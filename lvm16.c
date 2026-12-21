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

#define INCL_DOSMODULEMGR
#include <os2.h>
#include <string.h>
#include "lvm16.h"

static HMODULE                       s_hmodLvm         = 0;
static PFN_OPEN_LVM_ENGINE16         s_pOpenEngine     = NULL;
static PFN_CLOSE_LVM_ENGINE16        s_pCloseEngine    = NULL;
static PFN_FREE_ENGINE_MEMORY16      s_pFreeMemory     = NULL;
static PFN_COMMIT_CHANGES16          s_pCommit         = NULL;
static PFN_GET_VOLUME_INFORMATION16  s_pGetVolInfo     = NULL;
static PFN_GET_VOLUME_CONTROL_DATA16 s_pGetVolCtrlData = NULL;
static PFN_GET_INSTALLABLE_VOLUME16  s_pGetInstVol     = NULL;
static PFN_SET_INSTALLABLE16         s_pSetInstVol     = NULL;
static PFN_SET_MIN_INSTALL_SIZE16    s_pSetMinInstall  = NULL;
static PFN_GET_VALID_OPTIONS16       s_pGetValidOpts   = NULL;
static PFN_SET_STARTABLE16           s_pSetStartable   = NULL;
static PFN_BOOT_MANAGER_IS_INSTALLED16 s_pBootMgrInstalled = NULL;
static PFN_ADD_TO_BOOT_MANAGER16       s_pAddToBootMgr     = NULL;


/* ------------------------------------------------------------------ */
/* Load / unload                                                       */
/* ------------------------------------------------------------------ */
static BOOL Lvm16_BindExports(void)
{
    DosGetProcAddr(s_hmodLvm, "OPEN_LVM_ENGINE16",         (PPFN)&s_pOpenEngine);
    DosGetProcAddr(s_hmodLvm, "CLOSE_LVM_ENGINE16",        (PPFN)&s_pCloseEngine);
    DosGetProcAddr(s_hmodLvm, "FREE_ENGINE_MEMORY16",      (PPFN)&s_pFreeMemory);
    DosGetProcAddr(s_hmodLvm, "COMMIT_CHANGES16",          (PPFN)&s_pCommit);
    DosGetProcAddr(s_hmodLvm, "GET_VOLUME_INFORMATION16",  (PPFN)&s_pGetVolInfo);
    DosGetProcAddr(s_hmodLvm, "GET_VOLUME_CONTROL_DATA16", (PPFN)&s_pGetVolCtrlData);
    DosGetProcAddr(s_hmodLvm, "GET_INSTALLABLE_VOLUME16",  (PPFN)&s_pGetInstVol);
    DosGetProcAddr(s_hmodLvm, "SET_INSTALLABLE16",         (PPFN)&s_pSetInstVol);
    DosGetProcAddr(s_hmodLvm, "SET_MIN_INSTALL_SIZE16",    (PPFN)&s_pSetMinInstall);
    DosGetProcAddr(s_hmodLvm, "GET_VALID_OPTIONS16",       (PPFN)&s_pGetValidOpts);
    DosGetProcAddr(s_hmodLvm, "SET_STARTABLE16",           (PPFN)&s_pSetStartable);
    DosGetProcAddr(s_hmodLvm, "BOOT_MANAGER_IS_INSTALLED16", (PPFN)&s_pBootMgrInstalled);
    DosGetProcAddr(s_hmodLvm, "ADD_TO_BOOT_MANAGER16",       (PPFN)&s_pAddToBootMgr);

    return (s_pOpenEngine && s_pCloseEngine && s_pFreeMemory && s_pCommit &&
    s_pGetVolInfo && s_pGetVolCtrlData && s_pGetInstVol &&
    s_pSetInstVol && s_pSetStartable && s_pBootMgrInstalled &&
    s_pAddToBootMgr && s_pSetMinInstall && s_pGetValidOpts) ? TRUE : FALSE;

}

BOOL Lvm16_LoadFrom(const char far *pszPath)
{
    char szFailName[64];

    if (s_hmodLvm != 0) {
        return TRUE;
    }
    if (DosLoadModule(szFailName, sizeof(szFailName), (PSZ)pszPath, &s_hmodLvm) != 0) {
        s_hmodLvm = 0;
        return FALSE;
    }
    if (!Lvm16_BindExports()) {
        Lvm16_Unload();
        return FALSE;
    }
    return TRUE;
}

BOOL Lvm16_Load(void)
{
    return Lvm16_LoadFrom("LVM");
}

