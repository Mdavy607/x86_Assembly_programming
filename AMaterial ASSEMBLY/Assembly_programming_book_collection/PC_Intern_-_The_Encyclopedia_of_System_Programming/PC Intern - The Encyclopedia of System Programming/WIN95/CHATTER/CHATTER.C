/**********************************************************************/
/*                           C H A T T E R . C                        */
/*--------------------------------------------------------------------*/
/*   Task..........: Chat program via ISDN using                      */
/*                   ISDNFS.DLL                                       */
/*--------------------------------------------------------------------*/
/*   Authors.......: Michael Tischer & Bruno Jennrich                 */
/*   developed on .: 04/20/1995                                       */
/*   last update   : 11/02/1995                                       */
/*--------------------------------------------------------------------*/
/*   Compiler......: Only VC++ 1.5 !                                  */
/**********************************************************************/
                                                                     
/**- Stringent type checking ----------------------------------------**/
#define STRICT
                                                                    
/**- Include files --------------------------------------------------**/                                                                   
#include <windows.h>
#include <ctype.h>
#include "ctl3d.h"                                 /* 3D dialog boxes */
#include "resource.h"                              /* IDs of controls */
#include "isdnfs.h"        /* Structures and prototypes of ISDNFS.DLL */

/**- Global Variables -----------------------------------------------**/

LPCAPIAPP lpApp;                                  /* ISDN application */
LPDCHANNEL lpDChannel;                                   /* D Channel */
LPBCHANNEL lpBChannel;                                   /* B Channel */
                                               
/**********************************************************************/
/*   Function....: AddStatus                                          */
/*--------------------------------------------------------------------*/
/*   Task........: Adds Statustext to IDC_STATUS Listbox and          */
/*                 allows max. 200 list items                         */
/*   Parameters..: hDlg   - Window containing Listbox                 */
/*                 lpText - Text to be added                          */
/*   Return value: none                                               */
/**********************************************************************/
void AddStatus( HWND hDlg, LPSTR lpText )
{
                         /* With more than 200 items, delete top item */
  if( SendDlgItemMessage( hDlg, 
                          IDC_STATUS, 
                          LB_GETCOUNT, 
                          0, 
                          0L ) > 200 )
    SendDlgItemMessage( hDlg, 
                        IDC_STATUS, 
                        LB_DELETESTRING, 
                        0, 
                        0L );
                                                          /* Add text */
  SendDlgItemMessage( hDlg, 
                      IDC_STATUS, 
                      LB_ADDSTRING, 
                      0, 
                      ( LONG )lpText );  
                        /* make last inserted text focus of attention */
  SendDlgItemMessage( hDlg, 
                      IDC_STATUS, 
                      LB_SETTOPINDEX, 
                      ( int )SendDlgItemMessage( hDlg, 
                                                 IDC_STATUS, 
                                                 LB_GETCOUNT, 
                                                 0, 
                                                 0L ) - 1, 
                      0L );
}
                    
/**********************************************************************/
/*   Function....: AddMessage                                         */
/*--------------------------------------------------------------------*/
/*   Tasks.......: Adds message to IDC_MESSAGES Listbox and           */
/*                 allows max. 300 list items                         */
/*   Parameters..: hDlg   - Window containing the listbox             */
/*                 lpText - Message to be added                       */
/*   Return value: none                                               */
/*   Information.: To distinguish between sent and received           */
/*                 messages, the OWNRDRAW mechanism of a              */
/*                 Listbox gives them different                       */
/*                 colors.                                            */
/**********************************************************************/
void AddMessage( HWND hDlg, LPSTR lpMsg )
{ 
  if( SendDlgItemMessage( hDlg, IDC_MESSAGES, LB_GETCOUNT, 0, 0L ) > 200 )
    SendDlgItemMessage( hDlg, IDC_MESSAGES, LB_DELETESTRING, 0, 0L );
  SendDlgItemMessage( hDlg, IDC_MESSAGES, LB_ADDSTRING, 0, ( LONG )lpMsg );
  SendDlgItemMessage( hDlg, IDC_MESSAGES, LB_SETTOPINDEX, 
                    ( int )SendDlgItemMessage( hDlg, IDC_MESSAGES, LB_GETCOUNT, 0, 0L ) - 1, 0L );
}
                             
