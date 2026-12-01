/*
  SPDX-FileCopyrightText: 2009 Constantin Berzan <exit3219@gmail.com>

  SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "messagequeuejob.h"

#include "messagequeuebatchjob.h"

#include <Akonadi/Item>

using namespace Akonadi;
using namespace KMime;

/**
  @internal
*/
class Akonadi::MessageQueueJobPrivate
{
public:
    explicit MessageQueueJobPrivate(MessageQueueJob *qq)
        : q(qq)
    {
    }

    MessageQueueJob *const q;

    std::shared_ptr<Message> message;
    TransportAttribute transportAttribute;
    DispatchModeAttribute dispatchModeAttribute;
    SentBehaviourAttribute sentBehaviourAttribute;
    SentActionAttribute sentActionAttribute;
    AddressAttribute addressAttribute;
};

MessageQueueJob::MessageQueueJob(QObject *parent)
    : KCompositeJob(parent)
    , d(new MessageQueueJobPrivate(this))
{
}

MessageQueueJob::~MessageQueueJob() = default;

std::shared_ptr<Message> MessageQueueJob::message() const
{
    return d->message;
}

DispatchModeAttribute &MessageQueueJob::dispatchModeAttribute()
{
    return d->dispatchModeAttribute;
}

AddressAttribute &MessageQueueJob::addressAttribute()
{
    return d->addressAttribute;
}

TransportAttribute &MessageQueueJob::transportAttribute()
{
    return d->transportAttribute;
}

SentBehaviourAttribute &MessageQueueJob::sentBehaviourAttribute()
{
    return d->sentBehaviourAttribute;
}

SentActionAttribute &MessageQueueJob::sentActionAttribute()
{
    return d->sentActionAttribute;
}

void MessageQueueJob::setMessage(const std::shared_ptr<Message> &message)
{
    d->message = message;
}

void MessageQueueJob::start()
{
    Item item;
    item.setPayload<std::shared_ptr<Message>>(d->message);
    item.addAttribute(d->addressAttribute.clone());
    item.addAttribute(d->dispatchModeAttribute.clone());
    item.addAttribute(d->sentBehaviourAttribute.clone());
    item.addAttribute(d->sentActionAttribute.clone());
    item.addAttribute(d->transportAttribute.clone());
    auto batch = new MessageQueueBatchJob(this);
    batch->setMessages({item});
    addSubjob(batch);
    batch->start();
}

void MessageQueueJob::slotResult(KJob *job)
{
    // error handling
    KCompositeJob::slotResult(job);

    if (!error()) {
        emitResult();
    }
}

#include "moc_messagequeuejob.cpp"
