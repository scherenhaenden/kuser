/*
 *  Copyright (c) 1998 Denis Perchine <dyp@perchine.com>
 *  Copyright (c) 2004 Szombathelyi György <gyurco@freemail.hu>
 *  Former maintainer: Adriaan de Groot <groot@kde.org>
 *
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public
 *  License version 2 or at your option version 3 as published by
 *  the Free Software Foundation.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public License
 *  along with this library; see the file COPYING.LIB.  If not, write to
 *  the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 *  Boston, MA 2110-1301, USA.
 **/


#include <QHeaderView>
#include <QMessageBox>
#include <QTimer>
#include <ctime>

#include <KLocalizedString>
#include <KMessageBox>
#include <KStandardGuiItem>

#include "ku_global.h"
#include "ku_misc.h"
#include "ku_mainview.h"
#include "ku_adduser.h"
#include "ku_deluser.h"
#include "ku_edituser.h"
#include "ku_addgroup.h"
#include "ku_delgroup.h"
#include "ku_editgroup.h"
#include "ku_pwdlg.h"

KU_MainView::KU_MainView(QWidget *parent) : QTabWidget(parent)
{
  init();
  connect( this, SIGNAL(currentChanged(int)), this, SLOT(slotTabChanged()) );
}

KU_MainView::~KU_MainView()
{
  delete userview;
  delete groupview;
  delete usermodel;
  delete groupmodel;
}

void KU_MainView::init()
{
  users = nullptr;
  groups = nullptr;
  usermodel = nullptr;
  groupmodel = nullptr;

  userview = new QTreeView( nullptr );
  userview->setSelectionMode( QAbstractItemView::ExtendedSelection );
  userview->setRootIsDecorated( false );
  userview->setSortingEnabled(true);
  connect(userview->selectionModel(), SIGNAL(selectionChanged(const QItemSelection&, const QItemSelection&)), this, SLOT(userSelected()));
  addTab( userview, i18n("Users") );

  groupview = new QTreeView( nullptr );
  groupview->setSelectionMode( QAbstractItemView::ExtendedSelection );
  groupview->setRootIsDecorated( false );
  groupview->setSortingEnabled(true);
  connect(groupview->selectionModel(), SIGNAL(selectionChanged(const QItemSelection&, const QItemSelection&)), this, SLOT(groupSelected()));
  addTab( groupview, i18n("Groups") );
}

bool KU_MainView::queryClose()
{
  return ( updateUsers() && updateGroups() );
}

void KU_MainView::slotTabChanged()
{
  int index = currentIndex();
  qDebug("current tab changed to %i", index);
  if ( index == 0 )
  {
     emit userSelected(true);
     emit groupSelected(false);
  }
  else
  {
     emit userSelected(false);
     emit groupSelected(true);
  }
}

void KU_MainView::clearUsers()
{
  users = KU_Global::users();
  if ( users ) {
    users->clear();
  }
}

void KU_MainView::reloadUsers()
{
  users = KU_Global::users();
  if ( users ) {
    users->reload();
    if ( usermodel == nullptr ) {
      usermodel = new KU_UserModel( users );
      userproxymodel = new QSortFilterProxyModel(this);
      userproxymodel->setSourceModel(usermodel);
      userview->setModel( userproxymodel );
    }
    usermodel->init();
    userview->resizeColumnToContents( 0 );
  }
}

void KU_MainView::clearGroups()
{
  groups = KU_Global::groups();
  if ( groups ) {
    groups->clear();
  }
}

void KU_MainView::reloadGroups()
{
  groups = KU_Global::groups();
  if ( groups ) {
    groups->reload();
    if ( groupmodel == nullptr ) {
      groupmodel = new KU_GroupModel( groups );
      groupproxymodel = new QSortFilterProxyModel(this);
      groupproxymodel->setSourceModel(groupmodel);
      groupview->setModel( groupproxymodel );
    }
    groupmodel->init();
    groupview->resizeColumnToContents( 0 );
  }
}