/**********************************************************************/
/*   Function....:  FireIfError                                       */
/*--------------------------------------------------------------------*/
/*   Task........:  Output error message in Status Listbox            */
/*   Parameters..:  hDlg - Window containing the Status Listbox       */
/*                  err  - Error code                                 */
/*   Return value:  none                                              */
/*   Information.:  If the value in err does not describe an error(=0)*/
/*                  no item will be created in the Status Listobx.    */
/**********************************************************************/
void FireIfError( HWND hDlg, WORD err )
{
  char Buffer[ 200 ];
  if( err )
  {
    ISDN_GetErrorMsg( err, Buffer, sizeof( Buffer ) );
    AddStatus( hDlg, Buffer );
  }
}

/**********************************************************************/
/*   Function....: DrawEntireItem                                     */
/*--------------------------------------------------------------------*/
/*   Task........: Draws entire Listbox item                          */
/*   Parameters..: hDlg  - Window handle of Listbox                   */
/*                 lpDIS -DRAWITEMSTRUCT structure for drawing        */
/*                 an item                                            */
/*   Return value: none                                               */
/*   Information.: This function is called within the dialog box      */
/*                 procedure of dialog box containing an OWNERDRAW    */
/*                 Listbox.                                           */
/**********************************************************************/
void FAR PASCAL DrawEntireItem(HWND hDlg, LPDRAWITEMSTRUCT lpDIS )
{
  char cText[ 1024 ];
  COLORREF oldTextColor;
  
  /* Get text of list item to be drawn */
  SendDlgItemMessage( hDlg, 
                      IDC_MESSAGES, 
                      LB_GETTEXT, 
                      lpDIS->itemID, 
                      ( LONG  )cText );
  if( cText )
  { 
    /* Incoming or outgoing message? */
    if( cText[0] == 'I' )  /* incoming */
      oldTextColor = SetTextColor( lpDIS->hDC, RGB( 0, 0, 255 ) );
    else
      oldTextColor = SetTextColor( lpDIS->hDC, RGB( 0, 0,0 ) );
    /* Output text */
    ExtTextOut( lpDIS->hDC, 
                lpDIS->rcItem.left + 2, 
                lpDIS->rcItem.top + 1, 
                ETO_CLIPPED | ETO_OPAQUE,
                &lpDIS->rcItem,
                &cText[1],
                lstrlen( &cText[ 1 ] ), 
                NULL );
  }              
}

/**********************************************************************/
/*   Function....:  EnableConnect                                     */
/*--------------------------------------------------------------------*/
/*   Task........:  Controls for enabling, disabling                  */
/*                  connection.                                       */
/*   Parameters..:  hDlg    - Window containing controls              */
/*                  bEnable - TRUE, enable controls                   */
/*                            FALSE, disable controls                 */
/*   Return value:  none                                              */
/**********************************************************************/
void EnableConnect( HWND hDlg, BOOL Enable )
{
  if( Enable )     /* Enable controls */
  {                                                                  
    if( IsDlgButtonChecked( hDlg, IDC_SERVER ) )    /* Server mode? */
    {
      /* Disable connection and destination address */
      EnableWindow( GetDlgItem( hDlg, IDC_CONNECT ), FALSE ); 
      EnableWindow( GetDlgItem( hDlg, IDC_DESTINATIONADDRESS ), FALSE );
    }
    else
    {                                           
      /* Client mode - enable destination address */ 
      EnableWindow( GetDlgItem( hDlg, IDC_DESTINATIONADDRESS ), TRUE );
      
      /* If both destination address and EAZ were specified, then  */
      /* also enable connection */
      if( GetWindowTextLength( GetDlgItem( hDlg, IDC_DESTINATIONADDRESS ) ) &&
          GetWindowTextLength( GetDlgItem( hDlg, IDC_EAZ ) ) )
            EnableWindow( GetDlgItem( hDlg, IDC_CONNECT ), TRUE );
      else  EnableWindow( GetDlgItem( hDlg, IDC_CONNECT ), FALSE );
    }
  }
  else  /* Disable */
  {
    EnableWindow( GetDlgItem( hDlg, IDC_CONNECT ), FALSE );
    EnableWindow( GetDlgItem( hDlg, IDC_DESTINATIONADDRESS ), FALSE );
  }
                          
  /* Set EAZ and Server mode control */                        
  EnableWindow( GetDlgItem( hDlg, IDC_EAZ ), Enable );
  EnableWindow( GetDlgItem( hDlg, IDC_SERVER ), Enable );  
}

