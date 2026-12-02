// SPDX-FileCopyrightText: 2026 Carl Schwan <carl@carlschwan.eu>
// SPDX-License-Identifier: LGPL-2.0-or-later

#include "messagequeuebatchjob.h"

#include <Akonadi/AddressAttribute>
#include <Akonadi/DispatchModeAttribute>
#include <Akonadi/ItemCreateJob>
#include <Akonadi/MessageFlags>
#include <Akonadi/SentActionAttribute>
#include <Akonadi/SentBehaviourAttribute>
#include <Akonadi/SpecialMailCollections>
#include <Akonadi/SpecialMailCollectionsRequestJob>
#include <Akonadi/TransactionSequence>
#include <Akonadi/TransportAttribute>
#include <KLocalizedString>
#include <KMime/Message>

using namespace Akonadi;

class Akonadi::MessageQueueBatchJobPrivate
{
public:
    Item defaults;
    Item::List messages;
    Item::List queuedMessages;
};

MessageQueueBatchJob::MessageQueueBatchJob(QObject *parent)
    : KCompositeJob(parent)
    , d(std::make_unique<MessageQueueBatchJobPrivate>())
{
}

MessageQueueBatchJob::~MessageQueueBatchJob() = default;

void MessageQueueBatchJob::setMessages(const Item::List &messages)
{
    d->messages = messages;
}

AddressAttribute &MessageQueueBatchJob::addressAttribute()
{
    return *d->defaults.attribute<AddressAttribute>(Item::AddIfMissing);
}

TransportAttribute &MessageQueueBatchJob::transportAttribute()
{
    return *d->defaults.attribute<TransportAttribute>(Item::AddIfMissing);
}

DispatchModeAttribute &MessageQueueBatchJob::dispatchModeAttribute()
{
    return *d->defaults.attribute<DispatchModeAttribute>(Item::AddIfMissing);
}

SentBehaviourAttribute &MessageQueueBatchJob::sentBehaviourAttribute()
{
    return *d->defaults.attribute<SentBehaviourAttribute>(Item::AddIfMissing);
}

SentActionAttribute &MessageQueueBatchJob::sentActionAttribute()
{
    return *d->defaults.attribute<SentActionAttribute>(Item::AddIfMissing);
}

Item::List MessageQueueBatchJob::queuedMessages() const
{
    return isFinished() && !error() ? d->queuedMessages : Item::List();
}

void MessageQueueBatchJob::start()
{
    QString validationError;
    if (d->messages.isEmpty()) {
        validationError = i18n("No messages to queue.");
    }
    for (auto &item : d->messages) {
        if (!item.hasAttribute<AddressAttribute>()) {
            item.addAttribute(addressAttribute().clone());
        }
        if (!item.hasAttribute<TransportAttribute>()) {
            item.addAttribute(transportAttribute().clone());
        }
        if (!item.hasAttribute<DispatchModeAttribute>()) {
            item.addAttribute(dispatchModeAttribute().clone());
        }
        if (!item.hasAttribute<SentBehaviourAttribute>()) {
            item.addAttribute(sentBehaviourAttribute().clone());
        }
        if (!item.hasAttribute<SentActionAttribute>()) {
            item.addAttribute(sentActionAttribute().clone());
        }
        const auto address = item.attribute<AddressAttribute>();
        const auto sent = item.attribute<SentBehaviourAttribute>();
        if (!item.hasPayload<std::shared_ptr<KMime::Message>>() || !item.payload<std::shared_ptr<KMime::Message>>()) {
            validationError = i18n("Empty message.");
        } else if (!address || (address->to().isEmpty() && address->cc().isEmpty() && address->bcc().isEmpty())) {
            validationError = i18n("Message has no recipients.");
        } else if (item.attribute<TransportAttribute>()->transportId() < 0) {
            validationError = i18n("Message has no transport.");
        } else if (sent && sent->sentBehaviour() == SentBehaviourAttribute::MoveToCollection && !sent->moveToCollection().isValid()) {
            validationError = i18n("Message has invalid sent-mail folder.");
        }
        if (!validationError.isEmpty()) {
            break;
        }
    }
    if (!validationError.isEmpty()) {
        setError(KJob::UserDefinedError);
        setErrorText(validationError);
        emitResult();
        return;
    }

    auto request = new SpecialMailCollectionsRequestJob(this);
    request->requestDefaultCollection(SpecialMailCollections::Outbox);
    connect(request, &KJob::result, this, [this, request](KJob *job) {
        if (job->error()) {
            setError(job->error());
            setErrorText(job->errorText());
            emitResult();
            return;
        }

        auto transaction = new TransactionSequence(this);
        addSubjob(transaction);
        for (auto item : std::as_const(d->messages)) {
            item.setMimeType(KMime::Message::mimeType());
            const auto message = item.payload<std::shared_ptr<KMime::Message>>();
            MessageFlags::copyMessageFlags(*message, item);
            item.setFlag(MessageFlags::Queued);

            // Store the item in the outbox.
            auto create = new ItemCreateJob(item, request->collection(), transaction);
            connect(create, &KJob::result, this, [this, create](KJob *result) {
                if (!result->error()) {
                    d->queuedMessages.append(create->item());
                }
            });
        }
    });
    request->start();
}

void MessageQueueBatchJob::slotResult(KJob *job)
{
    KCompositeJob::slotResult(job);
    if (!error()) {
        emitResult();
    }
}

#include "moc_messagequeuebatchjob.cpp"
