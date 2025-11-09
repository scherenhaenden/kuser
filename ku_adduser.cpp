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
 *  Library General Public License for more details
 *
 *  You should have received a copy of the GNU Library General Public License
 *  along with this library; see the file COPYING.LIB.  If not, write to
 *  the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 *  Boston, MA 02110-1301, USA.
 **/


#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

#include <KLocalizedString>

#include "ku_adduser.h"

KU_AddUser::KU_AddUser(QWidget* parent, bool samba, uid_t auid, gid_t agid)
  : KU_EditUser(parent, new KU_User(), samba, false)
{
  QVBoxLayout *toplayout = new QVBoxLayout( this );
  QGridLayout *grid = new QGridLayout();
  toplayout->addLayout( grid );

  QLabel *lName = new QLabel( i18n("Name:"), this );
  leName = new QLineEdit( this );
  grid->addWidget( lName, 0, 0 );
  grid->addWidget( leName, 0, 1 );

  QLabel *lFullName = new QLabel( i18n("Full Name:"), this );
  leFullName = new QLineEdit( this );
  grid->addWidget( lFullName, 1, 0 );
  grid->addWidget( leFullName, 1, 1 );

  QLabel *lHome = new QLabel( i18n("Home Directory:"), this );
  leHome = new QLineEdit( this );
  grid->addWidget( lHome, 2, 0 );
  grid->addWidget( leHome, 2, 1 );

  QLabel *lShell = new QLabel( i18n("Shell:"), this );
  leShell = new QLineEdit( this );
  grid->addWidget( lShell, 3, 0 );
  grid->addWidget( leShell, 3, 1 );

  QLabel *lUid = new QLabel( i18n("User ID:"), this );
  sbUid = new QSpinBox( this );
  sbUid->setRange( 0, 65535 );
  sbUid->setValue( auid );
  grid->addWidget( lUid, 4, 0 );
  grid->addWidget( sbUid, 4, 1 );

  QLabel *lGid = new QLabel( i18n("Group ID:"), this );
  sbGid = new QSpinBox( this );
  sbGid->setRange( 0, 65535 );
  sbGid->setValue( agid );
  grid->addWidget( lGid, 5, 0 );
  grid->addWidget( sbGid, 5, 1 );

  cbPrivateGroup = new QCheckBox( i18n("Create a private group for this user"), this );
  grid->addWidget( cbPrivateGroup, 6, 0, 1, 2 );

  cbDelHome = new QCheckBox( i18n("Delete home directory when user is deleted"), this );
  grid->addWidget( cbDelHome, 7, 0, 1, 2 );

  cbDelMail = new QCheckBox( i18n("Delete mail spool when user is deleted"), this );
  grid->addWidget( cbDelMail, 8, 0, 1, 2 );

  QHBoxLayout *buttonbox = new QHBoxLayout();
  toplayout->addLayout( buttonbox );
  QPushButton *okbutton = new QPushButton( i18n("OK"), this );
  connect( okbutton, SIGNAL(clicked()), this, SLOT(accept()) );
  buttonbox->addWidget( okbutton );
  QPushButton *cancelbutton = new QPushButton( i18n("Cancel"), this );
  connect( cancelbutton, SIGNAL(clicked()), this, SLOT(reject()) );
  buttonbox->addWidget( cancelbutton );
}

bool KU_AddUser::createPrivateGroup() const
{
  return cbPrivateGroup->isChecked();
}
