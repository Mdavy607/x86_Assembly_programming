VERSION 4.00
Begin VB.Form frmMain 
   Caption         =   "MultiPython Controller"
   ClientHeight    =   2790
   ClientLeft      =   2580
   ClientTop       =   4080
   ClientWidth     =   4425
   Height          =   3195
   Left            =   2520
   LinkTopic       =   "Form1"
   ScaleHeight     =   2790
   ScaleWidth      =   4425
   Top             =   3735
   Width           =   4545
   Begin VB.CommandButton cmdExit 
      Caption         =   "&Exit"
      Height          =   315
      Left            =   3120
      TabIndex        =   9
      Top             =   2340
      Width           =   1155
   End
   Begin VB.TextBox txtSleep 
      Height          =   315
      Left            =   1380
      TabIndex        =   6
      Text            =   "500"
      Top             =   1860
      Width           =   555
   End
   Begin VB.CommandButton cmdColor 
      Caption         =   "Color"
      Height          =   315
      Left            =   60
      TabIndex        =   5
      Top             =   2340
      Width           =   1875
   End
   Begin VB.TextBox txtAngle 
      Height          =   315
      Left            =   1380
      TabIndex        =   3
      Text            =   "30"
      Top             =   1500
      Width           =   555
   End
   Begin VB.CommandButton cmdTerminate 
      Caption         =   "Terminate Thread"
      Enabled         =   0   'False
      Height          =   435
      Left            =   2460
      TabIndex        =   2
      Top             =   960
      Width           =   1875
   End
   Begin VB.CommandButton cmdStartNewThread 
      Caption         =   "Start New Thread"
      Height          =   435
      Left            =   60
      TabIndex        =   1
      Top             =   960
      Width           =   1875
   End
   Begin VB.ListBox lstThreads 
      Height          =   840
      Left            =   60
      TabIndex        =   0
      Top             =   60
      Width           =   4275
   End
   Begin VB.Label lblColor 
      Height          =   435
      Left            =   0
      TabIndex        =   8
      Top             =   2280
      Width           =   1995
   End
   Begin VB.Label Label2 
      Caption         =   "Sleep:"
      Height          =   255
      Left            =   60
      TabIndex        =   7
      Top             =   1920
      Width           =   1275
   End
   Begin MSComDlg.CommonDialog CommonDialog1 
      Left            =   2460
      Top             =   1860
      _Version        =   65536
      _ExtentX        =   847
      _ExtentY        =   847
      _StockProps     =   0
   End
   Begin VB.Label Label1 
      Caption         =   "Angle:"
      Height          =   255
      Left            =   60
      TabIndex        =   4
      Top             =   1560
      Width           =   555
   End
End
Attribute VB_Name = "frmMain"
Attribute VB_Creatable = False
Attribute VB_Exposed = False
Option Explicit

Private Declare Function CreateWindowThread Lib "MultiPle.dll" (ByVal lpCaption As String, ByVal cColor As Long, ByVal fAlpha As Single, ByVal lSleep As Long) As Long
Private Declare Sub CloseWindowThread Lib "MultiPle.dll" (ByVal hWnd As Long)

Private Declare Function IsWindow Lib "user32.dll" (ByVal hWnd&) As Integer
Private Declare Function GetWindowThreadProcessId Lib "user32.dll" (ByVal hWnd&, lpdwProcessId&) As Long
Private Declare Function SendMessageA Lib "user32.dll" (ByVal hWnd&, ByVal uMsg%, ByVal wParam&, ByVal lParam&) As Long

Dim NumWindows&


Private Sub cmdExit_Click()
    Me.Hide
    Unload Me
End Sub

Private Sub cmdColor_Click()
    On Error Resume Next
    
    CommonDialog1.CancelError = True
    CommonDialog1.Color = lblColor.BackColor
    Err = 0
    CommonDialog1.ShowColor
    If Err = 0 Then
        lblColor.BackColor = CommonDialog1.Color
    End If

End Sub
'Create new window, and therefore new threads
Private Sub cmdStartNewThread_Click()
    Dim strCaption$
    Dim lWnd&
    
    'Avoid reentrance by disabling the button
    cmdStartNewThread.Enabled = False
    'Set caption
    strCaption = "MultiPython " & NumWindows + 1
    NumWindows = NumWindows + 1
    'Create thread
    lWnd = CreateWindowThread(strCaption, ByVal CLng(lblColor.BackColor), ByVal CSng(txtAngle.Text), ByVal CLng(txtSleep.Text))
    'Handle and caption to Listbox
    lstThreads.AddItem strCaption
    lstThreads.ItemData(lstThreads.NewIndex) = lWnd
    cmdStartNewThread.Enabled = True
End Sub

'Close window selected from Listbox
Private Sub cmdTerminate_Click()
    Dim lWin&
    
    Screen.MousePointer = 11
    lWin& = lstThreads.ItemData(lstThreads.ListIndex)
    CloseWindowThread lWin
    cmdTerminate.Enabled = False
    lstThreads.RemoveItem lstThreads.ListIndex
    Screen.MousePointer = 0
End Sub

Private Sub Form_Load()
    ChDir App.Path
    lblColor.BackColor = RGB(0, 0, 0)
End Sub

'Close all windows still open
Private Sub Form_Unload(Cancel As Integer)
    Dim i&, lWin&
    For i = 0 To lstThreads.ListCount - 1
        lWin& = lstThreads.ItemData(i)
        CloseWindowThread lWin
    Next
End Sub

'When selecting a window from Listbox, check
'whether window is still active
Private Sub lstThreads_Click()
    cmdTerminate.Enabled = IsWindow(lstThreads.ItemData(lstThreads.ListIndex))
End Sub



