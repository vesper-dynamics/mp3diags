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

#ifndef PausableThreadH
#define PausableThreadH

#include <QList>
#include <QMutex>
#include <QString>
#include <QThread>
#include <QWaitCondition>

typedef QList<QString> StrList;

class PausableThread : public QThread
{
    Q_OBJECT

    QMutex m_mutex;
    QWaitCondition m_waitCondition;

    bool m_bPaused;
    bool m_bAborted;

protected:
    class CompleteNotif
    {
        bool m_bSuccess;
        PausableThread* m_pThread;
    public:
        CompleteNotif(PausableThread* pThread) : m_bSuccess(false), m_pThread(pThread) {}
        ~CompleteNotif() { m_pThread->notifComplete(m_bSuccess); }
        void setSuccess(bool bSuccess) { m_bSuccess = bSuccess; }
    };

public:
    PausableThread();
    virtual ~PausableThread();

    bool isAborted() const { return m_bAborted; }
    void checkPause();
    void emitStepChanged(const StrList& v, int nStep = -1) { emit stepChanged(v, nStep); }

    void pause();
    void resume();
    void abort();

    using QThread::msleep;
    using QThread::sleep;
    using QThread::usleep;

private:
    friend class ThreadRunnerDlgImpl;
    friend class PausableThread::CompleteNotif;
    void notifComplete(bool bSuccess) { emit completed(bSuccess); }

signals:
    void stepChanged(const StrList& v, int nStep);
    void completed(bool bSuccess);
};

PausableThread* getSerThread();
void setSerThread(PausableThread* pThread);

#endif