void Lvm16_Unload(void)
{
    if (s_hmodLvm != 0) {
        DosFreeModule(s_hmodLvm);
    }
    s_hmodLvm         = 0;
    s_pOpenEngine     = NULL;
    s_pCloseEngine    = NULL;
    s_pFreeMemory     = NULL;
    s_pCommit         = NULL;
    s_pGetVolInfo     = NULL;
    s_pGetVolCtrlData = NULL;
    s_pGetInstVol     = NULL;
    s_pSetInstVol     = NULL;
    s_pSetMinInstall  = NULL;
    s_pGetValidOpts   = NULL;
    s_pSetStartable   = NULL;
    s_pBootMgrInstalled = NULL;
    s_pAddToBootMgr     = NULL;
}

/* ------------------------------------------------------------------ */
/* Thin wrappers. Every one that takes pulError reports a missing      */
/* function as LVM16_ERR_NOT_LOADED instead of silently doing nothing. */
/* ------------------------------------------------------------------ */
void Lvm16_OpenEngine(BOOLEAN16 bIgnoreCHS, CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (s_pOpenEngine) s_pOpenEngine(bIgnoreCHS, pulError);
}

void Lvm16_CloseEngine(void)
{
    if (s_pCloseEngine) s_pCloseEngine();
}

void Lvm16_FreeMemory(ADDRESS16 pObject)
{
    if (s_pFreeMemory && pObject != NULL) s_pFreeMemory(pObject);
}

BOOLEAN16 Lvm16_CommitChanges(CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (!s_pCommit) return 0;
    return s_pCommit(pulError);
}

void Lvm16_SetStartable(CARDINAL32 ulVolHandle, CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (s_pSetStartable) s_pSetStartable(ulVolHandle, pulError);
}

void Lvm16_GetVolumeInfo(CARDINAL32 ulVolHandle,
                         Volume_Information_Record16 far *pVolInfo,
                         CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (pVolInfo) _fmemset(pVolInfo, 0, sizeof(*pVolInfo));
    if (s_pGetVolInfo && pVolInfo) s_pGetVolInfo(ulVolHandle, pVolInfo, pulError);
}

void Lvm16_GetVolumeControlData(Volume_Control_Array16 far *pArray,
                                CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (pArray) {
        pArray->Volume_Control_Data = NULL;
        pArray->Count = 0;
    }
    if (s_pGetVolCtrlData && pArray) {
        s_pGetVolCtrlData(&(pArray->Volume_Control_Data), &(pArray->Count), pulError);
    }
}

void Lvm16_GetInstallableVolume(Volume_Information_Record16 far *pVolInfo,
                                CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (pVolInfo) _fmemset(pVolInfo, 0, sizeof(*pVolInfo));
    if (s_pGetInstVol && pVolInfo) s_pGetInstVol(pVolInfo, pulError);
}

void Lvm16_SetInstallable(CARDINAL32 ulVolHandle, CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (s_pSetInstVol) s_pSetInstVol(ulVolHandle, pulError);
}

void Lvm16_SetMinInstallSize(CARDINAL32 ulSectors)
{
    if (s_pSetMinInstall) s_pSetMinInstall(ulSectors);
}

CARDINAL32 Lvm16_GetValidOptions(CARDINAL32 ulHandle, CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (!s_pGetValidOpts) return 0;
    return s_pGetValidOpts(ulHandle, pulError);
}

BOOL Lvm16_BootManagerIsInstalled(BOOLEAN16 far *pbActive, CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (pbActive) *pbActive = 0;
    if (!s_pBootMgrInstalled) return FALSE;
    return s_pBootMgrInstalled(pbActive, pulError) ? TRUE : FALSE;
}

void Lvm16_AddToBootManager(CARDINAL32 ulVolHandle, CARDINAL32 far *pulError)
{
    if (pulError) *pulError = LVM16_ERR_NOT_LOADED;
    if (s_pAddToBootMgr) s_pAddToBootMgr(ulVolHandle, pulError);
}

/* ------------------------------------------------------------------ */
/* High level                                                          */
/* ------------------------------------------------------------------ */

/* Engine must already be open. Same checks as SYSINST2's _lvmquery. */
static BOOL QueryOpen(char far *pcDrive, char far *pszName, CARDINAL32 far *pulError)
{
    Volume_Information_Record16 v;
    CARDINAL32 err = 0;

    Lvm16_GetInstallableVolume(&v, &err);
    *pulError = err;
    if (err != 0) return FALSE;

    /* SYSINST2 pre-sets Drive_Letter_Conflict to 1 and treats anything but
     * 0 afterwards as "no usable answer". Lvm16_GetInstallableVolume zeroes
     * the record, so only a record the DLL really filled can pass. */
    if (v.Partition_Count == 0 || v.Drive_Letter_Conflict != 0) {
        *pulError = LVM16_ERR_VOLUME_NOT_FOUND;
        return FALSE;
    }

    *pcDrive = v.Drive_Letter_Preference;
    _fmemcpy(pszName, v.Volume_Name, VOLUME_NAME_SIZE);
    pszName[VOLUME_NAME_SIZE] = '\0';
    return TRUE;
}

