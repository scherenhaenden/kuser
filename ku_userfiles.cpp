/*
 *  Copyright (c) 1998 Denis Perchine <dyp@perchine.com>
 *  Copyright (c) 2004 Szombathelyi György <gyurco@freemail.hu>
 *  Maintained by Adriaan de Groot <groot@kde.org>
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

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pwd.h>
#include <shadow.h>
#include <grp.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>

#include <QFile>

#include <KDebug>
#include <KStandardDirs>
#include <KSaveFile>

#include "ku_userfiles.h"

KU_UserFiles::KU_UserFiles(KConfigSkeleton *cfg) : KU_Users( (KU_Prefs*)cfg )
{
  pw_backuped = false;
  s_backuped = false;
  caps = Cap_POSIX;
#ifdef HAVE_SHADOW_H
  caps |= Cap_Shadow;
#endif
}

KU_UserFiles::~KU_UserFiles()
{
}

bool KU_UserFiles::reload()
{
  clear();
  return loadpwd() && loadsdw();
}

bool KU_UserFiles::dbcommit()
{
  return savepwd();
}

void KU_UserFiles::createPassword( KU_User &user, const QString &password )
{
  user.setPwd( password );
}

bool KU_UserFiles::loadpwd()
{
  struct passwd *p;

  setpwent();
  while( (p = getpwent()) != NULL )
  {
    KU_User u( p->pw_name, p->pw_gecos, p->pw_dir, p->pw_shell,
      p->pw_uid, p->pw_gid );
    u.setPwd( p->pw_passwd );
    append( u );
  }
  endpwent();
  return true;
}

bool KU_UserFiles::loadsdw()
{
#ifdef HAVE_SHADOW_H
  struct spwd *s;
  int i;

  setspent();
  while( (s = getspent()) != NULL )
  {
    if ( ( i = lookup( s->sp_namp ) ) > -1 )
    {
      KU_User &u = (*this)[i];
      u.setPwd( s->sp_pwdp );
      u.setLastChange( s->sp_lstchg );
      u.setMin( s->sp_min );
      u.setMax( s->sp_max );
      u.setWarn( s->sp_warn );
      u.setInactive( s->sp_inact );
      u.setExpire( s->sp_expire );
      u.setFlag( s->sp_flag );
    }
  }
  endspent();
#endif
  return true;
}

bool KU_UserFiles::savepwd()
{
  return true;
}
