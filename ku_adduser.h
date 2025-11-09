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


#ifndef _KU_ADDUSER_H_
#define _KU_ADDUSER_H_

#include "ku_edituser.h"
#include "ku_user.h"

class QCheckBox;

class KU_AddUser : public KU_EditUser
{
  Q_OBJECT
public:
  KU_AddUser(QWidget* parent, bool samba, uid_t auid, gid_t agid);

  bool createPrivateGroup() const;
  KU_User getNewUser() { return *mUser; }

protected:
  QCheckBox *cbPrivateGroup;
};

#endif // _KU_ADDUSER_H_
