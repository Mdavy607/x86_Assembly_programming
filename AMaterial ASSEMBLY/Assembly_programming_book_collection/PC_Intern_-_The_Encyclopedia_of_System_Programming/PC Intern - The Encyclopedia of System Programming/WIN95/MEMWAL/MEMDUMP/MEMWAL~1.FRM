VERSION 4.00
Begin VB.Form Form1 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "MemWalker"
   ClientHeight    =   6195
   ClientLeft      =   990
   ClientTop       =   1155
   ClientWidth     =   9405
   Height          =   6600
   Left            =   930
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6195
   ScaleWidth      =   9405
   ShowInTaskbar   =   0   'False
   Top             =   810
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
   Begin ComctlLib.TreeView ProcessAndModule 
      Height          =   1815
      Left            =   0
      TabIndex        =   0
      Top             =   60
      Width           =   5295
      _Version        =   65536
      _ExtentX        =   9340
      _ExtentY        =   3201
      _StockProps     =   196
      BorderStyle     =   1
      ImageList       =   ""
      Indentation     =   176
      LabelEdit       =   1
      LineStyle       =   1
      PathSeparator   =   "\"
      Style           =   7
   End
   Begin VB.Label PageOf 
      Alignment       =   2  'Center
      Height          =   315
      Left            =   5940
      TabIndex        =   6
      Top             =   5760
      Width           =   2715
   End
   Begin ComctlLib.ListView ListView1 
      Height          =   3795
      Left            =   0
      TabIndex        =   1
      Top             =   1920
      Width           =   5295
      _Version        =   65536
      _ExtentX        =   9340
      _ExtentY        =   6694
      _StockProps     =   205
      BackColor       =   12632256
      BeginProperty Font {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         name            =   "Courier New"
         charset         =   0
         weight          =   400
         size            =   6.75
         underline       =   0   'False
         italic          =   0   'False
         strikethrough   =   0   'False
      EndProperty
      BorderStyle     =   1
      Icons           =   ""
      LabelEdit       =   1
      SmallIcons      =   ""
      View            =   3
      NumItems        =   9
      i1              =   "MemWalker.frx":0000
      i2              =   "MemWalker.frx":00AA
      i3              =   "MemWalker.frx":0154
      i4              =   "MemWalker.frx":01FA
      i5              =   "MemWalker.frx":02A0
      i6              =   "MemWalker.frx":0346
      i7              =   "MemWalker.frx":03EC
      i8              =   "MemWalker.frx":0492
      i9              =   "MemWalker.frx":0538
   End
End
Attribute VB_Name = "Form1"
Attribute VB_Creatable = False
Attribute VB_Exposed = False
'MemWalker.Frm   - Form for displaying a process's memory regions
'                  and their contents. Through abstraction
'                  using the MemWalkContext structure, you can fit
'                  this form in other applications or in multiple page dialog
'                  boxes
'Created on   : 08/31/1995
'Last update: 09/05/1995
'Authors : Michael Tischer and Bruno Jennrich

Option Explicit

Dim ActProcessID As Long      'Process whose memory is displayed
Dim ActProcess As Long
'To design the application independently with regard to the
'output items, the corresponding controls are stored in a
'MemWalkContext structure.

Dim mwc As MemWalkContext
Private Declare Function GetCurrentProcess Lib "KERNEL32" () As Long
Private Declare Function GetCurrentProcessId Lib "KERNEL32" () As Long


'Fill ListView with information about memory
Private Sub Form_Load()
    ChDir App.Path
    GetProcessModules ProcessAndModule
    ActProcessID = GetCurrentProcessId()
    ActProcess = GetCurrentProcess()
    MemWalk ActProcess, ListView1
End Sub
'Sort contents of Listview by clicked column
Private Sub ListView1_ColumnClick(ByVal ColumnHeader As ColumnHeader)
    'Specify column to be sorted
    ListView1.SortKey = ColumnHeader.Index - 1
    'sort in ascending order, then in descending order:
    ListView1.SortOrder = ListView1.SortOrder Xor 1
    'Begin sorting procedure:
    ListView1.Sorted = True
End Sub

Private Sub ListView1_ItemClick(ByVal Item As ListItem)
    'Initialize MemWalkerContext structure, so that ShowMem
    'can set the status of the corresponding controls
    InitMemWalkContext mwc, ActProcess, _
                       ListView1, List1, NextPage, PrevPage, PageOf
    'Display contents of the first memory page in the clicked region
    ShowMem mwc
End Sub
'display next memory page
Private Sub NextPage_Click()
    mwc.ActPage = mwc.ActPage + 1
    ShowMem mwc
End Sub
'display previous memory page
Private Sub PrevPage_Click()
    mwc.ActPage = mwc.ActPage - 1
    ShowMem mwc
End Sub
'Process or module was selected
Private Sub ProcessAndModule_NodeClick(ByVal Node As Node)
    On Error GoTo EndeProcMod:
    Dim dwProcessID&, hProcess&, pBase&, pBaseText$
    Dim p As Node                   'Father of the selected TreeNode
    Dim itmX As ListItem            'Item of ListView containing the base address
                                    'of a module
    
    Set p = Node.Parent             'Get father
    'If there is a father, the node is a module
    With p
        dwProcessID = Val(.Tag)                 'Process of the module
        If ProcessIDIsValid(dwProcessID) Then   'Process still valid
            If dwProcessID <> ActProcessID Then 'New process?
                List1.Clear                     'Clear Mem list
                ActProcessID = dwProcessID
                ActProcess = OpenProcess(0, 0, dwProcessID)
                MemWalk ActProcess, ListView1   'Display memory of
            End If                              'the new process
            
            pBase = Val(Node.Tag)               'Base address of the module
            pBaseText = GetHex(pBase)
            'Find item with base address in memory card
            Set itmX = ListView1.FindItem(pBaseText)
            
            'Select item and activate ListView
            itmX.Selected = True
            ListView1.SetFocus
        Else
            MsgBox "Process is invalid"       'The process is invalid
            
            'Update processes and modules
            GetProcessModules ProcessAndModule

            'Display memory card of the current process
            ActProcessID = GetCurrentProcessId()
            ActProcess = GetCurrentProcess()
            List1.Clear
            
            MemWalk ActProcess, ListView1
        End If
    End With
    Exit Sub
EndeProcMod:
    'An error occurs if the selected
    'TreeNode is the node of a process
    
    dwProcessID = Val(Node.Tag)
    If ProcessIDIsValid(dwProcessID) Then   'Process valid?
        If ActProcessID <> dwProcessID Then 'New process?
            ActProcessID = dwProcessID
            ActProcess = OpenProcess(0, 0, dwProcessID)
            List1.Clear
            MemWalk ActProcess, ListView1
        End If
    Else
        MsgBox "Process is invalid"       'The process is invalid

        'Update processes and modules
        GetProcessModules ProcessAndModule

        'Display memory card of the current process
        ActProcessID = GetCurrentProcessId()
        ActProcess = GetCurrentProcess()
        List1.Clear

        MemWalk ActProcess, ListView1
    End If
    Exit Sub
End Sub

Private Sub Update_Click()
    
    GetProcessModules ProcessAndModule

    ' Show memory for current process
    ActProcessID = GetCurrentProcessId()
    ActProcess = GetCurrentProcess()
    List1.Clear

    MemWalk ActProcess, ListView1

End Sub


