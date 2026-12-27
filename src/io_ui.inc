; ============================================================================
; io_ui.inc - Console I/O, Input Validation & Visual Calculator UI (x86-64)
; ============================================================================

section '.text' code readable executable

; ----------------------------------------------------------------------------
; init_console: Sets UTF-8 codepage, console title, and ANSI virtual terminal
; ----------------------------------------------------------------------------
init_console:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    mov ecx, -11                ; STD_OUTPUT_HANDLE
    call [GetStdHandle]
    mov [hStdout], rax

    mov ecx, -10                ; STD_INPUT_HANDLE
    call [GetStdHandle]
    mov [hStdin], rax

    mov ecx, 65001              ; CP_UTF8
    call [SetConsoleOutputCP]

    lea rcx, [con_title]
    call [SetConsoleTitleA]

    ; Check if stdout is an interactive console and enable ANSI escape sequences
    mov rcx, [hStdout]
    lea rdx, [console_mode]
    call [GetConsoleMode]
    test eax, eax
    jz .not_tty

    mov byte [is_tty], 1
    mov edx, [console_mode]
    or edx, 4                   ; ENABLE_VIRTUAL_TERMINAL_PROCESSING
    mov rcx, [hStdout]
    call [SetConsoleMode]
    jmp .done

.not_tty:
    mov byte [is_tty], 0

.done:
    add rsp, 32
    pop rbp
    ret

; ----------------------------------------------------------------------------
; clear_screen: Clears terminal when running interactively
; ----------------------------------------------------------------------------
clear_screen:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    cmp byte [is_tty], 1
    jne .skip
    lea rcx, [ansi_cls]
    call [printf]
.skip:
    add rsp, 32
    pop rbp
    ret

; ----------------------------------------------------------------------------
; read_line: Reads a line from hStdin into line_buf.
; Returns: rax = string length, or -1 on EOF
; ----------------------------------------------------------------------------
read_line:
    push rbp
    mov rbp, rsp
    push rbx
    push rdi
    sub rsp, 48                 ; 32 shadow + 16 (5th arg + alignment)

    xor rbx, rbx
    lea rdi, [line_buf]

.read_loop:
    mov rcx, [hStdin]
    lea rdx, [in_ch]
    mov r8d, 1
    lea r9, [bytes_read]
    mov qword [rsp+32], 0
    call [ReadFile]

    test eax, eax
    jz .eof_or_err
    cmp dword [bytes_read], 0
    je .eof_or_err

    mov al, [in_ch]
    cmp al, 10                  ; LF '\n'
    je .line_done
    cmp al, 13                  ; CR '\r'
    je .read_loop

    cmp rbx, 126
    jge .read_loop
    mov [rdi + rbx], al
    inc rbx
    jmp .read_loop

.eof_or_err:
    test rbx, rbx
    jnz .line_done
    mov rax, -1
    jmp .ret_out

.line_done:
    mov byte [rdi + rbx], 0
    mov rax, rbx

.ret_out:
    add rsp, 48
    pop rdi
    pop rbx
    pop rbp
    ret

; ----------------------------------------------------------------------------
; read_int: Prompts with rcx, reads signed 64-bit integer into [r12] / rax.
; Input:  rcx = prompt string
; Output: rax = 1 if valid (value in rdx), 0 if invalid, -1 on EOF
; ----------------------------------------------------------------------------
read_int:
    push rbp
    mov rbp, rsp
    push rbx
    sub rsp, 40                 ; 1 push (odd) -> 40 keeps rsp 16-byte aligned

    mov rbx, rcx                ; save prompt pointer
    lea rcx, [fmt_str]
    mov rdx, rbx
    call [printf]

    call read_line
    cmp rax, -1
    je .eof

    lea rcx, [line_buf]
    lea rdx, [fmt_int_strict]
    lea r8, [tmp_int64]
    lea r9, [tmp_char]
    call [sscanf]

    cmp eax, 1
    jne .invalid

    mov rdx, [tmp_int64]
    mov rax, 1
    jmp .done

.invalid:
    lea rcx, [msg_invalid_num]
    call [printf]
    xor eax, eax
    jmp .done

.eof:
    mov rax, -1

.done:
    add rsp, 40
    pop rbx
    pop rbp
    ret

