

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

#ifndef KFILES_H
#define KFILES_H

/* Copy the boot/kernel files that SYSINST2 copies from <source>\DISK_0 and DISK_1
 * to the target drive (boot files in the root, others in
 * \OS2, \OS2\BOOT and \OS2\INSTALL\BOOTDISK; the directories are created).
 *
 *   pszSource   install source, e.g. "X:\\OS2IMAGE" (trailing '\\' optional)
 *   cTarget     target drive letter, e.g. 'E'
 *   pszFailed   optional (may be NULL): receives the name of the file that
 *               failed, buffer should hold at least 80 bytes
 *
 * Returns 0 on success, otherwise the OS/2 error code of the first failure
 * (the loop stops at the first failure). */
unsigned short CopyKnownDiskFiles(const char far *pszSource,
                                  char cTarget,
                                  char far *pszFailed);

#endif
