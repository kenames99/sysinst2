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

CHAR *pszCDScreen [HEIGHT_CDSCREEN]=
{
"                   IBM OS/2 Warp Setup and Installation",
" ",
" ",
"     ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"     บ                                                              บ",
"     บ             Insert the OS/2 Warp CD-ROM into the             บ",
"     บ                                                              บ",
"     บ                                                              บ",
"     บ                                                              บ",
"     บ             CD-ROM drive, and then press Enter.              บ",
"     บ                                                              บ",
"     ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" Enter   F3=Command Prompt",
};

CHAR *pszWelcome [HEIGHT_WELCOME]=
{
"                                 Welcome!",
" ",
" Congratulations on your purchase of IBM OS/2 Warp Version 4.",
" OS/2 Warp Version 4 contains the following powerful components",
" and services:",
" ",
"         - File and Print Sharing Services",
"         - Netscape Communicator",
"         - Tivoli Management Agent",
"         - TCP/IP Services",
"         - JAVA Virtual Machine",
" ",
" ",
" ",
" The following panels will guide you through the installation of the",
" OS/2 Warp operating system and the networking services that you select.",
" ",
" * \"OS/2 Warp\" or \"Operating System/2 version 4\" or \"Operating System/2\"",
"   references throughout these programs refer to the OS/2 Warp version 4",
"   Operating System product, which is included in OS/2 Warp, plus",
"   IBM and other networking products.",
" ",
" Enter   F3=Command Prompt",
};

CHAR *pszBox [HEIGHT_BOX]=
{
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ                                                        บ",
"บ               Process  Message:                        บ",
"บ                                                        บ",
"บ                                                        บ",
"บ                                                        บ",
"บ                                                        บ",
"บ                                                        บ",
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};

CHAR *pszSmallBox [HEIGHT_BOX]=
{
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ                                                        บ",
"บ                                                        บ",
"บ                                                        บ",
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};


CHAR *pszInsVolSel [HEIGHT_INS_VOL_SEL]=
{
"                        Installation Volume Selection",
" ",
" ",
"            The term \"hard disk\" refers to a physical device.",
"            A \"partition\" is a physical segment of a hard disk;",
"            a hard disk can containone or more partitions.",
"            A \"logical volume is one or more partitions with",
"            an associated drive letter and is logically treated as",
"            if it were a single contiguous partition.",
" ",
"              OS/2 Warp Version 4.5 will be installed on:",
"                Volume   ",
" ",
"            If you have multiple primary partitions set up on your",
"            hard disk, select option 2 to verify that the correct",
"            partition is active. When you select option 2, the LVM",
"            screen is displayed.",
" ",
"            Select an option:",
" ",
"            1. Accept the volume.",
" ",
"            2. Specify a different volume.",
" ",
"     F3=Command Prompt  F1=Help",
};

CHAR *pszLoadSys [HEIGHT_LOADSYS]=
{
" ",
"              Installing OS/2 Warp Version 4",
" ",
" ",
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ                                                        บ",
"บ         Loading system files. Please wait...           บ",
"บ                                                        บ",
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};

CHAR *pszPreIns [HEIGHT_PREINS]=
{
" ", // 1
" ",
"                 OS/2 Warp Version 4 Installation",
" ",
" ",
" ",
" ",  // 7
"             The installation program will guide you through each",
"             of these phases:",
" ",
"               1. Preparing your system:",
"                  - Select the installation volume",
"                  - Format (if necessary)",
"                  - Copy system files",
" ",  // 15
"               2. Configuring hardware and software options.",
" ",
"               3. Installing OS/2 Warp components.",
" ",
" ",  // 20
"             Press Enter to begin.",
" ",
" ",
" ",
" Enter  F3=Command Prompt",  // 25
};

CHAR *pszTooSmall [HEIGHT_TOOSMALL]=
{
" ",
"                             Volumes Too Small",
" ",
" ",
" ",
" ",
" ",
" ",
"          OS/2 Warp requires a minimum volume size of 120  MB.",
"          Currently there are no available volumes of at least this",
"          size on your hard disk. If you are going to install all the",
"          features of OS/2 Warp, you need 450 MB of hard disk space.",
" ",
" ",
"          Do one of the following:",
" ",
" ",
"             - Press Enter to modify the volume sizes.",
" ",
" ",
"             - Press F3 to exit to the OS/2 command prompt.",
" ",
" ",
" ",
" Enter  F3=Command Prompt",
};

CHAR *pszModVolWarn [HEIGHT_MODVOLWARN]=
{
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ                                                                              บ",
"บ                          Modifying Volumes Warning                           บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ         When volumes are modified, all data on those volumes                 บ",
"บ         is deleted. You should back up all necessary data before             บ",
"บ         continuing.                                                          บ",
"บ                                                                              บ",
"บ         Press F3 to exit the installation and back up any necessary          บ",
"บ         data. If you want to continue with installation, press               บ",
"บ         Enter.                                                               บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ Enter  Esc=Cancel  F3=Exit                                                   บ",
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};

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

