Attribute VB_Name = "Modul1"
'MemWal.bas  -  Module for controlling MemWalker
'                  The controls for display and interaction are
'                  specified via a MemWalkContext structure. That way
'                  way the module can be used easily in other applicat-
'                  ions.
'Created on    : 08.31.1995
'last update   : 09.05.1995
'Authors       : Michael Tischer and Bruno Jennrich

Option Explicit

'The following structures and constants were taken from the
'WINBASE.H include file and transferred to VB:
Type MEMORY_BASIC_INFORMATION
    BaseAddress As Long         'Address, rounded to Page
    AllocationBase As Long      'Address of region for allocation
    AllocationProtect As Long   'ProtectionAttributes for allocation
    RegionSize As Long          'Size of the region
    State As Long               'State of the region
    Protect As Long             'current ProtectionAttributes
    Type As Long                'Type of region
End Type

Global Const PAGE_NOACCESS = &H1     'Page attributes
Global Const PAGE_READONLY = &H2
Global Const PAGE_READWRITE = &H4
Global Const PAGE_WRITECOPY = &H8
Global Const PAGE_EXECUTE = &H10
Global Const PAGE_EXECUTE_READ = &H20
Global Const PAGE_EXECUTE_READWRITE = &H40
Global Const PAGE_EXECUTE_WRITECOPY = &H80
Global Const PAGE_GUARD = &H100
Global Const PAGE_NOCACHE = &H200
Global Const MEM_COMMIT = &H1000
Global Const MEM_RESERVE = &H2000
Global Const MEM_DECOMMIT = &H4000
Global Const MEM_RELEASE = &H8000
Global Const MEM_FREE = &H10000
Global Const MEM_PRIVATE = &H20000
Global Const MEM_MAPPED = &H40000
Global Const MEM_TOP_DOWN = &H100000
Global Const SEC_FILE = &H800000
Global Const SEC_IMAGE = &H1000000
Global Const SEC_RESERVE = &H4000000
Global Const SEC_COMMIT = &H8000000
Global Const SEC_NOCACHE = &H10000000
Global Const MEM_IMAGE = SEC_IMAGE

'Function declarations (only valid in this module)
Private Declare Function _
   VirtualQueryEx Lib "KERNEL32" (ByVal hProcess As Long, _
                                  ByVal lpAddress As Long, _
                                  mbi As MEMORY_BASIC_INFORMATION, _
                                  ByVal dwLength As Long) As Long

Private Declare Function _
   VirtualQuery Lib "KERNEL32" (ByVal lpAddress As Long, _
                                mbi As MEMORY_BASIC_INFORMATION, _
                                ByVal dwLength As Long) As Long


'The following functions come from a custom DLL:

'Display of a memory page in a listbox
Private Declare Sub _
  MemDump Lib "MemDump.Dll" (ByVal hProcess As Long, _
                             ByVal lpBase As Long, _
                             ByVal lPage As Long, _
                             ByVal hListBox As Long)

'Addition of two Longs ignoring the sign
Private Declare Sub _
  uAdd Lib "MemDump.Dll" (lRes As Long, _
                          ByVal lSum1 As Long, _
                          ByVal lSum2 As Long)

'The following user type is used to abstract the functions in
'this module, to guarantee easy adaptation to other applicat-
'ions:
Type MemWalkContext
    hProcess As Long    'Handle of the process
    ListView As Object  'For displaying the addresses
    List As Object      'For displaying the memory dump
    NextPage As Object  'For displaying the next memory page
    PrevPage As Object  'For displaying the previous memory page
    PageOf As Object    'For displaying the current/whole page
    ActPage As Long     'Current displayed page
    MaxPage As Long     'Maximum number of pages in a memory region
End Type

'Constants for SubItems of the ListView object
Const lvRegionSize = 1
Const lvState = 2
Const lvRealProtectionFlags = 5
Const lvAllocationBase = 8

'Converts a long word to a hexidecimal number (C notation)
Function GetHex(h As Long) As String
    Dim s As String
    s = Hex(h)                               'Convert to Hex
    s = "0x" & String(8 - Len(s), "0") & s   'Place Ox... in front
    GetHex = s                               'return
