# Microsoft Developer Studio Generated NMAKE File, Format Version 4.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

!IF "$(CFG)" == ""
CFG=Control - Win32 Release
!MESSAGE No configuration specified.  Defaulting to Control - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "Control - Win32 Release"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE on this makefile
!MESSAGE by defining the macro CFG on the command line.  For example:
!MESSAGE 
!MESSAGE NMAKE /f "Control.mak" CFG="Control - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Control - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 
################################################################################
# Begin Project
RSC=rc.exe
CPP=cl.exe
# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
OUTDIR=.
INTDIR=.

ALL : "$(OUTDIR)\Control.exe"

CLEAN : 
	-@erase ".\Control.exe"
	-@erase ".\CONTROL.OBJ"
	-@erase ".\ENUMFOLD.OBJ"
	-@erase ".\CONTROL.res"

# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /FR /YX /c
# ADD CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /YX /c
# SUBTRACT CPP /Fr
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/Control.bsc" 
BSC32_SBRS=
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:console /incremental:no\
 /pdb:"$(OUTDIR)/Control.pdb" /machine:I386 /out:"$(OUTDIR)/Control.exe" 
LINK32_OBJS= \
	"$(INTDIR)/CONTROL.OBJ" \
	"$(INTDIR)/ENUMFOLD.OBJ" \
	"$(INTDIR)/CONTROL.res" \
	"..\..\..\Msdev\Lib\Comctl32.lib" \
	"..\..\..\Msdev\Lib\Shell32.lib"

"$(OUTDIR)\Control.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

RSC_PROJ=/l 0x409 /fo"CONTROL.res" /d "NDEBUG" 
CPP_PROJ=/nologo /ML /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE"\
 /Fp"Control.pch" /YX /c 

.c.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx.obj:
   $(CPP) $(CPP_PROJ) $<  

.c.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cpp.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cxx.sbr:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Target

# Name "Control - Win32 Release"
################################################################################
# Begin Source File

SOURCE=.\CONTROL.C
DEP_CPP_CONTR=\
	".\enumfold.h"\
	

"$(INTDIR)\CONTROL.OBJ" : $(SOURCE) $(DEP_CPP_CONTR) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\CONTROL.RC

"$(INTDIR)\CONTROL.res" : $(SOURCE) "$(INTDIR)"
   $(RSC) $(RSC_PROJ) $(SOURCE)


# End Source File
################################################################################
# Begin Source File

SOURCE=.\ENUMFOLD.C
DEP_CPP_ENUMF=\
	".\enumfold.h"\
	

"$(INTDIR)\ENUMFOLD.OBJ" : $(SOURCE) $(DEP_CPP_ENUMF) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=\Msdev\Lib\Comctl32.lib
# End Source File
################################################################################
# Begin Source File

SOURCE=\Msdev\Lib\Shell32.lib
# End Source File
# End Target
# End Project
################################################################################
