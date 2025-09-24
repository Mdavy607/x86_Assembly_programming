GLOBAL  _READ_MSW, _READ_CR0, _WRITE_CR0

SEGMENT _TEXT PUBLIC CLASS=CODE USE16

_READ_MSW:
        smsw    ax
        retn

_READ_CR0:
        mov     eax, cr0	; read CR0 to eax
        mov     edx, eax
        shr     edx, 16		; dx:ax = CR0 (return value)
        retn

_WRITE_CR0:
        push    bp
        mov     bp, sp
        mov     eax, [ss:bp+4]	; eax = 32-bit parameter
        mov     cr0, eax
        pop     bp
        retn

SEGMENT _DATA PUBLIC CLASS=DATA