/**********************************************************************/
/*   Function....: EnableDisconnect                                   */
/*--------------------------------------------------------------------*/
/*   Task........: Enable or disable controls for                     */
/*                 connection.                                        */
/*   Parameters..: hDlg    - Window containing the controls           */
/*                 bEnable - TRUE, enable controls                    */
/*                           FALSE, disable controls                  */
/*   Return value: none                                               */
/**********************************************************************/
void EnableDisconnect( HWND hDlg, BOOL Enable )
{
  EnableWindow( GetDlgItem( hDlg, IDC_DISCONNECT ), Enable );
  EnableWindow( GetDlgItem( hDlg, IDC_TEXT ), Enable );  
  EnableWindow( GetDlgItem( hDlg, IDC_SEND ), Enable ); 
  EnableConnect( hDlg, !Enable );
}

/**********************************************************************/
/*   Function....: CHAT_Callback                                      */
/*--------------------------------------------------------------------*/
/*   Task........: Called by ISDNFS.DLL, to inform program            */
/*                 of changes in the state of the ISDN-Finite-        */
/*                 State machine                                      */
/*   Parameters..: iType    - Type of change                          */
/*                 UserData - User data                               */
/*                 lpPTR    - Type specific data                      */
/*   Return value: type specific                                      */
/**********************************************************************/
LONG FAR PASCAL __export CHAT_Callback( int iType, 
                                        LONG UserData, 
                                        LPVOID lpPTR ) 
{
  switch( iType )
  {
    // Reject incoming call? -------------------------------------------
    case CBT_CAPI_REJECTCALL:     
    {  
      LPSTR lpCaller;
      // Display application window normally ---------------------------
      ShowWindow( ( HWND )LOWORD( UserData ), SW_SHOWNORMAL );
      // Get CallerID --------------------------------------------------
      lpCaller = ISDN_CallerAddress( ( LPDCHANNEL ) lpPTR );
      lpCaller[ lpCaller[ 0 ] + 1 ]='\0';  // gehört in ISDN FS */

      // Add number of caller to State Listbox -------------------------
      AddStatus( ( HWND )LOWORD( UserData ), &lpCaller[1] );
      return FALSE;                      // Don't Reject (True = Reject)
    }
    break;

    // Line was disconnected (deliberately or by accident) -------------
    case CBT_CAPI_DISCONNECT:     
      EnableDisconnect( ( HWND )LOWORD( UserData ), FALSE );
    break;

    // Line was connected ----------------------------------------------
    case CBT_CAPI_CONNECT:        
        // ( LPDCHANNEL )lpPTR
    break;

    // The parameters are returned -------------------------------------
    case CBT_CAPI_GETPARAMS:      
    break;

    // An Info element was received ------------------------------------
    case CBT_CAPI_INFOELEMENT:    
    break;

    // A data packet was sent in its entirety --------------------------
    case CBT_CAPI_DATASENT:       
        // ( LPDCHANNEL )lpPTR
    break;

    // D channel error -------------------------------------------------
    case CBT_CAPI_ERRORDCHANNEL:        
      FireIfError( ( HWND )LOWORD( UserData ), 
                   ISDN_DChannelErr( ( LPDCHANNEL )lpPTR ) );          
    break;

    // B channel error -------------------------------------------------
    case CBT_CAPI_ERRORBCHANNEL:        
      FireIfError( ( HWND )LOWORD( UserData ), 
                   ISDN_BChannelErr( ( LPBCHANNEL ) lpPTR ) );          
    break;

    // Data packet received --------------------------------------------
    case CBT_CAPI_DATARECEIVED:   
    {
      char InBuffer[ 1024 + 1 ];
      InBuffer[0] = 'I';
      lstrcpyn( &InBuffer[1], 
               ISDN_ReceivedData( ( LPBCHANNEL )lpPTR ), 
               ISDN_ReceivedDataLen( ( LPBCHANNEL )lpPTR ) + 1 );
      AddMessage( ( HWND )LOWORD( UserData ), InBuffer );
    }
    break;

    // B3 disconnected -------------------------------------------------
    case CBT_CAPI_DISCONNECTB3: 
      // ( LPBCHANNEL )lpPTR
    break;

    // B3 connected ----------------------------------------------------
    case CBT_CAPI_CONNECTB3:      
      // ( LPBCHANNEL )lpPTR
      MessageBeep( 0 );
      AddStatus( ( HWND )LOWORD( UserData ), "Connected");
      EnableDisconnect( ( HWND )LOWORD( UserData ), TRUE );      
    break;
  }
}

