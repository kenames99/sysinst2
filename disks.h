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

/*
*  all the disk directories
*/

char *DSKARR[] = { "Disk_0\\", "Disk_1\\", "Disk_2\\",
                   "Disk_3\\", "Disk_4\\", "Disk_5\\",
                   "Disk_6\\", "Disk_7\\", "Disk_8\\",
                   "Disk_9\\", "Disk_10\\", "Disk_11\\",
                   "Disk_12\\", "Disk_13\\", "Disk_14\\",
                   "Disk_15\\", "Disk_16\\", "Disk_17\\",
                   "Disk_18\\", "Disk_19\\", "Disk_20\\",
                   "Disk_21\\", "Disk_22\\", "Disk_23\\",
                   "Disk_24\\", "Disk_25\\", "Disk_26\\",
                   "Disk_27\\", "Disk_28\\", "Disk_29\\",
                   "Disk_30\\", "Disk_31\\", "Disk_32\\",
                   "Disk_33\\", "Disk_34\\", "Disk_35\\",
                   "Disk_36\\", "Disk_37\\", "Disk_38\\",
                   "Disk_39\\", "Disk_40\\", "Disk_41\\",
                   "Disk_42\\", "Disk_43\\", "Disk_44\\",
                   "Disk_45\\"
}

/*
*  and all the other disk/file info
*/

// #include "disk0.h";
// #include "disk1.h";
// #include "disk2.h";
// #include "disk3.h";
// #include "disk4.h";
// #include "disk5.h";
// #include "disk6.h";
// #include "disk7.h";
// #include "disk8.h";
// #include "disk9.h";

/*
*  files and dirs for disk_0
*/
;
char *dsk0FilesArr[] = {
    "\\Disk_0\\TEDIT.HLP",
    "\\Disk_0\\TEDIT.EXE",
    "\\Disk_0\\SYSINSTX.COM",
    "\\Disk_0\\BUNDLE"
};

char *dsk0DirArr[] = {
    "C:\\OS2",
    "C:\\OS2",
    "C:\\OS2\\INSTALL\\BOOTDISK",
    "C: /c"
};

/*
*  files and dirs for disk_1
*/
char *dsk1FilesArr[] = {
    "\\Disk_1\\IBMINT13.I13",
    "\\Disk_1\\OS2DASD.DMD",
    "\\Disk_1\\OS2LVM.DMD",
    "\\Disk_1\\IBMKBD.SYS",
    "\\Disk_1\\KBDBASE.SYS",
    "\\Disk_1\\RESERVE.SYS",
    "\\Disk_1\\IBM1FLPY.ADD",
    "\\Disk_1\\IBMATAPI.FLT",
    "\\Disk_1\\RESOURCE.SYS",
    "\\Disk_1\\AIC7770.ADD",
    "\\Disk_1\\AIC7870.ADD",
    "\\Disk_1\\AIC78U2.ADD",
    "\\Disk_1\\AICU160.ADD",
    "\\Disk_1\\SYM_HI.ADD",
    "\\Disk_1\\SYM8XX.ADD",
    "\\Disk_1\\DELIVERY.SYS",
    "\\Disk_1\\DPT20XX.ADD",
    "\\Disk_1\\IPSRAID.ADD",
    "\\Disk_1\\IBMIDECD.FLT",
    "\\Disk_1\\QL10OS2.ADD",
    "\\Disk_1\\CLOCK02.SYS",
    "\\Disk_1\\IBM2FLPY.ADD",
    "\\Disk_1\\IBM2SCSI.ADD",
    "\\Disk_1\\SCREEN01.SYS",
    "\\Disk_1\\SCREEN02.SYS",
    "\\Disk_1\\PNP.SYS",
    "\\Disk_1\\XDFLOPPY.FLT",
    "\\Disk_1\\SNOOP.LST",
    "\\Disk_1\\AHA6360.SNP",
    "\\Disk_1\\AIC7770.SNP",
    "\\Disk_1\\AIC7870.SNP",
    "\\Disk_1\\DPT20XX.SNP",
    "\\Disk_1\\IBMKBD.SNP",
    "\\Disk_1\\IBM1FLPY.SNP",
    "\\Disk_1\\IBM1S506.SNP",
    "\\Disk_1\\IPSRAID.SNP",
    "\\Disk_1\\ISAPNP.SNP",
    "\\Disk_1\\MOUSE.SNP",
    "\\Disk_1\\NETDET1.SNP",
    "\\Disk_1\\NETDET2.SNP",
    "\\Disk_1\\PARALLEL.SNP",
    "\\Disk_1\\PCMCIA.SNP",
    "\\Disk_1\\PCIBUS.SNP",
    "\\Disk_1\\QL10OS2.SNP",
    "\\Disk_1\\RESRV.SNP",
    "\\Disk_1\\SERIAL.SNP",
    "\\Disk_1\\BUNDLE"
};

char *dsk1DirArr[] = {
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C: /c"
};

