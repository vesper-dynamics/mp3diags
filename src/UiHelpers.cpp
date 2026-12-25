/***************************************************************************
 *   MP3 Diags - diagnosis, repairs and tag editing for MP3 files          *
 *                                                                         *
 *   Copyright (C) 2009 by Marian Ciobanu                                  *
 *   ciobi@inbox.com                                                       *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License version 2 as     *
 *   published by the Free Software Foundation.                            *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/

#include  <iostream>

#include  <QDesktopServices>
#include  <QFileInfo>
#include  <QHeaderView>
#include  <QNetworkRequest>
#include  <QTableView>
#include  <QUrl>
#include  <QWidget>

#include  "Helpers.h"
#include  "Widgets.h"

using namespace std;

void listWidget(QWidget* p, int nIndent /* = 0*/)
{
    if (0 == nIndent) { cout << "\n----------------------------\n"; }
    cout << string(nIndent*2, ' ') << convStr(p->objectName()) << " " << p->x() << " " << p->y() << " " << p->width() << " " << p->height() << endl;
    QList<QWidget*> lst (p->findChildren<QWidget*>());
    for (QList<QWidget*>::iterator it = lst.begin(); it != lst.end(); ++it)
    {
        QWidget* q (*it);
        if (q->parentWidget() == p)
        {
            listWidget(q, nIndent + 1);
        }
    }
}

void openHelp(const string& strFileName)
{
    const vector<QString> v (getLocalHelpDirs());
    QString strDir;
    for (int i = 0; i < cSize(v); ++i)
    {
        if (QFileInfo(v[i] + convStr(strFileName)).isFile())
        {
            strDir = v[i];
            break;
        }
    }

    QString qs (strDir);
    if (qs.isEmpty())
    {
        qs = convStr(getWebHelpUrl());
    }
    else
    {
        qs = QUrl::fromLocalFile(qs).toString();
    }

    qs = qs + convStr(strFileName);

    CursorOverrider ovr;
    QDesktopServices::openUrl(QUrl(qs, QUrl::TolerantMode));
}

void decreaseRowHeaderFont(QTableView& qtableView)
{
#ifdef WIN32
    QFont font(qtableView.verticalHeader()->font());
    auto sz(font.pointSizeF());
    font.setPointSizeF(sz * 0.85);
    qtableView.verticalHeader()->setFont(font);
#else
    (void)qtableView;
#endif
}

void setHeaderColor(QTableView* pTableView)
{
#ifdef WIN32
    pTableView->setStyleSheet("QHeaderView::section { background-color:#f8f8f8 }");
#else
    (void)pTableView;
#endif
}

void setMp3DiagsUserAgent(QNetworkRequest& request)
{
    request.setRawHeader("User-Agent", "Mp3Diags/1.5 ( https://mp3diags.sourceforge.net/ )");
}

void setFirefoxUserAgent(QNetworkRequest& request)
{
    request.setRawHeader("User-Agent", "Mozilla/5.0 (X11; Linux x86_64; rv:120.0) Gecko/20100101 Firefox/120.0");
}

void setAcceptGzip(QNetworkRequest& request)
{
    request.setRawHeader("Accept-Encoding", "gzip");
}
