# Microsoft Developer Studio Generated NMAKE File, Format Version 4.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

!IF "$(CFG)" == ""
CFG=Program - Win32 Release
!MESSAGE No configuration specified.  Defaulting to Program - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "Program - Win32 Release"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE on this makefile
!MESSAGE by defining the macro CFG on the command line.  For example:
!MESSAGE 
!MESSAGE NMAKE /f "Program.mak" CFG="Program - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Program - Win32 Release" (based on "Win32 (x86) Application")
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
# PROP Target_Last_Scanned "Program - Win32 Release"
MTL=mktyplib.exe
RSC=rc.exe
CPP=cl.exe
# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "WinRel"
# PROP BASE Intermediate_Dir "WinRel"
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "WinRel"
# PROP Intermediate_Dir "WinRel"
OUTDIR=.\WinRel
INTDIR=.\WinRel

ALL : "$(OUTDIR)\Program.exe"

CLEAN : 
	-@erase ".\WinRel\Program.exe"
	-@erase ".\WinRel\EnumFold.obj"
	-@erase ".\WinRel\Program.obj"
	-@erase ".\WinRel\PaintPic.obj"
	-@erase ".\WinRel\ShortCut.obj"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /FR /YX /c
# ADD CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
# SUBTRACT CPP /Fr
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /win32
# ADD BASE RSC /l 0x407 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/Program.bsc" 
BSC32_SBRS=
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:windows /incremental:no\
 /pdb:"$(OUTDIR)/Program.pdb" /machine:I386 /out:"$(OUTDIR)/Program.exe" 
LINK32_OBJS= \
	".\WinRel\EnumFold.obj" \
	".\WinRel\Program.obj" \
	".\WinRel\PaintPic.obj" \
	".\WinRel\ShortCut.obj" \
	"..\..\..\Msdev\Lib\Comctl32.lib" \
	"..\..\..\Msdev\Lib\Shell32.lib"

"$(OUTDIR)\Program.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

MTL_PROJ=/nologo /D "NDEBUG" /win32 
CPP_PROJ=/nologo /ML /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)/Program.pch" /YX /Fo"$(INTDIR)/" /c 
CPP_OBJS=.\WinRel/
CPP_SBRS=

.c{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.c{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Target

# Name "Program - Win32 Release"
################################################################################
# Begin Source File

SOURCE=.\EnumFold.c
DEP_CPP_ENUMF=\
	".\EnumFold.h"\
	

"$(INTDIR)\EnumFold.obj" : $(SOURCE) $(DEP_CPP_ENUMF) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\ShortCut.c

"$(INTDIR)\ShortCut.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\PaintPic.c

"$(INTDIR)\PaintPic.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Program.c
DEP_CPP_PROGR=\
	".\EnumFold.h"\
	".\shortcut.h"\
	".\paintpic.h"\
	

"$(INTDIR)\Program.obj" : $(SOURCE) $(DEP_CPP_PROGR) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Program.rc
# PROP Exclude_From_Build 1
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
