/*
    SPDX-FileCopyrightText: 2006 Volker Krause <vkrause@kde.org>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include "akonadi-mime_export.h"

#include <Akonadi/EntityTreeModel>

namespace Akonadi
{
/*!
 * \class Akonadi::MessageModel
 * \inmodule AkonadiMime
 * \inheaderfile Akonadi/MessageModel
 *
 * A flat self-updating message model.
 */
class AKONADI_MIME_EXPORT MessageModel : public Akonadi::EntityTreeModel
{
    Q_OBJECT

public:
    /*!
      Column types.

      \value Subject Subject column.
      \value Sender Sender column.
      \value Receiver Receiver column.
      \value Date Date column.
      \value Size Size column.
    */
    enum Column {
        Subject,
        Sender,
        Receiver,
        Date,
        Size
    };

    /*!
      Creates a new message model.

      \a parent The parent object.
    */
    explicit MessageModel(Monitor *monitor, QObject *parent = nullptr);

    /*!
      Deletes the message model.
    */
    ~MessageModel() override = default;

protected:
    /*!
     */
    [[nodiscard]] int entityColumnCount(HeaderGroup headerGroup) const override;
    /*!
     */
    [[nodiscard]] QVariant entityHeaderData(int section, Qt::Orientation orientation, int role, HeaderGroup headerGroup) const override;
    /*!
     */
    [[nodiscard]] QVariant entityData(const Item &item, int column, int role = Qt::DisplayRole) const override;
};
}