; ----------------------------------------------------------------------------
; read_double: Prompts with rcx, reads IEEE-754 double into [rdx].
; Input:  rcx = prompt string, rdx = address of qword double
; Output: rax = 1 if valid, 0 if invalid, -1 on EOF
; ----------------------------------------------------------------------------
read_double:
    push rbp
    mov rbp, rsp
    push rbx
    push rsi
    sub rsp, 32                 ; 2 pushes (even) -> 32 keeps rsp 16-byte aligned

    mov rbx, rcx                ; prompt
    mov rsi, rdx                ; destination double*

    lea rcx, [fmt_str]
    mov rdx, rbx
    call [printf]

    call read_line
    cmp rax, -1
    je .eof

    lea rcx, [line_buf]
    lea rdx, [fmt_dbl_strict]
    mov r8, rsi
    lea r9, [tmp_char]
    call [sscanf]

    cmp eax, 1
    jne .invalid

    mov rax, 1
    jmp .done

.invalid:
    lea rcx, [msg_invalid_num]
    call [printf]
    xor eax, eax
    jmp .done

.eof:
    mov rax, -1

.done:
    add rsp, 32
    pop rsi
    pop rbx
    pop rbp
    ret

; ----------------------------------------------------------------------------
; print_binary_32: Prints 32-bit integer in ecx as 8 nibble groups (MSB->LSB)
; Uses CPU bit-shift (shl) and carry flag (jc) to visualize each bit
; ----------------------------------------------------------------------------
print_binary_32:
    push rbp
    mov rbp, rsp
    push rbx
    push rsi
    sub rsp, 32

    mov ebx, ecx                ; value to print
    mov esi, 32                 ; bit counter

.bit_loop:
    shl ebx, 1                  ; shift MSB into Carry Flag (CF)
    jc .is_one
    lea rcx, [bit_0_str]
    jmp .print_bit
.is_one:
    lea rcx, [bit_1_str]
.print_bit:
    call [printf]

    dec esi
    jz .bits_done

    ; Print space every 4 bits for visual nibble grouping
    mov eax, esi
    and eax, 3
    jnz .bit_loop

    lea rcx, [bit_space]
    call [printf]
    jmp .bit_loop

.bits_done:
    lea rcx, [ansi_reset]
    call [printf]

    add rsp, 32
    pop rsi
    pop rbx
    pop rbp
    ret

; ----------------------------------------------------------------------------
; add_history: Appends "<last_expr> = <last_result_str>" into memory buffer
; ----------------------------------------------------------------------------
add_history:
    push rbp
    mov rbp, rsp
    push rbx
    push rsi
    push rdi
    sub rsp, 40                 ; 3 pushes (odd) -> 40

    lea rcx, [temp_buf]
    lea rdx, [fmt_hist_entry]
    lea r8, [last_expr]
    lea r9, [last_result_str]
    call [sprintf]

    mov rax, [history_count]
    cmp rax, HISTORY_MAX
    jl .append_slot

    ; Buffer full: shift slots 1..9 down to 0..8
    lea rsi, [history_buf + 128]
    lea rdi, [history_buf]
    mov rcx, (HISTORY_MAX - 1) * 128
    rep movsb
    mov rax, HISTORY_MAX - 1
    jmp .copy_new

.append_slot:
    inc qword [history_count]

.copy_new:
    imul rax, 128
    lea rdi, [history_buf]
    add rdi, rax
    lea rsi, [temp_buf]
    mov rcx, 128
    rep movsb

    add rsp, 40
    pop rdi
    pop rsi
    pop rbx
    pop rbp
    ret

; ----------------------------------------------------------------------------
; record_result_dbl: Saves num_res to LCD state, prints result, logs history
; ----------------------------------------------------------------------------
record_result_dbl:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    mov rax, [num_res]
    mov [last_dbl_val], rax
    mov byte [last_int_valid], 0

    lea rcx, [last_result_str]
    lea rdx, [fmt_res_dbl]
    movsd xmm2, qword [num_res]
    mov r8, qword [num_res]
    call [sprintf]

    lea rcx, [fmt_res_box]
    lea rdx, [last_expr]
    lea r8, [last_result_str]
    call [printf]

    call add_history

    add rsp, 32
    pop rbp
    ret

