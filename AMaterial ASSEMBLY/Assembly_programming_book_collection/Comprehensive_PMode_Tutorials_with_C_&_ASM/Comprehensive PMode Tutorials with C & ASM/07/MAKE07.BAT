@echo off
cls
tcc -1 -K -IC:\TC\INCLUDE -LC:\TC\LIB -c -k -ms tut07.c
nasm pm.asm -f obj
nasm isr_wrap.asm -f obj
c:\tc\tlink c:\tc\lib\c0s tut07 pm isr_wrap, tut07,, c:\tc\lib\cs.lib
del *.obj
del *.map
