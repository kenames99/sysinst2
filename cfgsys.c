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
#define INCL_DOSMISC
#include <os2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <share.h>

extern char target;
extern char source[];
extern char chBootDrive;   /* Detected from COMSPEC in init() */
extern int  LorQ;
extern int  fstype;        /* 1 = HPFS, 2 = FAT, 3 = JFS */
extern BOOL LogPrintf(const char *pszFmt, ...);

char szBootCfgM[32];
char szBootCfgX[32];
char szBootCfgI[32];
USHORT copyRc;

/*
 * Copies a single BASEDEV/PSD driver binary from chBootDrive:\ (or
 * chBootDrive:\OS2\BOOT\) to d:\OS2\BOOT\ if it exists on the boot media.
 */
static void CopyDriverBinary(char chTargetDrive, const char *pszLine)
{
    const char *pStart;
    const char *pEnd;
    const char *pSlash;
    char szFileName[32];
    char szSrcPath[64];
    char szDstPath[64];
    size_t len;
    USHORT rc;
    char bDrive = chBootDrive ? chBootDrive : 'C';

    /* Advance past "BASEDEV=" or "PSD=" and any leading spaces */
    pStart = strchr(pszLine, '=');
    if (pStart == NULL) return;
    pStart++;
    while (*pStart == ' ' || *pStart == '\t') pStart++;

    /* Find end of path/filename (stop at whitespace or '/' switch) */
    pEnd = pStart;
    while (*pEnd != '\0' && *pEnd != ' ' && *pEnd != '\t' && *pEnd != '/') {
        pEnd++;
    }
    if (pEnd == pStart) return;

    /* Extract bare filename in case a path was specified (e.g., \OS2\BOOT\FOO.ADD) */
    pSlash = pEnd;
    while (pSlash > pStart && *(pSlash - 1) != '\\' && *(pSlash - 1) != ':') {
        pSlash--;
    }

    len = (size_t)(pEnd - pSlash);
    if (len == 0 || len >= sizeof(szFileName)) return;
    memcpy(szFileName, pSlash, len);
    szFileName[len] = '\0';

    snprintf(szDstPath, sizeof(szDstPath), "%c:\\OS2\\BOOT\\%s", chTargetDrive, szFileName);
    DosSetFileMode((PSZ)szDstPath, FILE_NORMAL, 0L);

    /* Try root of boot drive first (e.g., A:\DANIS506.ADD or Z:\DANIS506.ADD) */
    snprintf(szSrcPath, sizeof(szSrcPath), "%c:\\%s", bDrive, szFileName);
    rc = DosCopy((PSZ)szSrcPath, (PSZ)szDstPath, DCPY_EXISTING, 0L);
    if (rc == 0) {
        LogPrintf("Copied driver %s -> %s\r\n", szSrcPath, szDstPath);
        return;
    }

    /* Fallback: try \OS2\BOOT on the boot drive (e.g., Z:\OS2\BOOT\DANIS506.ADD) */
    snprintf(szSrcPath, sizeof(szSrcPath), "%c:\\OS2\\BOOT\\%s", bDrive, szFileName);
    rc = DosCopy((PSZ)szSrcPath, (PSZ)szDstPath, DCPY_EXISTING, 0L);
    if (rc == 0) {
        LogPrintf("Copied driver %s -> %s\r\n", szSrcPath, szDstPath);
    }
}

/*
 * Helper: case-insensitive substring check (for 16-bit Open Watcom)
 */
