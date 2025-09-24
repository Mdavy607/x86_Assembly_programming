VERSION 4.00
Begin VB.Form Form1 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "MemWalker"
   ClientHeight    =   6195
   ClientLeft      =   255
   ClientTop       =   1065
   ClientWidth     =   9405
   Height          =   6600
   Left            =   195
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6195
   ScaleWidth      =   9405
   ShowInTaskbar   =   0   'False
   Top             =   720
   Width           =   9525
   Begin VB.CommandButton NextPage 
      Caption         =   ">>"
      Enabled         =   0   'False
      Height          =   315
      Left            =   8760
      TabIndex        =   5
      Top             =   5760
      Width           =   555
   End
   Begin VB.CommandButton PrevPage 
      Caption         =   "<<"
      Enabled         =   0   'False
      Height          =   315
      Left            =   5340
      TabIndex        =   4
      Top             =   5760
      Width           =   555
   End
   Begin VB.ListBox List1 
      Enabled         =   0   'False
      BeginProperty Font 
         name            =   "Courier New"
         charset         =   0
         weight          =   400
         size            =   6.75
         underline       =   0   'False
         italic          =   0   'False
         strikethrough   =   0   'False
      EndProperty
      Height          =   5640
      Left            =   5340
      TabIndex        =   3
      Top             =   60
      Width           =   4035
   End
   Begin VB.CommandButton Update 
      Caption         =   "Update"
      Height          =   315
      Left            =   60
      TabIndex        =   2
      Top             =   5820
      Width           =   1215
   End
   Begin VB.PictureBox ProcessAndModule 
      Height          =   1815
      Left            =   0
      ScaleHeight     =   1755
      ScaleWidth      =   5235
      TabIndex        =   0
      Top             =   60
      Width           =   5295
   End
   Begin VB.PictureBox ListView1 
      BackColor       =   &H00C0C0C0&
      BeginProperty Font 
         name            =   "Courier New"
         charset         =   0
         weight          =   400
         size            =   6.75
         underline       =   0   'False
         italic          =   0   'False
         strikethrough   =   0   'False
      EndProperty
      Height          =   3795
      Left            =   0
      ScaleHeight     =   3735
      ScaleWidth      =   5235
      TabIndex        =   1
      Top             =   1920
      Width           =   5295
   End
   Begin VB.Label PageOf 
      Alignment       =   2  'Center
      Height          =   315
      Left            =   5940
      TabIndex        =   6
      Top             =   5760
      Width           =   2715
   End
End
Attribute VB_Name = "Form1"
Attribute VB_Creatable = False
Attribute VB_Exposed = False

'MemWalker.Frm   - Form for displaying a process's memory regions
'                  and their contents. Through abstraction by means of
'                  the MemWalkContext structure, you can fit this
'                  Form in other applications or in multiple page dialog
'                  boxes
'Created on   : 08.31.1995
'last update  : 09.05.1995
'Authors: Michael Tischer and Bruno Jennrich

Option Explicit

Dim CurProcessID As Long      'Process whose memory is displayed
Dim CurProcess As Long
'To design the application to be independent with regard to the
'output items, the corresponding controls are recorded in a
'MemWalkContext structure.

Dim mwc As MemWalkContext
Private Declare Function GetCurrentProcess Lib "KERNEL32" () As Long
Private Declare Function GetCurrentProcessId Lib "KERNEL32" () As Long

Private Sub Update_Click()
    GetProcessModules ProcessAndModule

    'Display memory card of current process
    CurProcessID = GetCurrentProcessId()
    CurProcess = GetCurrentProcess()
    List1.Clear

    MemWalk CurProcess, ListView1
End Sub

'Fill ListView with information about memory
Private Sub Form_Load()
    ChDir App.Path
    GetProcessModules ProcessAndModule
    CurProcessID = GetCurrentProcessId()
    CurProcess = GetCurrentProcess()
    MemWalk CurProcess, ListView1
End Sub
'Sort contents of ListView by clicked column
Private Sub ListView1_ColumnClick(ByVal ColumnHeader As ColumnHeader)
    'Specify column to be sorted
    ListView1.SortKey = ColumnHeader.Index - 1
    'sort once in ascending, once in descending order:
    ListView1.SortOrder = ListView1.SortOrder Xor 1
    'Launch sorting process:
    ListView1.Sorted = True
End Sub

Private Sub ListView1_ItemClick(ByVal Item As ListItem)
    'Initialize MemWalkerContext structure, so ShowMem can
    'set the status of the corresponding controls
    InitMemWalkContext mwc, CurProcess, _
                       ListView1, List1, NextPage, PrevPage, PageOf
    'Display contents of first memory page in the clicked region
    ShowMem mwc
End Sub
'display next memory page
Private Sub NextPage_Click()
    mwc.CurPage = mwc.CurPage + 1
    ShowMem mwc
End Sub
'display previous memory page
Private Sub PrevPage_Click()
    mwc.CurPage = mwc.CurPage - 1
    ShowMem mwc
End Sub
'Process or module was selected
Private Sub ProcessAndModule_NodeClick(ByVal Node As Node)
    On Error GoTo EndeProcMod:
    Dim dwProcessID&, hProcess&, pBase&, pBaseText$
    Dim p As Node                   'Father of selected TreeNode
    Dim itmX As ListItem            'Item of ListView containing
                                    'base address of a module
    
    Set p = Node.Parent             'Get father
    'If there is a father, then the node is a module
    With p
        dwProcessID = Val(.Tag)                 'Process of the module
        If ProcessIDIsValid(dwProcessID) Then   'Process still valid
            If dwProcessID <> CurProcessID Then 'New process?
                List1.Clear                     'Clear Mem list
                CurProcessID = dwProcessID
                CurProcess = OpenProcess(0, 0, dwProcessID)
                MemWalk CurProcess, ListView1   'Display memory of
            End If                              'new process
            
            pBase = Val(Node.Tag)               'Base address of module
            pBaseText = GetHex(pBase)
            'Find item with base address in memory card
            Set itmX = ListView1.FindItem(pBaseText)
            
            'Select item and enable ListView
            itmX.Selected = True
            ListView1.SetFocus
        Else
            MsgBox "Process is invalid"       'The process is invalid
            
            'Update processes and modules
            GetProcessModules ProcessAndModule

            'Display memory card of the current process
            CurProcessID = GetCurrentProcessId()
            CurProcess = GetCurrentProcess()
            List1.Clear
            
            MemWalk CurProcess, ListView1
        End If
    End With
    Exit Sub
EndeProcMod:
    'An error occurs if a selected TreeNode
    'turns out to be the node of a process
    
    dwProcessID = Val(Node.Tag)
    If ProcessIDIsValid(dwProcessID) Then   'Process valid?
        If CurProcessID <> dwProcessID Then 'New process?
            CurProcessID = dwProcessID
            CurProcess = OpenProcess(0, 0, dwProcessID)
            List1.Clear
            MemWalk CurProcess, ListView1
        End If
    Else
        MsgBox "Process is invalid"       'The process is invalid

        'Update processes and modules
        GetProcessModules ProcessAndModule

        'Display memory card of the current process
        CurProcessID = GetCurrentProcessId()
        CurProcess = GetCurrentProcess()
        List1.Clear

        MemWalk CurProcess, ListView1
    End If
    Exit Sub
End Sub
