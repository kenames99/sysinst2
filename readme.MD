SYSINST2.EXE replacement.

This is released under GNU General Public License v3.0.

This is to allow installation of OS/2 operating system onto JFS filesystem.
This fixes the long standing issue of not being able to do this unless you
were moving to eComStation or ArcaOS.

Requirements: I used openWatcom 1.9 and wrote this as a 16 bit program.
This also needs the LVM toolkit available from Alex Taylor's website at -
https://www.altsan.org/os2/toolkits/lvm/lvm_toolkit_15.zip
also, I had to include a small helper program due to some of the stage 2
installers and helpers do not use a cmd session to do some tasks and rather
use DosExec of some sort so a little rexx script would not run in those
cases. That is oemwrap.exe and source is also included for that.

Usage: You will need access to updated JFS.IFS, UJFS.DLL, CACHEJFS.exe,
CHKLGJFS.EXE, CLRBBLKS.EXE, JFSCHK32.EXE, LOGDUMP.EXE, JFS.MSG, JFSH.MSG,
and jfs.tdf for debugging if you need that. I can not provide those for
copywrite reasons. You need to update any of the jfs files I mentioned 
on the cd including in the boot image file(s) in the \bootimgs\ directory.
that is - bootdisk.pf. you will also need to update the *.dsk image files
in \diskimgs\os2\35\ if you use those. then update the files in 
\os2image\disk_2\JFS.IFS, this is also where you will put the new
SYSINST2.EXE. Then in \os2image\disk_3\UJFS.DLL and JFS.MSG. then in
\os2image\disk_20\ and \os2image\disk_21\ you need to update the JFS
compressed bundles using unpack2 and pack2 utilities. pack2.exe comes in
the os2 toolkit and unpack2.exe comes with os2. See unpackpack.txt for
text on updating the JFS pak files in disk_20 and disk_21 directories. 
I also started with an updated cdrom image of MCP2 which was updated with
updcd v2.61 with the latest OS/2 fixpaks I could find for MCP2.

And now for the boring stuff:
I am releasing this under the GPL-3 license hoping any updates will make
their way into the sources and any improvements can be enjoyed by all so
please leave links to updates or send to me to include here, full credit
will be given to any author that contributes.

I am calling format.com directly in this program so there are some gotchas
in doing that. First is you should always create a new volume to install to,
otherwise format will try to prompt for the volume name. Second is that the
"Do not format" on the "Format" panel will also skip the sysinstx program 
so the install volume will not be bootable, UNLESS, you do an F3 at the end
of phase 1 and run sysinstx x: where x: is the volume you installed to.

Yes, there is some AI code in here. Most of this was written a couple years
ago before AI came to be a big thing.

I am certain I have forgotten something in the readme. any suggestions
or corrections are welcome.

Enjoy!
