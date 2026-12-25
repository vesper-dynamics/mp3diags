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

#ifndef CoreRuntimeH
#define CoreRuntimeH

#include <string>

/// Optional host callbacks registered by the GUI (or custom host applications).
/// Standalone users of `mp3diags::core` get safe headless defaults automatically.
struct CoreHooks
{
    void (*traceFn)(const std::string&) = nullptr;
    void (*traceToFileFn)(const std::string&, int) = nullptr;
    void (*traceLastStepFn)(const std::string&, int) = nullptr;
    void (*logAssertFn)(const char*, int, const char*) = nullptr;
    void (*logAssertExtraFn)(const char*, int, const char*, const std::string&) = nullptr;
    bool (*itunesVarArtistsFn)() = nullptr;
    bool (*wmpVarArtistsFn)() = nullptr;
};

void setCoreHooks(const CoreHooks& hooks);
bool coreItunesVarArtists();
bool coreWmpVarArtists();

#endif
