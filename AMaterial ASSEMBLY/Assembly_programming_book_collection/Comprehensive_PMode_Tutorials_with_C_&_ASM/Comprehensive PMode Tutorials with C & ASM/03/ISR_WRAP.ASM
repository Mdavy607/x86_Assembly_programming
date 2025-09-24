GLOBAL  _ISR_00_WRAPPER, _ISR_20_WRAPPER
EXTERN  _ISR_00, _ISR_20

SEGMENT _TEXT PUBLIC CLASS=CODE USE16

_ISR_00_WRAPPER:
        push    ds
        push    es			; saving segment registers and
        pusha				; other regs because it's an ISR
        mov     ax, 10h
        mov     ds, ax
        mov     es, ax			; load ds and es with valid selector
        call    _ISR_00			; call actual ISR code
        popa				; restoring the regs
        pop     es
        pop     ds
        iret

_ISR_20_WRAPPER:
        push    ds
        push    es			; saving segment registers and
        pusha				; other regs because it's an ISR
        mov     ax, 10h
        mov     ds, ax
        mov     es, ax			; load ds and es with valid selector
        call    _ISR_20			; call actual ISR code
        popa				; restoring the regs
        pop     es
        pop     ds
        iret

SEGMENT _DATA PUBLIC CLASS=DATA
