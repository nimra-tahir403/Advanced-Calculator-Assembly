; ============================================================================
; COAL Project: Advanced Calculator with Visual Representation
; Architecture: x86-64 (Windows PE64 Console) + x87 FPU
; Assembler:    Flat Assembler (FASM)
; ============================================================================

format PE64 console
entry start

include 'data.inc'
include 'io_ui.inc'
include 'math_ops.inc'

section '.text' code readable executable

start:
    sub rsp, 40                 ; Win64 shadow space + 16-byte stack alignment
    finit                       ; Initialize x87 Floating-Point Unit (FPU)
    call init_console           ; Enable UTF-8 box drawing & ANSI colors

main_loop:
    call print_visual_dashboard

    lea rcx, [prompt_choice]
    call read_int
    cmp rax, -1                 ; EOF reached (e.g., scripted test ended)
    je exit_app
    test rax, rax
    jz .invalid_choice

    cmp rdx, 0
    je exit_app
    cmp rdx, 1
    je .opt_basic
    cmp rdx, 2
    je .opt_sci
    cmp rdx, 3
    je .opt_conv
    cmp rdx, 4
    je .opt_bit
    cmp rdx, 5
    je .opt_adv
    cmp rdx, 6
    je .opt_hist

.invalid_choice:
    lea rcx, [msg_invalid_opt]
    call [printf]
    call wait_enter
    jmp main_loop

.opt_basic:
    call menu_basic
    jmp main_loop

.opt_sci:
    call menu_scientific
    jmp main_loop

.opt_conv:
    call menu_converter
    jmp main_loop

.opt_bit:
    call menu_bitwise
    jmp main_loop

.opt_adv:
    call menu_advanced
    jmp main_loop

.opt_hist:
    call show_history
    jmp main_loop

exit_app:
    lea rcx, [msg_goodbye]
    call [printf]
    xor ecx, ecx
    call [ExitProcess]

; ============================================================================
; PE64 Import Table (KERNEL32.DLL & MSVCRT.DLL)
; ============================================================================
section '.idata' import data readable writeable
    dd 0, 0, 0, RVA kernel_name, RVA kernel_table
    dd 0, 0, 0, RVA msvcrt_name, RVA msvcrt_table
    dd 0, 0, 0, 0, 0

    kernel_table:
        GetStdHandle       dq RVA _GetStdHandle
        SetConsoleOutputCP dq RVA _SetConsoleOutputCP
        SetConsoleTitleA   dq RVA _SetConsoleTitleA
        GetConsoleMode     dq RVA _GetConsoleMode
        SetConsoleMode     dq RVA _SetConsoleMode
        ReadFile           dq RVA _ReadFile
        ExitProcess        dq RVA _ExitProcess
        dq 0

    msvcrt_table:
        printf  dq RVA _printf
        sprintf dq RVA _sprintf
        sscanf  dq RVA _sscanf
        dq 0

    kernel_name db 'KERNEL32.DLL', 0
    msvcrt_name db 'MSVCRT.DLL', 0

    _GetStdHandle       dw 0
                        db 'GetStdHandle', 0
    _SetConsoleOutputCP dw 0
                        db 'SetConsoleOutputCP', 0
    _SetConsoleTitleA   dw 0
                        db 'SetConsoleTitleA', 0
    _GetConsoleMode     dw 0
                        db 'GetConsoleMode', 0
    _SetConsoleMode     dw 0
                        db 'SetConsoleMode', 0
    _ReadFile           dw 0
                        db 'ReadFile', 0
    _ExitProcess        dw 0
                        db 'ExitProcess', 0

    _printf             dw 0
                        db 'printf', 0
    _sprintf            dw 0
                        db 'sprintf', 0
    _sscanf             dw 0
                        db 'sscanf', 0
