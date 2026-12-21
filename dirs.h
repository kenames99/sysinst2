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
*   start with the assumption of drive C:
*   change if necessary. these will all be DIRx
*/

/*
* also, for testing, change C:\ to C:\TESTOS2
*  these will all change in th init() func. (1st char)
*/

char DIRROOT[] = "C:\\";

char *DIRARR[] = {
    "x:\\OS2", "x:\\OS2\\APPS",
    "x:\\OS2\\APPS\\DLL", "x:\\OS2\\BITMAP",
    "x:\\OS2\\BOOK", "x:\\OS2\\BOOT",
    "x:\\OS2\\DLL", "x:\\OS2\\DLL\\DISPLAY",
    "x:\\OS2\\DLL\\FAXPM", "x:\\OS2\\DRIVERS",
    "x:\\OS2\\HELP", "x:\\OS2\\HELP\\GLOSS",
    "x:\\OS2\\INSTALL", "x:\\OS2\\INSTALL\\BOOTDISK",
    "x:\\OS2\\INSTALL\\VGA", "x:\\OS2\\MDOS",
    "x:\\OS2\\SYSTEM", "x:\\OS2\\SYSTEM\\TRACE",
    "x:\\PSFONTS", "x:\\PSFONTS\\PFM",
    "x:\\LANGUAGE", "x:\\LANGUAGE\\CODEPAGE",
    "x:\\LANGUAGE\\FONT", "x:\\LANGUAGE\\KEYBOARD",
    "x:\\LANGUAGE\\LOCALE"};

char *IBMINSARR[] = {    /* 5 diretories */
    "x:\\IBMINST",
    "x:\\IBMINST\\icons",
    "x:\\IBMINST\\LOGS",
    "x:\\IBMINST\\LOGS\\CONINST",
    "x:\\IBMINST\\tables"};
