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

#ifndef LVM16_H
#define LVM16_H

#ifndef OS2_INCLUDED
#include <os2.h>
#endif

#pragma pack(1)                                       /* important since Watcom does not do this by default */

#ifndef VOLUME_NAME_SIZE
#define VOLUME_NAME_SIZE     20
#endif
#ifndef FILESYSTEM_NAME_SIZE
#define FILESYSTEM_NAME_SIZE 20
#endif

typedef unsigned long  DoubleWord16;
typedef unsigned char  BOOLEAN16;
typedef unsigned long  CARDINAL32;
typedef void far      *ADDRESS16;

/* Byte-packed 16-bit layout matching IBM's lvm_data.h */
typedef struct _Volume_Information_Record16 {
    CARDINAL32 Volume_Size;                           /* Offset 0x00 (4 bytes)  */
    CARDINAL32 Partition_Count;                       /* Offset 0x04 (4 bytes)  */
    CARDINAL32 Drive_Letter_Conflict;                 /* Offset 0x08 (4 bytes)  */
    BOOLEAN16  Compatibility_Volume;                  /* Offset 0x0C (1 byte)   */
    BOOLEAN16  Bootable;                              /* Offset 0x0D (1 byte)   */
    char       Drive_Letter_Preference;               /* Offset 0x0E (1 byte)   */
    char       Current_Drive_Letter;                  /* Offset 0x0F (1 byte)   */
    char       Initial_Drive_Letter;                  /* Offset 0x10 (1 byte)   */
    BOOLEAN16  New_Volume;                            /* Offset 0x11 (1 byte)   */
    BYTE       Status;                                /* Offset 0x12 (1 byte)   */
    BYTE       Reserved_1;                            /* Offset 0x13 (1 byte)   */
    char       Volume_Name[VOLUME_NAME_SIZE];         /* Offset 0x14 (20 bytes) */
    char       File_System_Name[FILESYSTEM_NAME_SIZE];/* Offset 0x28 (20 bytes) */
} Volume_Information_Record16;

typedef struct _Volume_Control_Record16 {
    DoubleWord16 Volume_Serial_Number; /* Offset 0x00 (4 bytes) */
    CARDINAL32   Volume_Handle;        /* Offset 0x04 (4 bytes - opaque 32-bit LVM handle) */
    BOOLEAN16    Compatibility_Volume; /* Offset 0x08 (1 byte)  */
    BYTE         Device_Type;          /* Offset 0x09 (1 byte)  */
    BYTE         Reserved[2];          /* Offset 0x0A (2 bytes) */
} Volume_Control_Record16;             /* Total: 0x0C (12 bytes) */

typedef struct _Volume_Control_Array16 {
    Volume_Control_Record16 far *Volume_Control_Data;
    CARDINAL32                   Count;
} Volume_Control_Array16;

#pragma pack()

/* LVM option bit: volume may be made the installable volume (GET_VALID_OPTIONS16) */
#define LVM16_OPT_SET_INSTALLABLE   0x8000UL

/* Sectors per megabyte (512-byte sectors) */
#define LVM16_SECTORS_PER_MB        2048UL

/* Marker used for "LVM not loaded / function missing" in *pulError */
#define LVM16_ERR_NOT_LOADED        0xFFFFFFFFUL
/* LVM_ENGINE_VOLUME_NOT_FOUND from IBM's lvm_intr.h */
#define LVM16_ERR_VOLUME_NOT_FOUND  34UL

/* 16-bit entry point typedefs for LVM.DLL */
typedef void (pascal far *PFN_OPEN_LVM_ENGINE16)(
    BOOLEAN16 Ignore_CHS,
    CARDINAL32 far *Error_Code
);

typedef void (pascal far *PFN_CLOSE_LVM_ENGINE16)(void);

typedef void (pascal far *PFN_FREE_ENGINE_MEMORY16)(
    ADDRESS16 Object
);

typedef BOOLEAN16 (pascal far *PFN_COMMIT_CHANGES16)(
    CARDINAL32 far *Error_Code
);

typedef void (pascal far *PFN_GET_VOLUME_INFORMATION16)(
    CARDINAL32 Volume_Handle,
    Volume_Information_Record16 far *Volume_Information,
    CARDINAL32 far *Error_Code
);

typedef void (pascal far *PFN_GET_INSTALLABLE_VOLUME16)(
    Volume_Information_Record16 far *Volume_Information,
    CARDINAL32 far *Error_Code
);

