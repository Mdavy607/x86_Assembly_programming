Attribute VB_Name = "Modul3"
'ToolHe2 - Interface functions for Toolhelp32
'Created on   : 08/12/1995
'Last update: 09/06/1995
'Authors       : Michael Tischer and Bruno Jennrich

Option Explicit

'OpenProcess for getting the process handle using process ID
Declare Function OpenProcess Lib "KERNEL32.DLL" _
                 (ByVal fdwAccess As Long, _
                 ByVal fInherit As Long, _
                 ByVal IDProcess As Long) As Long
'Converts a string ending in Chr$(0) into a VB string
Function GetSz(ByVal s As String)
    Dim i As Integer
    i = InStr(s, Chr$(0))
    If i <> 0 Then
        GetSz = Mid$(s, 1, i - 1)
    Else
        GetSz = s
    End If
End Function

'ProcessIDIsValid: Is the specified process still available?
'Parameter       : dwProcessID - ID of the process to be checked
'Return value    : = 0         - Process invalid
'                  <>0         - Process invalid
Function ProcessIDIsValid(dwProcessID As Long)
    Dim hSnapshot As Long           'Handle to ToolHelp snapshot
    Dim pe As PROCESSENTRY32        'Process information

    'Save current process state
    hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)

    'Initialize structure for running processes
    pe.dwSize = Len(pe)
    If Process32First(hSnapshot, pe) Then   'first process
        Do
            'Process ID identical to passed ID?
            If pe.th32ProcessID = dwProcessID Then
                'Free snapshot
                CloseHandle (hSnapshot)

                'Process still valid, exit function
                ProcessIDIsValid = True
                Exit Function
            End If
            'Otherwise check next process
        Loop Until Process32Next(hSnapshot, pe) = 0
    End If
    CloseHandle (hSnapshot)

    'ProcessID is invalid
    ProcessIDIsValid = False
End Function
'FillProcessList : Inserts all currently running processes and their modules
'                  in a TreeView
'Parameter       : Processes - Object handle of TreeView
Sub GetProcessModules(Processes As Object)
    Dim hSnapshot As Long           'Handle to Toolhelp snapshot
    Dim pe As PROCESSENTRY32        'Process information

    Processes.Nodes.Clear           'Clear TreeView

    'Save current process state
    hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)

    'Initialize structure for running processes
    pe.dwSize = Len(pe)

    If Process32First(hSnapshot, pe) Then 'first process
        Do
            Dim Node As Node
            'Move ID and EXE file to TreeView
            Set Node = Processes.Nodes.Add(, , "ID" & CStr(pe.th32ProcessID), GetSz(pe.szExeFile))

            'Move ID of process to Tag
            Node.Tag = pe.th32ProcessID
            GetModules Processes, pe.th32ProcessID
            'Continue until all processes have been run
        Loop Until Process32Next(hSnapshot, pe) = 0
    End If
    CloseHandle (hSnapshot)                'Free snapshot
End Sub
'GetModules : Make list of modules of a given process
'Parameter  : Modules    - Object handle of TreeView
'             ProcessID - ID of process, whose modules are to be
'                         listed
'Return value  : none
Sub GetModules(Processes As Object, ProcessID As Long)
    Dim hSnapshot As Long               'Handle to Toolhelp snapshot
    Dim m As MODULEENTRY32              'Module information

    'Create snapshot using modules
    hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, ProcessID)

    'Initialize structure for running the modules
    m.dwSize = Len(m)

    If Module32First(hSnapshot, m) <> 0 Then 'first module
        Do
            Dim Node As Node
            'Move module names to TreeView
            Set Node = Processes.Nodes.Add("ID" & CStr(ProcessID), tvwChild, "M" & CStr(ProcessID) & CStr(m.szModule), "Base: " & GetHex(m.modBaseAddr) & "  " & GetSz(m.szModule))

            'Note base address of node
            Node.Tag = m.modBaseAddr
            'Continue until all modules have been run
        Loop Until Module32Next(hSnapshot, m) = 0
    End If
    CloseHandle (hSnapshot)           'Free snapshot
End Sub


