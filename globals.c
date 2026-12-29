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
char szSourcePath[CCHMAXPATH] = {0};
char   chBootDrive = 0; /* Global to store detected boot drive letter */

UCHAR   achNewDirName[256];

USHORT RC;      /* rc for top level code, calls from main() - added semicolon & C89 comment */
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