/**********************************************************************/
/*   Function....: CHAT_Listen                                        */
/*--------------------------------------------------------------------*/
/*   Task........: Send Listen request and put application in         */
/*                 wait state.                                        */
/*   Parameters..: hDlg - Handle of dialog box                        */
/*   Return value: none                                               */
/**********************************************************************/
void CHAT_Listen( HWND hDlg )
{
  DLPD dlpd;
  char EAZ[2];
  
  if( lpDChannel->PLCI == NO_PLCI )                // Is D channel free?
  {  
    // Get EAZ ---------------------------------------------------------
    GetWindowText( GetDlgItem( hDlg, IDC_EAZ ), EAZ, 2 );

    if( !isdigit( EAZ[0] ) )
    {
      FireIfError( hDlg, ERR_INVEAZ );
      return;
    }
    
    // Prepare D channel parameters ------------------------------------
    dlpd.wDataLength = 0x400;
    dlpd.bLinkAddressA = 3;
    dlpd.bLinkAddressB = 1;
    dlpd.bModuloMode = 8;
    dlpd.bWindowSize = 7;
    
    ISDN_InitDChannel( lpDChannel,
                       CHAT_Callback,                        // Callback
                       MAKELONG( hDlg, 0 ),                 // User data
                       TRUE,                       // passive connection
                       0,                                 // bController
                       0x0,                                 // #BChannel
                       0x3Fl,                               // lInfoMask
                       0,                            // bOutgoingService 
                       0x0,                       // bOutgoingServiceAdd
                       EAZ[0],                            //  bSourceEAZ
                       1 << ( EAZ[0] - '0' ),         // ServicedEAZMASK
                       0x80,                         // SERVICDED SIMASK
                       NULL,                              // DestAddress
                       1,                                 // bB2Protocol 
                       &dlpd,
                       NULL,                                  // lpB2XID
                       0,                                    // B2XIDLen
                       4,                                 // bB3Protocol
                       NULL );        
                       
    // Bind B channel structure to D channel ---------------------------                       
    ISDN_InitBChannel( lpBChannel );
    
    // Send Listen request ---------------------------------------------
    ISDN_Listen( lpDChannel );        // Callback sends an error message
  }   
  else FireIfError( hDlg, ERR_CONNECTIONUSED );
}

