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

#ifndef SYSINST2_H
#define SYSINST2_H

#ifndef OS2_INCLUDED
#define INCL_DOSPROCESS
#define INCL_DOSFILEMGR
#define INCL_DOSDEVICES
#define INCL_DOSMEMMGR
#define INCL_DOSMISC
#define INCL_DOSSIGNALS
#define INCL_DOSQUEUES
#define INCL_VIO
#define INCL_KBD
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <process.h>  /* For spawnlp */
#include <os2.h>
#endif

/* #include <lvm_intr.h> */
#include"lvm16.h"

#include "dirs.h"
#include "files00.h"
#include "disks.h"
#include "text00.h"
#include "version.h"
#include "format.h"

/* Common OS/2 key definitions matching SYSINST2.EXE */
#define KEY_ENTER       0x0D
#define KEY_ESC         0x1B
#define KEY_BACKSPACE   0x08
#define KEY_TAB         0x09

/* Extended scan codes (when chChar == 0x00 or 0xE0) */
#define SCAN_F1         0x3B
#define SCAN_F3         0x3D
#define SCAN_F10        0x44
#define SCAN_UP         0x48
#define SCAN_DOWN       0x50
#define SCAN_LEFT       0x4B
#define SCAN_RIGHT      0x4D
#define SCAN_PGUP       0x49
#define SCAN_PGDN       0x51

/* Screen attribute helpers (High nibble = background, Low nibble = foreground) */
#define ATTR_NORMAL    0x07   /* Light gray on black */
#define ATTR_HEADER    0x1F   /* Bright white on blue */
#define ATTR_STATUS    0x70   /* Black on light gray */

#define SEG_NAME   "\\SHAREMEM\\OEMPROG.DAT"
#define SEG_SIZE   30
#define NAME_MAX   20

#ifndef MAKEP
#define MAKEP(sel, off) ((void far *)(((unsigned long)(sel) << 16) | (unsigned)(off)))
#endif

#define BOX_ROW 6
#define BOX_COL 11

#define TOP_ROW          0   //Window Frame
#define LEFT_COL         0
#define BOT_ROW         25
#define RGT_COL         80

#define WM_BACKGROUND     (WM_BLUE << 4 ) + WM_WHITE
#define MKATRB(a,b )     ((BYTE) (a << 4 ) + b )

#define WM_BLACK      0x00
#define WM_BLUE       0x01
#define WM_GREEN      0x02
#define WM_CYAN       0x03
#define WM_RED        0x04
#define WM_MAGENTA    0x05
#define WM_BROWN      0x06
#define WM_PALEGRAY   0x07
#define WM_DKGREY     0x08
#define WM_LBLUE      0x09
#define WM_LGREEN     0x0A
#define WM_LCYAN      0x0B
#define WM_LRED       0x0C
#define WM_LMAGENTA   0x0D
#define WM_YELLOW     0x0E
#define WM_WHITE      0x0F
#define WM_MAX_COLOR  0X0F
#define TOP_ROW          0   //Window Frame
#define LEFT_COL         0
#define BOT_ROW         25
#define RGT_COL         80

#define F1 0x3B              //Function keys
#define HEIGHT_BOX 9
#define HEIGHT_SMALLBOX 5
#define HEIGHT_CDSCREEN 23
#define HEIGHT_WELCOME 23
#define HEIGHT_INS_VOL_SEL 25
#define HEIGHT_LOADSYS 9
#define HEIGHT_PREINS 25
#define HEIGHT_TOOSMALL 25
#define HEIGHT_MODVOLWARN 25
#define HEIGHT_INSVOLSEL1 25
#define HEIGHT_FATALSCREEN 10
#define HEIGHT_SOURENOTFOUND 10
#define HEIGHT_FATALERRORSCREEN 10
#define HEIGHT_DOHELP 25
#define HEIGHT_DOFORMAT 25
#define HEIGHT_DOFMTLORQ 25
#define HEIGHT_SELECTFS 25
#define HEIGHT_FMTHELP 25
#define HEIGHT_LORQHELP 25
#define HEIGHT_FSTYPEHELP 25
#define HEIGHT_NOINSTVOL 25
#define HEIGHT_FILECOPY 25
#define HEIGHT_FORMATPROGRESS 25

void trapCtlC();
void errHndlr(const char *pszText);
void installtype(void);
int setTarget(void);
void printwelcome(void);
void printloadsys(void);
void printpreins(void);
void printtoosmall(void);
void printModVolWarn(void);
void printInsVolSel1(void);
void printFatalScreen(void);
void printFatalErrorScreen(void);
void printFileCopy(void);
void printFormatProgress(void);
void ScreenInit(void);
void ScreenWriteAt(USHORT usRow, USHORT usCol, const char *pszText, BYTE bAttr);
void getkeyin();
void runcmd(void);
void keyF3Rtn(void);
void ListVolumes(void);
void chkDualBoot(void);
void copyCfg();
void clrscr(void);

USHORT WaitForKey(void);
USHORT init(int argc, char *argv[]);
USHORT RunMakeIni(void);
USHORT AppendVideoRc(void);
USHORT CopyPackedVideoBundles();

unsigned short CopyKnownDiskFiles(const char far *pszSource,
                                  char cTarget, char far *pszFailed);
