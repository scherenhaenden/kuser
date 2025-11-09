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
 *  Boston, MA 02110-1301, USA.
 **/

#include <QTimer>
#include <QToolBar>
#include <QIcon>
#include <QAction>
#include <QStatusBar>
#include <KActionCollection>
#include <KToggleAction>
#include <KStandardAction>
#include <KXmlGui/kxmlguifactory.h>
#include <KLocalizedString>
#include <QDebug>

#include "ku_global.h"
#include "ku_configdlg.h"
#include "ku_mainwidget.h"
#include "ku_selectconn.h"
#include "ku_mainview.h"
#include "ku_group.h"

KU_MainWidget::KU_MainWidget(QWidget *parent) : KXmlGuiWindow(parent)
{
  m_View = new KU_MainView(this);

  setupActions();
  mShowSys->setChecked( KU_Global::kcfg()->showsys() );
  m_View->setShowSys( mShowSys->isChecked() );
  init();
  m_View->slotTabChanged();

  statusBar()->showMessage(i18n("Reading configuration"));

  setCentralWidget(m_View);

  setupGUI();

  statusBar()->showMessage(i18n("Ready"));
}

KU_MainWidget::~KU_MainWidget()
{
  delete m_View;
}

bool KU_MainWidget::queryClose()
{
  return m_View->queryClose();
}

void KU_MainWidget::setupActions()
{
  KStandardAction::quit(this, SLOT(close()), actionCollection());
  KStandardAction::keyBindings(guiFactory(), SLOT(configureShortcuts()), actionCollection());

  KStandardAction::preferences(this, SLOT(properties()), actionCollection());
  QAction *action;

  action  = new QAction(QIcon::fromTheme( QLatin1String( "list-add-user") ), i18n("&Add..." ), this);
  actionCollection()->addAction( QLatin1String( "add_user" ), action );
  connect( action, SIGNAL(triggered(bool)), m_View, SLOT(useradd()) );

  action  = new QAction(QIcon::fromTheme( QLatin1String( "user-properties") ), i18n("&Edit..." ), this);
  actionCollection()->addAction( QLatin1String( "edit_user" ), action );
  connect( action, SIGNAL(triggered(bool)), m_View, SLOT(useredit()) );

  action  = new QAction(QIcon::fromTheme( QLatin1String( "list-remove-user") ), i18n("&Delete..." ), this);
  actionCollection()->addAction( QLatin1String( "delete_user" ), action );
  connect( action, SIGNAL(triggered(bool)), m_View, SLOT(userdel()) );

  action  = new QAction(QIcon::fromTheme( QLatin1String( "preferences-desktop-user-password") ), i18n("&Set Password..." ), this);
  actionCollection()->addAction( QLatin1String( "set_password_user" ), action );
  connect( action, SIGNAL(triggered(bool)), m_View, SLOT(setpwd()) );

  action  = new QAction(QIcon::fromTheme( QLatin1String( "user-group-new") ) , i18n("&Add..." ), this);
  actionCollection()->addAction( QLatin1String( "add_group" ), action );
  connect( action, SIGNAL(triggered(bool)), m_View, SLOT(grpadd()) );

  action  = new QAction(QIcon::fromTheme( QLatin1String( "user-group-properties") ), i18n("&Edit..." ), this);
  actionCollection()->addAction( QLatin1String( "edit_group" ), action );
  connect( action, SIGNAL(triggered(bool)), m_View, SLOT(grpedit()) );

  action  = new QAction(QIcon::fromTheme( QLatin1String( "user-group-delete") ), i18n("&Delete..." ), this);
  actionCollection()->addAction( QLatin1String( "delete_group" ), action );
  connect( action, SIGNAL(triggered(bool)), m_View, SLOT(grpdel()) );

  action  = new QAction(QIcon::fromTheme( QLatin1String( "view-refresh") ), i18n("&Reload..." ), this);
  actionCollection()->addAction( QLatin1String( "reload" ), action );
  connect( action, SIGNAL(triggered(bool)), this, SLOT(reload()) );

  action  = new QAction(i18n("&Select Connection..."), this);
  actionCollection()->addAction( QLatin1String( "select_conn" ), action );
  connect( action, SIGNAL(triggered(bool)), this, SLOT(selectconn()) );

  mShowSys  = new QAction(i18n("Show System Users/Groups"), this);
  mShowSys->setCheckable(true);
  actionCollection()->addAction( QLatin1String( "show_sys" ), mShowSys );
  connect( mShowSys, SIGNAL(triggered(bool)), this, SLOT(showSys(bool)) );
}

