/*a replacement of sysinst2.exe to allow install on JFS volume
 * Copyright (C) 2026 <Ken Ames> */

/* This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef LOG_H
#define LOG_H

#ifndef OS2_INCLUDED
#include <os2.h>
#endif

extern BOOL log2disk;

BOOL LogInit(USHORT usInitialSize);
BOOL LogSwitchToDisk(const char *pszFilePath);
BOOL LogPrintf(const char *pszFmt, ...);
void LogClose(void);

#endif
