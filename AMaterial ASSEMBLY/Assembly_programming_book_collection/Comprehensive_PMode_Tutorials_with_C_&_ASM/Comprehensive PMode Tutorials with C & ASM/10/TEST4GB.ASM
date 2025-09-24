GLOBAL  _TEST_4GB

SEGMENT _TEXT PUBLIC CLASS=CODE USE16

_TEST_4GB:
        push    es
        xor     ax, ax
        mov     es, ax
        mov     ecx, MSG_END-MSG
        mov     esi, MSG
        mov     edi, 0B8000h+80*4
        cld
        db 67h                          ; use 32-bit registers in 16-bit code
        rep     movsb
        pop     es
        retn

SEGMENT _DATA PUBLIC CLASS=DATA
MSG     DB      "  4   G B   S e g m e n t   i n   R e a l   M o d e !   "
        DB      "( a k a   B i g / U n r e a l   M o d e )   "
MSG_END:
