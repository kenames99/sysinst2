# Makefile for Open Watcom wmake (Linux, Windows or OS/2 host).
# Builds sysinst2.exe: a 16-bit, large-model, 286 OS/2 program.
#
#   wmake          build
#   wmake clean    remove build output
#
# Needs the WATCOM environment variable (owsetenv.sh) and $WATCOM/binl64
# (or binl) on PATH. In wmake an environment variable is written $(%NAME).

!ifndef %WATCOM
!error The WATCOM environment variable is not set. Run owsetenv first.
!endif

!ifdef __UNIX__
PS = /
RM = rm -f
!else
PS = \
RM = del
!endif

# One -i= per directory. Do not put ';' in a -i= option: the shell splits it.
# os21x (16-bit OS/2 headers) must come before h.
INCS    = -i=$(%WATCOM)$(PS)h$(PS)os21x -i=$(%WATCOM)$(PS)h

CC      = wcc
LD      = wlink
CFLAGS  = $(INCS) -w4 -e25 -zq -od -d2 -2 -ml -bt=os2
LDFLAGS = system os2 option map, maxe=25, quiet, symfile, stack=16384 debug all libr lvm.lib &
          libpath $(%WATCOM)$(PS)lib286 libpath $(%WATCOM)$(PS)lib286$(PS)os2
# LDFLAGS = system os2 option map, maxe=25, quiet, symfile, stack=32768 debug all libr lvm.lib &
#           libpath $(%WATCOM)$(PS)lib286 libpath $(%WATCOM)$(PS)lib286$(PS)os2

TARGET1  = sysinst2.exe
OBJS1    = sysinst2.obj log.obj lvm16.obj gettype.obj format.obj cfgsys.obj kfiles.obj instMakeINI.obj

TARGET2  = oemwrap.exe
OBJS2    = oemwrap.obj

all: $(TARGET1) $(TARGET2) .SYMBOLIC

# Every object the program needs must be listed here, or the linker reports
# "<name>_ is an undefined reference".
$(TARGET1): $(OBJS1)
	$(LD) $(LDFLAGS) name $(TARGET1) file { $(OBJS1) }

$(TARGET2): $(OBJS2)
	$(LD) $(LDFLAGS) name $(TARGET2) file { $(OBJS2) }

.c.obj:
	$(CC) $(CFLAGS) -fo=$@ $*.c

# Header dependencies (rebuild when a header changes)
sysinst2.obj: sysinst2.c sysinst2.h log.h lvm16.h
log.obj:   log.c log.h sysinst2.h
lvm16.obj:    lvm16.c lvm16.h sysinst2.h
format.obj:  format.c format.h sysinst2.h
gettype.obj: gettype.c
cfgsys.obj:  cfgsys.c
kfiles.obj:  kfiles.c kfiles.h
instMakeINI.obj: instMakeINI.c
oemwrap.obj: oemwrap.c

clean: .SYMBOLIC
	-$(RM) $(OBJS1) $(TARGET1) sysinst2.map sysinst2.sym sysinst2.exe $(OBJS2) $(TARGET2) oemwrap.map oemwrap.sym oemwrap.exe *.err

