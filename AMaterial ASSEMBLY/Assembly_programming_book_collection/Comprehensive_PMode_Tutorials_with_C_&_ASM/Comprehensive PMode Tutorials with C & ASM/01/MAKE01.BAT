@echo off
cls
tcc -1 -K -IC:\TC\INCLUDE -LC:\TC\LIB -c -k -ms tut01.c
nasm pm.asm -f obj
c:\tc\tlink c:\tc\lib\c0s tut01 pm, tut01,, c:\tc\lib\cs.lib
del *.obj
del *.map