CHAR *pszInsVolSel1 [HEIGHT_INSVOLSEL1]=
{
"                        Installation Volume Selection",
" ",
" ",
"             The term \"hard disk\" refers to a physical device.",
"             A \"partition\" is a physical segment of a hard disk;",
"             a hard disk can contain one or more partitions.",
"             A \"logicalvolume\" is one or more partitions with",
"             an associated drive letter and is logically treated as",
"             if it were a single contiguous partition.",
" ",
"               OS/2 Warp Version 4 will be installed on:",
"                 Volume   ",
" ",
"             If you have multiple primary partitions set up on your",
"             hard disk, select option 2 to verify that the correct",
"             partition is active. When you select option 2, the LVM",
"             screen is displayed.",
" ",
"             Select an option:",
" ",
"              1. Accept the volume.",
" ",
"              2. Specify a different volume.",
" ",
"  [1]  [2]  F3=Command Prompt  F1=Help",
};


CHAR *pszFatalScreen [HEIGHT_FATALSCREEN]=
{
"                        Fatal Installation Error!",
" ",
" ",
/*345676890123456789012345678901234567890123456789012345678901234567890*/
"     ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"     บ                                                              บ",
"     บ                No partitionable disks found.                 บ",
"     บ                                                              บ",
"     บ           OS/2 requires at least 1 disk of 120MB             บ",
"     บ                                                              บ",
"     ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};


CHAR *pszFatalErrorScreen [HEIGHT_FATALSCREEN]=
{
"                        Fatal Installation Error!",
" ",
" ",
/*345676890123456789012345678901234567890123456789012345678901234567890*/
"     ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"     บ                                                              บ",
"     บ                 A Fatal error has occured!                   บ",
"     บ                                                              บ",
"     บ             OS/2 installation has been aborted.              บ",
"     บ                                                              บ",
"     ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};

CHAR *pszSourceNotFound [HEIGHT_SOURENOTFOUND]=
{
    "                        Fatal Installation Error!",
    " ",
    " ",
    /*345676890123456789012345678901234567890123456789012345678901234567890*/
    "     ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
    "     บ                                                              บ",
    "     บ                     Source not found                         บ",
    "     บ                                                              บ",
    "     บ             OS/2 installation has been aborted.              บ",
    "     บ                                                              บ",
    "     ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};

CHAR *pszDoHelp [HEIGHT_DOHELP]=
{
" ",
"             Help installing OS/2 Warp Version 4",
" ",
" ",
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ         Press 1 to accept Volume                       บ",
"บ         Press 2 to load LVM and change Volume          บ",
"บ         Press F3 to run Cmd processor                  บ",
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
" ",    // 10
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",   // 20
" ",
" ",
" ",
" ",
" Enter"  // 25
};

CHAR *pszDoFmtLorQ [HEIGHT_DOFMTLORQ]=
{
"                      Formatting the Installation Volume",
" ",
" ",
"     The volumes on a hard diskmust be formatted before information",
"     can be stored there.",
" ",
"     The installation volume can be formatted to use either the High",
"     Performance File System (HPFS) or the File Allocation Table (FAT)",
"     file system.",
" ",
"     Formatting erases all files. If you need these files, use the BACKUP",
"     command from your existing operating system to back them up.",
" ",
"     Select an option.",
" ",
"       1. Do not format",
" ",
"       2. Perform a long format",
" ",
"       3. Perform a quick format",
" ",
" ",
" ",
" ",
"  [1]  [2]  F1=Help",
};

CHAR *pszSelectFS [HEIGHT_SELECTFS]=
{
" ",
"                            Select the File System",
" ",
" ",
" ",
"              It is recommended that you use the High Performance",
"              File System (HPFS) for the installation volume.",
" ",
"              For information about installing components of this",
"              operating system under JFS, press F1 for help now.",
" ",
"              Select an option.",
" ",
"                1. High Performance File System",
" ",
"                2. File Allocation Table File System",
" ",
"                3. JFS Journaling File System",
" ",
" ",
" ",
" ",
" ",
" ",
"  [1]  [2]  [3]  F3=Command Prompt  F1=Help",
//" Enter  Esc=Cancel  F1=Help"
};


CHAR *pszFmtHelp [HEIGHT_FMTHELP]=
{
" ",
"             Help installing OS/2 Warp Version 4",
" ",
" ",
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ         HPFS - Original IFS type file system           บ",
"บ         FAT  - DOS File Allocation Table FS            บ",
"บ         JFS  - Journaling File System IFS              บ",
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
" ",    // 10
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",
" ",   // 20
" ",
" ",
" ",
" ",
" Enter"  // 25
};

CHAR *pszLorQHelp [HEIGHT_LORQHELP]=
{
/*        1         2         3         4         5         6         7         8*/
/*3456768901234567890123456789012345678901234567890123456789012345678901234567890*/
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ                        Format the volume help                                บ",
"บ                             Long or Quick                                    บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ              This option allows the volume to be formatted                   บ",
"บ              with the file system of your choice in either                   บ",
"บ              a long format process or a shorter type of                      บ",
"บ              format process.                                                 บ",
"บ                                                                              บ",    // 10
"บ              The \"long\" format process takes whatever length                   บ",
"บ              of time needed to complete the process. This                    บ",
"บ              can take a long time depending on the size of                   บ",
"บ              the drive.                                                      บ",
"บ                                                                              บ",
"บ              The \"quick\" format takes a considerably less                      บ",
"บ              amount of time as it only clears and writes                     บ",
"บ              only the necessary data area of the drive.                      บ",
"บ                                                                              บ",
"บ                                                                              บ",   // 20
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ Enter                                                                        บ",  // 24
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};

CHAR *pszFSTypeHelp [HEIGHT_FSTYPEHELP]=
{
/*        1         2         3         4         5         6         7         8*/
/*3456768901234567890123456789012345678901234567890123456789012345678901234567890*/
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ                        Format the volume FS help                             บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                If you select this option, the volume is                      บ",
"บ                formatted with the file system of your choice.                บ",
"บ                Formatting deletes any and all existing files.                บ",
"บ                                                                              บ",
"บ                                                                              บ",    // 10
"บ                A file system manages the information on a                    บ",
"บ                volume. You will select either:                               บ",
"บ                                                                              บ",
"บ                  HPFS - High Performance File System                         บ",
"บ                                                                              บ",
"บ                  FAT  - File Allocation Table                                บ",
"บ                                                                              บ",
"บ                  JFS  - Journaling File System                               บ",
"บ                                                                              บ",
"บ                                                                              บ",   // 20
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ Enter                                                                        บ",  // 24
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};

CHAR *pszNoInstVol [HEIGHT_NOINSTVOL]=
{
/*        1         2         3         4         5         6         7         8*/
/*3456768901234567890123456789012345678901234567890123456789012345678901234567890*/
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                No Installable volumes found!                                 บ",
"บ                                                                              บ",
"บ                Select [2] to run LVM and prepare a partition                 บ",
"บ                and set it installable. You can also choose F3                บ",
"บ                to run the command processor where you can                    บ",
"บ                back up any files and data first.                             บ",
"บ                                                                              บ",    // 10
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",   // 20
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ [1]  [2]  [F3]=Command Prompt [Enter]                                        บ",  // 24
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};
CHAR *pszFileCopy [HEIGHT_FILECOPY]=
{
 /*        1         2         3         4         5         6         7         8*/
 /*3456768901234567890123456789012345678901234567890123456789012345678901234567890*/
"ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
"บ                                                                              บ",
"บ                      Installing OS/2 Warp Version 4                          บ",
"บ                                                                              บ",
"บ     ษอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป      บ",
"บ     บ                OS/2 Warp v4 Convenience Package                 บ      บ",
"บ     บ                                                                 บ      บ",
"บ     บ    Provides continuing support of new hardware amd device       บ      บ",
"บ     บ    drivers for the OS/2 operating system. DVD/UDP for data      บ      บ",
"บ     บ    storage and retrievalis included, along with USB support.    บ      บ",    // 10
"บ     บ                                                                 บ      บ",
"บ     ศอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ      บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ                                                                              บ",
"บ              Copying:                                                        บ",  // 18
"บ             ษอออออออออออออออออออออออออออออออออออออออออออออออออป              บ",
"บ             บ                                                 บ              บ",   // 20
"บ             บ                                                 บ              บ",
"บ             ศอออออออออออออออออออออออออออออออออออออออออออออออออผ              บ",
"บ             0%                      50%                     100%             บ",
"บ                                                                              บ",  // 24
"ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};
 /*        1         2         3         4         5         6         7         8*/
 /*3456768901234567890123456789012345678901234567890123456789012345678901234567890*/
/* 21 down and 17 thru 64 for % bar drawing. 25 over and 18 down for Diskette # */

CHAR *pszFormatProgress[HEIGHT_FORMATPROGRESS] =
{
    "ษออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป",
    "บ                                                                              บ",
    "บ                  Formatting the Installation Volume                          บ",
    "บ                                                                              บ",
    "บ     ษอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออป      บ",
    "บ     บ                                                                 บ      บ",
    "บ     บ     The installation volume is now being formatted with the     บ      บ",
    "บ     บ     selected file system. This process may take several         บ      บ",
    "บ     บ     minutes depending on the size of the partition and          บ      บ",
    "บ     บ     whether a long or quick format was selected.                บ      บ",    // 10
    "บ     บ                                                                 บ      บ",
    "บ     ศอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ      บ",
    "บ                                                                              บ",
    "บ                                                                              บ",
    "บ                                                                              บ",
    "บ                                                                              บ",
    "บ                                                                              บ",
    "บ              Formatting:                                                     บ",  // 18
    "บ             ษอออออออออออออออออออออออออออออออออออออออออออออออออป              บ",
    "บ             บ                                                 บ              บ",   // 20
    "บ             บ                                                 บ              บ",
    "บ             ศอออออออออออออออออออออออออออออออออออออออออออออออออผ              บ",
    "บ             0%                      50%                     100%             บ",
    "บ                                                                              บ",  // 24
    "ศออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออผ",
};
