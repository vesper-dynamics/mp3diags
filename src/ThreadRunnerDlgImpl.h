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


#ifndef ThreadRunnerDlgImplH
#define ThreadRunnerDlgImplH

#include <QDialog>
#include <QTimer>

#include <vector>

#include "PausableThread.h"
#include "ui_ThreadRunner.h"


//=====================================================================================================================
//=====================================================================================================================
//=====================================================================================================================


/*
Takes a PausableThread* on the constructor and sets itself as the owner (so the thread should be created with "new()")

The thread must not be already started. It starts the thread and has buttons for pause/resume and abort.

Closes itself when the thread completes.

----------

There are 2 events that can't be allow to work as usual:
    1) clicking the top-right "Close" button
    2) pressing ESC (which normally triggers the closing)

Allowing the window ro close would kill the thread too and leave everything in an inconsistent state. So on_m_pAbortB_clicked() is called instead.

To deal with Close, closeEvent() is overridden.

To prevent ESC from closing the dialog, Qt::Key_Escape is set as a shortcut for on_m_pAbortB_clicked(). (Alternatively, keyPressEvent and keyReleaseEvent could be used, but it's more complicated.)


*/
class ThreadRunnerDlgImpl : public QDialog, private Ui::ThreadRunnerDlg
{
    Q_OBJECT

    PausableThread* m_pThread;
    bool m_bSuccess;
    QTimer m_closeTimer;
    QTimer m_updateTimer;
    int m_nCounter;
    bool m_bShowCounter;

    time_t m_tRealBegin;
    time_t m_tRunningBegin;
    time_t m_tPauseBegin;

    StrList m_vStepInfo;
    bool m_bShowPauseAbort;
    bool m_bFirstTime;

public:
    enum TruncatePos { TRUNCATE_BEGIN, TRUNCATE_MIDDLE, TRUNCATE_END };

private:
    /*override*/ void closeEvent(QCloseEvent* pEvent); // needed to sort of disable the close button; the event gets ignored and on_m_pAbortB_clicked() gets called instead
#if 0
    int m_nLastKey;
    /*override*/ void keyPressEvent(QKeyEvent* pEvent);
    /*override*/ void keyReleaseEvent(QKeyEvent* pEvent);
#endif
    TruncatePos m_eTruncatePos;

    QString truncateLarge(const QString& s, int nKeepFirst = 0); // truncates strings that are too wide to display without resizing; uses m_eTruncatePos to determine where to truncate
public:
    enum { HIDE_COUNTER, SHOW_COUNTER };
    enum { HIDE_PAUSE_ABORT, SHOW_PAUSE_ABORT };
    //ThreadRunnerDlgImpl(PausableThread* pThread, bool bShowCounter, QWidget* pParent = 0, Qt::WindowFlags fl = 0);
    ThreadRunnerDlgImpl(QWidget* pParent, Qt::WindowFlags flags, PausableThread* pThread, bool bShowCounter, TruncatePos eTruncatePos, bool bShowPauseAbort = true);
    ~ThreadRunnerDlgImpl();
    /*$PUBLIC_FUNCTIONS$*/

    //void startThread(); // !!! start automatically
    /*void pauseThread();
    void resumeThread();
    void abortThread();*/

public slots:
    /*$PUBLIC_SLOTS$*/

protected:
    /*$PROTECTED_FUNCTIONS$*/

protected slots:
    /*$PROTECTED_SLOTS$*/

private slots:
    void onThreadCompleted(bool bSuccess);
    void on_m_pPauseResumeB_clicked();
    void on_m_pAbortB_clicked();
    //void onStepChanged(const QString& qstrLabel1, const QString& qstrLabel2 = "", const QString& qstrLabel3 = "", const QString& qstrLabel4 = "");
    void onStepChanged(const StrList& v, int nStep);
    void onCloseTimer();
    void onUpdateTimer();

    void onHelp();
};

#endif // #ifndef ThreadRunnerDlgImplH



