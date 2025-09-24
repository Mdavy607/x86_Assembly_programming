
// Include file for PaintPic.c

#ifndef __PAINTPIC_H
#define __PAINTPIC_H

void PaintPicture( HINSTANCE hInst,   // Instance in which logo/bitmap is established
                   HWND hWnd,          // Window in which logo is to be drawn
                   int IDBMP,                        // ID of bitmap to be drawn
                   HWND hWndCoords );      // Window that specifies logo coordinates
#endif