void KU_MainWidget::showSys( bool show )
{
  KU_Global::kcfg()->setShowsys( show );
  m_View->setShowSys( show );
  m_View->reloadUsers();
  m_View->reloadGroups();
}

void KU_MainWidget::properties()
{
  KU_ConfigDlg *configdlg = new KU_ConfigDlg( KU_Global::kcfg(), this );
  connect(configdlg, SIGNAL(settingsChanged(QString)), this, SLOT(slotApplySettings()));

  configdlg->show();
}

void KU_MainWidget::reload()
{
  init();
}

void KU_MainWidget::init()
{
  bool rw;

  m_View->clearUsers();
  m_View->clearGroups();
  KU_Global::init();
  rw = ! ( KU_Global::users()->getCaps() & KU_Group::Cap_ReadOnly );
  qDebug() << "Users rw()" << rw;
  actionCollection()->action(QLatin1String( "add_user" ))->setEnabled( rw );
  actionCollection()->action(QLatin1String( "edit_user" ))->setEnabled( rw );
  actionCollection()->action(QLatin1String( "delete_user" ))->setEnabled( rw );
  actionCollection()->action(QLatin1String( "set_password_user" ))->setEnabled( rw );
  if ( rw ) {
    connect( m_View, SIGNAL(userSelected(bool)),
      actionCollection()->action(QLatin1String( "edit_user" )), SLOT(setEnabled(bool)) );
    connect( m_View, SIGNAL(userSelected(bool)),
      actionCollection()->action(QLatin1String( "delete_user" )), SLOT(setEnabled(bool)) );
    connect( m_View, SIGNAL(userSelected(bool)),
      actionCollection()->action(QLatin1String( "set_password_user" )), SLOT(setEnabled(bool)) );
  } else {
    disconnect( m_View, SIGNAL(userSelected(bool)), nullptr, nullptr );
  }

  rw = ! ( KU_Global::groups()->getCaps() & KU_Group::Cap_ReadOnly );
  qDebug() << "Groups rw()" << rw;
  actionCollection()->action(QLatin1String( "add_group" ))->setEnabled( rw );
  actionCollection()->action(QLatin1String( "edit_group" ))->setEnabled( rw );
  actionCollection()->action(QLatin1String( "delete_group" ))->setEnabled( rw );
  if ( rw ) {
    connect( m_View, SIGNAL(groupSelected(bool)),
      actionCollection()->action(QLatin1String( "edit_group" )), SLOT(setEnabled(bool)) );
    connect( m_View, SIGNAL(groupSelected(bool)),
      actionCollection()->action(QLatin1String( "delete_group" )), SLOT(setEnabled(bool)) );
  } else {
    disconnect( m_View, SIGNAL(groupSelected(bool)), nullptr, nullptr );
  }
  m_View->reloadUsers();
  m_View->reloadGroups();
  QTimer::singleShot( 0, m_View, SLOT(slotTabChanged()) );
}

void KU_MainWidget::slotApplySettings()
{
  qDebug() << "settings changed!";
  init();
}

void KU_MainWidget::slotApplyConnection()
{
  qDebug() << "slotApplyConnection()";
  QString conn = sc->connSelected();
  KU_Global::kcfg()->setConnection( conn );
  KU_Global::initCfg( conn );
  slotApplySettings();
}

void KU_MainWidget::selectconn()
{
  sc = new KU_SelectConn( KU_Global::kcfg()->connection(), this );
  connect( sc, SIGNAL(applyClicked()), SLOT(slotApplyConnection()) );
  connect( sc, SIGNAL(okClicked()), SLOT(slotApplyConnection()) );
  sc->show();
}
