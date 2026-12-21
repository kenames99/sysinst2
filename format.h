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

#ifndef FORMAT_H
#define FORMAT_H

#ifndef OS2_INCLUDED
#define INCL_DOSPROCESS
#define INCL_DOSFILEMGR
#define INCL_DOSQUEUES
#define INCL_VIO
#define INCL_KBD
#include <os2.h>
#endif

/* Progress bar & status text helpers (reusable for format and file copy) */
void   UpdateFormatProgress(int pct);
void   UpdateFormatText(const char *pszText);

/* External execution helpers */
USHORT RunFormatWithProgress(const char *pszArgs);
USHORT RunSysinstxQuiet(char chDrive);

/* Main format workflow called from sysinst2.c */
int    doFormat(void);

#endif /* FORMAT_H */
