Attribute VB_Name = "Module3"
'ToolHe2 - Interface Functions for Toolhelp32
'Created on   : 08.12.1995
'last update: 09.06.1995
'Authors       : Michael Tischer and Bruno Jennrich

Option Explicit

'OpenProcess for getting the process handle via process ID
Declare Function OpenProcess Lib "KERNEL32.DLL" _
                 (ByVal fdwAccess As Long, _
                 ByVal fInherit As Long, _
                 ByVal IDProcess As Long) As Long
'Converts a string terminated with Chr$(0) into a VB string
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
'Parameter       : dwProcessID - ID of process to be checked
'Return value    : = 0         - Process invalid
'                  <>0         - Process invalid
Function ProcessIDIsValid(dwProcessID As Long)
    Dim hSnapshot As Long           'Handle to ToolHelp snapshot
    Dim pe As PROCESSENTRY32        'Process information

    'save current process state
    hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)

    'Initialize structure for browsing the processes
    pe.dwSize = Len(pe)
    If Process32First(hSnapshot, pe) Then   'first process
        Do
            'Process ID identical to passed ID?
            If pe.th32ProcessID = dwProcessID Then
                'release snapshot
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
'                  into a TreeView
'Parameter       : Processes - Object handle of TreeView
Sub GetProcessModules(Processes As Object)
    Dim hSnapshot As Long           'Handle to Toolhelp snapshot
    Dim pe As PROCESSENTRY32        'Process information

    Processes.Nodes.Clear           'Clear TreeView
    'save current process state
    hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)

    'Initialize structure for browsing the processes
    pe.dwSize = Len(pe)

    If Process32First(hSnapshot, pe) Then 'first process
        Do
            Dim Node As Node
            'Transfer ID and EXE file to TreeView
            Set Node = Processes.Nodes.Add(, , "ID" & CStr(pe.th32ProcessID), GetSz(pe.szExeFile))

            'Transfer process ID to Tag
            Node.Tag = pe.th32ProcessID
            GetModules Processes, pe.th32ProcessID
            'Continue until all processes have been browsed
        Loop Until Process32Next(hSnapshot, pe) = 0
    End If
    CloseHandle (hSnapshot)                'release Snapshot
End Sub
'GetModules : Put together list of modules of a given process
'Parameter  : Module    - Object handle of TreeView
'             ProcessID - ID of process whose modules are to
'                         be listed
'Return value  : none
Sub GetModules(Processes As Object, ProcessID As Long)
    Dim hSnapshot As Long               'Handle to Toolhelp snapshot
    Dim m As MODULEENTRY32              'Module information

    'Create snapshot through modules
    hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, ProcessID)

    'Initialize structure for browsing the modules
    m.dwSize = Len(m)

    If Module32First(hSnapshot, m) <> 0 Then 'first module
        Do
            Dim Node As Node
            'Transfer module names to TreeView
            Set Node = Processes.Nodes.Add("ID" & CStr(ProcessID), tvwChild, "M" & CStr(ProcessID) & CStr(m.szModule), "Base: " & GetHex(m.modBaseAddr) & "  " & GetSz(m.szModule))

            'Note base address of node
            Node.Tag = m.modBaseAddr
            'Continue until all the modules have been browsed
        Loop Until Module32Next(hSnapshot, m) = 0
    End If
    CloseHandle (hSnapshot)           'release snapshot
End Sub


