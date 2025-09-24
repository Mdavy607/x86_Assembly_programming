/**********************************************************************/
/*                   A R G S . H                                      */
/**------------------------------------------------------------------**/
/*  Task           : Header file for ARGS.C                           */
/**------------------------------------------------------------------**/
/*  Authors        : Michael Tischer / Bruno Jennrich                 */
/*  Developed on   : 03/20/1994                                       */
/*  Last update    : 04/14/1994                                       */
/**********************************************************************/
#ifndef _INC_ARGS_H
#define _INC_ARGS_H

#include "types.h"

#define _char   0
#define _int    1
#define _long   2
#define _string 3
#define _none   4

INT    GetArg( INT argc, PCHAR argv[],
               PCHAR lpPrefix, INT iType,
               PVOID lpVar, INT iNumElements );
INT    GetNArg( INT argc, PCHAR argv[ ],
                PCHAR lpPrefix,
                PCHAR lpString[], INT iNumElements );
INT    FindString( PCHAR lpArray[], PCHAR lpFind, INT iNum );
PCHAR  strichr   ( PCHAR lpStr, PCHAR lpSearch );
INT    htoi      ( PCHAR lpStr, INT iDef );

#endif

