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
#include <string.h>

#ifndef FERR_DISABLEHARDERR
#define FERR_DISABLEHARDERR 0
#endif
#ifndef FERR_ENABLEHARDERR
#define FERR_ENABLEHARDERR  1
#endif

#define SL_OFS_RECORD   0x21      /* dword in header: offset of record     */
#define SL_HDR_SIZE     0x25
#define SL_OFS_PACKBYTE 0x71      /* byte offset inside the record         */

BOOL LogPrintf(const char *pszFmt, ...);

/* Returns: 0 = Fullpack, 1 = Halfpack, -1 = error (rc in *pusRc if given) */
int GetPackType(PSZ pszSyslevelPath, PUSHORT pusRc)
{
    HFILE   hf;
    USHORT  action, rc, got;
    ULONG   newPos;
    BYTE    hdr[SL_HDR_SIZE];
    BYTE    b;
    ULONG   recOfs;

    rc = DosOpen(pszSyslevelPath, &hf, &action, 0L, 0, FILE_OPEN,
                 OPEN_ACCESS_READONLY | OPEN_SHARE_DENYNONE, 0L);
    if (rc) goto fail;

    rc = DosRead(hf, hdr, SL_HDR_SIZE, &got);
    if (rc || got != SL_HDR_SIZE) { if (!rc) rc = 1; goto closefail; }

    recOfs = *(ULONG *)(hdr + SL_OFS_RECORD);          /* little endian */

    rc = DosChgFilePtr(hf, recOfs + SL_OFS_PACKBYTE, FILE_BEGIN, &newPos);
    if (rc) goto closefail;

    rc = DosRead(hf, &b, 1, &got);
    if (rc || got != 1) { if (!rc) rc = 1; goto closefail; }

    DosClose(hf);
    if (pusRc) *pusRc = 0;
    return (b == 'W' || b == 'w') ? 1 : 0;

closefail:
    DosClose(hf);
fail:
    if (pusRc) *pusRc = rc;
    return -1;
}

int GetPackTypeFromSource(PSZ pszSrc, PSZ pszFound, PUSHORT pusRc)
{
    static const char rel[] = "\\DISK_2\\SYSLEVEL.OS2";
    char   path[96], *last;
    USHORT rc;
    int    t;

    if (!pszSrc || !*pszSrc || strlen(pszSrc) > 50) {
        if (pusRc) *pusRc = 0xFFFF;
        return -1;
    }
    strcpy(path, pszSrc);
    last = path + strlen(path) - 1;
    if (*last == '\\') *last = '\0';          /* drop trailing backslash */
    strcat(path, rel);
    /* next is a debug line */
    LogPrintf("%s\n", path);

    DosError(FERR_DISABLEHARDERR);
    t = GetPackType(path, &rc);
    DosError(FERR_ENABLEHARDERR);

    if (t >= 0 && pszFound) strcpy(pszFound, path);
    if (pusRc) *pusRc = (t >= 0) ? 0 : rc;
    return t;
}