void KU_MainView::setpwd()
{
  QModelIndexList selectedindexes = userview->selectionModel()->selectedRows();
  if ( selectedindexes.isEmpty() ) {
    if ( QMessageBox::question( nullptr, i18n("Change Password"),
      i18n("You have not selected any users. Change password for all users?"))
         == QMessageBox::No )
      return;
    // FIXME
    return;
  }

  for ( const QModelIndex &selectedindex : selectedindexes ) {
    QModelIndex index = userproxymodel->mapToSource(selectedindex);
    KU_User &user = (*users)[ index.row() ];
    KU_PwDlg *pwdlg = new KU_PwDlg(this);
    if ( pwdlg->exec() )
    {
      users->createPassword( user, pwdlg->getPassword() );
    }
    delete pwdlg;
  }
}

void KU_MainView::useradd()
{
  if (!users) return;

  KU_User user;
  bool samba = users->getCaps() & KU_User::Cap_Samba;

  if ( users->first_free() == KU_Users::NO_FREE ) {
    QMessageBox::warning( nullptr, i18n("Error"), i18n("You have run out of uid space.") );
    return;
  }

  KU_AddUser au(this, samba, users->first_free(), groups->first_free());
  if ( au.exec() )
  {
    QString name = au.leName->text();

    if ( users->lookup( name ) > -1 )
    {
      QMessageBox::warning( nullptr, i18n("Error"), i18n("User with name %1 already exists.", name ) );
      return;
    }

    user.setName( name );
    user.setFullName( au.leFullName->text() );
    user.setHomeDir( au.leHome->text() );
    user.setShell( au.leShell->text() );
    user.setUID( au.sbUid->value() );
    user.setGID( au.sbGid->value() );
    user.setDeleteHome( au.cbDelHome->isChecked() );
    user.setDeleteMailBox( au.cbDelMail->isChecked() );

    if ( users->getCaps() & KU_User::Cap_Shadow || samba ) {
      user.setLastChange( time(nullptr) );
    }

    if ( samba ) {
      user.setSID( au.getSID() );
      user.setPGSID( au.getPGSID() );
    }

    if ( au.createPrivateGroup() ) {
      // TODO
    }

    user = au.getNewUser();

    users->add( user );
    usermodel->init();
  }
}

void KU_MainView::useredit()
{
  if (!users) return;

  QList<int> selected;
  QModelIndexList selectedindexes = userview->selectionModel()->selectedRows();

  for ( const QModelIndex &selectedindex : selectedindexes ) {
    QModelIndex index = userproxymodel->mapToSource(selectedindex);
    selected << index.row();
  }

  bool samba = users->getCaps() & KU_User::Cap_Samba;

  for (int i : selected) {
    KU_User &user = (*users)[i];
    KU_EditUser eu( this, &user, samba,
      (users->getCaps() & KU_User::Cap_Shadow) != 0 );
    if ( eu.exec() )
    {
      users->mod( i, eu.getUser() );
    }
  }
}

void KU_MainView::userdel()
{
  if (!users) return;
  QModelIndexList selectedindexes = userview->selectionModel()->selectedRows();
  if ( selectedindexes.isEmpty() )
    return;

  QList<int> selected;
  for ( const QModelIndex &selectedindex : selectedindexes ) {
    QModelIndex index = userproxymodel->mapToSource(selectedindex);
    selected << index.row();
  }

  for ( int i : selected )
  {
    KU_User &user = (*users)[i];
    KU_DelUser du( &user, this );
    if ( du.exec() ) {
      int index = groups->lookup( user.getName() );
      if ( index > -1 ) {
        if ( QMessageBox::question( nullptr, i18n("Delete Group"), i18n("You are using private groups.\n"
          "Do you want to delete the private group for this user?") ) == QMessageBox::Yes )
        {
          groups->del( index );
        }
      }
      users->del( i );
    }
  }
}

