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

#define INCL_DOSMEMMGR
#define INCL_DOSFILEMGR
#include <os2.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "log.h"

BOOL log2disk = FALSE;

static SEL    s_selLog  = 0;
static USHORT s_usCap   = 0;
static USHORT s_usLen   = 0;
static HFILE  s_hfDisk  = 0;

/* Internal helper to append raw bytes into the 16-bit memory segment */
static BOOL AppendToMem(const char *pData, USHORT usBytes) {
    char far *pBuf;

    if (s_selLog == 0 || usBytes == 0) {
        return FALSE;
    }

    if ((ULONG)s_usLen + (ULONG)usBytes > (ULONG)s_usCap) {
        USHORT usNewCap = s_usCap + 4096;
        if (usNewCap < s_usCap) {
            usNewCap = 0; /* 0 tells DosReallocSeg to use max 65,536 bytes */
        }
        if (DosReallocSeg(usNewCap, s_selLog) != 0) {
            return FALSE;
        }
        s_usCap = (usNewCap == 0) ? 65535 : usNewCap;
    }

    pBuf = (char far *)MAKEP(s_selLog, s_usLen);
    _fmemcpy(pBuf, pData, usBytes);
    s_usLen += usBytes;
    return TRUE;
}

BOOL LogInit(USHORT usInitialSize) {
    log2disk = FALSE;
    s_hfDisk = 0;

    if (s_selLog != 0) {
        return TRUE;
    }
    if (usInitialSize == 0) {
        usInitialSize = 4096;
    }
    if (DosAllocSeg(usInitialSize, &s_selLog, SEG_NONSHARED) != 0) {
        s_selLog = 0;
        return FALSE;
    }
    s_usCap = usInitialSize;
    s_usLen = 0;
    return TRUE;
}

BOOL LogSwitchToDisk(const char *pszFilePath) {
    USHORT usAction, usWritten;

    if (log2disk && s_hfDisk != 0) {
        return TRUE; /* Already logging to disk */
    }

    if (DosOpen((PSZ)pszFilePath, &s_hfDisk, &usAction, (ULONG)s_usLen,
                FILE_NORMAL, FILE_CREATE | FILE_TRUNCATE,
                OPEN_ACCESS_WRITEONLY | OPEN_SHARE_DENYNONE, 0L) != 0) {
        s_hfDisk = 0;
        return FALSE;
    }

    /* Flush any buffered in-memory log lines to the new disk file */
    if (s_selLog != 0 && s_usLen > 0) {
        DosWrite(s_hfDisk, MAKEP(s_selLog, 0), s_usLen, &usWritten);
        DosFreeSeg(s_selLog);
        s_selLog = 0;
        s_usCap  = 0;
        s_usLen  = 0;
    }

    log2disk = TRUE;
    return TRUE;
}

BOOL LogPrintf(const char *pszFmt, ...) {
    char    szLine[512];
    int     nLen;
    va_list args;
    USHORT  usWritten;

    va_start(args, pszFmt);
    nLen = vsprintf(szLine, pszFmt, args);
    va_end(args);

    if (nLen <= 0) {
        return TRUE;
    }

    if (log2disk) {
        if (s_hfDisk == 0) {
            return FALSE;
        }
        return (DosWrite(s_hfDisk, szLine, (USHORT)nLen, &usWritten) == 0);
    } else {
        return AppendToMem(szLine, (USHORT)nLen);
    }
}

void LogClose(void) {
    if (s_hfDisk != 0) {
        DosClose(s_hfDisk);
        s_hfDisk = 0;
    }
    if (s_selLog != 0) {
        DosFreeSeg(s_selLog);
        s_selLog = 0;
        s_usCap  = 0;
        s_usLen  = 0;
    }
    log2disk = FALSE;
}
