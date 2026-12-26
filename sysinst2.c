/*a replacement of sysinst2.exe to allow install on JFS volume
 * Copyright (C) 2026 <Ken Ames>
 */
/*This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
*
*You should have received a copy of the GNU General Public License
*along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "sysinst2.h"
#include "screens.c"

void ListVolumes(void);
char szSourcePath[CCHMAXPATH] = {0};

USHORT RC;      /* rc for top level code, calls from main() - added semicolon & C89 comment */
char   chBootDrive = 0; /* Global to store detected boot drive letter */

/*
* error handler for fatal errors
*/
void errHndlr(const char *pszText) {

    char args[50];

    memset(args, 0, sizeof(args));
    if (pszText != NULL) {
        snprintf(args, sizeof(args), "%s", pszText);
    }
    clrscr();
    printFatalErrorScreen();
    VioWrtCharStrAtt(args, strlen(args), 12, 20, &bAttr, hvio);
/*  and now just freeze forever */
    for (;;) {
        DosSleep(1000L);
    }
}
/*
*  trap Ctl-C so no getting to system from here
*/
void trapCtlC() {
    PFNSIGHANDLER pfnPrev;
    USHORT        usPrevAction;

    DosSetSigHandler(NULL, &pfnPrev, &usPrevAction, SIGA_IGNORE, SIG_CTRLC);
    DosSetSigHandler(NULL, &pfnPrev, &usPrevAction, SIGA_IGNORE, SIG_CTRLBREAK);
}

void curoff() {

    viociTemp.attr = 0xFFFF;
    VioSetCurType(&viociTemp,hvio);

}

void clrscr() {
    //     system("cls");
    VioScrollDn(0,0,0xFFFF,0xFFFF,0xFFFF,bCell,hvio);
}

void keyF3Rtn() {
    kbdkeyinfo.chChar=0;
    kbdkeyinfo.chScan=0;

    do {
        KbdCharIn(&kbdkeyinfo, IO_WAIT, 0);
    }
    while (kbdkeyinfo.chScan != 61 && kbdkeyinfo.chChar != 13);
    return;
}

void runcmd(void) {
    USHORT      rc = 0;
    CHAR        szLoadError[100];
    RESULTCODES ReturnCodes;
    /* Argument block must be double-null terminated: "argv[0]\0argv[1...]\0\0" */
    CHAR        szArgs[] = "cmd.exe\0\0";

    rc = DosExecPgm(szLoadError,
                    sizeof(szLoadError),
                    EXEC_SYNC,
                    szArgs,
                    NULL,           /* Inherit parent environment */
                    &ReturnCodes,
                    "cmd.exe");
    return;
}

/*
 * spawnlp(P_WAIT, "LVM.EXE", "LVM.EXE", "/SI:FS", "/SIZE:120", NULL);
 * (#include <process.h>)
 * runs - LVM.EXE directly without needing CMD.EXE.
 *
*/
int doLvm(void) {    /*this requires cmd.com be available as comspec */
    USHORT rc;

    LogPrintf("Launching LVM /SI:FS /SIZE:120...\r\n");
    rc = system("LVM /SI:FS /SIZE:120");
    LogPrintf("LVM exited with rc = %d\r\n", rc);

    return rc;
}

/*  int doLvm() {
    system("LVM /SI:fs/SIZE:120");
    return 0;
} */

/*
*  get a keypress
*/
void getkeyin() {
    KbdCharIn(&kbdkeyinfo, IO_WAIT, 0);
}

/*
* set row and column position
*/
int gotoxy( ULONG x, USHORT y) {
    USHORT rc;

    rc = VioSetCurPos(x, y, hvio);

    return rc;
}

/*
 * set row and column position
 */
int SetPos( ULONG row, USHORT column ) {
    USHORT rc;

    rc = VioSetCurPos( row, column, hvio);
    return rc;
}

/*
 * Clears the Read-Only attribute (sets FILE_NORMAL) on all non-directory files
 * inside pszDirPath (e.g., "D:\\OS2\\INSTALL").
 *   *** This is a just in case thing ***
 */
void ClearReadOnlyDir(const char *pszDirPath)
{
    HDIR         hDir = HDIR_CREATE;
    FILEFINDBUF  ffb;
    USHORT       usSearchCount = 1;
    USHORT       rc;
    char         szPattern[CCHMAXPATH];
    char         szFullPath[CCHMAXPATH];

    snprintf(szPattern, sizeof(szPattern), "%s\\*.*", pszDirPath);

    rc = DosFindFirst((PSZ)szPattern,
                      &hDir,
                      FILE_NORMAL | FILE_READONLY | FILE_ARCHIVED,
                      &ffb,
                      sizeof(ffb),
                      &usSearchCount,
                      0L);

    while (rc == 0 && usSearchCount > 0) {
        if (ffb.attrFile & FILE_READONLY) {
            snprintf(szFullPath, sizeof(szFullPath), "%s\\%s", pszDirPath, ffb.achName);
            DosSetFileMode((PSZ)szFullPath, FILE_NORMAL, 0L);
        }
        usSearchCount = 1;
        rc = DosFindNext(hDir, &ffb, sizeof(ffb), &usSearchCount);
    }

    if (hDir != HDIR_CREATE) {
        DosFindClose(hDir);
    }
}

/*
* put up the  message box
*/
void printbox() {           /* set a number for this  */
    //       printf("\n PintBox\n ");
    for (usRow = BOX_ROW,usIndex = 0;usIndex < HEIGHT_BOX; usIndex++,
        usRow++ ) {
        VioWrtCharStrAtt(pszBox[usIndex],strlen(pszBox[usIndex]),
                         usRow,
                         BOX_COL,
                         &bAttr,
                         hvio );
        }
}

/*
* put up the  message box
*/
void printSmallBox() {           /* set a number for this  */
    //       printf("\n PintBox\n ");
    for (usRow = BOX_ROW,usIndex = 0;usIndex < HEIGHT_SMALLBOX; usIndex++,
        usRow++ ) {
        VioWrtCharStrAtt(pszSmallBox[usIndex],strlen(pszSmallBox[usIndex]),
                         usRow,
                         BOX_COL,
                         &bAttr,
                         hvio );
        }
}