End Function
'Transfer memory card of passed process to a ListView object
'The ListView control must have the corresponding column headings,
'they are not loaded here!
Sub MemWalk(ByVal hProcess As Long, ListView As Object)
    Dim mbi As MEMORY_BASIC_INFORMATION
    Dim ProtectionFlags(10) As Long
    Dim States(3) As Long
    Dim Types(3) As Long
    Dim lpAddress As Long
    Dim dAddress As Double 'parallel running address pointer, which
                           'breaks through the signed/unsigned barrier
    Dim i As Integer
    Dim itmX As ListItem

    Const START_ADDR = 0                  'browse memory from 0
    Const LAST_ADDR = 3221225472# - 1     'to 3 GB
    
    'To make it easier to get the various flags, they are first
    'transferred to an array. Then, it's easy to browse and test
    'them in a For-Next loop
    ProtectionFlags(0) = PAGE_NOACCESS
    ProtectionFlags(1) = PAGE_READONLY
    ProtectionFlags(2) = PAGE_READWRITE
    'ProtectionFlags(3) = PAGE_WRITECOPY    'Are not set by VirtualQuery
    'ProtectionFlags(4) = PAGE_EXECUTE      'under Win95!
    'ProtectionFlags(5) = PAGE_EXECUTE_READ
    'ProtectionFlags(6) = PAGE_EXECUTE_READWRITE
    'ProtectionFlags(7) = PAGE_EXECUTE_WRITECOPY
    'ProtectionFlags(8) = PAGE_GUARD
    'ProtectionFlags(9) = PAGE_NOCACHE

    States(0) = MEM_COMMIT
    States(1) = MEM_RESERVE
    States(2) = MEM_FREE

    'Empty ListView
    ListView.ListItems.Clear

    lpAddress = START_ADDR
    dAddress = START_ADDR
    
    While dAddress < LAST_ADDR 'up to 3 GB, everything beyond that belongs to the system!
        'Get information about memory at 'lpAddress' address
        If VirtualQueryEx(hProcess, lpAddress, mbi, Len(mbi)) Then
        End If
        
        'The base address of the region is noted in the main item
        Set itmX = ListView.ListItems.Add(, , GetHex(mbi.BaseAddress))
    
        'First subitem contains the allocation base       (<=BaseAddress)
        itmX.SubItems(lvAllocationBase) = GetHex(mbi.AllocationBase)

        'Which Protectionflags does the region have?
        For i = 0 To 2
            If (mbi.Protect And ProtectionFlags(i)) <> 0 Then
                itmX.SubItems(lvRealProtectionFlags + i) = "X"
            Else
                itmX.SubItems(lvRealProtectionFlags + i) = " "
            End If
        Next i
        
        'Transfer size of the region
        itmX.SubItems(lvRegionSize) = GetHex(mbi.RegionSize)

        'Is the memory COMMITTED, RESERVED or FREE?
        For i = 0 To 2
            If (mbi.State And States(i)) Then
                itmX.SubItems(lvState + i) = "X"
            Else
                itmX.SubItems(lvState + i) = " "
            End If
        Next i
        
        'Type is always MEM_PRIVATE under Windows 95,
        'so it's not listed here!
        
        'lpAddress and dAddress to the beginning of the next region
        uAdd lpAddress, lpAddress, mbi.RegionSize
        dAddress = dAddress + mbi.RegionSize
    Wend
End Sub
'Displays the contents of a single memory page. Which page, which
'region and which process is noted in MemWalkContext
Sub ShowMem(mwc As MemWalkContext)
    Dim itmX As ListItem
    Set itmX = mwc.ListView.SelectedItem
    
    'Is the memory COMMITTED?
    If itmX.SubItems(lvState) <> " " Then
        mwc.List.Enabled = True
        
        'The base address of the region is in the main item
        'It has to be converted
        MemDump Val(mwc.hProcess), _
                Val("&h" & Mid$(itmX, 3)), _
                mwc.ActPage, _
                mwc.List.hWnd
                
        'Which page was displayed?
        mwc.PageOf.Caption = "Page " & _
                             mwc.ActPage + 1 & _
                             " of " _
                             & mwc.MaxPage
        'Can we also display the next page or the previous one?
        mwc.NextPage.Enabled = mwc.ActPage + 1 < mwc.MaxPage
        mwc.PrevPage.Enabled = mwc.ActPage > 0
    Else
        'Memory not committed, thus no display and no browsing
        mwc.List.Clear
        mwc.NextPage.Enabled = False
        mwc.PrevPage.Enabled = False
        mwc.List.Enabled = True
        mwc.PageOf.Caption = "Memory not committed"
    End If
End Sub
'Initialize MemWalkContext. For this purpose, the required controls are
'noted in user type. This procedure is called when the user selects a new
'item in ListView
Sub InitMemWalkContext(mwc As MemWalkContext, _
                       hProcess As Long, _
                       ListView As Object, _
                       List As Object, _
                       NextPage As Object, _
                       PrevPage As Object, _
                       PageOf As Object)
    Dim itmX As ListItem
    
    mwc.hProcess = hProcess         'Note process handle
    
    Set mwc.ListView = ListView     'Note control
    Set mwc.List = List
    Set mwc.NextPage = NextPage
    Set mwc.PrevPage = PrevPage
    Set mwc.PageOf = PageOf
    
    mwc.ActPage = 0                 'if at all, then display first page
    
    Set itmX = mwc.ListView.SelectedItem
    'calculate maximum number of pages in currently selected region
    mwc.MaxPage = Val("&H" & Mid$(itmX.SubItems(lvRegionSize), 3)) / 4096
End Sub
