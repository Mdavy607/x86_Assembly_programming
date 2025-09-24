/**********************************************************************/
/*                         P R O G R A M . C                          */
/*--------------------------------------------------------------------*/
/* Task    : Functions for selecting and creating a program           */
/*           group.                                                   */
/*--------------------------------------------------------------------*/
/* Authors       : Michael Tischer and Bruno Jennrich                 */
/* developed on  : 09/15/1995                                         */
/* last update   : 09/27/1995                                         */
/**********************************************************************/

#include <windows.h>
#include <shlobj.h>
#include <commctrl.h>

#include "enumfold.h"
#include "shortcut.h"

#include "resource.h"
#include "paintpic.h"

//----- Constants ------------------------------------------------------

#define CG_NOEDIT      0x00000001                       // No user input
#define CG_CREATEGROUP 0x00000002              // Create group directory
#define WM_GETGROUPS WM_USER + 1

//----- Typedefs -------------------------------------------------------

typedef struct tagCHOOSEGROUP
{ 
  HWND  hWnd;                       // Parent window of modal dialog box
  DWORD dwFlags;                                                // Flags
  LPSTR pszTitle;                                 // Title of dialog box
  DWORD dwError;                                  // error that occurred
  char szGroupName[ MAX_PATH ];               // Name of group directory
} CHOOSEGROUP;
typedef CHOOSEGROUP *PCHOOSEGROUP;

//----- Global Variables -----------------------------------------------

HTREEITEM hItemStack[ 20 ];          // Stack for parent objects of tree
HINSTANCE hInstModule;           // Dialog box is located in this module

/**********************************************************************/
/* EnumShellCallback - Callback function for enumerating Shell        */
/*                     objects                                        */
/*--------------------------------------------------------------------*/
/* Parameters:    lpFolder        - Address of IShellFolder inter-    */
/*                                  face of current object            */
/*                pszPath         - Pathname of object or NULL        */
/*                pszDisplayName  - DisplayName of object             */
/*                ulAttrib        - Attributes of object              */
/*                dwUser          - User data (TreeView handle)       */
/*                pidlPath        - PIDL of object (relative to       */
/*                                  Desktop)                          */
/*                pidl            - PIDL of object (relative to       */
/*                                  parent object)                    */
/*                iLevel          - Nesting level                     */
/* Return value : TRUE - continue enumerating objects of current      */
/*                       nesting level.                               */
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
  // Only folders or groups are accepted in TreeView of dialog       
  // box. Programs contained in the group that can be called are     
  // not included.            

  if( ulAttrib & SFGAO_FOLDER )     
  {
    HWND            hTree;                         // Handle of TreeView
    TV_INSERTSTRUCT tis;                      // for inserting new items
    SHFILEINFO      sfi;                      // For getting object info
    int             iIcon,                     // Indexes of object icon
                    iSelIcon;

    hTree = (HWND)dwUser;                      // Get handle of TreeView
    
    // Get index of icon in the System Image list ----------------------
    SHGetFileInfo( (LPSTR)pidlPath, 
                   0,
                   &sfi,
                   sizeof(sfi),
                   SHGFI_PIDL |
                   SHGFI_SMALLICON | 
                   SHGFI_SYSICONINDEX );
    iIcon = sfi.iIcon;

    SHGetFileInfo( (LPSTR)pidlPath, 
                   0,
                   &sfi,
                   sizeof(sfi),
                   SHGFI_PIDL |
                   SHGFI_SMALLICON | 
                   SHGFI_SELECTED |
                   SHGFI_SYSICONINDEX );
    iSelIcon = sfi.iIcon;

    // Based on iLevel, get parent item for new item                 ---
    // to be inserted  
    tis.hParent = iLevel ? hItemStack[ iLevel -1 ] : TVI_ROOT;

    tis.hInsertAfter = TVI_SORT;            // We need to sort the items

    // Item has text, icon and user data -------------------------------
    tis.item.mask = TVIF_TEXT | 
                    TVIF_IMAGE | 
                    TVIF_SELECTEDIMAGE |
                    TVIF_PARAM;
    
    tis.item.hItem  = NULL;               // I still don't know who I am
    tis.item.state = 0;           
    tis.item.stateMask = 0;     
    
    // Since the DisplayName of the top object is the                ---
    // path name of the program directory, it is replaced by         ---
    // "Program". At all other levels the DisplayName matches        ---
    // the name displayed in the Startup menu or in the              ---
    // program groups.                                               ---
    
    tis.item.pszText = ( iLevel == 0 ) ? "Program" : pszDisplayName;        
    tis.item.cchTextMax = lstrlen( tis.item.pszText );      

    tis.item.iImage         = iIcon;                    // Specify icons
    tis.item.iSelectedImage = iSelIcon;  
    tis.item.cChildren = 0;                               // No children
    
    // Allocate memory for path of current item. This                  -
    // memory will be released again in the TVN_DELETEITEM             -
    // notification.                                                   -
    tis.item.lParam = (long)malloc( lstrlen( pszPath ) + 1 );
    if( tis.item.lParam )
      lstrcpy( (LPSTR)tis.item.lParam, pszPath );

    // Insert item in TreeView and store handle of new item            -
    // in private stack so that this item can serve as parent          -
    // in subsequent calls of this callback.                           -
    hItemStack[ iLevel ] = ( HTREEITEM )SendMessage( hTree, 
                                                     TVM_INSERTITEM, 
                                                     0, 
                                                     (LPARAM)&tis); 
  }
  return TRUE;                     // continue enumerating Shell objects
}

