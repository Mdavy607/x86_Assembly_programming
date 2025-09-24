@echo off
cls
tcc -1 -K -IC:\TC\INCLUDE -LC:\TC\LIB -c -k -ms tut09.c
nasm pm.asm -f obj
nasm isr_wrap.asm -f obj
c:\tc\tlink c:\tc\lib\c0s tut09 pm isr_wrap, tut09,, c:\tc\lib\cs.lib
del *.obj
del *.map
