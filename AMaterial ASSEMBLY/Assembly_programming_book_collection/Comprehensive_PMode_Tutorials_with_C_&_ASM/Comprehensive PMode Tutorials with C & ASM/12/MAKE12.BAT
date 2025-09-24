@echo off
cls
tcc -1 -K -IC:\TC\INCLUDE -LC:\TC\LIB -c -k -ms tut12.c
nasm pm.asm -f obj
nasm isr_wrap.asm -f obj
nasm tasks.asm -f obj
c:\tc\tlink c:\tc\lib\c0s tut12 pm isr_wrap tasks, tut12,, c:\tc\lib\cs.lib
del *.obj
del *.map