/*
*  files and dirs for disk_2
*/
  char *dsk2FilesArr[] = {
    "\\Disk_2\\ANSICALL.DLL",
    "\\Disk_2\\BKSCALLS.DLL",
    "\\Disk_2\\BMSCALLS.DLL",
    "\\Disk_2\\BVHINIT.DLL",
    "\\Disk_2\\BVSCALLS.DLL",
    "\\Disk_2\\CDFS.IFS",
    "\\Disk_2\\CDFS.IFS",
    "\\Disk_2\\CDFS.IFS",
    "\\Disk_2\\CMD.EXE",
    "\\Disk_2\\COUNTRY.SYS",
    "\\Disk_2\\DOS.SYS",
    "\\Disk_2\\DOSCALL1.DLL",
    "\\Disk_2\\HARDERR.EXE",
    "\\Disk_2\\HPFS.IFS",
    "\\Disk_2\\JFS.IFS",
    "\\Disk_2\\KBDCALLS.DLL",
    "\\Disk_2\\MOUCALLS.DLL",
    "\\Disk_2\\MOUSE.SYS",
    "\\Disk_2\\MSG.DLL",
    "\\Disk_2\\NAMPIPES.DLL",
    "\\Disk_2\\NLS.DLL",
    "\\Disk_2\\NPXEMLTR.DLL",
    "\\Disk_2\\OS2CHAR.DLL",
    "\\Disk_2\\OS2CDROM.DMD",
    "\\Disk_2\\POINTDD.SYS",
    "\\Disk_2\\QUECALLS.DLL",
    "\\Disk_2\\SESMGR.DLL",
    "\\Disk_2\\SYSLEVEL.OS2",
    "\\Disk_2\\TESTCFG.SYS",
    "\\Disk_2\\VIOCALLS.DLL",
    "\\Disk_2\\RMVIEW.EXE",
    "\\Disk_2\\RMINFO.DLL",
    "\\Disk_2\\BUNDLE"
};

char *dsk2DirArr[] = {
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\INSTALL",
    "C:\\OS2\\",
    "C:\\OS2\\SYSTEM",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\DLL",
    "C:\\OS2\\SYSTEM",
    "C:\\OS2\\INSTALL",
    "C:\\OS2\\INSTALL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\DLL",
    "C:\\OS2\\DLL",
    "C:\\OS2\\INSTALL",
    "C:\\OS2\\BOOT",
    "C:\\OS2\\DLL",
    "C:\\OS2",
    "C:\\OS2\\DLL",
    "C: /c"
};

/*
*  files and dirs for disk_3
*/
char *dsk3FilesArr[] = {
                       "\\Disk_3\\CHKDSK.COM",
                       "\\Disk_3\\CHKDSK.SYS",
                       "\\Disk_3\\CHKDSK32.DLL",
                       "\\Disk_3\\CHKINST.EXE",
                       "\\Disk_3\\FORMAT.COM",
                       "\\Disk_3\\UHPFS.DLL",
                       "\\Disk_3\\UHPFS.DLL",
                       "\\Disk_3\\UJFS.DLL",
                       "\\Disk_3\\UJFS.DLL",
                       "\\Disk_3\\JFS.MSG",
                       "\\Disk_3\\JFS.MSG",
                       "\\Disk_3\\LIBUNI.DLL",
                       "\\Disk_3\\UCONV.DLL",
                       "\\Disk_3\\BLISTLAY.OUT",
                       "\\Disk_3\\BUNDLE" };

char *dsk3DirArr[] = {
                     "C:\\OS2",
                     "C:\\OS2\\BOOT",
                     "C:\\OS2\\DLL",
                     "C:\\OS2\\INSTALL",
                     "C:\\OS2",
                     "C:\\OS2\\DLL" ,
                     "C:\\OS2\\INSTALL",
                     "C:\\OS2\\DLL",
                     "C:\\OS2\\INSTALL",
                     "C:\\OS2",
                     "C:\\OS2\\INSTALL",
                     "C:\\OS2\\DLL",
                     "C:\\OS2\\DLL",
                     "C:\\OS2\\INSTALL",
                     "C: /c"
};

/*
*  files and dirs for disk_4
*/
 char *dsk4FilesArr[] = {
    "\\Disk_4\\DOS",
    "\\Disk_4\\REXX",
    "\\Disk_4\\BUNDLE",
};

char *dsk4DirArr[] = {
    "C: /c",
    "C: /c",
    "C: /c"
};

/*
*  files and dirs for disk_5
*/
 char *dsk5FilesArr[] = {
    "\\Disk_5\\PRESCHEK",
    "\\Disk_5\\VGA",
    "\\Disk_5\\USB",
    "\\Disk_5\\BUNDLE",
};

char *dsk5DirArr[] = {
    "C: /c",
    "C: /c",
    "C: /c",
    "C: /c",
};

/*
*  files and dirs for disk_6
*/
char *dsk6FilesArr[] = {
    "\\Disk_6\\BUNDLE"
};

char *dsk6DirArr[] = {
    "C: /c"
};

/*
*  files and dirs for disk_7
*/
  char *dsk7FilesArr[] = {
    "\\Disk_7\\SCSIADDS",
    "\\Disk_7\\BUNDLE"
};

char *dsk7DirArr[] = {
    "C: /c",
    "C: /c"
};

/*
*  files and dirs for disk_8
*/
  char *dsk8FilesArr[] = {
    "\\Disk_8\\BUNDLE"
};

char *dsk8DirArr[] = {
    "C: /c"
};

/*
*  files and dirs for disk_9
*/
char *dsk9FilesArr[] = {
    "\\Disk_9\\BUNDLE"
};

char *dsk9DirArr[] = {
    "C: /c"
};

