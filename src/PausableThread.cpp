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

#include "PausableThread.h"

static PausableThread* s_pSerThread = nullptr;

PausableThread* getSerThread()
{
    return s_pSerThread;
}

void setSerThread(PausableThread* pThread)
{
    s_pSerThread = pThread;
}

PausableThread::PausableThread() : m_bPaused(false), m_bAborted(false)
{
    static bool s_bRegistered (false);
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        qRegisterMetaType<StrList>("StrList");
    }
}

PausableThread::~PausableThread()
{
}

void PausableThread::pause()
{
    m_bPaused = true;
}

void PausableThread::resume()
{
    QMutexLocker lck(&m_mutex);
    m_bPaused = false;
    m_waitCondition.wakeAll();
}

void PausableThread::abort()
{
    QMutexLocker lck(&m_mutex);
    m_bAborted = true;
    m_waitCondition.wakeAll();
}

void PausableThread::checkPause()
{
    if (!m_bPaused) { return; }

    QMutexLocker lck(&m_mutex);
    if (!m_bPaused) { return; }
    if (m_bAborted) { return; }

    m_waitCondition.wait(&m_mutex);
}
