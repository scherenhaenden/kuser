/*
 *  Copyright (c) 2006 Szombathelyi György <gyurco@freemail.hu>
 *
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public License
 *  along with this library; see the file COPYING.LIB.  If not, write to
 *  the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 *  Boston, MA 02110-1301, USA.
 **/

#include <KLocalizedString>

#include "ku_usermodel.h"

KU_UserModel::KU_UserModel(KU_Users *users)
  : mUsers(users)
{
}

int KU_UserModel::rowCount( const QModelIndex & parent ) const
{
  if (parent.isValid())
    return 0;
  return mUsers->count();
}

int KU_UserModel::columnCount( const QModelIndex & parent ) const
{
  if (parent.isValid())
    return 0;
  return 4;
}

QVariant KU_UserModel::headerData( int section, Qt::Orientation orientation, int role ) const
{
  if (role != Qt::DisplayRole)
    return QVariant();

  if (orientation == Qt::Horizontal) {
    switch (section) {
      case 0:
        return i18n("User Name");
      case 1:
        return i18n("UID");
      case 2:
        return i18n("Group");
      case 3:
        return i18n("Full Name");
    }
  }
  return QAbstractTableModel::headerData(section, orientation, role);
}

QVariant KU_UserModel::data( const QModelIndex & index, int role ) const
{
  if (!index.isValid())
    return QVariant();

  if (index.row() >= mUsers->count())
    return QVariant();

  if (role == Qt::DisplayRole)
  {
    const KU_User &user = mUsers->at(index.row());
    switch (index.column())
    {
      case 0:
        return user.getName();
      case 1:
        return user.getUID();
      case 2:
        return user.getGID();
      case 3:
        return user.getFullName();
    }
  }
  return QVariant();
}

bool KU_UserModel::insertRows( int row, int count, const QModelIndex & parent )
{
  beginInsertRows(parent, row, row + count - 1);
  for (int i = 0; i < count; ++i) {
    mUsers->insert(row + i, KU_User());
  }
  endInsertRows();
  return true;
}

bool KU_UserModel::removeRows( int row, int count, const QModelIndex & parent )
{
  beginRemoveRows(parent, row, row + count - 1);
  for (int i = 0; i < count; ++i) {
    mUsers->removeAt(row);
  }
  endRemoveRows();
  return true;
}

bool KU_UserModel::setData( const QModelIndex & index, const QVariant & value, int role )
{
  if (role != Qt::EditRole)
    return false;

  KU_User &user = (*mUsers)[index.row()];
  switch (index.column())
  {
    case 0:
      user.setName(value.toString());
      break;
    case 1:
      user.setUID(value.toUInt());
      break;
    case 2:
      user.setGID(value.toUInt());
      break;
    case 3:
      user.setFullName(value.toString());
      break;
  }
  emit dataChanged(index, index);
  return true;
}

void KU_UserModel::commitMod()
{
  mUsers->commitMod();
  init();
}

void KU_UserModel::commitDel()
{
  mUsers->commitDel();
  init();
}

void KU_UserModel::commitAdd()
{
  mUsers->commitAdd();
  init();
}

bool KU_UserSortingProxyModel::lessThan( const QModelIndex & left, const QModelIndex & right ) const
{
  if (left.column() == 1 || left.column() == 2)
  {
    return sourceModel()->data(left).toUInt() < sourceModel()->data(right).toUInt();
  }
  return QSortFilterProxyModel::lessThan(left, right);
}

bool KU_UserSortingProxyModel::filterAcceptsRow( int source_row, const QModelIndex & source_parent ) const
{
  if (mFirstUser == 0)
    return true;

  QModelIndex index = sourceModel()->index(source_row, 1, source_parent);
  return sourceModel()->data(index).toUInt() >= mFirstUser;
}
