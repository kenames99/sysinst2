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

