typedef void (pascal far *PFN_GET_VOLUME_CONTROL_DATA16)(
    Volume_Control_Record16 far * far *Volume_Control_Data,
    CARDINAL32 far *Count,
    CARDINAL32 far *Error_Code
);

typedef void (pascal far *PFN_SET_INSTALLABLE16)(
    CARDINAL32 Volume_Handle,
    CARDINAL32 far *Error_Code
);

typedef void (pascal far *PFN_SET_MIN_INSTALL_SIZE16)(
    CARDINAL32 Min_Sectors
);

typedef CARDINAL32 (pascal far *PFN_GET_VALID_OPTIONS16)(
    CARDINAL32 Handle,
    CARDINAL32 far *Error_Code
);

typedef void (_far _pascal *PFN_SET_STARTABLE16)(
    CARDINAL32 Volume_Handle,
    CARDINAL32 _far *Error_Code
);

typedef BOOLEAN16 (_far _pascal *PFN_BOOT_MANAGER_IS_INSTALLED16)(
    BOOLEAN16 _far *Active,
    CARDINAL32 _far *Error_Code
);

typedef void (_far _pascal *PFN_ADD_TO_BOOT_MANAGER16)(
    CARDINAL32 Volume_Handle,
    CARDINAL32 _far *Error_Code
);

/* ---- Load / unload ---- */
BOOL Lvm16_Load(void);                          /* loads "LVM" through LIBPATH      */
BOOL Lvm16_LoadFrom(const char far *pszPath);   /* loads LVM.DLL from a full path   */
void Lvm16_Unload(void);

/* ---- Thin wrappers (each reports "not loaded" through *pulError) ---- */
void Lvm16_OpenEngine(BOOLEAN16 bIgnoreCHS, CARDINAL32 far *pulError);
void Lvm16_CloseEngine(void);
void Lvm16_FreeMemory(ADDRESS16 pObject);
BOOLEAN16 Lvm16_CommitChanges(CARDINAL32 far *pulError);
void Lvm16_GetVolumeInfo(CARDINAL32 ulVolHandle,
                         Volume_Information_Record16 far *pVolInfo,
                         CARDINAL32 far *pulError);
void Lvm16_GetVolumeControlData(Volume_Control_Array16 far *pArray,
                                CARDINAL32 far *pulError);
void Lvm16_GetInstallableVolume(Volume_Information_Record16 far *pVolInfo,
                                CARDINAL32 far *pulError);
void Lvm16_SetInstallable(CARDINAL32 ulVolHandle, CARDINAL32 far *pulError);
void Lvm16_SetMinInstallSize(CARDINAL32 ulSectors);
CARDINAL32 Lvm16_GetValidOptions(CARDINAL32 ulHandle, CARDINAL32 far *pulError);
void Lvm16_SetStartable(CARDINAL32 ulVolHandle, CARDINAL32 far *pulError);
BOOL Lvm16_MakeStartable(char cTarget, CARDINAL32 far *pulError);
BOOL Lvm16_BootManagerIsInstalled(BOOLEAN16 far *pbActive, CARDINAL32 far *pulError);
void Lvm16_AddToBootManager(CARDINAL32 ulVolHandle, CARDINAL32 far *pulError);

/* ---- High level: mirrors SYSINST2's _lvmquery / _setinstallable ---- */

/* Sets the minimum install size, opens the engine, asks for the installable
 * volume, closes the engine.
 * Returns TRUE and fills *pcDrive (Drive_Letter_Preference) and pszName
 * (>= VOLUME_NAME_SIZE + 1 bytes) only if there was no error and the drive
 * letter preference is unique (Drive_Letter_Conflict == 0), like SYSINST2.
 * Otherwise returns FALSE; *pulError is the LVM error (34 = none installable)
 * and *pcDrive is '0'. */
BOOL Lvm16_QueryInstallable(CARDINAL32 ulMinMB,
                            char far *pcDrive, char far *pszName,
                            CARDINAL32 far *pulError);

/* Marks the volume whose Drive_Letter_Preference is cTarget as installable and
 * commits, like SYSINST2's _setinstallable. TRUE on success. */
BOOL Lvm16_MakeInstallable(CARDINAL32 ulMinMB, char cTarget,
                           CARDINAL32 far *pulError);

/* Query; if nothing is installable and cTarget is a letter, make it installable
 * and query again. */
BOOL Lvm16_GetInstallTarget(CARDINAL32 ulMinMB, char cTarget,
                            char far *pcDrive, char far *pszName,
                            CARDINAL32 far *pulError);

#endif
