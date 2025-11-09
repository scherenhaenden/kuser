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

#include "ku_groupmodel.h"

KU_GroupModel::KU_GroupModel(KU_Groups *groups)
  : mGroups(groups)
{
}

int KU_GroupModel::rowCount( const QModelIndex & parent ) const
{
  if (parent.isValid())
    return 0;
  return mGroups->count();
}

int KU_GroupModel::columnCount( const QModelIndex & parent ) const
{
  if (parent.isValid())
    return 0;
  return 2;
}

QVariant KU_GroupModel::headerData( int section, Qt::Orientation orientation, int role ) const
{
  if (role != Qt::DisplayRole)
    return QVariant();

  if (orientation == Qt::Horizontal) {
    switch (section) {
      case 0:
        return i18n("Group Name");
      case 1:
        return i18n("GID");
    }
  }
  return QAbstractTableModel::headerData(section, orientation, role);
}

QVariant KU_GroupModel::data( const QModelIndex & index, int role ) const
{
  if (!index.isValid())
    return QVariant();

  if (index.row() >= mGroups->count())
    return QVariant();

  if (role == Qt::DisplayRole)
  {
    const KU_Group &group = mGroups->at(index.row());
    switch (index.column())
    {
      case 0:
        return group.getName();
      case 1:
        return group.getGID();
    }
  }
  return QVariant();
}

bool KU_GroupModel::insertRows( int row, int count, const QModelIndex & parent )
{
  beginInsertRows(parent, row, row + count - 1);
  for (int i = 0; i < count; ++i) {
    mGroups->insert(row + i, KU_Group());
  }
  endInsertRows();
  return true;
}

bool KU_GroupModel::removeRows( int row, int count, const QModelIndex & parent )
{
  beginRemoveRows(parent, row, row + count - 1);
  for (int i = 0; i < count; ++i) {
    mGroups->removeAt(row);
  }
  endRemoveRows();
  return true;
}

bool KU_GroupModel::setData( const QModelIndex & index, const QVariant & value, int role )
{
  if (role != Qt::EditRole)
    return false;

  KU_Group &group = (*mGroups)[index.row()];
  switch (index.column())
  {
    case 0:
      group.setName(value.toString());
      break;
    case 1:
      group.setGID(value.toUInt());
      break;
  }
  emit dataChanged(index, index);
  return true;
}

void KU_GroupModel::commitMod()
{
  mGroups->commitMod();
  init();
}

void KU_GroupModel::commitDel()
{
  mGroups->commitDel();
  init();
}

void KU_GroupModel::commitAdd()
{
  mGroups->commitAdd();
  init();
}

bool KU_GroupSortingProxyModel::lessThan( const QModelIndex & left, const QModelIndex & right ) const
{
  if (left.column() == 1)
  {
    return sourceModel()->data(left).toUInt() < sourceModel()->data(right).toUInt();
  }
  return QSortFilterProxyModel::lessThan(left, right);
}

bool KU_GroupSortingProxyModel::filterAcceptsRow( int source_row, const QModelIndex & source_parent ) const
{
  if (mFirstGroup == 0)
    return true;

  QModelIndex index = sourceModel()->index(source_row, 1, source_parent);
  return sourceModel()->data(index).toUInt() >= mFirstGroup;
}
