/*
  SPDX-FileCopyrightText: 2009 Kevin Ottens <ervin@kde.org>

  SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include "akonadi-mime_export.h"

#include <Akonadi/Attribute>

#include <KIMAP/Acl>

#include <QMap>

#include <memory>
namespace Akonadi
{
class ImapAclAttributePrivate;
/*!
 * \class Akonadi::ImapAclAttribute
 * \brief The ImapAclAttribute class stores IMAP ACL information as an Akonadi attribute
 * \inmodule AkonadiMime
 * \inheaderfile Akonadi/ImapAclAttribute
 * \author Kevin Ottens <ervin@kde.org>
 */
class AKONADI_MIME_EXPORT ImapAclAttribute : public Akonadi::Attribute
{
public:
    /*!
     * Constructs a default ImapAclAttribute.
     */
    ImapAclAttribute();
    /*!
     * Constructs an ImapAclAttribute with given rights.
     * \a rights The current ACL rights
     * \a oldRights The previous ACL rights
     */
    ImapAclAttribute(const QMap<QByteArray, KIMAP::Acl::Rights> &rights, const QMap<QByteArray, KIMAP::Acl::Rights> &oldRights);
    /*!
     * Destructs the ImapAclAttribute.
     */
    ~ImapAclAttribute() override;
    /*!
     * Sets the ACL rights.
     * \a rights The ACL rights map
     */
    void setRights(const QMap<QByteArray, KIMAP::Acl::Rights> &rights);
    /*!
     * Returns the current ACL rights.
     */
    [[nodiscard]] QMap<QByteArray, KIMAP::Acl::Rights> rights() const;
    /*!
     * Returns the previous ACL rights.
     */
    [[nodiscard]] QMap<QByteArray, KIMAP::Acl::Rights> oldRights() const;
    /*!
     * Sets the user's own ACL rights.
     * \a rights The user's ACL rights
     */
    void setMyRights(KIMAP::Acl::Rights rights);
    /*!
     * Returns the user's own ACL rights.
     */
    [[nodiscard]] KIMAP::Acl::Rights myRights() const;
    /*!
     * Returns the type of this attribute.
     */
    [[nodiscard]] QByteArray type() const override;
    /*!
     * Returns a new ImapAclAttribute with the same data
     */
    ImapAclAttribute *clone() const override;
    /*!
     * Serializes this attribute to a byte array.
     * Returns the serialized attribute data
     */
    [[nodiscard]] QByteArray serialized() const override;
    /*!
     * Deserializes an attribute from a byte array.
     * \a data The serialized attribute data
     */
    void deserialize(const QByteArray &data) override;

    /*!
     * Compares this attribute with another for equality.
     * \a other The attribute to compare with
     * Returns true if equal, false otherwise
     */
    bool operator==(const ImapAclAttribute &other) const;

private:
    std::unique_ptr<ImapAclAttributePrivate> const d;
};
}
