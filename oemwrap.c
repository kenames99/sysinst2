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

#define INCL_DOSPROCESS
#define INCL_DOSFILEMGR
#define INCL_DOSMISC
#include <os2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static BOOL ContainsNoCase(const char *pszHaystack, const char *pszNeedle)
{
    size_t hLen = strlen(pszHaystack);
    size_t nLen = strlen(pszNeedle);
    size_t i;
    if (nLen == 0 || nLen > hLen) return FALSE;
    for (i = 0; i <= hLen - nLen; i++) {
        if (strnicmp(pszHaystack + i, pszNeedle, nLen) == 0) return TRUE;
    }
    return FALSE;
}

int main(int argc, char *argv[])
{
    char chDrive = 'C';
    char szArgs[256];
    char szFail[64];
    char szCfg[32], szTmp[32], szLst[32];
    char szLine[256];
    char saved[32][128];
    int  nSaved = 0, i;
    BOOL hasDani506 = FALSE, hasDaniAtap = FALSE;
    RESULTCODES resCodes;
    USHORT rc;
    FILE *fpIn, *fpOut;

    if (argv[0] && argv[0][1] == ':') {
        chDrive = (char)toupper((unsigned char)argv[0][0]);
    }

    /* 1. Build argument buffer for DosExecPgm and run NPCONFIG.EXE */
    memset(szArgs, 0, sizeof(szArgs));
    snprintf(szArgs, sizeof(szArgs) - 2, "%c:\\IBMINST\\NPCONFIG.EXE", chDrive);
    if (argc > 1) {
        size_t pos = strlen(szArgs) + 1;
        for (i = 1; i < argc && pos < sizeof(szArgs) - 2; i++) {
            size_t len = strlen(argv[i]);
            if (pos + len + 2 >= sizeof(szArgs)) break;
            memcpy(szArgs + pos, argv[i], len);
            pos += len;
            szArgs[pos++] = ' ';
        }
        if (pos > strlen(szArgs) + 1) szArgs[pos - 1] = '\0';
    }

    snprintf(szLine, sizeof(szLine), "%c:\\IBMINST\\NPCONFIG.EXE", chDrive);
    rc = DosExecPgm(szFail, sizeof(szFail), EXEC_SYNC,
                    (PSZ)szArgs, NULL, &resCodes, (PSZ)szLine);

    /* 2. Load saved BASEDEV/PSD lines from \IBMINST\BASEDEVS.LST */
    snprintf(szLst, sizeof(szLst), "%c:\\IBMINST\\BASEDEVS.LST", chDrive);
    fpIn = fopen(szLst, "rb");
    if (fpIn != NULL) {
        while (nSaved < 32 && fgets(szLine, sizeof(szLine), fpIn) != NULL) {
            size_t len = strlen(szLine);
            while (len > 0 && (szLine[len - 1] == '\r' || szLine[len - 1] == '\n')) {
                szLine[--len] = '\0';
            }
            if (szLine[0] == '\0') continue;
            strncpy(saved[nSaved], szLine, sizeof(saved[0]) - 1);
            saved[nSaved][sizeof(saved[0]) - 1] = '\0';
            if (ContainsNoCase(saved[nSaved], "DANIS506.ADD")) hasDani506 = TRUE;
            if (ContainsNoCase(saved[nSaved], "DANIATAP.FLT")) hasDaniAtap = TRUE;
            nSaved++;
        }
        fclose(fpIn);
    }

    /* 3. Merge saved BASEDEVs into final CONFIG.SYS */
    snprintf(szCfg, sizeof(szCfg), "%c:\\CONFIG.SYS", chDrive);
    snprintf(szTmp, sizeof(szTmp), "%c:\\CONFIG.TMP", chDrive);
    fpIn  = fopen(szCfg, "rb");
    fpOut = fopen(szTmp, "wb");
    if (fpIn != NULL && fpOut != NULL && nSaved > 0) {
        while (fgets(szLine, sizeof(szLine), fpIn) != NULL) {
            size_t len = strlen(szLine);
            char *p = szLine;
            BOOL skip = FALSE;

            while (len > 0 && (szLine[len - 1] == '\r' || szLine[len - 1] == '\n')) {
                szLine[--len] = '\0';
            }
            while (*p == ' ' || *p == '\t') p++;

            if (hasDani506 && strnicmp(p, "BASEDEV=", 8) == 0 &&
                ContainsNoCase(p, "IBM1S506.ADD")) {
                fprintf(fpOut, "REM %s\r\n", szLine);
                continue;
            }
            if (hasDaniAtap && strnicmp(p, "BASEDEV=", 8) == 0 &&
                ContainsNoCase(p, "IBMATAPI.FLT")) {
                fprintf(fpOut, "REM %s\r\n", szLine);
                continue;
            }

            for (i = 0; i < nSaved; i++) {
                if (stricmp(p, saved[i]) == 0) {
                    skip = TRUE;
                    break;
                }
            }
            if (!skip) {
                fprintf(fpOut, "%s\r\n", szLine);
            }
        }

        for (i = 0; i < nSaved; i++) {
            fprintf(fpOut, "%s\r\n", saved[i]);
        }
    }
    if (fpIn)  fclose(fpIn);
    if (fpOut) fclose(fpOut);

    if (nSaved > 0) {
        DosSetFileMode((PSZ)szCfg, FILE_NORMAL, 0L);
        if (DosCopy((PSZ)szTmp, (PSZ)szCfg, DCPY_EXISTING, 0L) == 0) {
            DosDelete((PSZ)szTmp, 0L);
        }
    }

    return (rc == 0) ? (int)resCodes.codeResult : (int)rc;
}
