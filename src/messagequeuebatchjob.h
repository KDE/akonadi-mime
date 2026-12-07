// SPDX-FileCopyrightText: 2026 Carl Schwan <carl@carlschwan.eu>
// SPDX-License-Identifier: LGPL-2.0-or-later

#pragma once

#include "akonadi-mime_export.h"

#include <Akonadi/AddressAttribute>
#include <Akonadi/DispatchModeAttribute>
#include <Akonadi/Item>
#include <Akonadi/SentActionAttribute>
#include <Akonadi/SentBehaviourAttribute>
#include <Akonadi/TransportAttribute>
#include <KCompositeJob>

#include <memory>

namespace Akonadi
{
class MessageQueueBatchJobPrivate;

/*!
 * \class Akonadi::MessageQueueBatchJob
 * \inmodule AkonadiMime
 * \inheaderfile Akonadi/MessageQueueBatchJob
 *
 * \brief Queues a batch of messages in a single transaction.
 *
 * Each item must have a KMime::Message shared-pointer payload. Batch attributes
 * provide the default envelope, transport, dispatch mode, sent behavior, and actions.
 * An attribute present on an item overrides that batch default. This allows Bcc
 * variants to use separate envelopes while sharing the other delivery settings.
 * All items are created in a single transaction before the dispatcher can see them.
 *
 * \since 6.10
 */
class AKONADI_MIME_EXPORT MessageQueueBatchJob : public KCompositeJob
{
    Q_OBJECT

public:
    /*! Creates a batch job. Call start() after setting the messages. */
    explicit MessageQueueBatchJob(QObject *parent = nullptr);
    /*!
     */
    ~MessageQueueBatchJob() override;

    /*! Sets the \a messages to queue. Must be called before start(). */
    void setMessages(const Akonadi::Item::List &messages);

    /*! Returns the committed items on success, or an empty list otherwise. */
    [[nodiscard]] Akonadi::Item::List queuedMessages() const;

    /*!
      Returns a reference to the address attribute for this message.
      Modify the returned attribute to change the receivers or the from
      address.
    */
    AddressAttribute &addressAttribute();

    /*!
      Returns a reference to the transport attribute for this message batch.
      Modify the returned attribute to change the transport used for
      sending the mail.
    */
    TransportAttribute &transportAttribute();

    /*!
      Returns a reference to the dispatch mode attribute for this message batch.
      Modify the returned attribute to change the dispatch mode.
    */
    DispatchModeAttribute &dispatchModeAttribute();

    /*!
      Returns a reference to the default sent behaviour attribute for this message batch.
      Modify the returned attribute to change the sent behaviour.
    */
    SentBehaviourAttribute &sentBehaviourAttribute();

    /*!
      Returns a reference to the sent behaviour attribute for this message batch.
      Modify the returned attribute to change the sent behaviour.
    */
    SentActionAttribute &sentActionAttribute();

    /*!
     */
    void start() override;

protected Q_SLOTS:
    /*!
     */
    void slotResult(KJob *job) override;

private:
    std::unique_ptr<MessageQueueBatchJobPrivate> const d;
};
}
