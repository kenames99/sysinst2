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


// UNPACK2.EXE X:\\OS2IMAGE\\Disk_3\\BLISTLAY.OUT C:\\OS2\\INSTALL
// UNPACK2.EXE X:\\OS2IMAGE\\Disk_3\\BUNDLE C: /c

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
                     "C: /c" };