/**********************************************************************/
/* FillTreeWithGroups - Fill specified TreeView with all              */
/*                      available program groups.                     */
/*--------------------------------------------------------------------*/
/* Parameters:    hTree - Handle of TreeView to be filled             */
/* Return value : none                                                */
/**********************************************************************/
void FillTreeWithGroups( HWND hTree )
{
  HIMAGELIST hImageList;                   // Handle of System ImageList
  SHFILEINFO sfi;                       // Structure for SHGetFileInfo()

  // first remove all items of TreeView --------------------------------
  SendMessage( hTree, 
               TVM_DELETEITEM, 
               0, 
               (LONG)TVI_ROOT ); 
  
  // Get handle of System ImageList ------------------------------------
  hImageList = (HIMAGELIST)SHGetFileInfo( "",       // no special object
                                          0,
                                          &sfi,
                                          sizeof( sfi ),
                                          SHGFI_PIDL | 
                                          SHGFI_SYSICONINDEX | 
                                          SHGFI_SMALLICON );
  
  if( hImageList )               // Make ImageList available to TreeView
    SendMessage( hTree, TVM_SETIMAGELIST, 0, (LONG)hImageList );

  // Enumerate program groups ------------------------------------------
  EnumFolders( CSIDL_PROGRAMS, EnumShellCallback, (LONG)hTree );
}

/**********************************************************************/
/* GetTreePath - Get whole pathname from the root of the tree         */
/*               to the specified TreeItem. The individual            */
/*               names are separated by "\".                          */
/*--------------------------------------------------------------------*/
/* Parameter :    hTree     - Handle of TreeView                      */
/*                hTI       - Handle of TreeItem up to where the      */
/*                            path is to be obtained.                 */
/*                pszBuffer - Address of buffer that receives         */
/*                            the path.                               */
/*                cbBuffer  - Size of buffer                          */
/*                iRevLevel - Reverse level of item specified in      */
/*                            hTI.                                    */
/* Return value : none                                                */
/*--------------------------------------------------------------------*/
/* Info : This function starts from a TreeItem and works              */
/*        recursively back to the root. Once there, the               */
/*        names of the items are copied to the passed buffer,         */
/*        with a backslash (\) attached to all of the items           */
/*        except the last one (iRevLevel=0).                          */
/**********************************************************************/
void GetTreePath( HWND      hTree,
                  HTREEITEM hTI,
                  LPSTR     pszBuffer,
                  int       cbBuffer,
                  int       iRevLevel )
{
  static int iPos = 0;                     // current position in buffer
  TV_ITEM tvi;                                       // current TreeItem

  // Get parent item of item specified in hTI --------------------------
  HTREEITEM hParent = (HTREEITEM) SendMessage( hTree, 
                                               TVM_GETNEXTITEM, 
                                               TVGN_PARENT, 
                                               (LONG)hTI );

  if( hParent )                        // work your way back to the root
    GetTreePath( hTree, 
                 hParent, 
                 pszBuffer, 
                 cbBuffer, 
                 iRevLevel + 1 );
  else iPos = 0;
  
  // Copy text of current TreeItem to buffer ---------------------------
  tvi.mask       = TVIF_TEXT;
  tvi.pszText    = &pszBuffer[ iPos ];
  tvi.cchTextMax = cbBuffer - iPos;
  tvi.hItem      = hTI;
  SendMessage( hTree, TVM_GETITEM, 0, (LONG)&tvi); 

  iPos = lstrlen( pszBuffer );                   // Get length of buffer
  
  if( ( iPos + 1 < cbBuffer ) && ( iRevLevel ) ) // still room for "\" ?
  {
    pszBuffer[ iPos++ ] = '\\';
    pszBuffer[ iPos   ] = '\0';
  }
}                   