static BOOL ContainsNoCase(const char *pszHaystack, const char *pszNeedle)
{
    size_t hLen = strlen(pszHaystack);
    size_t nLen = strlen(pszNeedle);
    size_t i;

    if (nLen == 0 || nLen > hLen) return FALSE;
    for (i = 0; i <= hLen - nLen; i++) {
        if (strnicmp(pszHaystack + i, pszNeedle, nLen) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

/*
 * Reads chBootDrive:\CONFIG.SYS using shared-read (_SH_DENYNO), copies all
 * active BASEDEV= and PSD= lines into fpOut (skipping boot-media-only drivers),
 * and copies their driver binaries to chTargetDrive:\OS2\BOOT\.
 */
static void CopyBootBaseDevs(FILE *fpOut, char chTargetDrive)
{
    FILE *fpBoot;
    char  szBootCfg[16];
    char  szLine[256];
    char *p;

    snprintf(szBootCfg, sizeof(szBootCfg), "%c:\\CONFIG.SYS",
             chBootDrive ? chBootDrive : 'C');

    fpBoot = _fsopen(szBootCfg, "rb", _SH_DENYNO);
    if (fpBoot == NULL) {
        LogPrintf("Warning: Could not open %s; writing fallback BASEDEVs.\r\n", szBootCfg);
        fprintf(fpOut, "BASEDEV=IBMKBD.SYS\r\n");
        fprintf(fpOut, "BASEDEV=IBM1FLPY.ADD\r\n");
        fprintf(fpOut, "BASEDEV=IBM1S506.ADD\r\n");
        fprintf(fpOut, "BASEDEV=XDFLOPPY.FLT\r\n");
        fprintf(fpOut, "BASEDEV=OS2DASD.DMD\r\n");
        fprintf(fpOut, "BASEDEV=OS2LVM.DMD\r\n");
        fprintf(fpOut, "BASEDEV=CHKDSK.SYS\r\n");
        return;
    }

    LogPrintf("Copying BASEDEV/PSD drivers from %s...\r\n", szBootCfg);

    while (fgets(szLine, sizeof(szLine), fpBoot) != NULL) {
        size_t len = strlen(szLine);
        while (len > 0 && (szLine[len - 1] == '\r' || szLine[len - 1] == '\n')) {
            szLine[--len] = '\0';
        }

        p = szLine;
        while (*p == ' ' || *p == '\t') p++;

        if (strnicmp(p, "BASEDEV=", 8) != 0 && strnicmp(p, "PSD=", 4) != 0) {
            continue;
        }

        if (ContainsNoCase(p, "MEMDISK.ADD") ||
            ContainsNoCase(p, "RAMFS.IFS")   ||
            ContainsNoCase(p, "VDISK.SYS")) {
            continue;
            }

            fprintf(fpOut, "%s\r\n", p);
        CopyDriverBinary(chTargetDrive, p);
    }

    fclose(fpBoot);
}

/*
 * Looks up a SET variable or kernel directive in the active environment
 * (if bIsSetVar is TRUE) or inside chBootDrive:\CONFIG.SYS (_SH_DENYNO),
 * and writes it to fpOut.
 */
static void WriteConfigVar(FILE *fpOut, const char *pszVarName,
                           const char *pszDefault, BOOL bIsSetVar)
{
    PSZ    pszVal = NULL;
    FILE  *fpBoot = NULL;
    char   szBootCfg[16];
    char   szPrefix[48];
    char   szLine[256];
    size_t prefixLen;

    if (bIsSetVar &&
        DosScanEnv((PSZ)pszVarName, &pszVal) == 0 &&
        pszVal != NULL && pszVal[0] != '\0') {
        fprintf(fpOut, "SET %s=%s\r\n", pszVarName, pszVal);
    return;
        }

        snprintf(szBootCfg, sizeof(szBootCfg), "%c:\\CONFIG.SYS",
                 chBootDrive ? chBootDrive : 'C');

        if (bIsSetVar) {
            snprintf(szPrefix, sizeof(szPrefix), "SET %s=", pszVarName);
        } else {
            snprintf(szPrefix, sizeof(szPrefix), "%s=", pszVarName);
        }
        prefixLen = strlen(szPrefix);

        fpBoot = _fsopen(szBootCfg, "rb", _SH_DENYNO);
        if (fpBoot != NULL) {
            while (fgets(szLine, sizeof(szLine), fpBoot) != NULL) {
                size_t len = strlen(szLine);
                char *p = szLine;

                while (len > 0 && (szLine[len - 1] == '\r' || szLine[len - 1] == '\n')) {
                    szLine[--len] = '\0';
                }
                while (*p == ' ' || *p == '\t') p++;

                if (strnicmp(p, szPrefix, prefixLen) == 0) {
                    fprintf(fpOut, "%s\r\n", p);
                    fclose(fpBoot);
                    return;
                }
            }
            fclose(fpBoot);
        } else {
            LogPrintf("Warning: Could not open %s for %s\r\n", szBootCfg, pszVarName);
        }

        if (pszDefault != NULL) {
            if (bIsSetVar) {
                fprintf(fpOut, "SET %s=%s\r\n", pszVarName, pszDefault);
            } else {
                fprintf(fpOut, "%s=%s\r\n", pszVarName, pszDefault);
            }
        }
}

/*
 * Writes the Phase 1 -> Phase 2 (CONINST / RSPINST) handoff environment
 * variables into the newly generated CONFIG.SYS.
 */
static void WriteInstallerStateVars(FILE *fpOut)
{
    fprintf(fpOut, "SET MACHINE=%d\r\n", 1);
    WriteConfigVar(fpOut, "VIODISPLAY", "4",        TRUE);
    WriteConfigVar(fpOut, "VIOADAPTER", "3",        TRUE);
    WriteConfigVar(fpOut, "VIOMEM",     "262144",   TRUE);
    WriteConfigVar(fpOut, "MODEL",      "252",      TRUE);
    WriteConfigVar(fpOut, "SUBMODEL",   "1",        TRUE);
    WriteConfigVar(fpOut, "PLANARID",   "0",        TRUE);
    WriteConfigVar(fpOut, "MOUSE",      "0",        TRUE);
    WriteConfigVar(fpOut, "MOUSECOM",   "0",        TRUE);
    WriteConfigVar(fpOut, "FULLINST",   "CAB$3$4$", TRUE);

    /* Dual boot is not supported in this installer */
    fprintf(fpOut, "SET DUALBOOT=0\r\n");

    /* Sync filesystem & format flags with actual installer selections */
    fprintf(fpOut, "SET HPFSREQ=1\r\n");
    fprintf(fpOut, "SET JFSREQ=1\r\n");
    fprintf(fpOut, "SET FORMAT=1\r\n");
}

/*
 * Writes \IBMINST\BASEDEVS.LST (captured from chBootDrive:\CONFIG.SYS) and
 * copies OEMWRAP.EXE to \IBMINST\OEMWRAP.EXE so Phase 2 runs NPCONFIG.EXE
 * and then restores our custom BASEDEV/PSD/RESERVEDRIVELETTER lines into the
 * final production CONFIG.SYS.
 */
static void WriteOemWrapper(char chTargetDrive)
{
    FILE  *fpBoot;
    FILE  *fpLst;
    char   szBootCfg[16];
    char   szLstPath[48];
    char   szSrcExe[48];
    char   szDstExe[48];
    char   szLine[256];
    char  *p;
    USHORT rc;
    char   bDrive = chBootDrive ? chBootDrive : 'C';

    snprintf(szBootCfg, sizeof(szBootCfg), "%c:\\CONFIG.SYS", bDrive);
    snprintf(szLstPath, sizeof(szLstPath), "%c:\\IBMINST\\BASEDEVS.LST", chTargetDrive);
    snprintf(szSrcExe,  sizeof(szSrcExe),  "%c:\\OEMWRAP.EXE", bDrive);
    snprintf(szDstExe,  sizeof(szDstExe),  "%c:\\IBMINST\\OEMWRAP.EXE", chTargetDrive);

    /* Ensure \IBMINST exists on target drive */
    szLine[0] = chTargetDrive;
    strcpy(szLine + 1, ":\\IBMINST");
    DosMkDir((PSZ)szLine, 0L);

    /* 1. Save active BASEDEV=, PSD=, and RESERVEDRIVELETTER= lines from boot drive */
    fpBoot = _fsopen(szBootCfg, "rb", _SH_DENYNO);
    fpLst  = fopen(szLstPath, "wb");
    if (fpBoot != NULL && fpLst != NULL) {
        while (fgets(szLine, sizeof(szLine), fpBoot) != NULL) {
            size_t len = strlen(szLine);
            while (len > 0 && (szLine[len - 1] == '\r' || szLine[len - 1] == '\n')) {
                szLine[--len] = '\0';
            }
            p = szLine;
            while (*p == ' ' || *p == '\t') p++;

            if (strnicmp(p, "BASEDEV=", 8) != 0 &&
                strnicmp(p, "PSD=", 4) != 0 &&
                strnicmp(p, "RESERVEDRIVELETTER=", 19) != 0) {
                continue;
                }
                if (ContainsNoCase(p, "MEMDISK.ADD") ||
                    ContainsNoCase(p, "RAMFS.IFS")   ||
                    ContainsNoCase(p, "VDISK.SYS")) {
                    continue;
                    }
                    fprintf(fpLst, "%s\r\n", p);
        }
    }
    if (fpBoot) fclose(fpBoot);
    if (fpLst)  fclose(fpLst);

    /* 2. Copy OEMWRAP.EXE from boot drive to target \IBMINST\OEMWRAP.EXE */
    DosSetFileMode((PSZ)szDstExe, FILE_NORMAL, 0L);
    rc = DosCopy((PSZ)szSrcExe, (PSZ)szDstExe, DCPY_EXISTING, 0L);
    if (rc != 0) {
        LogPrintf("Warning: DosCopy %s -> %s failed (rc=%u)\r\n", szSrcExe, szDstExe, rc);
    } else {
        LogPrintf("Installed %s and %s\r\n", szDstExe, szLstPath);
    }
}

/*
 * Generates a clean base CONFIG.SYS on the target drive (e.g., D:\CONFIG.SYS)
 * with dynamic BASEDEV/PSD storage & USB drivers copied from the boot drive.
 */
int GenerateConfigSys(void)
{
    char   os2src = source[0];
    FILE  *fp;
    char   szPath[16];
    char   d = (char)toupper((unsigned char)target);
    PSZ    pszVal = NULL;
    USHORT rc;

    snprintf(szPath, sizeof(szPath), "%c:\\CONFIG.SYS", d);
    DosSetFileMode((PSZ)szPath, FILE_NORMAL, 0L);

    fp = fopen(szPath, "wb");
    if (fp == NULL) {
        LogPrintf("Failed to create %s\r\n", szPath);
        return 1;
    }

    LogPrintf("Generating clean %s (FS=%d)...\r\n", szPath, fstype);

    /* 1. Filesystem IFS Drivers */
    fprintf(fp, "IFS=\\OS2\\INSTALL\\JFS.IFS\r\n");
    fprintf(fp, "IFS=\\OS2\\INSTALL\\HPFS.IFS /AUTOCHECK:%c\r\n", d);

    /* 2. Video, Shell & Environment Paths */
    fprintf(fp, "DEVINFO=SCR,VGA,\\OS2\\BOOT\\VIOTBL.DCP\r\n");
    fprintf(fp, "SET VIDEO_DEVICES=VIO_VGA\r\n");
    fprintf(fp, "SET VIO_VGA=DEVICE(BVHVGA)\r\n");
    fprintf(fp, "PROTSHELL=%c:\\OS2\\PMSHELL.EXE\r\n", d);
    fprintf(fp, "SET USER_INI=%c:\\OS2\\INSTALL\\INSTALL.INI\r\n", d);
    fprintf(fp, "SET SYSTEM_INI=%c:\\OS2\\INSTALL\\INSTALL.INI\r\n", d);
    fprintf(fp, "SET OS2_SHELL=%c:\\OS2\\CMD.EXE\r\n", d);
    fprintf(fp, "SET AUTOSTART=PROGRAMS,TASKLIST,FOLDERS\r\n");
    fprintf(fp, "SET RUNWORKPLACE=%c:\\OS2\\PMSHELL.EXE\r\n", d);
    fprintf(fp, "SET COMSPEC=%c:\\OS2\\CMD.EXE\r\n", d);

    //    fprintf(fp, "LIBPATH=.;\\OS2\\INSTALL;\\OS2\\DLL;\\OS2\\MDOS;\\;\r\n");
    fprintf(fp, "LIBPATH=.;%c:\\OS2\\INSTALL;%c:\\OS2\\DLL;%c:\\OS2\\MDOS;%c:\\;\r\n", d, d, d, d);

    fprintf(fp, "SET PATH=.;%c:\\OS2;%c:\\OS2\\BOOT;%c:\\OS2\\SYSTEM;%c:\\OS2\\INSTALL;%c:\\OS2\\MDOS;%c:\\;\r\n", d, d, d, d, d, d);

    //    fprintf(fp, "SET DPATH=.;\\OS2;\\OS2\\BOOT;\\OS2\\SYSTEM;\\OS2\\INSTALL;\\;\r\n");
    fprintf(fp, "SET DPATH=.;%c:\\OS2;%c:\\OS2\\BOOT;%c:\\OS2\\SYSTEM;%c:\\OS2\\INSTALL;%c:\\IBMINST;%c:\\;\r\n", d, d, d, d, d, d);

    fprintf(fp, "SET PROMPT=[$P]\r\n");
    fprintf(fp, "SET HELP=\\OS2\\HELP;\r\n");
    fprintf(fp, "PAUSEONERROR=NO\r\n");

    /* 3. Kernel & Memory Settings */
    fprintf(fp, "BUFFERS=90\r\n");
    fprintf(fp, "IOPL=YES\r\n");
    fprintf(fp, "DISKCACHE=D,LW\r\n");
    fprintf(fp, "MAXWAIT=3\r\n");
    fprintf(fp, "MEMMAN=SWAP,PROTECT\r\n");
    fprintf(fp, "THREADS=128\r\n");
    fprintf(fp, "DEVICE=\\OS2\\BOOT\\DOS.SYS\r\n");
    fprintf(fp, "DEVICE=\\OS2\\BOOT\\PMDD.SYS\r\n");
    fprintf(fp, "DEVICE=\\OS2\\BOOT\\OS2CDROM.DMD /Q\r\n");
    fprintf(fp, "SET KEYS=ON\r\n");
    fprintf(fp, "PROTECTONLY=YES\r\n");

    fprintf(fp, "SET DESKTOP=<WP_MAINT>\r\n");
    fprintf(fp, "DEVICE=\\OS2\\BOOT\\POINTDD.SYS\r\n");
    fprintf(fp, "DEVICE=\\OS2\\BOOT\\MOUSE.SYS\r\n");
    fprintf(fp, "CODEPAGE=850\r\n");
    fprintf(fp, "COUNTRY=001,\\OS2\\SYSTEM\\COUNTRY.SYS\r\n");
    fprintf(fp, "DEVINFO=KBD,US,\\OS2\\KEYBOARD.DCP\r\n");
    fprintf(fp, "SWAPPATH=%c:\\OS2\\SYSTEM 64 2048\r\n", d);

    /* 5. Dynamic BASEDEV & PSD Drivers from Boot Drive */
    CopyBootBaseDevs(fp, d);

    fprintf(fp, "BASEDEV=I2OXPORT.SYS\r\n");
    fprintf(fp, "BASEDEV=I2OSOSM.ADD\r\n");
    fprintf(fp, "DEVICE=\\OS2\\BOOT\\TESTCFG.SYS\r\n");

    /* 6. Installer & Phase 2 Handoff Variables */
    fprintf(fp, "SET INSTALLTYPE=ADVANCED\r\n");
    fprintf(fp, "SET SOURCEPATH=%c:\\OS2IMAGE\r\n", os2src);
    fprintf(fp, "SET DISKTYPE=3\r\n");
    fprintf(fp, "SET FDISKETTESOURCE=0\r\n");
    fprintf(fp, "SET FIRSTDISK=10\r\n");
    fprintf(fp, "SET RAMABIOS=0\r\n");
    fprintf(fp, "SET NUMDISKS=14\r\n");
    fprintf(fp, "SET TARGETPATH=%c:\r\n", d);
    fprintf(fp, "SET SAVECONNECT=1\r\n");
    fprintf(fp, "SET CDROMINST=1\r\n");

    WriteOemWrapper(d);
    fprintf(fp, "SET OEMPROGRAM=%c:\\IBMINST\\OEMWRAP.EXE\r\n", d);

    WriteInstallerStateVars(fp);

    fprintf(fp, "SET RUNINSTALL=%c:\\OS2\\INSTALL\\INSTALL.EXE\r\n", d);
    fprintf(fp, "SET OLDUSER_INI=%c:\\OS2\\OS2.INI\r\n", d);
    fprintf(fp, "SET OLDSYSTEM_INI=%c:\\OS2\\OS2SYS.INI\r\n", d);

    /* 7. DOS / SVGA Support */
    fprintf(fp, "REM ------------------------------------------------------------\r\n");
    fprintf(fp, "REM   DOS support for SVGA\r\n");
    fprintf(fp, "REM ------------------------------------------------------------\r\n");
    fprintf(fp, "FILES=20\r\n");
    fprintf(fp, "BREAK=OFF\r\n");
    fprintf(fp, "PROTECTONLY=NO\r\n");
    fprintf(fp, "SHELL=\\OS2\\MDOS\\COMMAND.COM \\OS2\\MDOS /P\r\n");
    fprintf(fp, "FCBS=16,8\r\n");
    fprintf(fp, "RMSIZE=640\r\n");
    fprintf(fp, "DOS=LOW,NOUMB\r\n");
    fprintf(fp, "DEVICE=\\OS2\\MDOS\\VSVGA.SYS\r\n");
    fprintf(fp, "EARLYMEMINIT=TRUE\r\n\r\n");

    rc = DosScanEnv("EXITWHENDONE", &pszVal);
    if (rc == 0 && pszVal != NULL) {
        fprintf(fp, "SET EXITWHENDONE=%d\r\n", (atoi(pszVal) != 0) ? 1 : 0);
    }

    /* Non-SET kernel directive read directly from boot CONFIG.SYS */
    WriteConfigVar(fp, "RESERVEDRIVELETTER", NULL, FALSE);

    fprintf(fp, "IFS=\\OS2\\BOOT\\CDFS.IFS /Q /W\r\n");
    fprintf(fp, "DEVICE=\\OS2\\BOOT\\REFPART.SYS\r\n");
    fclose(fp);
    LogPrintf("Successfully wrote %s\r\n", szPath);

    /* Copy to CONFIG.M, CONFIG.X, and \OS2\INSTALL\CONFIG.SYS */
    snprintf(szBootCfgM, sizeof(szBootCfgM), "%c:\\OS2\\BOOT\\CONFIG.M", d);
    snprintf(szBootCfgX, sizeof(szBootCfgX), "%c:\\OS2\\BOOT\\CONFIG.X", d);
    snprintf(szBootCfgI, sizeof(szBootCfgI), "%c:\\OS2\\INSTALL\\CONFIG.SYS", d);

    DosSetFileMode((PSZ)szBootCfgM, FILE_NORMAL, 0L);
    DosSetFileMode((PSZ)szBootCfgX, FILE_NORMAL, 0L);
    DosSetFileMode((PSZ)szBootCfgI, FILE_NORMAL, 0L);

    copyRc = DosCopy((PSZ)szPath, (PSZ)szBootCfgM, DCPY_EXISTING, 0L);
    if (copyRc != 0) {
        LogPrintf("Warning: DosCopy to %s failed (rc=%u)\r\n", szBootCfgM, copyRc);
    }

    copyRc = DosCopy((PSZ)szPath, (PSZ)szBootCfgX, DCPY_EXISTING, 0L);
    if (copyRc != 0) {
        LogPrintf("Warning: DosCopy to %s failed (rc=%u)\r\n", szBootCfgX, copyRc);
    }

    copyRc = DosCopy((PSZ)szPath, (PSZ)szBootCfgI, DCPY_EXISTING, 0L);
    if (copyRc != 0) {
        LogPrintf("Warning: DosCopy to %s failed (rc=%u)\r\n", szBootCfgI, copyRc);
    }

    return 0;
}
