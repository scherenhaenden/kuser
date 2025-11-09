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

#ifndef _KU_MAINWIDGET_H_
#define _KU_MAINWIDGET_H_

#include <KXmlGui/kxmlguiwindow.h>

class KU_MainView;
class KU_SelectConn;
class QAction;

class KU_MainWidget : public KXmlGuiWindow
{
  Q_OBJECT
public:
  explicit KU_MainWidget(QWidget *parent = 0);
  ~KU_MainWidget();

  bool queryClose() override;

protected Q_SLOTS:
  void properties();
  void reload();
  void selectconn();
  void showSys( bool show );
  void slotApplySettings();
  void slotApplyConnection();

private:
  void setupActions();
  void init();

  KU_MainView *m_View;
  QAction     *mShowSys;
  KU_SelectConn *sc;
};

#endif
