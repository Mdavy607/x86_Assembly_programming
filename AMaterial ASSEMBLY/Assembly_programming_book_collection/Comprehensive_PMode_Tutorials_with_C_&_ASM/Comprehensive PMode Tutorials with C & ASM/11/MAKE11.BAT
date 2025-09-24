@echo off
cls
tcc -1 -K -IC:\TC\INCLUDE -LC:\TC\LIB -c -k -ms tut11.c
nasm pm.asm -f obj
nasm isr_wrap.asm -f obj
nasm tasks.asm -f obj
c:\tc\tlink c:\tc\lib\c0s tut11 pm isr_wrap tasks, tut11,, c:\tc\lib\cs.lib
del *.obj
del *.map