/**********************************************************************/
/* UpdateSelection - Fill static text field with current              */
/*                   selected program group plus user                 */
/*                   input text.                                      */
/*--------------------------------------------------------------------*/
/* Parameters:    hWnd      - Handle of dialog box                    */
/* Return value : none                                                */
/**********************************************************************/
void UpdateSelection( HWND hWnd )
{
    char szGroup[ MAX_PATH * 2 + 1 ];
    char szEditName[ MAX_PATH ];
    HTREEITEM hSelItem;

    // Get current item ------------------------------------------------
    hSelItem = (HTREEITEM )SendMessage( GetDlgItem( hWnd, IDC_GROUPS ),
                                        TVM_GETNEXTITEM, 
                                        TVGN_CARET, 
                                        0 );

    // Get TreePath to root --------------------------------------------
    GetTreePath( GetDlgItem( hWnd, IDC_GROUPS ), 
                 hSelItem,
                 szGroup,
                 MAX_PATH,
                 0 );
    // Get group name input by user ------------------------------------
    SendMessage( GetDlgItem( hWnd, IDC_GROUPNAME ), 
                 WM_GETTEXT,
                 MAX_PATH,
                 (LPARAM)szEditName );
    
    if( lstrlen( szEditName ) )
    {
      lstrcat( szGroup, "\\" );
      lstrcat( szGroup, szEditName );
    }

    // Copy whole group names to text field ----------------------------
    SendMessage( GetDlgItem( hWnd, IDC_SELECTION ),
                 WM_SETTEXT,
                 0,
                 (LPARAM)szGroup );
}

