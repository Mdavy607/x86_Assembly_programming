GLOBAL  _TASK1, _TASK2

SEGMENT _TEXT PUBLIC CLASS=CODE USE32

_TASK1:
        mov     ax, 23h
        mov     es, ax
        mov     ebx, 80*10+10*2
.1
        inc     byte [es:ebx]
        jmp     .1

_TASK2:
        mov     ax, 23h
        mov     es, ax
        mov     ebx, 80*12+10*2
.1
        inc     byte [es:ebx]
        jmp     .1

SEGMENT _DATA PUBLIC CLASS=DATA
