/**********************************************************************/
/*                     M E M D U M P . C                              */
/*--------------------------------------------------------------------*/
/* Task    : Function for displaying the contents of a memory page    */
/*--------------------------------------------------------------------*/
/* Authors       : Michael Tischer and Bruno Jennrich                 */
/* developed on  : 09.01.1995                                         */
/* last update   : 09.05.1995                                         */
/**********************************************************************/
#include <windows.h>

// Constants -----------------------------------------------------------

// wsprintf-Formatstring
#define FORMAT  "%08X %02X %02X %02X %02X %02X %02X %02X %02X\
  %C %C %C %C %C %C %C %C"
#define TOCHAR( c ) isprint((c)) ? (c) : '.'

/**********************************************************************/
/* MemDump : Display the contents of a memory page in Listbox         */
/*--------------------------------------------------------------------*/
/* Parameter:    hProcess - Handle of process from whose addrss       */
/*                          space a page is taken for display         */
/*               lpBase   - Base address starting from where memory   */
/*                          is to be read                             */
/*               lPage    - Number der page to be displayed re lpBase */
/*               hListBox - Handle of Listbox                         */
/* Return value: none                                                 */
/**********************************************************************/
void WINAPI MemDump( HANDLE hProcess, 
                     LPVOID lpBase, 
                     long   lPage, 
                     HWND   hListBox )
{
  BYTE Page[ 4096 ];             // Buffer for receiving the memory page
  DWORD dwBytesRead;            // Number of bytes read from the process

  
  SendMessage( hListBox, LB_RESETCONTENT, 0, 0 );       // Empty Listbox

  // Transfer memory page from target process to page ------------------
  ReadProcessMemory( hProcess, 
                     ( LPVOID ) ( ( long )lpBase + lPage * 4096 ), 
                     Page, 
                     4096, 
                     &dwBytesRead );

  if( dwBytesRead )                              // Able to read memory?
  { int i;
    char Buffer[ 100 ];
    
    for( i = 0; i < 4096; i += 8 )
    {
      // Put together output line --------------------------------------
      wsprintf( Buffer, 
                FORMAT,
                ( DWORD )lpBase + lPage * 4096 + i,
                
                ( int )Page[ i ],
                ( int )Page[ i + 1 ],
                ( int )Page[ i + 2 ],
                ( int )Page[ i + 3 ],
                ( int )Page[ i + 4 ],
                ( int )Page[ i + 5 ],
                ( int )Page[ i + 5 ],
                ( int )Page[ i + 7 ],
                
                TOCHAR( ( int )Page[ i ] ),
                TOCHAR( ( int )Page[ i + 1 ] ),
                TOCHAR( ( int )Page[ i + 2 ] ),
                TOCHAR( ( int )Page[ i + 3 ] ),
                TOCHAR( ( int )Page[ i + 4 ] ),
                TOCHAR( ( int )Page[ i + 5 ] ),
                TOCHAR( ( int )Page[ i + 6 ] ),
                TOCHAR( ( int )Page[ i + 7] ) );
      // Add output line to Listbox ------------------------------------
      SendMessage( hListBox, 
                   LB_ADDSTRING, 
                   0, 
                   ( LONG )( LPVOID )Buffer );
    }
    // Prepare Listbox for horizontal scrolling ------------------------
    SendMessage( hListBox, LB_SETHORIZONTALEXTENT, 500, 0 );
  }
}

/**********************************************************************/
/* uAdd : Adds two Long variables ignoring the sign.                  */
/*--------------------------------------------------------------------*/
/* Parameter:    lRes  - Result                                       */
/*               lSum1 - first summand                                */
/*               lSum2 - second summand                               */
/* Return value: none                                                 */
/**********************************************************************/
void WINAPI uAdd( LPDWORD lRes, DWORD lSum1, DWORD lSum2 )
{
  *lRes = lSum1 + lSum2;
}