/**********************************************************************/
/* DialogProc - Default dialog box function                           */
/*--------------------------------------------------------------------*/
/* Parameters:    Default parameters                                  */
/* Return value : Default return value                                */
/*--------------------------------------------------------------------*/
/* Info : The dialog box handled by this dialog function is           */
/*        called by ChooseGroup().                                    */
/**********************************************************************/
BOOL CALLBACK DialogProc( HWND hWnd, UINT uMsg, WPARAM wp, LPARAM lp )
{
  static PCHOOSEGROUP pCG = NULL;                  // Accepts address of
                                                // CHOOSEGROUP structure
  switch( uMsg )
  {
    // This message is the first of the messages processed by     
    // this procedure. The pCG pointer is initialized here, so       
    // that other messages can safely access this                      
    // pointer.
    case WM_INITDIALOG:
    {
      pCG = ( PCHOOSEGROUP ) lp;    // lp is specified in DialogBoxParam

      if( pCG->dwFlags & CG_NOEDIT )
      {
        // We need to select an existing group, without               --
        // giving the user the opportunity to create a new            --
        // (sub) group.                                               --
        
        // Hide input box and its label --------------------------------
        ShowWindow( GetDlgItem( hWnd, IDC_GROUPNAME ), SW_HIDE );
        ShowWindow( GetDlgItem( hWnd, IDC_GROUPNAMELABEL ), SW_HIDE );
      }

      // Give the dialog box a new title? ------------------------------
      if( pCG->pszTitle )
        SetWindowText( hWnd, pCG->pszTitle );
      
      // Set focus to TreeView -----------------------------------------
      SetFocus( GetDlgItem( hWnd, IDC_GROUPS ) ); 

      // A message for getting all program groups is POSTed            -
      // so that the dialog box can build itself                       -
      PostMessage( hWnd, WM_GETGROUPS, 0, 0 );
      return FALSE; 
    }
    break;

    // This message is POSTed in WM_INITDIALOG -------------------------
    case WM_GETGROUPS:
    {
      HTREEITEM hRoot;
      
      // Get all program groups ----------------------------------------
      FillTreeWithGroups( GetDlgItem( hWnd, IDC_GROUPS ) );
      
      // Select root item ----------------------------------------------
      hRoot = (HTREEITEM )SendMessage( GetDlgItem( hWnd, IDC_GROUPS ),
                                       TVM_GETNEXTITEM, 
                                       TVGN_ROOT, 
                                       0 );
      SendMessage( GetDlgItem( hWnd, IDC_GROUPS ), 
                   TVM_SELECTITEM, 
                   TVGN_CARET, 
                   (LPARAM)hRoot );
    }
    break;

    // WM_NOTIFY messages inform the dialog box about events in the
    // contained controls         
    case WM_NOTIFY:
      switch( LOWORD( wp ) )
      {
        case IDC_GROUPS:// The TreeView control has something to tell us
        {
          NM_TREEVIEW FAR *pnmtv;

          pnmtv = (NM_TREEVIEW FAR *) lp;            // Get message data
          
          switch( pnmtv->hdr.code )
          {
            case TVN_SELCHANGED:              // Change the current item
              UpdateSelection( hWnd ); 
            break;
            case TVN_DELETEITEM:                // Item has been deleted
              // Release memory for path specification -----------------
              if( pnmtv->itemOld.lParam )              
                free( (LPVOID)pnmtv->itemOld.lParam );
            break;
          }
        }
      }
    break;

    // Respond to pressing of buttons ----------------------------------
    case WM_COMMAND:
      switch( LOWORD( wp ) )
      {
        case IDC_GROUPNAME:
          if( HIWORD( wp )==EN_CHANGE )
            UpdateSelection( hWnd );
        break;
        case IDCANCEL:          // on cancel exit dialog box immediately
          EndDialog( hWnd, 0 );
        break;

        case IDOK:
        {
          TV_ITEM tvi;

          // get current item ------------------------------------------
          tvi.hItem = (HTREEITEM )SendMessage( 
                                         GetDlgItem( hWnd, IDC_GROUPS ),
                                         TVM_GETNEXTITEM, 
                                         TVGN_CARET, 0 );
          if( tvi.hItem )
          {
            tvi.mask = TVIF_PARAM;
            SendMessage( GetDlgItem( hWnd, IDC_GROUPS ), 
                         TVM_GETITEM,     
                         0, (LPARAM)&tvi );
            
            if( tvi.lParam )
            {
              lstrcpy( pCG->szGroupName, (LPSTR)tvi.lParam );
              lstrcat( pCG->szGroupName, "\\" );

              SendMessage( GetDlgItem( hWnd, IDC_GROUPNAME ),
                           WM_GETTEXT,
                           MAX_PATH - lstrlen(pCG->szGroupName),
                           ( LPARAM ) &pCG->szGroupName[
                                           lstrlen(pCG->szGroupName)] );
              
              // Create the new group right away ? ---------------------
              if( pCG->dwFlags & CG_CREATEGROUP )
              {
                char szProgramPath[ MAX_PATH ];
                LPITEMIDLIST pidl;

                SetLastError( 0 );                       // Delete error
              
                // Create program group directory ----------------------
                CreateDirectory( pCG->szGroupName, NULL );
                pCG->dwError = GetLastError();

                // Error creating directory? ---------------------------
                if( ( pCG->dwError != 0 ) && 
                    ( pCG->dwError != ERROR_ALREADY_EXISTS ) )
                {
                  MessageBox( hWnd, 
                              "Error creating the directory",
                              "Error",
                              0 );
                  EndDialog( hWnd, FALSE );
                  break;
                }

                // To display the changes in the program groups,        
                // the Shell must be informed that the basic file   
                // structure has changed. For this purpose, the    
                // Shell is informed that something has happened      
                // in the root directory of the program group.
                if( SUCCEEDED( SHGetSpecialFolderLocation( NULL, 
                                                      CSIDL_PROGRAMS, &
                                                      pidl ) ) )
                {
                  // Get path of program group directory. --------------
                  SHGetPathFromIDList( pidl, szProgramPath );
                  
                  // Notify of changes --------------------------------- 
                  SHChangeNotify( SHCNE_UPDATEDIR,
                                 SHCNF_FLUSH | SHCNF_PATH,
                                 (LPVOID)szProgramPath,
                                 0 );
                  CoTaskMemFree( (LPVOID)pidl );
                }
              }
            }
          }
          EndDialog( hWnd, TRUE );
        }
        break;
      }
    break;
    case WM_PAINT:
      // Draw PCI bitmap
      PaintPicture( (HINSTANCE)GetWindowLong( hWnd, GWL_HINSTANCE ),
                     hWnd,
                     IDB_PCI, 
                     GetDlgItem( hWnd, IDC_PCIPICTURE ) );
    break;
  }
  return FALSE;
}

