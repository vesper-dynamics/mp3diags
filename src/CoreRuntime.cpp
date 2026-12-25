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

#include "CoreRuntime.h"
#include "Helpers.h"

#include <cstdlib>
#include <iostream>

static CoreHooks g_hooks;

void setCoreHooks(const CoreHooks& hooks)
{
    g_hooks = hooks;
}

bool coreItunesVarArtists()
{
    return g_hooks.itunesVarArtistsFn ? g_hooks.itunesVarArtistsFn() : true;
}

bool coreWmpVarArtists()
{
    return g_hooks.wmpVarArtistsFn ? g_hooks.wmpVarArtistsFn() : true;
}

void trace(const std::string& s)
{
    if (g_hooks.traceFn)
    {
        g_hooks.traceFn(s);
    }
}

void traceToFile(const std::string& s, int nLevelChange)
{
    if (g_hooks.traceToFileFn)
    {
        g_hooks.traceToFileFn(s, nLevelChange);
    }
}

void traceLastStep(const std::string& s, int nLevelChange)
{
    if (g_hooks.traceLastStepFn)
    {
        g_hooks.traceLastStepFn(s, nLevelChange);
    }
}

void logAssert(const char* szFile, int nLine, const char* szCond)
{
    if (g_hooks.logAssertFn)
    {
        g_hooks.logAssertFn(szFile, nLine, szCond);
        return;
    }
    std::cerr << "Assertion failure in " << szFile << ":" << nLine << ": " << szCond << '\n';
    std::abort();
}

void logAssert(const char* szFile, int nLine, const char* szCond, const std::string& strAddtlInfo)
{
    if (g_hooks.logAssertExtraFn)
    {
        g_hooks.logAssertExtraFn(szFile, nLine, szCond, strAddtlInfo);
        return;
    }
    std::cerr << "Assertion failure in " << szFile << ":" << nLine << ": " << szCond
              << " (" << strAddtlInfo << ")\n";
    std::abort();
}
