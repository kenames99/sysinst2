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
#define INCL_DOSQUEUES
#define INCL_VIO
#define INCL_KBD
#include <os2.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "format.h"

/* Color & attribute helpers matching sysinst2.h */
#ifndef WM_BLUE
#define WM_BLUE       0x01
#define WM_YELLOW     0x0E
#define WM_WHITE      0x0F
#define MKATRB(a, b)  ((BYTE)((a << 4) + b))
#endif

/* Globals defined in sysinst2.h / sysinst2.c */
extern HVIO       hvio;
extern BYTE       bAttr;
extern KBDKEYINFO kbdkeyinfo;
extern char       drive;
extern char       source[];
extern char       fstext[];
extern int        fstype;
extern int        LorQ;

/* Functions defined in sysinst2.c */
extern void clrscr(void);
extern void curoff(void);
extern void getkeyin(void);
extern void runcmd(void);
extern int  printscrn(int nmbr);
extern void printDoFmtLorQ(void);
extern void printSelectFS(void);
extern void printFormatProgress(void);
extern BOOL LogPrintf(const char *pszFmt, ...);

/*
 * Draws a solid CP437 progress bar (0..100%) on row 20, columns 15..63
 * (49 columns wide inside pszFormatProgress), leaving row 19 for text.
 */
void UpdateFormatProgress(int pct)
{
    USHORT usFillCols;
    BYTE   bBlockChar = 0xDB;   /* CP437 solid full block */
    BYTE   bSpaceChar = 0x20;   /* Space to clear bar */
    BYTE   bBarAttr   = MKATRB(WM_BLUE, WM_YELLOW);

    if (pct < 0)   pct = 0;
    if (pct > 100) pct = 100;

    usFillCols = (USHORT)(((long)pct * 49L) / 100L);

    if (usFillCols == 0) {
        VioWrtNChar(&bSpaceChar, 49, 20, 15, hvio);
    } else {
        VioWrtNChar(&bBlockChar, usFillCols, 20, 15, hvio);
        VioWrtNAttr(&bBarAttr,   usFillCols, 20, 15, hvio);
    }
}

/*
 * Safely writes status text onto row 19, columns 15..63 (max 49 chars)
 * without overwriting the box borders.
 */
void UpdateFormatText(const char *pszText)
{
    BYTE   bSpace = 0x20;
    USHORT len    = (pszText != NULL) ? strlen(pszText) : 0;

    if (len > 49) {
        len = 49;
    }

    VioWrtNChar(&bSpace, 49, 19, 15, hvio);
    if (len > 0) {
        VioWrtCharStrAtt((PCH)pszText, len, 19, 15, &bAttr, hvio);
    }
}

/*
 * Launches FORMAT.COM asynchronously with an in-memory stdin pipe ("Y\r\n")
 * and stdout/stderr piped back to parse progress and capture any SYSxxxx error.
 */
