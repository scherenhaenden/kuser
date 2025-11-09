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


#ifndef _KU_USER_H_
#define _KU_USER_H_

#include <QString>
#include <QList>
#include <QObject>

#include "sid.h"
#include "ku_prefs.h"

class KU_User
{
public:
  enum Caps {
    Cap_None = 0,
    Cap_POSIX = 1,
    Cap_Shadow = 2,
    Cap_Samba = 4,
    Cap_InetOrg = 8,
    Cap_Kerberos = 16,
    Cap_BSD = 32,
    Cap_Disable_POSIX = 64
  };

  KU_User();
  KU_User(const QString &AuserName, const QString &AfullName,
    const QString &AhomeDir, const QString &Ashell,
    uid_t Auid, gid_t Agid);
  virtual ~KU_User();

  const QString &getName() const { return mName; }
  void setName(const QString &AName) { mName = AName; }
  const QString &getFullName() const { return mFullName; }
  void setFullName(const QString &AFullName) { mFullName = AFullName; }
  const QString &getHomeDir() const { return mHomeDir; }
  void setHomeDir(const QString &AHomeDir) { mHomeDir = AHomeDir; }
  const QString &getShell() const { return mShell; }
  void setShell(const QString &AShell) { mShell = AShell; }

  uid_t getUID() const { return mUid; }
  void setUID(uid_t AUid) { mUid = AUid; }

  gid_t getGID() const { return mGid; }
  void setGID(gid_t AGid) { mGid = AGid; }

  const QString &getPwd() const { return mPwd; }
  void setPwd(const QString &APwd) { mPwd = APwd; }

  time_t getLastChange() const { return mLastChange; }
  void setLastChange( time_t val) { mLastChange = val; }

  int getMin() const { return mMin; }
  void setMin(int val) { mMin = val; }
  int getMax() const { return mMax; }
  void setMax(int val) { mMax = val; }
  int getWarn() const { return mWarn; }
  void setWarn(int val) { mWarn = val; }
  int getInactive() const { return mInactive; }
  void setInactive(int val) { mInactive = val; }
  time_t getExpire() const { return mExpire; }
  void setExpire(time_t val) { mExpire = val; }
  long getFlag() const { return mFlag; }
  void setFlag(long val) { mFlag = val; }

  bool getDisabled() const { return mDisabled; }
  void setDisabled(bool val) { mDisabled = val; }

  const SID &getSID() const { return mSid; }
  void setSID(const SID &val) { mSid = val; }

  const SID &getPGSID() const { return mPgSid; }
  void setPGSID(const SID &val) { mPgSid = val; }

  const QString &getLMPwd() const { return mLMPwd; }
  void setLMPwd(const QString &val) { mLMPwd = val; }

  const QString &getNTPwd() const { return mNTPwd; }
  void setNTPwd(const QString &val) { mNTPwd = val; }

  const QString &getHomePath() const { return mHomePath; }
  void setHomePath(const QString &val) { mHomePath = val; }
  const QString &getHomeDrive() const { return mHomeDrive; }
  void setHomeDrive(const QString &val) { mHomeDrive = val; }
  const QString &getLoginScript() const { return mLoginScript; }
  void setLoginScript(const QString &val) { mLoginScript = val; }
  const QString &getProfilePath() const { return mProfilePath; }
  void setProfilePath(const QString &val) { mProfilePath = val; }
  const QString &getWorkstations() const { return mWorkstations; }
  void setWorkstations(const QString &val) { mWorkstations = val; }
  const QString &getDomain() const { return mDomain; }
  void setDomain(const QString &val) { mDomain = val; }

  int getCaps() const { return mCaps; }
  void setCaps( int val ) { mCaps = val; }

  bool getDeleteHome() const { return mDeleteHome; }
  void setDeleteHome(bool val) { mDeleteHome = val; }

  bool getDeleteMailBox() const { return mDeleteMailBox; }
  void setDeleteMailBox(bool val) { mDeleteMailBox = val; }

  const QString &getOffice1() const { return mOffice1; }
  void setOffice1(const QString &val) { mOffice1 = val; }
  const QString &getOffice2() const { return mOffice2; }
  void setOffice2(const QString &val) { mOffice2 = val; }
  const QString &getAddress() const { return mAddress; }
  void setAddress(const QString &val) { mAddress = val; }

  const QString &getSurname() const { return mSurname; }
  void setSurname(const QString &val) { mSurname = val; }
  const QString &getEmail() const { return mEmail; }
  void setEmail(const QString &val) { mEmail = val; }

  const QString &getOffice() const { return mOffice; }
  void setOffice(const QString &val) { mOffice = val; }
  const QString &getWorkPhone() const { return mWorkPhone; }
  void setWorkPhone(const QString &val) { mWorkPhone = val; }
  const QString &getHomePhone() const { return mHomePhone; }
  void setHomePhone(const QString &val) { mHomePhone = val; }
  const QString &getClass() const { return mClass; }
  void setClass(const QString &val) { mClass = val; }

  KU_User &operator=( const KU_User &user );

protected:
  QString mName;
  QString mFullName;
  QString mHomeDir;
  QString mShell;
  uid_t mUid;
  gid_t mGid;
  QString mPwd;
  time_t mLastChange;
  int mMin, mMax, mWarn, mInactive;
  time_t mExpire;
  long mFlag;
  bool mDisabled;
  SID mSid;
  SID mPgSid;
  QString mLMPwd;
  QString mNTPwd;
  QString mHomePath;
  QString mHomeDrive;
  QString mLoginScript;
  QString mProfilePath;
  QString mWorkstations;
  QString mDomain;
  int mCaps;
  bool mDeleteHome;
  bool mDeleteMailBox;

  QString mSurname, mEmail;

  QString mOffice1, mOffice2, mAddress;
  QString mOffice, mWorkPhone, mHomePhone, mClass;
};

class KU_Users : public QList<KU_User>
{
public:
  enum ErrorCode {
    NO_ERROR,
    PERMISSION_DENIED,
    EXEC_FAILED,
    SOURCE_NOT_FOUND,
    OTHER_ERROR
  };
  enum { NO_FREE = (uid_t) -1 };
  KU_Users(KU_Prefs *cfg);
  virtual ~KU_Users();
  virtual bool reload() = 0;
  virtual bool dbcommit() = 0;
  virtual void createPassword( KU_User &user, const QString &password );
  virtual void doCreate( KU_User *user );
  virtual void doDelete( KU_User *user );
  int lookup(const QString &name) const;
  int lookup(uid_t uid) const;
  int lookup_sam(uint rid) const;

  const QString &errorString() const { return mErrorString; }
  const QString &errorDetails() const { return mErrorDetails; }
  ErrorCode errorCode() const { return mErrorCode; }

  int getCaps() const { return caps; }
  const QString &getDOMSID() const { return domsid; }

  uid_t first_free();
  uint first_free_sam();

  typedef QMap< int, KU_User > ModList;
  typedef QList< KU_User > AddList;
  typedef QList< int > DelList;

  void mod( int index, const KU_User &user );
  void add( const KU_User &user );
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

typedef QList<KU_User>::Iterator KU_UserIterator;
typedef QList<KU_User>::ConstIterator KU_UserConstIterator;

#endif //_KU_USER_H_