BOOL Lvm16_QueryInstallable(CARDINAL32 ulMinMB,
                            char far *pcDrive, char far *pszName,
                            CARDINAL32 far *pulError)
{
    CARDINAL32 err = 0;
    BOOL ok;

    *pcDrive  = '0';
    pszName[0] = '\0';

    Lvm16_SetMinInstallSize(ulMinMB * LVM16_SECTORS_PER_MB);   /* before opening */
    Lvm16_OpenEngine(0, &err);
    if (err != 0) { *pulError = err; return FALSE; }

    ok = QueryOpen(pcDrive, pszName, pulError);
    Lvm16_CloseEngine();

    if (!ok) { *pcDrive = '0'; pszName[0] = '\0'; }
    return ok;
}

BOOL Lvm16_MakeInstallable(CARDINAL32 ulMinMB, char cTarget,
                           CARDINAL32 far *pulError)
{
    Volume_Control_Array16      arr;
    Volume_Information_Record16 v;
    CARDINAL32                  err = 0, e2, i, hVol = 0;
    BOOL                        ok = FALSE;

    Lvm16_SetMinInstallSize(ulMinMB * LVM16_SECTORS_PER_MB);
    Lvm16_OpenEngine(0, &err);
    if (err != 0) { *pulError = err; return FALSE; }

    Lvm16_GetVolumeControlData(&arr, &err);
    if (err != 0) { *pulError = err; Lvm16_CloseEngine(); return FALSE; }

    for (i = 0; i < arr.Count; i++) {
        e2 = 0;
        Lvm16_GetVolumeInfo(arr.Volume_Control_Data[i].Volume_Handle, &v, &e2);
        if (e2 == 0 && v.Drive_Letter_Preference == cTarget) {
            hVol = arr.Volume_Control_Data[i].Volume_Handle;
            break;
        }
    }
    Lvm16_FreeMemory((ADDRESS16)arr.Volume_Control_Data);

    if (hVol == 0) {
        *pulError = LVM16_ERR_VOLUME_NOT_FOUND;
    } else {
        err = 0;
        Lvm16_SetInstallable(hVol, &err);
        if (err == 0) {
            if (Lvm16_CommitChanges(&err) && err == 0) ok = TRUE;
        }
        *pulError = err;
    }

    Lvm16_CloseEngine();
    return ok;
}

BOOL Lvm16_GetInstallTarget(CARDINAL32 ulMinMB, char cTarget,
                            char far *pcDrive, char far *pszName,
                            CARDINAL32 far *pulError)
{
    if (Lvm16_QueryInstallable(ulMinMB, pcDrive, pszName, pulError))
        return TRUE;

    if (cTarget >= 'A' && cTarget <= 'Z') {
        if (!Lvm16_MakeInstallable(ulMinMB, cTarget, pulError))
            return FALSE;
        return Lvm16_QueryInstallable(ulMinMB, pcDrive, pszName, pulError);
    }
    return FALSE;
}

BOOL Lvm16_MakeStartable(char cTarget, CARDINAL32 far *pulError)
{
    Volume_Control_Array16      arr;
    Volume_Information_Record16 v;
    CARDINAL32                  err = 0, e2, i, hVol = 0;
    BOOLEAN16                   bBmInstalled = 0, bBmActive = 0;
    BOOL                        ok = FALSE;

    Lvm16_OpenEngine(0, &err);
    if (err != 0) { *pulError = err; return FALSE; }

    Lvm16_GetVolumeControlData(&arr, &err);
    if (err != 0) { *pulError = err; Lvm16_CloseEngine(); return FALSE; }

    for (i = 0; i < arr.Count; i++) {
        e2 = 0;
        Lvm16_GetVolumeInfo(arr.Volume_Control_Data[i].Volume_Handle, &v, &e2);
        if (e2 == 0 && (v.Status == 0x03 || v.Drive_Letter_Preference == cTarget)) {
            hVol = arr.Volume_Control_Data[i].Volume_Handle;
            break;
        }
    }
    Lvm16_FreeMemory((ADDRESS16)arr.Volume_Control_Data);

    if (hVol == 0) {
        *pulError = LVM16_ERR_VOLUME_NOT_FOUND;
    } else {
        err = 0;
        bBmInstalled = Lvm16_BootManagerIsInstalled(&bBmActive, &err);

        err = 0;
        if (bBmInstalled && bBmActive) {
            /* Boot Manager is installed and active -> make volume Bootable (menu entry) */
            Lvm16_AddToBootManager(hVol, &err);
        } else {
            /* No active Boot Manager -> make primary volume Startable */
            Lvm16_SetStartable(hVol, &err);
        }

        if (err == 0 && Lvm16_CommitChanges(&err) && err == 0) {
            ok = TRUE;
        }
        *pulError = err;
    }

    Lvm16_CloseEngine();
    return ok;
}