USHORT RunFormatWithProgress(const char *pszArgs)
{
    HFILE       hOutRd = 0xFFFF, hOutWr = 0xFFFF;
    HFILE       hInRd  = 0xFFFF, hInWr  = 0xFFFF;
    HFILE       hSaveIn = 0xFFFF, hSaveOut = 0xFFFF, hSaveErr = 0xFFFF;
    HFILE       h0 = 0, h1 = 1, h2 = 2;
    USHORT      rc, cbRead, cbWritten, waitRc;
    CHAR        err[32], blk[256], buf[128], line[80];
    char        szLastLine[80] = "";
    int         linePos = 0, pct = 0;
    RESULTCODES res = {0}, waitRes = {0};
    PID         pidChild = 0;

    memset(blk, 0, sizeof(blk));
    snprintf(blk, sizeof(blk) - 2, "FORMAT.COM%c%s", '\0', pszArgs);

    /* 1. Create pipes for FORMAT.COM's stdin (0) and stdout/stderr (1, 2) */
    if ((rc = DosMakePipe(&hInRd, &hInWr, 64)) != 0) {
        return rc;
    }
    if ((rc = DosMakePipe(&hOutRd, &hOutWr, 512)) != 0) {
        DosClose(hInRd);
        DosClose(hInWr);
        return rc;
    }

    /* Keep parent-only pipe ends private so child doesn't inherit them */
    DosSetFHandState(hInWr,  OPEN_FLAGS_NOINHERIT);
    DosSetFHandState(hOutRd, OPEN_FLAGS_NOINHERIT);

    /* 2. Pre-load "Y\r\n" into stdin pipe and close write end */
    DosWrite(hInWr, "Y\r\n", 3, &cbWritten);
    DosClose(hInWr);

    /* 3. Redirect stdin (0), stdout (1), and stderr (2) to the pipes */
    DosDupHandle(0, &hSaveIn);
    DosDupHandle(hInRd, &h0);

    DosDupHandle(1, &hSaveOut);
    DosDupHandle(hOutWr, &h1);

    DosDupHandle(2, &hSaveErr);
    DosDupHandle(hOutWr, &h2);

    /* 4. Launch FORMAT.COM asynchronously */
    rc = DosExecPgm(err, sizeof(err), EXEC_ASYNC, blk, NULL, &res, "FORMAT.COM");

    /* 5. Restore parent handles and close child-side pipe ends in parent */
    if (hSaveIn != 0xFFFF)  { h0 = 0; DosDupHandle(hSaveIn,  &h0); DosClose(hSaveIn); }
    if (hSaveOut != 0xFFFF) { h1 = 1; DosDupHandle(hSaveOut, &h1); DosClose(hSaveOut); }
    if (hSaveErr != 0xFFFF) { h2 = 2; DosDupHandle(hSaveErr, &h2); DosClose(hSaveErr); }
    DosClose(hInRd);
    DosClose(hOutWr);

    if (rc != 0) {
        DosClose(hOutRd);
        return rc;
    }

    /* 6. Read FORMAT.COM output until pipe closes (EOF) */
    while (DosRead(hOutRd, buf, sizeof(buf), &cbRead) == 0 && cbRead > 0) {
        USHORT k;
        for (k = 0; k < cbRead; k++) {
            if (buf[k] == '\r' || buf[k] == '\n') {
                line[linePos] = '\0';
                if (line[0] != '\0') {
                    LogPrintf("FMT: %s\r\n", line);
                    strncpy(szLastLine, line, sizeof(szLastLine) - 1);
                    szLastLine[sizeof(szLastLine) - 1] = '\0';
                }
                if (strstr(line, "percent") != NULL || strchr(line, '%') != NULL) {
                    int val = atoi(line);
                    if (val >= 0 && val <= 100 && val != pct) {
                        pct = val;
                        UpdateFormatProgress(pct);
                    }
                }
                linePos = 0;
            } else if (linePos < (int)sizeof(line) - 1) {
                line[linePos++] = buf[k];
            }
        }
    }

    /* Flush any final unterminated line at EOF */
    if (linePos > 0) {
        line[linePos] = '\0';
        LogPrintf("FMT: %s\r\n", line);
        strncpy(szLastLine, line, sizeof(szLastLine) - 1);
        szLastLine[sizeof(szLastLine) - 1] = '\0';
    }

    DosClose(hOutRd);

    /* 7. Reap child process and retrieve exit code using separate waitRes */
    waitRc = DosCwait(DCWA_PROCESS, DCWW_WAIT, &waitRes, &pidChild, res.codeTerminate);
    if (waitRc == 0) {
        if (waitRes.codeResult != 0 && szLastLine[0] != '\0') {
            UpdateFormatText(szLastLine);
            getkeyin();
        }
        return waitRes.codeResult;
    }

    /* Child already exited/reaped when pipe closed */
    return 0;
}

/*
 * Runs SYSINSTX.COM quietly via DosExecPgm (no CMD.EXE required).
 */
USHORT RunSysinstxQuiet(char chDrive)
{
    HFILE       hNul = 0xFFFF, hSaveOut = 0xFFFF, hSaveErr = 0xFFFF;
    HFILE       h1 = 1, h2 = 2;
    USHORT      rc, act;
    CHAR        err[32], blk[64], arg[8];
    RESULTCODES res;

    snprintf(arg, sizeof(arg), "%c:", chDrive);
    memset(blk, 0, sizeof(blk));
    snprintf(blk, sizeof(blk) - 2, "SYSINSTX.COM%c%s", '\0', arg);

    if (DosOpen("NUL", &hNul, &act, 0L, 0, FILE_OPEN,
                OPEN_ACCESS_WRITEONLY | OPEN_SHARE_DENYNONE, 0L) == 0) {
        DosDupHandle(1, &hSaveOut);
        DosDupHandle(2, &hSaveErr);
        DosDupHandle(hNul, &h1);
        DosDupHandle(hNul, &h2);
    }

    rc = DosExecPgm(err, sizeof(err), EXEC_SYNC, blk, NULL, &res, "SYSINSTX.COM");

    if (hSaveOut != 0xFFFF) { h1 = 1; DosDupHandle(hSaveOut, &h1); DosClose(hSaveOut); }
    if (hSaveErr != 0xFFFF) { h2 = 2; DosDupHandle(hSaveErr, &h2); DosClose(hSaveErr); }
    if (hNul != 0xFFFF)     { DosClose(hNul); }

    return rc ? rc : res.codeResult;
}

