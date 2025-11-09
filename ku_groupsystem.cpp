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
#include <grp.h>

#include "ku_groupsystem.h"

KU_GroupSystem::KU_GroupSystem(KConfigSkeleton *cfg) : KU_Groups( (KU_Prefs*)cfg )
{
  caps = Cap_POSIX;
#ifdef HAVE_GSHADOW_H
  caps |= Cap_Passwd;
#endif
}

KU_GroupSystem::~KU_GroupSystem()
{
}

bool KU_GroupSystem::reload()
{
  struct group *g;
  int i;
  char **mem;

  clear();
  setgrent();
  while( (g = getgrent()) != NULL )
  {
    KU_Group group( g->gr_name, g->gr_passwd, g->gr_gid );
    i = 0;
    mem = g->gr_mem;
    while( *mem )
    {
      group.addUser( *mem );
      mem++;
    }
    append( group );
  }
  endgrent();
  return true;
}
