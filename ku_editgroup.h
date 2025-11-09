/*
 *  Copyright (c) 2004 Szombathelyi György <gyurco@freemail.hu>
 *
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


#ifndef _KU_EDITGROUP_H_
#define _KU_EDITGROUP_H_

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QListWidget>

#include "ku_group.h"
#include "sid.h"

class KU_EditGroup : public QDialog
{
  Q_OBJECT
public:
  KU_EditGroup(QWidget* parent, KU_Group *AGroup, bool samba);
  KU_Group getGroup() const { return *mGroup; }

protected Q_SLOTS:
  void addUser();
  void removeUser();
  virtual void accept();

protected:
  KU_Group *mGroup;
  bool mSamba;
  QLineEdit *leName;
  QSpinBox *sbGid;
  QListWidget *lwUsers;
};

#endif // _KU_EDITGROUP_H_
