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

#include <QLabel>
#include <QRegExp>
#include <QVBoxLayout>
#include <QDebug>
#include <QMessageBox>
#include <QInputDialog>
#include <KSharedConfig>
#include <KLocalizedString>
#include <QDialogButtonBox>

#include "ku_global.h"
#include "ku_selectconn.h"
#include "ku_configdlg.h"

KU_SelectConn::KU_SelectConn(const QString &selected, QWidget *parent) :
  QDialog( parent)
{
  QStringList conns;
  setWindowTitle(i18n("Connection Selection"));
  QDialogButtonBox *buttonBox = new QDialogButtonBox( QDialogButtonBox::Ok | QDialogButtonBox::Apply | QDialogButtonBox::Cancel, this );
  QPushButton *newButton = buttonBox->addButton(i18n("&New..."), QDialogButtonBox::ActionRole);
  QPushButton *editButton = buttonBox->addButton(i18n("&Edit"), QDialogButtonBox::ActionRole);
  QPushButton *deleteButton = buttonBox->addButton(i18n("&Delete"), QDialogButtonBox::ActionRole);

  connect( buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept );
  connect( buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject );
  connect( buttonBox, &QDialogButtonBox::clicked, this, &KU_SelectConn::slotApply );

  QFrame *page = new QFrame();
  QVBoxLayout *topLayout = new QVBoxLayout( page );
  topLayout->setSpacing( 10 );
  QLabel *label = new QLabel( i18n("Defined connections:"), page );
  mCombo = new QComboBox( page );
  mSelected = selected;
  qDebug() << "selected item: " << mSelected;

  conns = KSharedConfig::openConfig()->groupList();
  QStringList::iterator it = conns.begin();
  int i = 0, sel = 0;
  while ( it != conns.end() ) {
    if ( (*it).startsWith( QLatin1String( "connection-" ) ) ) {
      (*it).remove( QRegExp(QLatin1String( "^connection-" )) );
      if ( (*it) == mSelected ) sel = i;
      i++;
      it++;
    } else
      it = conns.erase( it );
  }
  mCombo->insertItems( 0, conns );
  //TODO i18n ?
  if ( mCombo->count() == 0 ) mCombo->addItem( QLatin1String( "default" ) );
  mCombo->setCurrentIndex( sel );
  mSelected = connSelected();
  topLayout->addWidget( label );
  topLayout->addWidget( mCombo );
  topLayout->addWidget( buttonBox );
  setLayout(topLayout);

  connect( deleteButton, SIGNAL(clicked()), SLOT(slotUser1()) );
  connect( editButton, SIGNAL(clicked()), SLOT(slotUser2()) );
  connect( newButton, SIGNAL(clicked()), SLOT(slotUser3()) );
}

QString KU_SelectConn::connSelected()
{
  return mCombo->currentText();
}

void KU_SelectConn::slotUser3()
{
  newconn = QInputDialog::getText( this, i18n("New Connection"),
    i18n("Please type the name of the new connection:") );
  if ( newconn.isEmpty() ) return;
  if ( KSharedConfig::openConfig()->groupList().contains( QLatin1String( "connection-" ) + newconn ) ) {
    QMessageBox::warning( 0, i18n("Error"), i18n("A connection with this name already exists.") );
    return;
  }

  KSharedConfig::Ptr config( KSharedConfig::openConfig() );
  KU_Prefs kcfg( config, newconn );

  KU_ConfigDlg cfgdlg( &kcfg, this );
  connect(&cfgdlg, SIGNAL(settingsChanged(QString)), this, SLOT(slotNewApplySettings()));
  cfgdlg.exec();

  if ( newconn.isEmpty() )
    emit( applyClicked() );
}

void KU_SelectConn::slotNewApplySettings()
{
  if ( !newconn.isEmpty() ) {
    mCombo->addItem( newconn );
    mCombo->setCurrentIndex( mCombo->count()-1 );
    mSelected = newconn;
  }
}

void KU_SelectConn::slotUser2()
{
  qDebug() << "slotUser2: " << connSelected();

  KSharedConfig::Ptr config( KSharedConfig::openConfig() );
  KU_Prefs kcfg( config, connSelected() );
  kcfg.readConfig();

  KU_ConfigDlg cfgdlg( &kcfg, this );
  connect( &cfgdlg, SIGNAL(settingsChanged(QString)), this, SLOT(slotApplySettings()) );
  cfgdlg.exec();
}

void KU_SelectConn::slotUser1()
{
  QString conn = connSelected();
  if ( QMessageBox::question( 0, i18n("Delete Connection"), i18n("Do you really want to delete the connection '%1'?",
     conn ), QMessageBox::Yes | QMessageBox::No ) == QMessageBox::No ) return;

  KSharedConfig::openConfig()->deleteGroup( QLatin1String( "connection-" ) + conn );
  KSharedConfig::openConfig()->sync();
  mCombo->removeItem( mCombo->currentIndex() );
  if ( mCombo->count() == 0 ) {
      //TODO i18n ?
    mCombo->addItem( QLatin1String( "default" ) );
    mCombo->setCurrentIndex( 0 );
  }
  qDebug() << "slotUser1: " << conn << " " << mSelected;
  if ( mSelected == conn )
    emit( applyClicked() );
}

void KU_SelectConn::slotApply()
{
  qDebug() << "slotApply()";
  if ( connSelected() != mSelected ) {
    mSelected = connSelected();
    emit( applyClicked() );
  }
}

void KU_SelectConn::slotApplySettings()
{
  qDebug() << "slotApplySettings()";
  if ( connSelected() == mSelected )
    emit( applyClicked() );
}
