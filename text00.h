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

char txt000[] = "Installing OS/2 Warp 4.5 CP2 with updates.";
char txt001[] = "Response file interface is not being used.";
char txt002[] = "Non-ABIOS machine";
char txt004[] = "Disk type: ";
char txt005[] = "Fullpack Installation";
char txt006[] = "Halfpack Installation";
char txt007[] = "LVM.EXE";
char txt008[] = "CHKINST.EXE";
char txt009[] = "Formatting fixed disk";
char txt010[] = "";
char txt011[] = "";
char txt012[] = "";


char xfer[]="Tranferring boot files...     ";




char txt014[] = "";

char txtcpy[] = "Copy Error";
char txtcpye[] = "An error occurred when System Installation tried to copy a file.";

char txtdel[] = "Delete Error";
char txtdele[] = "An error occurred when System Installation tried to delete a file.";

char txtcfg[] = "Device Configuration Error";
char txtcfge[] = "An error occurred when System Installation tried to determine your system configuration.";

char txtclo[] = "Close Error";
char txtcloe[] = "An error occurred when System Installation tried to close a file.";

char txtmkd[] = "Make Directory Error";
char txtmkde[] = "An error occurred when System Installation tried to create a directory.";

char txtren[] = "Rename Error";
char txtrene[] = "An error occurred when System Installation tried to rename a file.";

char txtopn[] = "Open File Error";
char txtepne[] = "An error occurred when System Installation tried to open a file.";

char txtrea[] = "Read Error";
char txtreae[] = "An error occurred when System Installation tried to read a file.";

char txtwrt[] = "Write Error";
char txtwrte[] = "An error occurred when System Installation tried to write a file.";

char txtfmt[] = "Format Error";
char txtfmte[] = "An error has been detected. The target drive is not formatted and the formatpartition option was not selected.";

char txtvid[] = "Video Error";
char txtvide[] = "System Installation detected a video system error.  Check your video adapter and display.";

char txtins[] = "System Install Internal Error";
char txtinse[] = "System Installation detected an internal error.";

char txtsys[] = "SYS Error";
char txtsyse[] = "An error occurred when System Installation tried to transfer system files to your fixed disk.  Your fixed disk may be corrupted.";

char txtunp[] = "Unpack File Not Found";
char txtunpe[] = "No files matched the passed file specification.";

char txtunp1[] = "Unpack Partial Copy";
char txtunp1e[] = "Only some files were copied.  You may be out of disk space.";

char txtunp2[] = "Unpack Ctrl+Break Error";
char txtunp2e[] = "A Ctrl+Break was detected by Unpack.  The program was terminated.";

char txtunp3[] = "Unpack Critical Error";
char txtunp3e[] = "A Critical Error occurred during a file decompression or copy.";

char txtpgm[] = "Program Error";
char txtpgme[] = "An error occurred while trying to run a program.";

char txtsfa[] = "Get/Set file Attributes Error";
char txtsfae[] = "An error occurred while trying to get or set the attributes of a file.";

char txtmae[] = "Memory Allocation Error";
char txtmaee[] = "An error occurred when System Installation tried to allocate a segment of memory.";

char txtswp[] = "Swapping Error";
char txtswp1[] = "An error occurred when System Installation tried to";
char txtswp2[] = " initiate swapping.  There may not be enough space on";
char txtswp3[] = " your hard drive, it may be corrupted, or it may contain";
char txtswp4[] = " unsupported disk compression software.";

char txtswpdsk[] = "into drive %1, then press Enter.";
char txtcpycpl[] = "%1 copy is complete";
char txtformfd[] = "Formatting fixed disk";
char txtinscpl[] = "Installation is complete";
char txtmodel [] = "Model[] = %1";
char txtrenfls[] = "Renaming files %1";
char txtcpyfil[] = "%1 is being copied to your fixed disk";
char txtsysfls[] = "System files are being copied to your fixed disk";
char txtsyscpl[] = "System file transfer is complete";
char txtcpyfls[] = "Copying files %1";
char txtreinsr[] = "Reinsert the Installation Diskette";
char txtfmtcpl[] = "Format of fixed disk is complete";
char txtreinsr1[] = "Reinsert OS/2 Warp Diskette 1";
char txtmakdir[] = "Making directory %1";
char txtdelfil[] = "Deleting file %1";
char txtlakfls[] = "The Hardware Systems Programs Diskette does not have all the necessary files";
char txtinsfil[] = "Installing %1";
char txtinsdsk[] = "Insert Diskette";
char txtremdsk[] = "Remove the diskette from drive %1.";
char txtsubmdl[] = "Submodel[] = %1";
char txtno_DB [] = "No Dual Boot is installed.";
char txtDB_ins[] = "Dual Boot installed";
char *pCopy[] = {"copy "};
