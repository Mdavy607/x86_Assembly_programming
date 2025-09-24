@echo off
cls
tcc -1 -K -IC:\TC\INCLUDE -LC:\TC\LIB -c -k -ms tut10.c
nasm pm.asm -f obj
nasm test4gb.asm -f obj
c:\tc\tlink c:\tc\lib\c0s tut10 pm test4gb, tut10,, c:\tc\lib\cs.lib
del *.obj
del *.map