/**********************************************************************/
/* ChooseGroup - Selection or creation of a program group             */
/*--------------------------------------------------------------------*/
/* Parameters:    pCG - Address of an initialized CHOOSEGROUP         */
/*                      structure.                                    */
/* Return value : TRUE  - User selected OK and requested operation    */
/*                        was executed properly                       */
/*                FALSE - User selected Cancel or error               */
/*                        (s. pGC->dwError)                           */
/*--------------------------------------------------------------------*/
/* Info : The dialog box handled by this dialog function is           */
/*        called by ChooseGroup().                                    */
/**********************************************************************/
BOOL ChooseGroup( PCHOOSEGROUP pCG )
{
  BOOL bRetVal;
  HRESULT hrCoInit;

  InitCommonControls();        // Initialize Common Controls in any case
  
  hrCoInit = CoInitialize( NULL );                     // Initialize OLE

  // Display dialog box         ----------------------------------------
  bRetVal = DialogBoxParam( hInstModule, 
                            MAKEINTRESOURCE( IDD_CHOOSEGROUP ), 
                            pCG->hWnd, 
                            DialogProc,
                            (LPARAM)pCG );
  
  // If CoInitialize() was called by this function for the first time,--
  // it means that hrCoInit doesn't contain any errors. Therefore,    --
  // OLE must be uninitialized here again.                            --
  if( SUCCEEDED( hrCoInit ) ) CoUninitialize();
  return bRetVal;
}

/**********************************************************************/
/* WinMain - Start function                                           */
/*--------------------------------------------------------------------*/
/* Parameter:  default parameters                                     */
/* Return value: default return value                                 */
/**********************************************************************/
int WINAPI WinMain( HINSTANCE hInst, 
                    HINSTANCE hInstPrev, 
                    LPSTR     lpszCommand, 
                    int       nCmdShow )
{
  CHOOSEGROUP CG;
  
  // Note module instance, to swap ChooseGroup() to DLL if necessary ---
  hInstModule = hInst; 
          
  
  CG.hWnd = NULL;
  CG.dwFlags = CG_CREATEGROUP;
  CG.pszTitle = 0;

  if( ChooseGroup( &CG ) )                               // Select group
  {
    char szShortCut[ MAX_PATH ];
    char szApplication[ MAX_PATH ];         // application to be started
    char szAppDir[ MAX_PATH ];                  // application directory
    LPSTR pszAppArgs = "";                            // Dummy arguments
     
    // Create shortcuts to this program --------------------------------
    GetModuleFileName( hInst, szApplication, sizeof( szApplication ) );
    GetCurrentDirectory( sizeof( szAppDir ), szAppDir );

    // Create three shortcuts in selected or created group -------------
    lstrcpy( szShortCut, CG.szGroupName );
    lstrcat( szShortCut, "\\Shortcut1.LNK");
    CreateShortcut( szApplication, pszAppArgs, 
                    szShortCut, szAppDir, SW_SHOW );

    lstrcpy( szShortCut, CG.szGroupName );
    lstrcat( szShortCut, "\\ Shortcut2.LNK");
    CreateShortcut( szApplication, pszAppArgs, 
                    szShortCut, szAppDir, SW_SHOW );
            
    lstrcpy( szShortCut, CG.szGroupName );
    lstrcat( szShortCut, "\\ Shortcut3.LNK");
    CreateShortcut( szApplication, pszAppArgs, 
                    szShortCut, szAppDir, SW_SHOW );
  }
  return 0;
}
