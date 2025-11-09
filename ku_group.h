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


#ifndef _KU_GROUP_H_
#define _KU_GROUP_H_

#include <QString>
#include <QList>

#include "sid.h"
#include "ku_prefs.h"

class KU_Group
{
public:
  enum Caps {
    Cap_None = 0,
    Cap_POSIX = 1,
    Cap_Passwd = 2,
    Cap_Samba = 4,
    Cap_ReadOnly = 8
  };
  KU_Group();
  KU_Group(const QString &AgroupName, const QString &Apasswd,
    gid_t Agid);
  virtual ~KU_Group();

  const QString &getName() const { return mName; }
  void setName(const QString &AName) { mName = AName; }
  const QString &getPwd() const { return mPwd; }
  void setPwd(const QString &APwd) { mPwd = APwd; }

  gid_t getGID() const { return mGid; }
  void setGID(gid_t AGid) { mGid = AGid; }

  uint count() const;
  void clear_users() { mUserList.clear(); }
  bool addUser(const QString &Auser);
  bool removeUser(const QString &Auser);
  const QString &user(uint Aindex) const;
  bool lookup_user(const QString &Auser) const;

  int getCaps() const { return mCaps; }
  void setCaps( int val ) { mCaps = val; }

  const SID &getSID() const { return mSid; }
  void setSID(const SID &val) { mSid = val; }
  const QString &getDesc() const { return mDesc; }
  void setDesc(const QString &val) { mDesc = val; }
  const QString &getDisplayName() const { return mDisplayName; }
  void setDisplayName(const QString &val) { mDisplayName = val; }
  int getType() const { return mType; }
  void setType(int val) { mType = val; }

protected:
  QString mName;
  QString mPwd;
  gid_t mGid;
  QStringList mUserList;
  int mCaps;
  SID mSid;
  QString mDesc;
  QString mDisplayName;
  int mType;
};

class KU_Groups : public QList<KU_Group>
{
public:
  enum ErrorCode {
    NO_ERROR,
    PERMISSION_DENIED,
    EXEC_FAILED,
    SOURCE_NOT_FOUND,
    OTHER_ERROR
  };
  enum { NO_FREE = (gid_t) -1 };
  KU_Groups( KU_Prefs *cfg );
  virtual ~KU_Groups();
  virtual bool reload() = 0;
  virtual bool dbcommit() = 0;
  int lookup(const QString &name) const;
  int lookup(gid_t gid) const;
  int lookup_sam( const SID &sid ) const;

  const QString &errorString() const { return mErrorString; }
  const QString &errorDetails() const { return mErrorDetails; }
  ErrorCode errorCode() const { return mErrorCode; }

  int getCaps() const { return caps; }
  const QString &getDOMSID() const { return domsid; }

  gid_t first_free();
  uint first_free_sam();

  typedef QMap< int, KU_Group > ModList;
  typedef QList< KU_Group > AddList;
  typedef QList< int > DelList;

  void mod( int index, const KU_Group &group );
  void add( const KU_Group &group );
  void del( int index );

  const ModList &getMod() const { return mMod; }
  const AddList &getAdd() const { return mAdd; }
  const DelList &getDel() const { return mDel; }

  void commitMod();
  void commitDel();
  void commitAdd();

  void cancelMods();

protected:
  KU_Prefs *mCfg;
  int caps;
  QString domsid;
  ModList mMod, mModSucc;
  AddList mAdd, mAddSucc;
  DelList mDel, mDelSucc;

  QString mErrorString;
  QString mErrorDetails;
  ErrorCode mErrorCode;

};

typedef QList<KU_Group>::Iterator KU_GroupIterator;
typedef QList<KU_Group>::ConstIterator KU_GroupConstIterator;


#endif // _KU_GROUP_H_
