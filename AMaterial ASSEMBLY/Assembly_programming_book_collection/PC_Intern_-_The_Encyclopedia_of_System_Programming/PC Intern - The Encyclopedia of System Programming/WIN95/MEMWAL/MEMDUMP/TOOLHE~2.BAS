Attribute VB_Name = "Modul2"
'TOOLHE1.BAS - Module for utilization of the Toolhelp32 functions
'                 Translated from TLHELP32.H
'                 The ToolHelp functions are located in Kernel32.DLL
'Created on    : 08/12/1995
'Last update : 09/06/1995
'Authors          : Michael Tischer and Bruno Jennrich
Option Explicit

Const MAX_MODULE_NAME32 = 256
Const MAX_PATH = 260

Declare Function CreateToolhelp32Snapshot Lib "KERNEL32.DLL" _
                 (ByVal dwFlags As Long, _
                  ByVal th32ProcessID As Long) As Long
Declare Function CloseHandle Lib "KERNEL32.DLL" _
                 (ByVal h As Long) As Integer

Global Const TH32CS_SNAPHEAPLIST = &H1
Global Const TH32CS_SNAPPROCESS = &H2
Global Const TH32CS_SNAPTHREAD = &H4
Global Const TH32CS_SNAPMODULE = &H8
Global Const TH32CS_SNAPALL = &H1 Or &H2 Or &H4 Or &H8
Global Const TH32CS_INHERIT = &H80000000


'- Heap Enumerators --------------------------------------------------------
Type HEAPLIST32
    dwSize As Long
    th32ProcessID As Long    'owner process
    th32HeapID As Long       'heap (in owner process)
    dwFlags As Long
End Type
Global Const HF32_DEFAULT = 1  ' process's default heap
Global Const HF32_SHARED = 2   ' is shared heap

Declare Function Heap32ListFirst Lib "KERNEL32.DLL" _
                 (ByVal hSnapshot As Long, lphl As HEAPLIST32) As Integer
Declare Function Heap32ListNext Lib "KERNEL32.DLL" _
                 (ByVal hSnapshot As Long, lphl As HEAPLIST32) As Integer

Type HEAPENTRY32
    dwSize As Long
    hHandle As Long
    dwAddress As Long
    dwBlockSize As Long
    dwFlags As Long
    dwLockCount As Long
    dwResvd As Long
    th32ProcessID As Long
    th32HeapID As Long
End Type

Global Const LF32_FIXED = &H1
Global Const LF32_FREE = &H2
Global Const LF32_MOVEABLE = &H4

Declare Function Heap32First Lib "KERNEL32.DLL" _
                (lphe As HEAPENTRY32, _
                 ByVal th32ProcessID As Long, _
                 ByVal th32HeapID As Long) As Integer
Declare Function Heap32Next Lib "KERNEL32.DLL" _
                 (lphe As HEAPENTRY32) As Integer
Declare Function Toolhelp32ReadProcessMemory Lib "KERNEL32.DLL" _
                 (ByVal th32ProcessID As Long, _
                 ByVal lpBaseAddress As Long, _
                 ByVal lpBuffer As Long, _
                 ByVal cbRead As Long, _
                 lpNumberOfBytesRead As Long) As Integer


'- Process Enumerators -----------------------------------------------------
Type PROCESSENTRY32
    dwSize As Long
    cntUsage As Long
    th32ProcessID As Long
    th32DefaultHeapID As Long
    th32ModuleID As Long
    cntThreads As Long
    th32ParentProcessID As Long
    pcPriClassBase As Long
    dwFlags As Long
    szExeFile As String * MAX_PATH
End Type

Declare Function Process32First Lib "KERNEL32.DLL" _
                 (ByVal hSnapshot As Long, _
                  lppe As PROCESSENTRY32) As Integer
Declare Function Process32Next Lib "KERNEL32.DLL" _
                 (ByVal hSnapshot As Long, _
                 lppe As PROCESSENTRY32) As Integer

'- Thread Enumerators ------------------------------------------------------
Type THREADENTRY32
    dwSize As Long
    cntUsage As Long
    th32ThreadID As Long
    th32OwnerProcessID As Long
    tpBasePri As Long
    tpDeltaPri As Long
    dwFlags As Long
End Type

Declare Function Thread32First Lib "KERNEL32.DLL" _
                 (ByVal hSnapshot As Long, _
                 lpte As THREADENTRY32) As Integer
Declare Function Thread32Next Lib "KERNEL32.DLL" _
                 (ByVal hSnapshot As Long, _
                 lpte As THREADENTRY32) As Integer

'- Module Enumerators -------------------------------------------------------
Type MODULEENTRY32
    dwSize As Long
    th32ModuleID As Long
    th32ProcessID As Long
    GlblcntUsage As Long
    ProccntUsage As Long
    modBaseAddr As Long
    modBaseSize As Long
    hModule As Long
    szModule As String * MAX_MODULE_NAME32
    szExePath As String * MAX_PATH
End Type

Declare Function Module32First Lib "KERNEL32.DLL" _
                 (ByVal hSnapshot As Long, _
                  lpme As MODULEENTRY32) As Integer
Declare Function Module32Next Lib "KERNEL32.DLL" _
                 (ByVal hSnapshot As Long, _
                 lpme As MODULEENTRY32) As Integer