/*
* display the help screen
*/
void printDoHelp() {  // case 20
    //    printf("\nLoadSys\n");
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_DOHELP; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszDoHelp[usIndex],strlen(pszDoHelp[usIndex]),
                         usRow,
                         10,
                         &bAttr,
                         hvio );
    }
}

void printSourceNotFound() {  // case 7
    bAttr  = MKATRB(WM_RED,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_SOURENOTFOUND; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszSourceNotFound[usIndex],strlen(pszSourceNotFound[usIndex]),
                        usRow,
                        10,
                        &bAttr,
                        hvio );
    }
}

/*
* display the format help screen
*/
void printFmtHelp() {  // case 20
    //    printf("\nLoadSys\n");
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_FMTHELP; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszFmtHelp[usIndex],strlen(pszFmtHelp[usIndex]),
                         usRow,
                         10,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the Long or Quick format type help scree
*/
void printLorQHelp() {
    for (usRow=0, usIndex=0; usIndex<HEIGHT_LORQHELP; usRow++, usIndex++) {
        VioWrtCharStrAtt(pszLorQHelp[usIndex],strlen(pszLorQHelp[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio);
    }
}

/*
*  display the No Istallable Volume screen
*/
void printNoInstVol() {
    for (usRow=0, usIndex=0; usIndex<HEIGHT_NOINSTVOL; usRow++, usIndex++) {
        VioWrtCharStrAtt(pszNoInstVol[usIndex],strlen(pszNoInstVol[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio);
    }
}

/*
*  display the format screen
*/
void printDoFmtLorQ() {  // case 17
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_DOFMTLORQ; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszDoFmtLorQ[usIndex],strlen(pszDoFmtLorQ[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the select file system screen
*/
void printSelectFS() {  // case 17
    //    printf("\nLoadSys\n");
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_SELECTFS; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszSelectFS[usIndex],strlen(pszSelectFS[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the install volume selection screen
*/
void printinsvolsel() {
    //       printf("\n PrintVolSel\n");
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_INS_VOL_SEL; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszInsVolSel[usIndex],strlen(pszInsVolSel[usIndex]),
                         usRow,
                         1,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the install volume selection screen
*/
void printloadsys() {  // case 2
    //    printf("\nLoadSys\n");
    bAttr  = MKATRB(WM_BLUE,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_LOADSYS; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszLoadSys[usIndex],strlen(pszLoadSys[usIndex]),
                         usRow,
                         10,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the welcome screen
*/
void printwelcome() {  //case 1:
    //       printf("\n PrintWelcome\n");
    bAttr  = MKATRB(WM_BLUE,WM_WHITE );
    for (usRow = 2,usIndex = 0;usIndex < HEIGHT_WELCOME; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszWelcome[usIndex],strlen(pszWelcome[usIndex]),
                         usRow,
                         3,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the pre-install screen
*/
void printpreins() {  //case 3:
    //      printf("\nPrintPreIns\n");
    bAttr  = MKATRB(WM_BLUE,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_PREINS; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszPreIns[usIndex],strlen(pszPreIns[usIndex]),
                         usRow,
                         1,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the volume too small screen
*/
void printtoosmall() {  //case 4:
    //      printf("\nPrintTooSmall\n");
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_TOOSMALL; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszTooSmall[usIndex],strlen(pszTooSmall[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the modify volumes warning screen
*/
void printModVolWarn() {  //case 5:
    //       printf("\nPrintModVolWarn\n");
    bAttr  = MKATRB(WM_BLACK,WM_YELLOW );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_MODVOLWARN; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszModVolWarn[usIndex],strlen(pszModVolWarn[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
    }
    bAttr  = MKATRB(WM_BLUE,WM_WHITE );
}


/*
*  display the install volumes select screen 1
*/
void printInsVolSel1() {  //case 6:
    //       printf("PrintVolSel\n");
    bAttr  = MKATRB(WM_BLUE,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_INSVOLSEL1; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszInsVolSel1[usIndex],strlen(pszInsVolSel1[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
    }
}

/*
 *  display the install volumes select screen
 */
void printInsVolSel() {  //case 6:
    //       printf("PrintVolSel\n");
    bAttr  = MKATRB(WM_BLUE,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_INSVOLSEL1; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszInsVolSel[usIndex],strlen(pszInsVolSel[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
    }
}

/*
*  display the install volumes select screen
*/
void printFatalScreen() {  //case 15
    //       printf("\nPrintFatalScreen\n");
    bAttr  = MKATRB(WM_RED,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_FATALSCREEN; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszFatalScreen[usIndex],strlen(pszFatalScreen[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
        for (;;) {
            getkeyin();
        }
    }
}

/*
 *  display the install volumes select screen
 */
void printFatalErrorScreen() {  //case 15 *****************************************************************
    //       printf("\nPrintFatalScreen\n");
    bAttr  = MKATRB(WM_RED,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_FATALERRORSCREEN; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszFatalErrorScreen[usIndex],strlen(pszFatalErrorScreen[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
        for (;;) {
            getkeyin();
        }
    }
}

/*
*  display the install volumes select screen
*/
void printFatalScrn() {  //case 16
    //       printf("\nPrintFatalScreen\n");
    bAttr  = MKATRB(WM_RED,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_FATALSCREEN; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszFatalScreen[usIndex],strlen(pszFatalScreen[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
    }
}
// (CharStr, Length, Row, Column, Attr, VioHandle);


/*
*  display a test screen
*/

void printtst() {
    //       printf("\nPrintTest\n");
    VioWrtCharStrAtt(pszTestText,strlen(pszTestText),
                     usRow,
                     BOX_COL,
                     &bAttr,
                     hvio );
}

void printFileCopy() {  // case 7
    bAttr  = MKATRB(WM_BLUE,WM_WHITE );
    for (usRow = 0,usIndex = 0;usIndex < HEIGHT_FILECOPY; usIndex++,usRow++ ) {
        VioWrtCharStrAtt(pszFileCopy[usIndex],strlen(pszFileCopy[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio );
    }
}

void printFormatProgress(void)
{
    bAttr = MKATRB(WM_BLUE, WM_WHITE);
    for (usRow = 0, usIndex = 0; usIndex < HEIGHT_FORMATPROGRESS; usIndex++, usRow++) {
        VioWrtCharStrAtt(pszFormatProgress[usIndex], strlen(pszFormatProgress[usIndex]),
                         usRow,
                         0,
                         &bAttr,
                         hvio);
    }
}

/*
 *  check to make sure install drv is installable
 *  prints to proper location if it is, returns if not
 */
void drvavail() {

    USHORT rc = 0;
    /*    if (bstat == 0x03) {
     *       setTarget();
     *       rc = VioWrtCharStrAtt( insdrv, 1, 11, 24, &bAttr, 0);
     *       return;
} */
    if (instfound) {
        setTarget();
        rc = VioWrtCharStrAtt( insdrv, 1, 11, 24, &bAttr, 0);
    }

    return;
}

/*
*   set disk targets function
*/
int setTarget() {

    //insdrv[0] = &drive;
    insdrv = &drive;

    DIRROOT[0] = drive;

    for (i=0; i<25; i++) {
        DIRARR[i][0] = drive;
    }

    for (i=0; i<5; i++) {
        IBMINSARR[i][0] = drive;
    }

    for (i=0; i<dsk0; i++) {
        dsk0DirArr[i][0] = drive;
    }

    for (i=0; i<dsk1; i++) {
        dsk1DirArr[i][0] = drive;
    }

    for (i=0; i<dsk2; i++) {
        dsk2DirArr[i][0] = drive;
    }

    for (i=3; i<dsk3; i++) {
        dsk3DirArr[i][0] = drive;
    }

    for (i=0; i<dsk4; i++) {
        dsk4DirArr[i][0] = drive;
    }

    for (i=0; i<dsk5; i++) {
        dsk5DirArr[i][0] = drive;
    }

    for (i=0; i<dsk6; i++) {
        dsk6DirArr[i][0] = drive;
    }

    for (i=0; i<dsk7; i++) {
        dsk7DirArr[i][0] = drive;
    }

    for (i=0; i<dsk8; i++) {
        dsk8DirArr[i][0] = drive;
    }

    for (i=9; i<dsk9; i++) {
        dsk9DirArr[i][0] = drive;
    }
    return 0;
}

/*
*  make the install.rc match the video hardware
*/
USHORT AppendVideoRc(void)
{
    FILE       *fpSrc, *fpDst;
    const char *pszRcName;
    char        szSrcPath[CCHMAXPATH];
    char        szDstPath[CCHMAXPATH];
    char        buf[512];
    size_t      nRead;
    char        d = (char)toupper((unsigned char)target);
    USHORT      rc = 0;

    /* Map viocfg.display to IBM's desktop resource script */
    switch (usVioDisplay) {
        case 0:  pszRcName = "MDAM.RC"; break;
        case 1:  pszRcName = "CGAM.RC"; break;
        case 2:  pszRcName = "EGAM.RC"; break;
        default: pszRcName = "VGAM.RC"; break; /* Includes display == 4 (VGA/8514) */
    }

    snprintf(szSrcPath, sizeof(szSrcPath), "%c:\\OS2\\%s", d, pszRcName);
    snprintf(szDstPath, sizeof(szDstPath), "%c:\\OS2\\INSTALL\\INSTALL.RC", d);

    /* Ensure INSTALL.RC is writable before appending */
    DosSetFileMode((PSZ)szDstPath, FILE_NORMAL, 0L);

    fpSrc = fopen(szSrcPath, "rb");
    if (fpSrc == NULL) {
        LogPrintf("Warning: Could not open %s to append to INSTALL.RC\r\n", szSrcPath);
        return 1;
    }

    fpDst = fopen(szDstPath, "ab");
    if (fpDst == NULL) {
        LogPrintf("Error: Could not open %s for append\r\n", szDstPath);
        fclose(fpSrc);
        return 1;
    }

    /* Ensure a clean newline boundary before appending */
    fprintf(fpDst, "\r\n");

    while ((nRead = fread(buf, 1, sizeof(buf), fpSrc)) > 0) {
        /* add a check to fwrite here */
        rc = fwrite(buf, 1, nRead, fpDst);
        if(rc){
            snprintf(szDstPath, sizeof(szDstPath), "INSTALL.RC update failed. rc = %d", rc);
            errHndlr(szDstPath);
        }
    }

    fclose(fpSrc);
    fclose(fpDst);

    LogPrintf("Appended %s to %s (usVioDisplay=%u)\r\n", szSrcPath, szDstPath, usVioDisplay);
    return 0;
}

/* init also needs to set sig handler to trap CTL-C */
/* look in old dir for example code */
USHORT init(int argc, char *argv[]) {
/* Add initialization code here */
   VIOCONFIGINFO viocfg;
   PSZ    pszComspec = NULL;
   USHORT rc;
   size_t len;

   /* Avoid unused parameter warnings in Open Watcom */
   (void)argc;
   (void)argv;


   if (argc < 2 || argv[1] == NULL || argv[1][0] == '\0') {
       /* return proper error code here */
       return 1; /* Missing source path argument */
   }

/* Copy argv[1] safely into the global buffer */
   strncpy(szSourcePath, argv[1], CCHMAXPATH - 1);
   szSourcePath[CCHMAXPATH - 1] = '\0';

/* Optional: Strip trailing backslash unless it's a root drive like "A:\" */
   len = strlen(szSourcePath);
   if (len > 3 && szSourcePath[len - 1] == '\\') {
       szSourcePath[len - 1] = '\0';
   }

/* Query COMSPEC (e.g., "C:\OS2\CMD.EXE") to find the boot drive */
/* this is in case we need it */
   rc = DosScanEnv("COMSPEC", &pszComspec);
   if (rc != 0 || pszComspec == NULL || pszComspec[1] != ':') {
       /* insert proper error handling here */
       return (rc != 0) ? rc : 1;
   }

   chBootDrive = (char)toupper(pszComspec[0]);

   VioModeInfo.cb = sizeof(VioModeInfo);
   VioGetMode(&VioModeInfo,hvio );
   VioGetCurType(&viociCursor,hvio);
   VioGetCurType(&viociTemp,hvio);

   memset(&viocfg, 0, sizeof(viocfg));
   viocfg.cb = sizeof(viocfg);
   if (VioGetConfig(0, &viocfg, hvio) == 0) {
       usVioAdapter = viocfg.adapter;
       usVioDisplay = viocfg.display;
       ulVioMemory  = viocfg.cbMemory;
   }

   trapCtlC();

   return 0;      /* Must return a USHORT value */
}

int hrdwrChk() {

    HFILE    hf;
    USHORT   action, rc;
    BYTE     disk = 0;
    USHORT bus  = 0;
    ULONG  parm = 0;

    #pragma pack(1)
    typedef struct {            /* OEMHLP$ cat 0x80 func 5 (layout inferred) */
        BYTE   bModel;          /* +0 */
        BYTE   b1;              /* +1 unknown */
        BYTE   bSubmodel;       /* +2 */
        BYTE   b3;              /* +3 unknown */
        BYTE   bBusArch;        /* +4 */
        BYTE   b5;              /* +5 unknown */
        USHORT usAbios;         /* +6 nonzero = ABIOS machine */
        BYTE   pad[8];          /* SYSINST2 gives it room; be generous */
    } MACHINFO;
    #pragma pack()

    MACHINFO mi = {0};

        rc = DosOpen("OEMHLP$", &hf, &action, 0L, 0,
                     FILE_OPEN, OPEN_ACCESS_READWRITE | OPEN_SHARE_DENYNONE, 0L);
        if (rc) { LogPrintf("DosOpen OEMHLP$ failed, rc=%u\n", rc); getkeyin(); return 1; }

        rc = DosDevIOCtl(&mi, NULL, 5, 0x80, hf);
        if (rc) { LogPrintf("IOCtl 5 failed, rc=%u\n", rc); DosClose(hf); getkeyin(); return 1; }

        if (mi.bModel == 0xFC && mi.bSubmodel == 1)
            DosDevIOCtl(&disk, NULL, 0x0D, 0x80, hf);   /* same condition SYSINST2 uses */

            DosClose(hf);

        LogPrintf("Model = %x\r\nSubmodel = %x\n", mi.bModel, mi.bSubmodel);
        LogPrintf("Response file interface is not being used.\r\n");
        LogPrintf(mi.usAbios ? "ABIOS machine\r\n" : "Non-ABIOS machine\r\n");

        rc = DosOpen("TESTCFG$", &hf, &action, 0L, 0, FILE_OPEN,
                     OPEN_ACCESS_READWRITE | OPEN_SHARE_DENYNONE | OPEN_FLAGS_NOINHERIT, 0L);
        if (rc) { return (int)0xFFFF; }

        rc = DosDevIOCtl(&bus, &parm, 0x60, 0x80, hf);
        DosClose(hf);
        if(rc){ LogPrintf("Bus Architecture check failed.\r\n"); return 1; /* insert proper error code here */}
        LogPrintf("Bus Architecture: |%x|\r\nDisk Type: |%x|\r\n", bus, disk);

        /* check if not on FC type machine and 0 bus arch. that is unsupprted. */
/*        getkeyin(); */
        return 0;
}

/*
*  Print the screen according to number passed.
*/
int printscrn(nmbr) {

    numbr = nmbr;

    clrscr();

    do {                 // print appropriate screen
        switch (nmbr) {
            case 1:
                curoff();
                clrscr();
                printwelcome();
                break;

            case 2:
                printloadsys();
                break;

            case 3:
                curoff();
                clrscr();
                printpreins();
                break;

            case 4:
                curoff();
                clrscr();
                printtoosmall();
                break;

            case 5:
                curoff();
                clrscr();
                printModVolWarn();

                break;

            case 6:
                curoff();
                clrscr();
                printInsVolSel1();
                drvavail();
                break;
            case 7:
                curoff();
                clrscr();
                printSourceNotFound();
                break;

            case 8:
                curoff();
                clrscr();
                printf("screen cleared\n");
                getkeyin();
                printFileCopy();
                break;

            case 15:
                curoff();
                clrscr();
                printFatalScreen();
                break;

            case 17:    // format screen
                curoff();
                clrscr();
                //            printDoFormat();
                break;

            case 20:
                curoff();
                clrscr();
                printDoHelp();
                break;

            case 21:
                curoff();
                clrscr();
                printFmtHelp();
                break;

            case 22:
                curoff();
                clrscr();
                printLorQHelp();
                break;

            case 23:
                curoff();
                clrscr();
                printNoInstVol();
                break;

            default:
                return 0;
        }
        if (nmbr==2) {
            return 0; // screen 2 does not need input, it times out
        }
        kbdkeyinfo.chChar=0;
        kbdkeyinfo.chScan=0;
        keyF3Rtn();
        if (kbdkeyinfo.chScan==61) {      // F3 key code
            system("cls");
            runcmd();
        }

    } while ( kbdkeyinfo.chScan==61 );

    return 0;
}

/*
*  read the syslevel info to find out what type of pkg we are installing.
*/
void installtype() {

    USHORT rc; char used[96];

    int t = GetPackTypeFromSource(source, used, &rc);
    if (t < 0)       LogPrintf("read failed, rc=%u\n", rc);
    else if (t == 1) LogPrintf("Halfpack Installation\n");
    else             LogPrintf("Fullpack Installation\n");
    return;
}

/* this makes x:\\sourcedir from x:\sourcedir, changing all \ to \\ */
/* somewhere else I am making source and srcvol the same again */
int mkSrcVol() {

    int i,j;

    for (i=0, j=0 ; i < strlen(source) ; i++, j++) {
        if (source[i]!= '\0') {
            srcvol[j] = source[i];
            if (source[i]=='\\') {
                j++;
                srcvol[j] = '\\';
            }
        }
    }
    srcvol[j] = '\0';

    return 0;
}

/*  I likely do not need this any more  */
// int getInsVol() {
//
//     if (bstat !=0x03) {   // 0x03 for installable, 0x02 for startable
//         do {
//             dskchk();
//             printNoInstVol();
//             kbdkeyinfo.chChar=0;
//             kbdkeyinfo.chScan=0;
//             getkeyin();
//
//             if (kbdkeyinfo.chChar==0x32) {  // 2
//                 doLvm();
//                 if (bstat==0x02) {
//                     return 0;
//                 }
//             }
//             if (kbdkeyinfo.chScan==0x3B) {  // F1
//                 printscrn(20);              // dohelp();
//             }
//             if (kbdkeyinfo.chScan==0x3D) {  /* F3 so run CMD.EXE */
//                 system("cls");
//                 runcmd();
//             }
//             if (kbdkeyinfo.chChar==0x1B) {  // hmm, not working
//                 continue;                   // should be just like "enter"
//             }
//             /*        } while ( kbdkeyinfo.chScan !=0x02 ); *//* press '1' and it returns 0x02 */
//         } while (bstat != 0x03 && bstat != 0x02);
//     }
//     return 0;
// }

void getvolinfo(void) {

    #pragma pack(1)
    typedef struct _Volume_Information_Record {
        unsigned long Volume_Size;              /* Number of sectors in volume */
        unsigned long Partition_Count;          /* Number of partitions */
        unsigned long Drive_Letter_Conflict;    /* 0 = None, 1 = Hidden, 2 = In use, 4 = Invalid */
        unsigned char Compatibility_Volume;     /* TRUE (1) if compatibility volume */
        unsigned char Bootable;                 /* TRUE (1) if bootable */
        char          Drive_Letter_Preference;  /* Drive letter assigned in DLA */
        char          Current_Drive_Letter;     /* Currently mounted drive letter (0 if unmounted) */
        char          Initial_Drive_Letter;     /* Drive letter when engine opened */
        unsigned char New_Volume;               /* TRUE if created this session */
        unsigned char Status;                   /* 0 = None, 1 = Bootable, 2 = Startable, 3 = Installable */
        unsigned char Reserved_1;
        char          Volume_Name[20];          /* Null-terminated volume name */
        char          File_System_Name[20];     /* e.g., "HPFS", "JFS", "FAT" */
    } Volume_Information_Record;
    #pragma pack()

    unsigned long err = 0;
    Volume_Information_Record vol_info;

/*    Lvm16_OpenEngine(0, &err);
    if (err != 0) {
        printf("OPEN_LVM_ENGINE16 failed: %lu\n", err);
        return 1;
    } */
    Lvm16_GetInstallableVolume(&vol_info, &err);
    if (err == 0) {
        printf("Installable Volume: %s\n", vol_info.Volume_Name);
        printf("Current Drive:      %c:\n", vol_info.Current_Drive_Letter);
        printf("Assigned Letter:    %c:\n", vol_info.Drive_Letter_Preference);
        printf("File System:        %s\n", vol_info.File_System_Name);
        getkeyin();
    } else {
        printf("Ken's No installable volume set (Error: %lu)\n", err);
        getkeyin();
    }
/*    CLOSE_LVM_ENGINE16();
    return 0; */
}

void ListVolumes(void)
{

    char       name[VOLUME_NAME_SIZE + 1];
    CARDINAL32 err = 0;
    CARDINAL32 minMB = 120;
    BOOL       ok;

    if (!Lvm16_Load()) { printf("LVM load failed\n"); return; } // 1; }

    ok = Lvm16_QueryInstallable(minMB, &drive, name, &err);
    if (ok)
        instfound = TRUE;   // printf("installable volume: %c: [%s]\n", drive, name);
    else
        instfound = FALSE;  // printf("no installable volume, LVM error %lu\n", err);

    Lvm16_Unload();
    target = drive;
//    printf("Flag is: %s\n", ok ? "true" : "false");
    return; // ok ? 0 : 2;

}

int findsrc(int argc, char *argv[]) {
/* chk cmdline, cfg.sys, env, then drive scanning */
    snprintf(source, sizeof(source), "%s", argv[1]);
    if (strlen(source) > 2 && source[0] >= 'A' && source[0] <= 'Z') { return 0; }
/*  only doing cmdline from sysinst2 for now */
    return 0;
}

int cpyUnpack(void) {
    USHORT rc = 0;
    char   szSrc[CCHMAXPATH];
    char   szDst[CCHMAXPATH];
    char   szLog[256];

    // VioWrtCharStrAtt(blnkln, sizeof(blnkln), 8, 14, &bAttr, hvio);
    // VioWrtCharStrAtt("Starting cpyUnpack", 18, 8, 14, &bAttr, hvio);
    // getkeyin();

    for (i = 0; i < 2; i++) {
        snprintf(szSrc, sizeof(szSrc), "%s\\Disk_3\\%s", source, unpck[i]);
        snprintf(szDst, sizeof(szDst), "%s\\%s", DIRARR[0], unpck[i]);
        snprintf(szLog, sizeof(szLog), "Copying files %s -> %s\r\n", szSrc, szDst);

        LogPrintf("%s", szLog);
        rc = DosCopy((PSZ)szSrc, (PSZ)szDst, DCPY_EXISTING, 0L);
        if (rc == 0) {
            DosSetFileMode((PSZ)szDst, FILE_NORMAL, 0L);
        }
        if (rc != 0) {
            LogPrintf("DosCopy failed (rc=%u): %s\r\n", rc, szSrc);
        }
    }
    return rc;
}

USHORT RunQuiet(const char *pszExe, const char *pszArgs) {
    HFILE hNul, hOut = 0xFFFF, h1 = 1;
    USHORT rc, act;
    CHAR err[32], blk[256];
    RESULTCODES res;

    memset(blk, 0, sizeof(blk));
    snprintf(blk, sizeof(blk) - 2, "%s%c%s", pszExe, '\0', pszArgs ? pszArgs : "");

    if (!DosOpen("NUL", &hNul, &act, 0L, 0, FILE_OPEN, OPEN_ACCESS_WRITEONLY | OPEN_SHARE_DENYNONE, 0L)) {
        DosDupHandle(1, &hOut);
        DosDupHandle(hNul, &h1);
    }

    rc = DosExecPgm(err, sizeof(err), EXEC_SYNC, blk, NULL, &res, (PSZ)pszExe);

    if (hOut != 0xFFFF) { h1 = 1; DosDupHandle(hOut, &h1); DosClose(hOut); DosClose(hNul); }
    if (rc != 0) {
        LogPrintf("UNPACK2 failed  on %s", pszArgs);
    }
//    system("cls");
//    printf("rc=%d %s\n", rc, pszArgs);
    return rc ? rc : res.codeResult;
}

int prepCmd(int cnt) {
    char   printArgs[50];
    char   args[256];
    char   szUnpackExe[CCHMAXPATH];
    int    nTotalFiles;
    USHORT rc;

    (void)cnt;

    /* Display current archive path on row 19 (auto-clears & truncates to 49 chars) */
    snprintf(printArgs, sizeof(printArgs), "%s%s", source, tmp1);
    UpdateFormatText(printArgs);

    /* Build UNPACK2.EXE arguments and full path */
    snprintf(args, sizeof(args), "%s%s %s", source, tmp1, tmp2);
    snprintf(szUnpackExe, sizeof(szUnpackExe), "%s\\UNPACK2.EXE", DIRARR[0]);
    LogPrintf("UNPACK2 %s\r\n", args);

    rc = RunQuiet(szUnpackExe, args);

    /* Increment file counter and advance progress bar on row 20 */
    nFiles++;
    nTotalFiles = dsk3 + dsk4 + dsk5 + dsk6 + dsk7 +
    dsk8 + dsk9 + dsk0 + dsk1 + dsk2; /* 110 files */
    if (nTotalFiles > 0) {
        UpdateFormatProgress((int)(((long)nFiles * 100L) / (long)nTotalFiles));
    }

    return (int)rc;
}

int cpydsk39() {

    int i;

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 3", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 3\n");
    for (i=0; i<dsk3; i++) {
        strcpy(tmp1, dsk3FilesArr[i]);
        strcpy(tmp2, dsk3DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 4", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 4\n");
    for (i=0; i<dsk4; i++) {
        strcpy(tmp1, dsk4FilesArr[i]);
        strcpy(tmp2, dsk4DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 5", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 5\n");
    for (i=0; i<dsk5; i++) {
        strcpy(tmp1, dsk5FilesArr[i]);
        strcpy(tmp2, dsk5DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 6", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 6\n");
    for (i=0; i<dsk6; i++) {
        strcpy(tmp1, dsk6FilesArr[i]);
        strcpy(tmp2, dsk6DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 7", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 7\n");
    for (i=0; i<dsk7; i++) {
        strcpy(tmp1, dsk7FilesArr[i]);
        strcpy(tmp2, dsk7DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 8", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 8\n");
    for (i=0; i<dsk8; i++) {
        strcpy(tmp1, dsk8FilesArr[i]);
        strcpy(tmp2, dsk8DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 9", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 9\n");
    for (i=0; i<dsk9; i++) {
        strcpy(tmp1, dsk9FilesArr[i]);
        strcpy(tmp2, dsk9DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 0", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 0\n");
    for (i=0; i<dsk0; i++) {
        strcpy(tmp1, dsk0FilesArr[i]);
        strcpy(tmp2, dsk0DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 1", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 1\n");
    for (i=0; i<dsk1; i++) {
        strcpy(tmp1, dsk1FilesArr[i]);
        strcpy(tmp2, dsk1DirArr[i]);
        prepCmd(i);
    }

    VioWrtCharStrAtt(blnkln, sizeof(blnkFC), 17, 25, &bAttr, hvio);
    VioWrtCharStrAtt("Diskette 2", 10, 17, 25, &bAttr, hvio);
    LogPrintf("Disk 2\n");
    for (i=0; i<dsk2; i++) {
        strcpy(tmp1, dsk2FilesArr[i]);
        strcpy(tmp2, dsk2DirArr[i]);
        prepCmd(i);
    }

    DosSleep(2000);
    clrscr();
    return 0;
}

/* may need these too */
/*
 * Copies packed video archives intact into <target>:\OS2\INSTALL\VGA\
 * (GRADD and VGADOS from DISK_4; VGA from DISK_5).
 */
USHORT CopyPackedVideoBundles(void)
{
    static const struct {
        const char *pszDisk;
        const char *pszFile;
    } aBundles[] = {
        { "DISK_4", "GRADD"  },
        { "DISK_4", "VGADOS" },
        { "DISK_5", "VGA"    }
    };

    char   szSrc[CCHMAXPATH];
    char   szDst[CCHMAXPATH];
    USHORT rc = 0, stepRc;
    int    i;
    char   d = (char)toupper((unsigned char)target);

    for (i = 0; i < 3; i++) {
        snprintf(szSrc, sizeof(szSrc), "%s\\%s\\%s",
                 source, aBundles[i].pszDisk, aBundles[i].pszFile);
        snprintf(szDst, sizeof(szDst), "%c:\\OS2\\INSTALL\\VGA\\%s",
                 d, aBundles[i].pszFile);

        /* Clear Read-Only if destination already exists */
        DosSetFileMode((PSZ)szDst, FILE_NORMAL, 0L);

        stepRc = DosCopy((PSZ)szSrc, (PSZ)szDst, DCPY_EXISTING, 0L);
        if (stepRc != 0) {
            LogPrintf("CopyPackedVideoBundles failed (rc=%u): %s -> %s\r\n",
                      stepRc, szSrc, szDst);
            rc = stepRc;
        } else {
            /* Strip Read-Only attribute copied from CD-ROM */
            DosSetFileMode((PSZ)szDst, FILE_NORMAL, 0L);
            LogPrintf("Copied %s -> %s\r\n", szSrc, szDst);
        }
    }

    return rc;
}

/*    cpyFiles(); */ /* and there are a bunch! */
int cpyFiles() {

    char   szSrc[CCHMAXPATH];
    char   szDst[CCHMAXPATH];
    char   d = (char)toupper((unsigned char)target);
    USHORT rc = 0;

    rc = cpydsk39();
    rc = cpydsk02();
    rc = CopyPackedVideoBundles();


    /* and this file is not found but easier to copy then unpack */
    snprintf(szSrc, sizeof(szSrc), "%c:\\OS2\\MDOS\\VDMAAT.SYS", d);
    snprintf(szDst, sizeof(szDst), "%c:\\OS2\\MDOS\\VDMA.SYS", d);

    DosSetFileMode((PSZ)szDst, FILE_NORMAL, 0L);
    rc = DosCopy((PSZ)szSrc, (PSZ)szDst, DCPY_EXISTING, 0L);
    if (rc != 0) {
        LogPrintf("Warning: Failed to copy %s -> %s (rc=%u)\r\n", szSrc, szDst, rc);
    } else {
        DosSetFileMode((PSZ)szDst, FILE_NORMAL, 0L);
    }

    return 0;
}

int cpydsk02(){
    USHORT rc;
    char szDir[32];
    char d = (char)toupper((unsigned char)target);

    rc = CopyKnownDiskFiles(source, target, NULL);
    if(rc != 0 ) {
        LogPrintf("Copy of know files failed. (OS2KRNL, etc...)\r\n");
    }
    /* now clear any read only attributes  */
    snprintf(szDir, sizeof(szDir), "%c:\\OS2\\INSTALL", d);
//    ClearReadOnlyDir(szDir);

    snprintf(szDir, sizeof(szDir), "%c:\\OS2", d);
//    ClearReadOnlyDir(szDir);


    return 0;
}

int doInstall() {

    USHORT rc = 0;

    clrscr();
/*    VioWrtCharStrAtt(blnkln, sizeof(blnkln), 8, 14, &bAttr, hvio); */
/*    VioWrtCharStrAtt("Entering doInstall", 20, 8, 14, &bAttr, hvio); */
//    getkeyin();
    rc = cpyUnpack();
    printFileCopy();
    rc = cpyFiles();
    /* now set up video in install.rc */
    AppendVideoRc();
    return 0;
}

/*
* check dualboot status and return it
*/
void chkDualBoot(void){
    LogPrintf("Dual boot is not supported at this time.\n");
}

void copyCfg() {   // I do not remember why this function exists

//    int i;
//    insdrv = &drive; should not need this since insdrv was init'ed earlier
    pcfgsys = &cfgsys;
    strcpy(pcfgsys, source);
    strcat(pcfgsys, "\\DISK_9\\CONFIG.SYS ");
    strcat(pcfgsys, insdrv);
    // use this loop to back up a char
    /*    for (i=0; i<strlen(cfgsys); i++) {
     *       if (cfgsys[i]=='\0') {
     *           i--;
     *           cfgsys[i]='\0';
     *           break;
}

} */
    strcat(pcfgsys, ":\\CONFIG.SYS");
    printf("copyCFG is: %s\n", pcfgsys);
    getkeyin();
}

int makeDirs() {

    int i;
    USHORT rc1;

    // set up for the dosmkdir call
    clrscr();
//    VioWrtCharStrAtt(blnkln, sizeof(blnkln), 8, 14, &bAttr, hvio);
//    VioWrtCharStrAtt("Entering makeDirs()", 19, 8, 14, &bAttr, hvio);
//    getkeyin();

/* DosMkDir does not use anything except the first parm, second must be 0L */
//    pEABuf = NULL;  /* Indicate no EAs are to be defined for the directory  */
    DosMkDir(DIRROOT, 0L);
    for (i=0; i<25; i++) {

        strcpy(achNewDirName, DIRARR[i]);
        rc1 = DosMkDir(achNewDirName, 0L);   /* Create the new directory */
        LogPrintf("Making directory %s\n", achNewDirName);
        if (rc1==5) {
            /* put the logging in here anyway */
            continue;
        }
    }
    clrscr();
//    VioWrtCharStrAtt(blnkln, sizeof(blnkln), 8, 14, &bAttr, hvio);
//    VioWrtCharStrAtt("finished making directories", 27, 8, 14, &bAttr, hvio);

    //    printf("done making directories."); // debug stuff
//    getkeyin();  // debug stuff
    clrscr();
    return 0;
}

int main(int argc, char *argv[]) {

//    Volume_Information_Record16 v;
    CARDINAL32 lvmErr = 0;
    char far *p;
    SEL sel;
    USHORT i, rc;
    bAttr  = MKATRB(WM_BLUE,WM_WHITE );
    bCell[0] = 0x20;
    bCell[1] = WM_BACKGROUND;

    // system("cls");
    // for (i = 0; i < argc; i++) {
    //     printf("argv[%d] = %s\n", i, argv[i]);
    // }
    // getkeyin();


    rc = findsrc(argc, argv);
    if (rc==2){
        printscrn(7); /* source not found screen, fix this to print install path not found */
    }

    LogInit(4096);
    /*   LogPrintf("Initializing SYSINST2...\r\n"); */

    /* may and prob will not need mksrcvol,we will see */
    mkSrcVol();

    /* start the entries in installer log*/
    LogPrintf("                   INSTALL.LOG\r\n\r\n");
    LogPrintf("%s\n", pszVersion);

    RC = init(argc, argv);   /* Pass 'argv', not '*argv[]' */
    if (RC != 0) {
     /* insert proper error handling here */
//     printf("init() failed with code %d\n", RC);
     LogPrintf("init() failed with code %d\n", RC);
     getkeyin();
    }

    /* so save it for later */
/*    getkeyin(); */

    hrdwrChk();  /* test for and log hardware */
    LogPrintf("Returned from hardware check.\r\n");

    installtype(argv[1]);  /* set Full or Half pack install and log it */

    ListVolumes();
    if(target == 0){
           /* forgot what I was going to put here */
    }

    // add a check of volume size here for the too small screen
    //    if ( volsize<235000) {  // 235000 sectors is about 120mb

    if (!instfound) {
        /******************************************************************
         * change this to chk for installable vol
         **********************************************/
        do {
            printscrn(23);     /* TooSmall or no installable volume   */
            printscrn(5);     /* Modify Volume Warning screen */
            doLvm();
            // do log entry here maybe?
            ListVolumes();
        } while ( !instfound ); /* drive is our target drive */
    }

    LogPrintf("Greater than 120MB primary partition exists.\r\n");

//    target = drive; // target already == drive

    do {
        clrscr();
//        getInsVol();  // should not need this any more
//        clrscr();
        printInsVolSel();     /* printInsVolSel1(); */    /* why InsVolSel1 ? */
        drvavail();            /* checks if drive ==0 or prints letter if not */
        kbdkeyinfo.chChar=0;
        kbdkeyinfo.chScan=0;
        getkeyin();
        if (kbdkeyinfo.chChar==0x32) {  // 2
            printscrn(5);
            doLvm();  //system("LVM");
            ListVolumes();
        }
        if (kbdkeyinfo.chScan==0x3B) {  // F1
            printscrn(20);              // dohelp();
        }
        if (kbdkeyinfo.chScan==0x3D) {  /* F3 so run CMD.EXE */
            system("cls");
            runcmd();
        }
        if (kbdkeyinfo.chChar==0x1B) {  // hmm, not working
            break;  // maybe?
//            continue;                   // should be just like "enter"
        }
    } while ( kbdkeyinfo.chScan !=0x02 );

    rc = doFormat();
    if (rc) {
        printscrn(15);  // fatal error
    }

    rc = makeDirs();
    if (rc != 0 && rc != 5) {
        printf("\nDosCreateDir error: return code = %u\n", rc);
    }
    logstring[0] = drive;
/*    printf("drive='%c' (0x%02X), logstring=[%s]\n",
           drive ? drive : '?', (unsigned char)drive, logstring); */
//    getkeyin();
//    if (LogSwitchToDisk("C:\\os2\\myinst2.log")){
    if (LogSwitchToDisk(logstring)){
            LogPrintf("Switched logging to hard disk.\r\n");
    }else {
        printf("LogSwitchToDisk FAILED!\n");
        getkeyin();
    }

    chkDualBoot();

    rc = doInstall();
    if (rc){
        system("cls");
        printf("doInstall() error. rc=%d\n\nPress any key.\n", rc);
        getkeyin();
        clrscr();
    }

    if (Lvm16_Load()) {
        if (!Lvm16_MakeStartable(target, &lvmErr)) {
            LogPrintf("Lvm16_MakeStartable failed: err=%lu\r\n", lvmErr);
        } else {
            LogPrintf("Volume %c: set Startable and committed.\r\n", target);
        }
        Lvm16_Unload();
    }

    curoff();
    clrscr();

    VioWrtCharStrAtt("Writing config.sys file.", 23, 10, 10, &bAttr, hvio);

    rc = GenerateConfigSys();
    if(rc){
        LogPrintf("Writing of config.sys failed with rc=%d\n", rc);
        VioWrtCharStrAtt("Writing of config.sys file failed.", 26, 10, 10, &bAttr, hvio);
    }

    if(!rc){
        VioWrtCharStrAtt("Writing of config.sys successful.", 33, 10, 10, &bAttr, hvio);
    }

    RunMakeIni();

    /* the following is only temp to test
 * Logging to disk need to wait until after boot vol and format and dir create completes
 */
/*    if (LogSwitchToDisk("C:\\os2\\myinst2.log")){
        LogPrintf("Switched logging to hard disk.\r\n");
    }  */
    /* LogClose();*/
/*    curoff();
    clrscr(); */


/*
 *  get the current configuration and cursor type
 */

//    getkeyin();

    VioWrtCharStrAtt("sysinst2 successful. press any key.", 35, 12, 10, &bAttr, hvio);
//    printscrn(2);     /* loading system files */
//    DosSleep(2000);   /* a short pause        */
//    printscrn(3);     /* PreIns               */



    /* CONINST allocates the segment before it starts SYSINST2, so attach. */
    RC = DosGetShrSeg(SEG_NAME, &sel);
    if (RC != 0) {
        /* printf("oemprog: DosGetShrSeg(%s) failed, rc=%u\n", SEG_NAME, rc); */
        /* insert proper error handler here*/
        return 1;
    }

    target = (char)toupper((unsigned char)target);

    p = (char far *)MAKEP(sel, 0);
    p[0] = target;
    p[1] = ':';
    for (i = 0; i < NAME_MAX && volname[i] != '\0'; i++)
        p[2 + i] = volname[i];
    p[2 + i] = '\0';

//    printf("\nTarget=%c\nbstat=%2x\nDrive=%c\n", target, bstat, drive);
    getkeyin();
    DosFreeSeg(sel);
    LogClose();
    return 0;
}
/* use the following to get installable volume. should simplify things. */
/*
 V *olume_Information_Record16 v;
 CARDINAL32 err = 0;

 Lvm16_OpenEngine(0, &err);
 if (!err) {
     Lvm16_GetInstallableVolume(&v, &err);
     if (!err) { */
/* v.Volume_Name, v.Drive_Letter_Preference, v.Current_Drive_Letter */
/*         }
 *       Lvm16_CloseEngine();
}
*/
