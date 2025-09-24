/**********************************************************************/
/*                         C O N T R O L . C                          */
/*--------------------------------------------------------------------*/
/* Task    : Display of Control Panel applications in a ListView      */
/*--------------------------------------------------------------------*/
/* Authors       : Michael Tischer and Bruno Jennrich                 */
/* developed on  : 09/15/1995                                         */
/* last update   : 09/27/1995                                         */
/**********************************************************************/
#include <windows.h>
#include <shlobj.h>
#include <commctrl.h>

#include "enumfold.h"
#include "resource.h"


//----- Constants ------------------------------------------------------
#define WM_CONTROLAPPLETS WM_USER + 1

/**********************************************************************/
/* EnumShellCallback - Callback function for enumerating Shell        */
/*                     objects                                        */
/*--------------------------------------------------------------------*/
/* Parameters:    lpFolder        - Address of IShellFolder inter-    */
/*                                  face of current object            */
/*                pszPath         - Path name of object or NULL       */
/*                pszDisplayName  - DisplayName of object             */
/*                ulAttrib        - Attributes of object              */
/*                dwUser          - User data (ListView handle)       */
/*                pidlPath        - PIDL of object (relative to       */
/*                                  Desktop)                          */
/*                pidl            - PIDL of object (relative to       */
/*                                  parent object)                    */
/*                iLevel          - Nesting level                     */
/* Return value : TRUE  - enumerate other objects of current          */
/*                        nesting level.                              */
/*                FALSE - continue at parent level                    */
/**********************************************************************/
BOOL WINAPI EnumShellCallback( LPSHELLFOLDER lpFolder,
                               PSTR          pszPath, 
                               PSTR          pszDisplayName,
                               DWORD         ulAttrib,
                               DWORD         dwUser,
                               LPITEMIDLIST  pidlPath,
                               LPITEMIDLIST  pidl,
                               int           iLevel )
{
  LV_ITEM    lvi;                // Structure for adding a ListView item
  SHFILEINFO sfi;            // Structure for object or file information

  
  // The first passed object is the "Control Panel" folder.        -----
  // However, we won't add this one to the ListView.               -----
  if( iLevel == 0 ) return TRUE; 

  // Get index of object icon within the System Image list -------------
  SHGetFileInfo( (LPSTR)pidlPath,
                 0,
                 &sfi,
                 sizeof(sfi),
                 SHGFI_PIDL |
                 SHGFI_SYSICONINDEX );

  // Prepare structure for adding the item.                -------------
  // Item has text, icon and user data.                    -------------
  lvi.mask       = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
  lvi.iItem      = 0;           
  lvi.iSubItem   = 0;
  lvi.state      = 0;        
  lvi.stateMask  = 0;    
  lvi.pszText    = pszDisplayName;                    // In ListView the     
  lvi.cchTextMax = lstrlen( pszDisplayName );// DisplayName is displayed
  lvi.iImage     = sfi.iIcon;                       // Assign icon index
  
  // The pathname of the object is saved in lParam. For this          --
  // purpose, the address of a buffer is placed in lParam. However,   --
  // later this buffer must be released by the ListView notification  --
  // LVM_DELETEITEM.                                                  --
  lvi.lParam     = (long)malloc( lstrlen( pszPath ) + 1 );       
  if( lvi.lParam ) lstrcpy( ( LPSTR )lvi.lParam, pszPath );

  // Add item to ListView. The handle of the ListView is passed in   ---
  // dwUser.                                                         ---
  SendMessage( (HWND) dwUser, LVM_INSERTITEM, 0, (LONG)(LPVOID)&lvi ); 
  return TRUE;
}

/**********************************************************************/
/* FillListWithControlApplets - Fill given ListView with objects of   */
/*                              the Control Panel                     */
/*--------------------------------------------------------------------*/
/* Parameter :    hList - Handle of ListView control to be filled     */
/* Return value : none                                                */
/**********************************************************************/
void FillListWithControlApplets( HWND hList )
{
  HIMAGELIST hImageList;
  SHFILEINFO sfi;
  
  // Delete all previous items of the ListView           ---------------
  SendMessage( hList, LVM_DELETEALLITEMS, 0, 0 ); 
  
  // Get handle of System Image list with small icons            -------
  hImageList = (HIMAGELIST)SHGetFileInfo( "",
                                          0,
                                          &sfi,
                                          sizeof(sfi),
                                          SHGFI_PIDL |
                                          SHGFI_SMALLICON |
                                          SHGFI_SYSICONINDEX );
  
  // Pass Image List to ListView. Since the ListView automatically    --
  // deletes the ImageLists assigned to it, they must be deselected   --
  // again before destroying the ListView, since otherwise the        --
  // System Image lists will be destroyed, meaning no more icons      --
  // will be displayed throughout the system.                         --
  SendMessage( hList, LVM_SETIMAGELIST, LVSIL_SMALL, (LONG)hImageList );
  
  // Get handle of System Image list with normal icons            ------
  hImageList = (HIMAGELIST)SHGetFileInfo( "",
                                          0,
                                          &sfi,
                                          sizeof(sfi),
                                          SHGFI_PIDL |
                                          SHGFI_ICON | 
                                          SHGFI_SYSICONINDEX | 
                                          SHGFI_ICONLOCATION );
  
  // Pass Image List to ListView ---------------------------------------
  SendMessage( hList, LVM_SETIMAGELIST, LVSIL_NORMAL, (LONG)hImageList);

  // Enumerate Control Panel applets -----------------------------------
  EnumFolders( CSIDL_CONTROLS, EnumShellCallback, (DWORD)hList );
}

