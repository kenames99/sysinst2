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