; ----------------------------------------------------------------------------
; record_result_int: Saves int_res to LCD state, prints result, logs history
; ----------------------------------------------------------------------------
record_result_int:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    mov rax, [int_res]
    mov [last_int_val], rax
    mov byte [last_int_valid], 1

    lea rcx, [last_result_str]
    lea rdx, [fmt_res_int]
    mov r8, rax
    call [sprintf]

    lea rcx, [fmt_res_box]
    lea rdx, [last_expr]
    lea r8, [last_result_str]
    call [printf]

    call add_history

    add rsp, 32
    pop rbp
    ret

; ----------------------------------------------------------------------------
; print_visual_dashboard: Renders the calculator LCD, Keypad, and Main Menu
; ----------------------------------------------------------------------------
print_visual_dashboard:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    call clear_screen

    lea rcx, [ui_top_border]
    call [printf]
    lea rcx, [ui_title_line]
    call [printf]
    lea rcx, [ui_sep_lcd]
    call [printf]
    lea rcx, [ui_lcd_hdr]
    call [printf]

    lea rcx, [ui_lcd_expr]
    lea rdx, [last_expr]
    call [printf]

    lea rcx, [ui_lcd_res]
    lea rdx, [last_result_str]
    call [printf]

    cmp byte [last_int_valid], 1
    jne .show_float_lcd

    lea rcx, [ui_lcd_hex]
    mov rdx, [last_int_val]
    mov r8, [last_int_val]
    call [printf]

    lea rcx, [ui_lcd_bin_pre]
    call [printf]
    mov ecx, dword [last_int_val]
    call print_binary_32
    lea rcx, [ui_lcd_bin_post]
    call [printf]
    jmp .show_keypad

.show_float_lcd:
    lea rcx, [ui_lcd_flt_info]
    mov rdx, [last_dbl_val]
    call [printf]

.show_keypad:
    lea rcx, [ui_sep_lcd]
    call [printf]
    lea rcx, [ui_keypad_1]
    call [printf]
    lea rcx, [ui_keypad_2]
    call [printf]
    lea rcx, [ui_keypad_3]
    call [printf]
    lea rcx, [ui_keypad_4]
    call [printf]
    lea rcx, [ui_keypad_5]
    call [printf]
    lea rcx, [ui_keypad_6]
    call [printf]
    lea rcx, [ui_keypad_7]
    call [printf]
    lea rcx, [ui_keypad_8]
    call [printf]
    lea rcx, [ui_keypad_9]
    call [printf]
    lea rcx, [ui_menu_hdr]
    call [printf]

    add rsp, 32
    pop rbp
    ret

; ----------------------------------------------------------------------------
; show_history: Displays all stored calculations in the memory buffer
; ----------------------------------------------------------------------------
show_history:
    push rbp
    mov rbp, rsp
    push rbx
    push rsi
    sub rsp, 32

    lea rcx, [hist_hdr]
    call [printf]

    mov rax, [history_count]
    test rax, rax
    jnz .has_items

    lea rcx, [hist_empty]
    call [printf]
    jmp .done

.has_items:
    xor rbx, rbx
    lea rsi, [history_buf]

.hist_loop:
    cmp rbx, [history_count]
    jge .done

    lea rcx, [hist_row]
    mov rdx, rbx
    inc rdx                     ; 1-based index
    mov r8, rsi
    call [printf]

    add rsi, 128
    inc rbx
    jmp .hist_loop

.done:
    lea rcx, [hist_ftr]
    call [printf]
    call wait_enter

    add rsp, 32
    pop rsi
    pop rbx
    pop rbp
    ret

; ----------------------------------------------------------------------------
; wait_enter: Pauses before clearing/redrawing dashboard in interactive mode
; ----------------------------------------------------------------------------
wait_enter:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    cmp byte [is_tty], 1
    jne .skip
    lea rcx, [prompt_enter]
    call [printf]
    call read_line
.skip:
    add rsp, 32
    pop rbp
    ret

section '.data' data readable writeable
    fmt_int_strict  db '%lld %c', 0
    fmt_dbl_strict  db '%lf %c', 0
    tmp_int64       dq 0
    tmp_char        db 0
