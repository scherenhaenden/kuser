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

#include "ku_delgroup.h"

KU_DelGroup::KU_DelGroup(KU_Group *AGroup, QWidget *parent) : QDialog(parent)
{
  QVBoxLayout *toplayout = new QVBoxLayout( this );
  QLabel *label = new QLabel( i18n("Are you sure you want to delete the group '%1'?", AGroup->getName()), this );
  toplayout->addWidget( label );

  QHBoxLayout *buttonbox = new QHBoxLayout();
  toplayout->addLayout( buttonbox );
  QPushButton *okbutton = new QPushButton( i18n("OK"), this );
  connect( okbutton, SIGNAL(clicked()), this, SLOT(accept()) );
  buttonbox->addWidget( okbutton );
  QPushButton *cancelbutton = new QPushButton( i18n("Cancel"), this );
  connect( cancelbutton, SIGNAL(clicked()), this, SLOT(reject()) );
  buttonbox->addWidget( cancelbutton );
}
