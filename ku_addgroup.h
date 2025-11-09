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
 *  MERCHANTABILITY or FITNESS for a particular PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public License
 *  along with this library; see the file COPYING.LIB.  If not, write to
 *  the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 *  Boston, MA 02110-1301, USA.
 **/


#ifndef _KU_ADDGROUP_H_
#define _KU_ADDGROUP_H_

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>

#include "ku_group.h"
#include "sid.h"

class KU_AddGroup : public QDialog
{
  Q_OBJECT
public:
  KU_AddGroup(QWidget* parent, gid_t agid);

  QLineEdit *leName;
  QSpinBox *sbGid;

  const SID &getSID() { return mSid; }

protected Q_SLOTS:
  virtual void accept();

protected:
  SID mSid;
};

#endif // _KU_ADDGROUP_H_