/**********************************************************************/
/*   Function....: CHAT_Connect                                       */
/*--------------------------------------------------------------------*/
/*   Task........: Begin active connection                            */
/*   Parameters..: hDlg - Window handle of dialog box                 */
/*   Return value: none                                               */
/**********************************************************************/
void CHAT_Connect( HWND hDlg )
{
  DLPD dlpd;
  char EAZ[2];
  char DestinationAddress[ 100 ];
  
  // Prepare D channel parameters ------------------------------------
  dlpd.wDataLength = 0x400;
  dlpd.bLinkAddressA = 3;
  dlpd.bLinkAddressB = 1;
  dlpd.bModuloMode = 8;
  dlpd.bWindowSize = 7;
                      
  // Get EAZ and destination address -----------------------------------
  GetWindowText( GetDlgItem( hDlg, IDC_EAZ ), EAZ, 2 );                      
  GetWindowText( GetDlgItem( hDlg, IDC_DESTINATIONADDRESS ), 
                 DestinationAddress, sizeof(DestinationAddress) - 1 );
  
  ISDN_InitDChannel( lpDChannel,
                     CHAT_Callback,                          // Callback
                     MAKELONG( hDlg, 0 ),                   // User data
                     FALSE,                         // active connection
                     0,                                   // bController
                     0x83,                                   // BChannel
                     0x3Fl,                                 // lInfoMask
                     7,                              // bOutgoingService 
                     0x0,                         // bOutgoingServiceAdd
                     EAZ[0],                               // bSourceEAZ
                     1 << (EAZ[0] - '0' ),            // ServicedEAZMASK
                     0,                              // SERVICDED SIMASK
                     DestinationAddress,
                     1,                              // BYTE bB2Protocol
                     &dlpd,
                     NULL,                                    // lpB2XID
                     0,                                      // B2XIDLen
                     4,                                   // bB3Protocol
                     NULL );        
                     
  // Bind B channel structure to D channel -----------------------------
  ISDN_InitBChannel( lpBChannel );
  
  // Send Connect request ----------------------------------------------
  ISDN_Connect( lpDChannel );
}

