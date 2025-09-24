EXTERN  _EXC_HANDLER, _GPF_HANDLER, _IRQ_HANDLER

GLOBAL  _EXC_HAS_ERROR, _WRAPPERS

SEGMENT _TEXT PUBLIC CLASS=CODE USE16

%macro  WRAPPER 2
%1:
        push    ax
        mov     ax, %2			; save exception number
        jmp     _EXC_COMMON		; jump to the common code
%endmacro

_EXC_COMMON:
        push    bp
        mov     bp, sp
        push    ds
        push    es			; saving segment registers and
        pushad				; other regs because it's an ISR
        mov     bx, 10h
        mov     ds, bx
        mov     es, bx			; load ds and es with valid selector
        mov     bx, ax
        cmp     byte [_EXC_HAS_ERROR+bx], 0
        je      .1
        push    word [ss:bp+4]		; error code
        push    dword [ss:bp+8]		; ip
        push    word [ss:bp+12]		; cs
        jmp     .2
.1:
        push    word 0			; error code
        push    dword [ss:bp+4]		; ip
        push    word [ss:bp+8]		; cs
.2:
        push    ax			; exception no
; void exc_handler (no, cs, ip, error)
        call    _EXC_HANDLER		; call actual ISR code
        add     sp, 10
        popad				; restoring the regs
        pop     es
        pop     ds
        pop     bp
        pop     ax
        iretd

WRAPPER _ISR_00_WRAPPER, 00h

_ISR_01_WRAPPER:
        mov     ax, 1                   ; int vector number
        or      ax, 100h                ; just to differ IRQs and sofware INTs
        push    ax                      ; push int vector number
        call    _IRQ_HANDLER
        pop     ax
        iretd
        jmp short _ISR_01_WRAPPER

WRAPPER _ISR_02_WRAPPER, 02h
WRAPPER _ISR_03_WRAPPER, 03h
WRAPPER _ISR_04_WRAPPER, 04h
WRAPPER _ISR_05_WRAPPER, 05h
WRAPPER _ISR_06_WRAPPER, 06h

_ISR_07_WRAPPER:
        clts                            ; we need this to avoid problems with FPU
        iretd

WRAPPER _ISR_08_WRAPPER, 08h
WRAPPER _ISR_09_WRAPPER, 09h
WRAPPER _ISR_0A_WRAPPER, 0Ah
WRAPPER _ISR_0B_WRAPPER, 0Bh
WRAPPER _ISR_0C_WRAPPER, 0Ch

_ISR_0D_WRAPPER:
        call    _GPF_HANDLER		; call actual ISR code
        add     sp, 4                   ; pop off error code
        iretd
        jmp short _ISR_0D_WRAPPER       ; if we forget about this stuff,
                                        ; we won't be able to run this task
                                        ; again anymore

WRAPPER _ISR_0E_WRAPPER, 0Eh
WRAPPER _ISR_0F_WRAPPER, 0Fh
WRAPPER _ISR_10_WRAPPER, 10h
WRAPPER _ISR_11_WRAPPER, 11h
WRAPPER _ISR_12_WRAPPER, 12h
WRAPPER _ISR_13_WRAPPER, 13h
WRAPPER _ISR_14_WRAPPER, 14h
WRAPPER _ISR_15_WRAPPER, 15h
WRAPPER _ISR_16_WRAPPER, 16h
WRAPPER _ISR_17_WRAPPER, 17h
WRAPPER _ISR_18_WRAPPER, 18h
WRAPPER _ISR_19_WRAPPER, 19h
WRAPPER _ISR_1A_WRAPPER, 1Ah
WRAPPER _ISR_1B_WRAPPER, 1Bh
WRAPPER _ISR_1C_WRAPPER, 1Ch
WRAPPER _ISR_1D_WRAPPER, 1Dh
WRAPPER _ISR_1E_WRAPPER, 1Eh
WRAPPER _ISR_1F_WRAPPER, 1Fh

%macro  IWRAPPER 2
%1:
        push    word %2			; push IRQ number
        call    _IRQ_HANDLER
        pop     ax
        iretd
        jmp short %1
%endmacro

IWRAPPER _ISR_20_WRAPPER, 00h
IWRAPPER _ISR_21_WRAPPER, 01h
IWRAPPER _ISR_22_WRAPPER, 02h
IWRAPPER _ISR_23_WRAPPER, 03h
IWRAPPER _ISR_24_WRAPPER, 04h
IWRAPPER _ISR_25_WRAPPER, 05h
IWRAPPER _ISR_26_WRAPPER, 06h
IWRAPPER _ISR_27_WRAPPER, 07h
IWRAPPER _ISR_28_WRAPPER, 08h
IWRAPPER _ISR_29_WRAPPER, 09h
IWRAPPER _ISR_2A_WRAPPER, 0Ah
IWRAPPER _ISR_2B_WRAPPER, 0Bh
IWRAPPER _ISR_2C_WRAPPER, 0Ch
IWRAPPER _ISR_2D_WRAPPER, 0Dh
IWRAPPER _ISR_2E_WRAPPER, 0Eh
IWRAPPER _ISR_2F_WRAPPER, 0Fh

SEGMENT _DATA PUBLIC CLASS=DATA

_EXC_HAS_ERROR  DB      0,0,0,0,0,0,0,0, 1,0,1,1,1,1,1,0
                DB      0,1,0,0,0,0,0,0, 0,0,0,0,0,0,0,0

_WRAPPERS:
DW      _ISR_00_WRAPPER, _ISR_01_WRAPPER, _ISR_02_WRAPPER, _ISR_03_WRAPPER
DW      _ISR_04_WRAPPER, _ISR_05_WRAPPER, _ISR_06_WRAPPER, _ISR_07_WRAPPER
DW      _ISR_08_WRAPPER, _ISR_09_WRAPPER, _ISR_0A_WRAPPER, _ISR_0B_WRAPPER
DW      _ISR_0C_WRAPPER, _ISR_0D_WRAPPER, _ISR_0E_WRAPPER, _ISR_0F_WRAPPER
DW      _ISR_10_WRAPPER, _ISR_11_WRAPPER, _ISR_12_WRAPPER, _ISR_13_WRAPPER
DW      _ISR_14_WRAPPER, _ISR_15_WRAPPER, _ISR_16_WRAPPER, _ISR_17_WRAPPER
DW      _ISR_18_WRAPPER, _ISR_19_WRAPPER, _ISR_1A_WRAPPER, _ISR_1B_WRAPPER
DW      _ISR_1C_WRAPPER, _ISR_1D_WRAPPER, _ISR_1E_WRAPPER, _ISR_1F_WRAPPER
DW      _ISR_20_WRAPPER, _ISR_21_WRAPPER, _ISR_22_WRAPPER, _ISR_23_WRAPPER
DW      _ISR_24_WRAPPER, _ISR_25_WRAPPER, _ISR_26_WRAPPER, _ISR_27_WRAPPER
DW      _ISR_28_WRAPPER, _ISR_29_WRAPPER, _ISR_2A_WRAPPER, _ISR_2B_WRAPPER
DW      _ISR_2C_WRAPPER, _ISR_2D_WRAPPER, _ISR_2E_WRAPPER, _ISR_2F_WRAPPER
