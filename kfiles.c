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

#define INCL_DOSFILEMGR
#define INCL_DOSERRORS
#include <os2.h>
#include <string.h>
#include "kfiles.h"
#include "log.h"

typedef struct {
    char        chDisk;     /* '0', '1', ... -> <source>\DISK_n\ */
    const char *pszSrc;     /* file name on the media */
    const char *pszDst;     /* destination, relative to the target drive root */
    int         fDstIsDir;  /* 1: pszDst is a directory, keep the source name;
                               0: pszDst is the full target path (rename)     */
} KNOWNFILE;

/* Pairs decoded from SYSINST2's data table. Disk numbers for the OS2* boot
 * files, TEDIT.*, README.TXT, SYSINSTX.COM, OS2DASD.DMD and OS2LVM.DMD come
 * from your description of the media. */
static const KNOWNFILE g_aFiles[] = {
    { '0', "OS2KRNLI",    "\\OS2KRNL",             0 },  /* renamed */
    { '0', "OS2LDR",      "\\OS2LDR",              0 },
    { '0', "OS2LDR.MSG",  "\\OS2LDR.MSG",          0 },
    { '0', "OS2DUMP",     "\\OS2DUMP",             0 },
    { '0', "OS2VER",      "\\OS2VER",              0 },
//    { '0', "OS2BOOT",     "\\OS2BOOT",             0 },
    { '0', "README.TXT",  "\\README.TXT",          0 },
    { '0', "TEDIT.EXE",   "\\OS2",                 1 },
    { '0', "TEDIT.HLP",   "\\OS2",                 1 },
    { '0', "SYSINSTX.COM","\\OS2\\INSTALL\\BOOTDISK", 1 },
    { '1', "OS2DASD.DMD", "\\OS2\\BOOT",           1 },
    { '1', "OS2LVM.DMD",  "\\OS2\\BOOT",           1 },
    { '1', "CLOCK01.SYS",  "\\OS2\\BOOT",           1 },
    { 0, NULL, NULL, 0 }
};

#define PATHMAX 260

/* Create every directory level of "X:\a\b\c". Existing directories are fine. */
static void MakePath(const char *pszFull)
{
    char   sz[PATHMAX];
    USHORT i, n = (USHORT)strlen(pszFull);

    strcpy(sz, pszFull);
    for (i = 3; i <= n; i++) {              /* skip "X:\" */
        if (sz[i] == '\\' || sz[i] == '\0') {
            char c = sz[i];
            sz[i] = '\0';
            DosMkDir((PSZ)sz, 0L);          /* error = already exists, ignore */
            sz[i] = c;
        }
    }
}

unsigned short CopyKnownDiskFiles(const char far *pszSource,
                                  char cTarget,
                                  char far *pszFailed)
{
    char   szBase[PATHMAX];
    char   szSrc[PATHMAX];
    char   szDst[PATHMAX];
    char   szDir[PATHMAX];
    USHORT rc, i, n;

    if (pszFailed != NULL) pszFailed[0] = '\0';

    n = (USHORT)_fstrlen(pszSource);
    if (n == 0 || n > PATHMAX - 40) return ERROR_BAD_PATHNAME;
    _fmemcpy(szBase, pszSource, n);
    szBase[n] = '\0';
    if (szBase[n - 1] != '\\') { szBase[n++] = '\\'; szBase[n] = '\0'; }

    for (i = 0; g_aFiles[i].pszSrc != NULL; i++) {
        /* <source>\DISK_n\name */
        strcpy(szSrc, szBase);
        strcat(szSrc, "DISK_");
        n = (USHORT)strlen(szSrc);
        szSrc[n] = g_aFiles[i].chDisk;
        szSrc[n + 1] = '\0';
        strcat(szSrc, "\\");
        strcat(szSrc, g_aFiles[i].pszSrc);

        /* <drive>:<dst> */
        szDst[0] = cTarget;
        szDst[1] = ':';
        szDst[2] = '\0';

        if (g_aFiles[i].fDstIsDir) {
            strcpy(szDir, szDst);
            strcat(szDir, g_aFiles[i].pszDst);
            MakePath(szDir);
            strcpy(szDst, szDir);
            strcat(szDst, "\\");
            strcat(szDst, g_aFiles[i].pszSrc);
        } else {
            strcat(szDst, g_aFiles[i].pszDst);
        }

        /* clear R/S/H on an existing target so the overwrite succeeds */
        DosSetFileMode((PSZ)szDst, 0, 0L);

        rc = DosCopy((PSZ)szSrc, (PSZ)szDst, 1, 0L);   /* 1 = replace */
        LogPrintf("Copying %s %s\r\n", szSrc, szDst);
        if (rc != 0) {
            if (pszFailed != NULL)
                LogPrintf("Copying %s %s failed.\r\n", szSrc, szDst);
                _fstrcpy(pszFailed, (const char far *)g_aFiles[i].pszSrc);
            return rc;
        }
    }
    return 0;
}