void KU_MainView::grpadd()
{
  if (!groups) return;

  if ( groups->first_free() == KU_Groups::NO_FREE ) {
    QMessageBox::warning( nullptr, i18n("Error"), i18n("You have run out of gid space.") );
    return;
  }

  KU_AddGroup ag(this, groups->first_free());
  if ( ag.exec() ) {
    KU_Group group;
    group.setName( ag.leName->text() );
    group.setGID( ag.sbGid->value() );
    if ( groups->getCaps() & KU_Group::Cap_Samba ) {
      group.setSID( ag.getSID() );
    }
    groups->add( group );
    groupmodel->init();
  }
}

void KU_MainView::grpedit()
{
  if (!groups) return;
  QModelIndexList selectedindexes = groupview->selectionModel()->selectedRows();
  if ( selectedindexes.isEmpty() )
    return;

  bool samba = ( groups->getCaps() & KU_Group::Cap_Samba );

  for ( const QModelIndex &selectedindex : selectedindexes ) {
    QModelIndex index = groupproxymodel->mapToSource(selectedindex);
    KU_Group &group = (*groups)[index.row()];
    KU_EditGroup eg(this, &group, samba);
    if ( eg.exec() )
    {
      groups->mod( index.row(), eg.getGroup() );
    }
  }
}

void KU_MainView::grpdel()
{
  if (!groups) return;
  QModelIndexList selectedindexes = groupview->selectionModel()->selectedRows();
  if ( selectedindexes.isEmpty() )
    return;

  QStringList busy_groups;
  for ( const QModelIndex &selectedindex : selectedindexes ) {
    QModelIndex index = groupproxymodel->mapToSource(selectedindex);
    KU_Group &group = (*groups)[index.row()];
    for ( KU_UserConstIterator it = users->begin(); it != users->end(); ++it )
    {
      if ( it->getGID() == group.getGID() )
      {
        QMessageBox::critical( nullptr, i18n("Error"), i18n( "The group '%1' is the primary group of one or more users (such as '%2'); it cannot be deleted.", group.getName(), it->getName() ) );
        return;
      }
    }
  }

  if ( selectedindexes.count() == 1 ) {
    QModelIndex index = groupproxymodel->mapToSource(selectedindexes.first());
      if (QMessageBox::question( nullptr, i18n("Delete Group"),
        i18n("Are you sure you want to delete the group '%1'?", (*groups)[index.row()].getName())) == QMessageBox::Yes)
          groups->del( index.row() );
  } else {
      if (QMessageBox::question( nullptr, i18n("Delete Groups"),
        i18n("Are you sure you want to delete the selected groups?")) == QMessageBox::Yes)
      {
        for ( const QModelIndex &selectedindex : selectedindexes ) {
          QModelIndex index = groupproxymodel->mapToSource(selectedindex);
          groups->del( index.row() );
        }
      }
  }
}

void KU_MainView::userSelected()
{
  emit userSelected( ! userview->selectionModel()->selectedRows().isEmpty() );
}

void KU_MainView::groupSelected()
{
  emit groupSelected( ! groupview->selectionModel()->selectedRows().isEmpty() );
}

bool KU_MainView::updateUsers()
{
  if ( users && ( ! users->getMod().isEmpty() || ! users->getAdd().isEmpty()
    || ! users->getDel().isEmpty() ) )
  {
    if ( KMessageBox::questionTwoActionsCancel( this,
      i18n("The user database has been changed. Do you want to commit the changes?"), i18n("Commit Changes?"), KStandardGuiItem::ok(), KStandardGuiItem::cancel() ) == KMessageBox::PrimaryAction ) {
      users->dbcommit();
    } else {
      return false;
    }
  }
  return true;
}

bool KU_MainView::updateGroups()
{
  if ( groups && ( ! groups->getMod().isEmpty() || ! groups->getAdd().isEmpty()
    || ! groups->getDel().isEmpty() ) )
  {
    if ( KMessageBox::questionTwoActionsCancel( this,
      i18n("The group database has been changed. Do you want to commit the changes?"), i18n("Commit Changes?"), KStandardGuiItem::ok(), KStandardGuiItem::cancel() ) == KMessageBox::PrimaryAction ) {
      groups->dbcommit();
    } else {
      return false;
    }
  }
  return true;
}