/**********************************************************************/
/*   Function....: ChatDlgProc                                        */
/*--------------------------------------------------------------------*/
/*   Task........: Dialog box procedure                               */
/*   Parameters..: Default parameters                                 */
/*   Return value: Default return value                               */
/**********************************************************************/
BOOL FAR PASCAL _export ChatDlgProc( HWND hDlg,UINT uMsg, WPARAM wParam,LPARAM lParam )
{
  // The following call must occur in all applications that            -
  // use ISDNFS-DLL. This is the only way to guarantee that            -
  // incoming CAPI messages will be received and processed.            -
  if( ISDN_DispatchMsg( uMsg ) )                    // Message for CAPI?
    return 0L;
    
  switch( uMsg )
  {
    case WM_DESTROY:
      ISDN_FreeApp( &lpApp );     // Release ISDN application and buffer
    break;
    
    case WM_INITDIALOG: 
    { 
      char EAZ[2], DestinationAddress[128]; 
      
      FireIfError( hDlg, ISDN_AllocApp( hDlg, &lpApp ) ); 
          
      lpDChannel = ISDN_AllocDChannel( lpApp ); 
      lpBChannel = ISDN_AllocBChannel( lpDChannel );

      // Load INI settings ---------------------------------------------
      GetPrivateProfileString( "SETTINGS", "EAZ","", EAZ, 
                               sizeof( EAZ ), "CHATTER.INI");
      GetPrivateProfileString( "SETTINGS", "DESTINATIONADDRESS","", DestinationAddress, 
                               sizeof( DestinationAddress ), "CHATTER.INI");
    
      SetWindowText( GetDlgItem( hDlg, IDC_EAZ ), EAZ );
      SetWindowText( GetDlgItem( hDlg, IDC_DESTINATIONADDRESS ),  
                                 DestinationAddress );
      
      EnableDisconnect( hDlg, FALSE );
    }
    return TRUE;                                                           
    
    case WM_DRAWITEM:                               // Ownerdraw Listbox
      if( wParam == IDC_MESSAGES )
      {
        LPDRAWITEMSTRUCT lpDIS = (LPDRAWITEMSTRUCT)lParam;
    
        switch (lpDIS->itemAction)
{
          case ODA_DRAWENTIRE:
            DrawEntireItem(hDlg, lpDIS );
          break;
        }
        return(TRUE);
      }
    break;
    
    case WM_MEASUREITEM:
      if( wParam == IDC_MESSAGES )
      {
        LPMEASUREITEMSTRUCT lpMIS = ( LPMEASUREITEMSTRUCT ) lParam;
        HDC hDC = GetDC( hDlg );
        lpMIS->itemHeight = HIWORD( GetTextExtent( hDC, "W", 1 ) ) + 2;
        ReleaseDC( hDlg, hDC );
        return TRUE;
      }
    break;
    
    case WM_COMMAND:
      switch( wParam )
      {
        case IDC_SEND:                                   // Send message
          if( !ISDN_CanSend( lpBChannel ) )             // Send allowed?
            FireIfError( hDlg, ERR_CANTSEND ); 
          else
          {
            int iLen;
            char Buffer[ 1025 ];
            
            // Get message to be sent (0 = Outgoing) -------------------
            Buffer[0] = 'O';                      // for Listbox display
            iLen = GetWindowText( GetDlgItem( hDlg, IDC_TEXT ), 
                                  &Buffer[ 1 ], sizeof( Buffer ) - 1 );
            if( iLen )
            {
              // Send data and handle any errors immediately -----------
              FireIfError( hDlg, 
                           ISDN_SendData( lpBChannel,
                                          &Buffer[ 1 ], 
                                          iLen ) );
              // Display outgoing message in Listbox -------------------
              if( lpBChannel->iErr == 0 )
              {
                AddMessage( hDlg, Buffer );
                SetWindowText( GetDlgItem( hDlg, IDC_TEXT ), "" );
              }
              else MessageBeep ( 0 );
              SetFocus( GetDlgItem( hDlg, IDC_TEXT ) );
            }
          }
        break;
        case IDC_CONNECT:                                     // Connect
          AddStatus( hDlg, "active connection" );
          CHAT_Connect( hDlg );
          EnableConnect( hDlg, FALSE );
        break;
        case IDC_DISCONNECT:                               // Disconnect
          AddStatus( hDlg, "disconnection" );
          ISDN_DChannelDisconnect( lpDChannel );
        break;
        
        // With changes in EAZ or Server checkbox the                 
        // passive connection must be started again.   
        case IDC_EAZ:     
        case IDC_SERVER:  
if( ( HIWORD( lParam ) == BN_CLICKED ) ||
              ( HIWORD( lParam ) == EN_CHANGE ) )
            if( IsDlgButtonChecked( hDlg, IDC_SERVER ) && 
                GetWindowTextLength( GetDlgItem( hDlg, IDC_EAZ ) ) )
            {
              AddStatus( hDlg, "passive connection" );
              CHAT_Listen( hDlg );
            }          
            
       case IDC_DESTINATIONADDRESS:  
          EnableConnect( hDlg, TRUE );                // Connect allowed
        break;
      } 
      return 0;
    break;
    
    case WM_CLOSE:                                    // End application
    {
      char Buffer[128];
      // Save Ini settings ---------------------------------------------
      GetWindowText( GetDlgItem( hDlg, IDC_EAZ ), 
                     Buffer, 
                     sizeof( Buffer ) );
      WritePrivateProfileString("SETTINGS", "EAZ", 
                                Buffer, "CHATTER.INI" );
      GetWindowText( GetDlgItem( hDlg, IDC_DESTINATIONADDRESS ), 
                     Buffer, 
                     sizeof( Buffer ) );
      WritePrivateProfileString("SETTINGS", 
                                "DESTINATIONADDRESS",
                                Buffer, 
                                "CHATTER.INI" );
      EndDialog( hDlg, 0 );                            
    }
  }
  return FALSE;
}

/**********************************************************************/
/*   Function....: WinMain                                            */
/*--------------------------------------------------------------------*/
/*   Task........: Start function                                     */
/*   Parameters..: Default parameters                                 */
/**********************************************************************/
int FAR PASCAL __export WinMain(HINSTANCE hinstCurrent, 
                                HINSTANCE hinstPrevious, 
                                LPSTR lpszCmdLine, 
                                int nCmdShow)
{
  // Chatter can only be started once ----------------------------------
  if( hinstPrevious ) return 0; 

  // Enable 3-D dialog box ---------------------------------------------
  Ctl3dRegister(hinstCurrent);
  Ctl3dAutoSubclass(hinstCurrent);

  // Call dialog box ---------------------------------------------------
  DialogBox( hinstCurrent, 
             MAKEINTRESOURCE( IDD_CHAT ), 
             NULL, 
             ChatDlgProc );

  // Remove 3-D dialog boxes -------------------------------------------
  Ctl3dUnregister(hinstCurrent);
  return 0;
}