int GenerateConfigSys(void);
int GetPackType(PSZ pszSyslevelPath, PUSHORT pusRc);
int GetPackTypeFromSource(PSZ pszSrc, PSZ pszFound, PUSHORT pusRc);
int findsrc(int argc, char *argv[]);
int makeDirs(void);
int cpyUnpack(void);
int copyFiles(void);
int cpyFiles(void);
int cpydsk02(void);
/* Wrapper API Prototypes for 16-bit SYSINST2 */
BOOL Lvm16_Load(void);
void Lvm16_Unload(void);

void Lvm16_OpenEngine(BOOLEAN16 bIgnoreCHS, CARDINAL32 far *pulError);
void Lvm16_CloseEngine(void);
void Lvm16_FreeMemory(ADDRESS16 pObject);

void Lvm16_GetVolumeControlData(Volume_Control_Array16 far *pArray,
                                CARDINAL32 far *pulError);

void Lvm16_GetVolumeInfo(CARDINAL32 ulVolHandle,
                         Volume_Information_Record16 far *pVolInfo,
                         CARDINAL32 far *pulError);


BOOL instfound = FALSE;
BOOL LogInit(USHORT usInitialSize);
BOOL LogSwitchToDisk(const char *pszFilePath);
BOOL LogPrintf(const char *pszFmt, ...);
BOOL volumetype = FALSE;
BOOL cpyFrmFloppy;
BOOL logexist = FALSE;

void LogClose(void);
void exit(int error);

char target = 0;
char volname[] = "MerlinCP";
char tmp1[] = "                                                              "; /* 62 chars */
char tmp2[] = "                                                              ";
char blnkln[] = "                                                ";
char blnkFC[] = "                                                ";
char errtxt;
char *perrtxt;
char drive = 0;
char zero = 0;
char drv1[]="C ";
char *insdrv=0;
// int zero = 0;
char srcdrv, bksrcdrv;  /* for copyfromfloppy */
char *stats = "          ";
char stats1[] = "           ";
char *blank = "          ";
char *pszInstall ="";
char hpfs[] = "HPFS "; /* type 1 */
char fat[] = "FAT ";   /* type 2 */
char jfs[] = "JFS ";   /* type 3 */
char fmt[80];
char fmt1[48];
char *pFmt;     /* pointer to fmt, initialized in doFormat() */
char fstext[]="    ";
char fmttxt[]="FORMAT";
char fmttxt1[]=".COM ";
char fstxt[]="/FS:";
char fmtblank[64] = "";
char drvpmpt[] = "X:\\";
char source[255];
char srcvol[255];
char *cmd[255];
char cmd1[255];
char *pcmd1;
char dupstr;
char *pszCfgSys = "C:\\CONFIG.SYS";
char *pszAutoEX = "C:\\AUTOEXEC.BAT";
char *pdupstr;
char *pszTestText = "test text";
char *pszLineCount = "0";
char *pszLineCount1 = "24";
char cfgsys[100];
char *pcfgsys;
char logfile[];
char *plogfile;
char curdsk[5];
char *logstring = "C:\\OS2\\INSTALL\\MyInstal.log";
char path[96];

UCHAR   achNewDirName[256];
USHORT usVioAdapter = 3;        /* Default: VGA */
USHORT usVioDisplay = 4;        /* Default: VGA color */
ULONG  ulVioMemory  = 262144L;  /* Default: 256 KB */

/*APIRET rc,rc1;*/
CARDINAL32 Error_Code = 99999;
Volume_Control_Array16    vca;
Volume_Information_Record16   vir, vir1;

unsigned long int  volsize = 0;

unsigned long MaxCyl,MaxHead,MaxSect,MaxDrive;
ULONG   ulDriveNum   = 0;      /* Drive number (A=1, B=2, C=3, ...)    */
ULONG   ulDriveMap   = 0;      /* Mapping of valid drives              */


int i = 0, j = 0, LVM_error = 0, fstype = 0, LorQ = 0, bstat = 0;
int k=446;
/*a couple vars for counting files */
int  nFiles = 0;
// char fileCount[2] = "0";
char fileCount[16];

char *dskArray[] = {
    "dsk0","dsk1","dsk2",
    "dsk3","dsk4","dsk5",
    "dsk6","dsk7","dsk8","dsk9"
};

extern char szSourcePath[CCHMAXPATH];

int dsk0=4, dsk1=47, dsk2=33, dsk3=15, dsk4=3;
int dsk5=4, dsk6=1, dsk7=2, dsk8=1, dsk9=1;

int dskCount[] = {4,47,33,15,3,4,1,2,1,1};

/* int GetPackType(PUSHORT pusRc); */
int printscrn(int);

PEAOP pEABuf = NULL;
VIOCURSORINFO viociCursor;
VIOCURSORINFO viociTemp;
VIOMODEINFO   VioModeInfo;
HVIO  hvio = 0 ;
BOOL fError = FALSE;
char c;
int numbr;
KBDKEYINFO    kbdkeyinfo;
BYTE  bAttr  = MKATRB(WM_BLUE,WM_WHITE );
USHORT usAttrib = VP_WAIT | VP_OPAQUE;
USHORT  usRow,usIndex;
USHORT  usStatus = MOUSE_DISABLED;
BYTE bCell[2];
PVOID pvSaveWindBuf;
KBDKEYINFO kbdkeyinfo;

#endif
