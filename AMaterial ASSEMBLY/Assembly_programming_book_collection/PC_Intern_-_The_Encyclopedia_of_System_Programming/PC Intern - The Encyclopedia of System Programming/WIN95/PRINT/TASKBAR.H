
// Include file for TaskBar.h

#ifndef __TASKBAR_H
#define __TASKBAR_H
BOOL TaskBarAddIcon( HWND  hControllingWnd, 
                     UINT  uWMTaskbar,
                     UINT  uTaskBarID, 
                     HICON hTaskBarIcon, 
                     LPSTR lpszTip );
BOOL TaskBarDeleteIcon( HWND  hControllingWnd, 
                        UINT  uTaskBarID );
BOOL TaskBarSetToolTip( HWND  hControllingWnd, 
                        UINT  uTaskBarID,
                        LPSTR lpszTip );
BOOL TaskBarSetIcon( HWND  hControllingWnd, 
                     UINT  uTaskBarID,
                     HICON hTaskBarIcon );
#endif


