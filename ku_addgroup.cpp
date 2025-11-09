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


#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

#include <KLocalizedString>

#include "ku_addgroup.h"

KU_AddGroup::KU_AddGroup(QWidget* parent, gid_t agid) : QDialog(parent)
{
  QVBoxLayout *toplayout = new QVBoxLayout( this );
  QGridLayout *grid = new QGridLayout();
  toplayout->addLayout( grid );

  QLabel *lName = new QLabel( i18n("Name:"), this );
  leName = new QLineEdit( this );
  grid->addWidget( lName, 0, 0 );
  grid->addWidget( leName, 0, 1 );

  QLabel *lGid = new QLabel( i18n("Group ID:"), this );
  sbGid = new QSpinBox( this );
  sbGid->setRange( 0, 65535 );
  sbGid->setValue( agid );
  grid->addWidget( lGid, 1, 0 );
  grid->addWidget( sbGid, 1, 1 );

  QHBoxLayout *buttonbox = new QHBoxLayout();
  toplayout->addLayout( buttonbox );
  QPushButton *okbutton = new QPushButton( i18n("OK"), this );
  connect( okbutton, SIGNAL(clicked()), this, SLOT(accept()) );
  buttonbox->addWidget( okbutton );
  QPushButton *cancelbutton = new QPushButton( i18n("Cancel"), this );
  connect( cancelbutton, SIGNAL(clicked()), this, SLOT(reject()) );
  buttonbox->addWidget( cancelbutton );
}

void KU_AddGroup::accept()
{
  QDialog::accept();
}
