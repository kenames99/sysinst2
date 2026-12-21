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
#define INCL_DOSPROCESS
#include <os2.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

extern char target;
extern BOOL LogPrintf(const char *pszFmt, ...);

static USHORT ExecMakeIniInDir(const char *pszDir, const char *pszExePath, const char *pszArgs)
{
    CHAR        szErr[32], szBlk[128];
    HFILE       hNul = 0xFFFF, hSaveOut = 0xFFFF, hSaveErr = 0xFFFF;
    HFILE       h1 = 1, h2 = 2;
    USHORT      rc = 0, act = 0;
    RESULTCODES res;

    rc = DosChDir((PSZ)pszDir, 0L);
    if (rc != 0) {
        LogPrintf("DosChDir(%s) failed: rc=%u\r\n", pszDir, rc);
        return rc;
    }

    memset(szBlk, 0, sizeof(szBlk));
    snprintf(szBlk, sizeof(szBlk) - 2, "MAKEINI.EXE%c%s", '\0', pszArgs);

    if (DosOpen("NUL", &hNul, &act, 0L, 0, FILE_OPEN,
        OPEN_ACCESS_WRITEONLY | OPEN_SHARE_DENYNONE, 0L) == 0) {
        DosDupHandle(1, &hSaveOut);
    DosDupHandle(2, &hSaveErr);
    DosDupHandle(hNul, &h1);
    DosDupHandle(hNul, &h2);
        }

        LogPrintf("Running %s %s in %s...\r\n", pszExePath, pszArgs, pszDir);
        rc = DosExecPgm(szErr, sizeof(szErr), EXEC_SYNC, szBlk, NULL, &res, (PSZ)pszExePath);

        if (hSaveOut != 0xFFFF) { h1 = 1; DosDupHandle(hSaveOut, &h1); DosClose(hSaveOut); }
        if (hSaveErr != 0xFFFF) { h2 = 2; DosDupHandle(hSaveErr, &h2); DosClose(hSaveErr); }
        if (hNul != 0xFFFF)     { DosClose(hNul); }

        if (rc != 0) {
            LogPrintf("DosExecPgm(MAKEINI) failed: rc=%u (%s)\r\n", rc, szErr);
            return rc;
        }
        if (res.codeResult != 0) {
            LogPrintf("MAKEINI.EXE (%s) exited with error: rc=%u\r\n", pszArgs, res.codeResult);
            return res.codeResult;
        }

        return 0;
}

/*
 * Changes to <target>:\OS2\INSTALL, runs MAKEINI.EXE OS2.INI INSTALL.RC
 * (and OS2SYS.INI INISYS.RC if needed), then restores the previous drive/dir.
 */


USHORT RunMakeIni(void)
{
    USHORT usOrigDisk = 0, usTargetDisk = 0;
    ULONG  ulDriveMap = 0;
    CHAR   szOrigDir[CCHMAXPATH];
    USHORT cbOrigDir = sizeof(szOrigDir);
    CHAR   szDir[32];
    CHAR   szExePath[CCHMAXPATH];
    USHORT rc = 0;
    char   d = (char)toupper((unsigned char)target);

    /* 1. Save current drive and working directory */
    DosQCurDisk(&usOrigDisk, &ulDriveMap);
    szOrigDir[0] = '\0';
    DosQCurDir(0, szOrigDir, &cbOrigDir);

    /* 2. Switch to target drive */
    usTargetDisk = (USHORT)(d - 'A' + 1);
    rc = DosSelectDisk(usTargetDisk);
    if (rc != 0) {
        LogPrintf("DosSelectDisk(%c:) failed: rc=%u\r\n", d, rc);
        return rc;
    }

    snprintf(szExePath, sizeof(szExePath), "%c:\\OS2\\MAKEINI.EXE", d);

    /* 3. Build INSTALL.INI inside <target>:\OS2\INSTALL */
    snprintf(szDir, sizeof(szDir), "%c:\\OS2\\INSTALL", d);
    rc = ExecMakeIniInDir(szDir, szExePath, "INSTALL.INI INSTALL.RC");

    /* 4. Build OS2.INI and OS2SYS.INI inside <target>:\OS2 */
    // if (rc == 0) {
    //     snprintf(szDir, sizeof(szDir), "%c:\\OS2", d);
    //     rc = ExecMakeIniInDir(szDir, szExePath, "OS2.INI INI.RC");
    // }
    if (rc == 0) {
        snprintf(szDir, sizeof(szDir), "%c:\\OS2", d);
        rc = ExecMakeIniInDir(szDir, szExePath, "OS2SYS.INI INISYS.RC");
    }

    /* 5. Restore original drive and working directory */
    DosSelectDisk(usOrigDisk);
    if (szOrigDir[0] != '\0') {
        CHAR szRestorePath[CCHMAXPATH];
        snprintf(szRestorePath, sizeof(szRestorePath), "%c:\\%s",
                 (char)('A' + usOrigDisk - 1), szOrigDir);
        DosChDir((PSZ)szRestorePath, 0L);
    }

    if (rc == 0) {
        LogPrintf("INI files (INSTALL.INI, OS2SYS.INI) generated successfully.\r\n");
    }

    return rc;
}
