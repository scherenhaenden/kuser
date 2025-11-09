/*
 *  Copyright (c) 2004 Szombathelyi György <gyurco@freemail.hu>
 *
 *
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public
 *  License as published by the Free software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public License
 *  along with this library; see the file COPYING.LIB.  If not, write to
 *  the Free software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 *  Boston, MA 02110-1301, USA.
 **/


#ifndef _KU_EDITUSER_H_
#define _KU_EDITUSER_H_

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QTabWidget>

#include "ku_user.h"

class KU_EditUser : public QDialog
{
  Q_OBJECT
public:
  KU_EditUser(QWidget* parent, KU_User *AUser, bool samba, bool shadow);
  KU_User getUser() const { return *mUser; }
  const SID &getSID();
  const SID &getPGSID();

  QLineEdit *leName;
  QLineEdit *leFullName;
  QLineEdit *leHome;
  QLineEdit *leShell;
  QSpinBox *sbUid;
  QSpinBox *sbGid;
  QCheckBox *cbDelHome;
  QCheckBox *cbDelMail;

protected:
  void init();

protected Q_SLOTS:
  virtual void accept();

protected:
  KU_User *mUser;
  bool mSamba;
  bool mShadow;
  QTabWidget *tab;
};

#endif // _KU_EDITUSER_H_
