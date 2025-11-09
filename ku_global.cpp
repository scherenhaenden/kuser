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


#include <KConfig>
#include <KConfigGroup>
#include <KSharedConfig>
#include <KConfigSkeleton>

#include "ku_global.h"
#include "ku_prefs.h"
#include "ku_user.h"
#include "ku_group.h"
#include "ku_userfiles.h"
#include "ku_groupfiles.h"
#include "ku_usersystem.h"
#include "ku_groupsystem.h"
#include "ku_userldap.h"
#include "ku_groupldap.h"

KU_Users *KU_Global::mUsers = 0;
KU_Groups *KU_Global::mGroups = 0;
KU_Prefs *KU_Global::mCfg = 0;

void KU_Global::init()
{
  if ( ! mCfg ) {
    mCfg = new KU_Prefs( KSharedConfig::openConfig( "kuser" ), "local" );
  }

  initCfg( mCfg->connection() );
}

void KU_Global::initCfg( const QString &conn )
{
  if ( mUsers )
    delete mUsers;
  if ( mGroups )
    delete mGroups;

  KConfigGroup group = KConfig( "kuser" ).group( conn );
  QString type = group.readEntry( "Type", "local" );

  if ( type == "local" )
  {
    mUsers = new KU_UserFiles( (KConfigSkeleton*)mCfg );
    mGroups = new KU_GroupFiles( (KConfigSkeleton*)mCfg );
  } else if ( type == "ldap" ) {
#ifdef HAVE_KLDAP
    mUsers = new KU_UserLDAP( (KConfigSkeleton*)mCfg );
    mGroups = new KU_GroupLDAP( (KConfigSkeleton*)mCfg );
#else
    mUsers = new KU_UserSystem( (KConfigSkeleton*)mCfg );
    mGroups = new KU_GroupSystem( (KConfigSkeleton*)mCfg );
#endif
  } else {
    mUsers = new KU_UserSystem( (KConfigSkeleton*)mCfg );
    mGroups = new KU_GroupSystem( (KConfigSkeleton*)mCfg );
  }
}

KU_Users *KU_Global::users()
{
  return mUsers;
}

KU_Groups *KU_Global::groups()
{
  return mGroups;
}

KU_Prefs *KU_Global::kcfg()
{
  return mCfg;
}