/**********************************************************************/
/* StartControlApplet - Start Control Panel applet selected in        */
/*                      ListView.                                     */
/*--------------------------------------------------------------------*/
/* Parameters:    hWnd - Handle of dialog box containing the          */
/*                       ListView.                                    */
/* Return value : none                                                */
/**********************************************************************/
void StartControlApplet( HWND hWnd )
{
  LV_ITEM lvi;
  char szDisplayName[MAX_PATH];
  char szPath[MAX_PATH];
  
  // Get index of current item                                       ---
  // Logic: Browse entire list (LVNI_ALL),                           ---
  //        starting from first item (-1) to                         ---
  //        the first selected item (LVNI_FOCUSED)                   ---
  lvi.iItem = ( int )SendMessage( GetDlgItem( hWnd, 
                                              IDC_APPLETS ), 
                                  LVM_GETNEXTITEM, 
                                  (WPARAM)-1, 
                                  MAKELPARAM( LVNI_ALL | 
                                              LVNI_FOCUSED,
                                              0 ) );
  
  // Text and user data required from selected             
  // item    
  lvi.mask = LVIF_TEXT | LVIF_PARAM;
  lvi.iSubItem = 0;                                       // No subitems

  lvi.pszText = szDisplayName;
  lvi.cchTextMax = sizeof( szDisplayName );
  
  // Gather data from selected item ------------------------------------
  SendMessage( GetDlgItem( hWnd, IDC_APPLETS ), 
               LVM_GETITEM, 
               lvi.iItem, 
               (LONG)&lvi );
  
  // The following call is sent to execute a Control Panel           ---
  // application: Control.EXE "ObjectPath ObjectDisplayName"         ---

  szPath[0]='\0';  
  if( lvi.lParam ) lstrcat( szPath, (LPSTR)lvi.lParam );                                
  lstrcat( szPath, " " );                                
  lstrcat( szPath, szDisplayName );                                
  
  ShellExecute( hWnd,                             // Execute CONTROL.EXE
                NULL, 
                "control.exe", 
                szPath, 
                NULL, 
                SW_SHOW );
}

/**********************************************************************/
/* DialogProc - Default dialog box function                           */
/*--------------------------------------------------------------------*/
/* Parameters:    Default parameters                                  */
/* Return value : Default return value                                */
/**********************************************************************/
BOOL CALLBACK DialogProc( HWND hWnd, UINT uMsg, WPARAM wp, LPARAM lp )
{
  switch( uMsg )
  {
    case WM_INITDIALOG:
      // Allow dialog box to be built. By POSTing the following      ---
      // message, the Control Applets won't be enumerated until      ---
      // after dialog box is built.                                  ---
      PostMessage( hWnd, WM_CONTROLAPPLETS, 0, 0 );
    break;
    case WM_CONTROLAPPLETS:
      // Add all Control Panel applets to ListView ---------------------
      FillListWithControlApplets( GetDlgItem( hWnd, IDC_APPLETS ) );
    break;
    case WM_DESTROY:
      // At this point in time, the controls are still completely    ---
      // intact. Since the ListView control automatically deletes    ---
      // the Image Lists assigned to it, they must be deselected.    ---
      // (Deleting the System Image lists would result in the        ---
      // Explorer and Shell no longer being able to display icons).  ---
      SendMessage( GetDlgItem( hWnd, IDC_APPLETS ), 
                   LVM_SETIMAGELIST, 
                   LVSIL_SMALL, 
                   (LONG)0 );    

      SendMessage( GetDlgItem( hWnd, IDC_APPLETS ), 
                   LVM_SETIMAGELIST, 
                   LVSIL_NORMAL, 
                   (LONG)0 );    
    break;

    // Edit notifications of the controls.               ---------------
    case WM_NOTIFY:
      switch( LOWORD( wp ) )
      {
        case IDC_APPLETS:             // Edit action of ListView control
        {
          NM_LISTVIEW FAR *pnmtv;
          pnmtv = (NM_LISTVIEW FAR *) lp;

          switch( pnmtv->hdr.code )                     // Which action?
          {
            // If an item has been selected, the corresponding        --
            // Control Panel application can also be started          --
            case LVN_ITEMCHANGED:
              EnableWindow( GetDlgItem( hWnd, IDC_EXECUTE ), TRUE );
            break;
            case NM_DBLCLK:                              // Double-click
              StartControlApplet( hWnd );
            break;
            case LVN_DELETEITEM:
              // ListView item has been deleted. Now all we have      --
              // to do is release the memory whose address was        --
              // saved in lParam.                                     --
              if( pnmtv->lParam ) free( (void*)pnmtv->lParam );
            break;
          }
        }
      }
    break;
    case WM_COMMAND:                        // Which button was pressed?
      switch( wp )
      {
        case IDC_EXECUTE:
          StartControlApplet( hWnd );
        break;
        case IDCANCEL:
          EndDialog( hWnd, 0 );
        break;
      }
    break;
  }
  return FALSE;
}

/**********************************************************************/
/* WinMain - Start function                                           */
/*--------------------------------------------------------------------*/
/* Parameters:    Default parameters                                  */
/* Return value : Default return value                                */
/**********************************************************************/
int WINAPI WinMain( HINSTANCE hInst, 
                    HINSTANCE hInstPrev, 
                    LPSTR     lpszCommand, 
                    int       nCmdShow )
{
  InitCommonControls();                     // Initialize CommonControls
  CoInitialize( NULL );                                // Initialize OLE
  DialogBox( hInst,                                   // Call dialog box
             MAKEINTRESOURCE( IDD_CONTROLPANEL ), 
             NULL, 
             DialogProc );
  CoUninitialize();                                     // Uninstall OLE
  return 0;
}
