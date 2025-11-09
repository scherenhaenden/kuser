/*
 *  Copyright (c) 2004 Szombathelyi György <gyurco@freemail.hu>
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

#include <QByteArray>
#include <QLabel>
#include <QCryptographicHash>
#include <QDebug>
#include <KLocalizedString>

#include "ku_userldap.h"
#include "ku_misc.h"

KU_UserLDAP::KU_UserLDAP(KU_Prefs *cfg) : KU_Users( cfg )
{
}

KU_UserLDAP::~KU_UserLDAP()
{
}

QString KU_UserLDAP::getRDN(const KU_User &user) const
{
    return QString();
}

void KU_UserLDAP::createPassword( KU_User &user, const QString &password )
{
}

bool KU_UserLDAP::reload()
{
  return true;
}

bool KU_UserLDAP::dbcommit()
{
  return true;
}