/*
 * Full format and boot-sector initialization routine.
 */
int doFormat(void)
{
    USHORT rc = 0;
    char   fmtArgs[80];
    char   szHeader[48];
    char   szErr[50];

    do {
        clrscr();
        printDoFmtLorQ();
        LorQ = 2;
        getkeyin();
        if (kbdkeyinfo.chChar == 0x31) {        /* 1 = Do not format */
            LorQ = 0;
        } else if (kbdkeyinfo.chChar == 0x32) { /* 2 = Long format */
            LorQ = 2;
        } else if (kbdkeyinfo.chChar == 0x33) { /* 3 = Quick format */
            LorQ = 1;
        } else if (kbdkeyinfo.chScan == 0x3B) { /* F1 = Help */
            printscrn(22);
        }
    } while (kbdkeyinfo.chScan != 0x02 && kbdkeyinfo.chScan != 0x03 && kbdkeyinfo.chScan != 0x04);

    if (LorQ > 0) {
        do {
            clrscr();
            printSelectFS();
            getkeyin();
            if (kbdkeyinfo.chChar == 0x31) {        /* 1 = HPFS */
                fstype = 1;
                strcpy(fstext, "HPFS");
            } else if (kbdkeyinfo.chChar == 0x32) { /* 2 = FAT */
                fstype = 2;
                strcpy(fstext, "FAT");
            } else if (kbdkeyinfo.chChar == 0x33) { /* 3 = JFS */
                fstype = 3;
                strcpy(fstext, "JFS");
            } else if (kbdkeyinfo.chScan == 0x3B) { /* F1 = Help */
                printscrn(21);
            } else if (kbdkeyinfo.chScan == 0x3D) { /* F3 = Command Prompt */
                clrscr();
                runcmd();
            }
        } while (kbdkeyinfo.chScan != 0x02 && kbdkeyinfo.chScan != 0x03 && kbdkeyinfo.chScan != 0x04);
    }

    if (LorQ == 0) {
        return 0; /* User chose not to format */
    }

    /* Build FORMAT.COM arguments (skip /L when JFS is selected) */
    if (LorQ == 2 && fstype != 3) {
        snprintf(fmtArgs, sizeof(fmtArgs), "%c: /FS:%s /V:MCP2UPDT /L", drive, fstext);
    } else {
        snprintf(fmtArgs, sizeof(fmtArgs), "%c: /FS:%s /V:MCP2UPDT", drive, fstext);
    }

    /* Draw the dedicated format progress screen */
    clrscr();
    curoff();
    printFormatProgress();

    snprintf(szHeader, sizeof(szHeader), "Drive %c: (%s)", drive, fstext);
    VioWrtCharStrAtt(szHeader, strlen(szHeader), 17, 27, &bAttr, hvio);

    UpdateFormatText("Formatting volume...");
    UpdateFormatProgress(0);

    LogPrintf("Running FORMAT.COM %s\r\n", fmtArgs);
    rc = RunFormatWithProgress(fmtArgs);
    if (rc != 0) {
        snprintf(szErr, sizeof(szErr), "FORMAT.COM failed: rc=%u", rc);
        UpdateFormatText(szErr);
        getkeyin();
        return (int)rc;
    }

    UpdateFormatProgress(100);
    UpdateFormatText("Transferring system boot files...");
    DosSleep(500);

    LogPrintf("Running SYSINSTX.COM %c:\r\n", drive);
    rc = RunSysinstxQuiet(drive);
    if (rc != 0) {
        snprintf(szErr, sizeof(szErr), "SYSINSTX.COM failed: rc=%u", rc);
        UpdateFormatText(szErr);
        getkeyin();
        return (int)rc;
    }

    UpdateFormatText("Format complete.");
    DosSleep(1000);

    return 0;
}
