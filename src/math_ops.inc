; ============================================================================
; math_ops.inc - Arithmetic, Scientific (x87 FPU), Base Converter,
;                Bitwise ALU Visualizer & Advanced Math Utilities (x86-64)
; ============================================================================

section '.text' code readable executable

; ============================================================================
; 1. BASIC ARITHMETIC MENU
; ============================================================================
menu_basic:
    push rbp
    mov rbp, rsp
    push rbx
    sub rsp, 40                 ; 1 push (odd) -> 40 keeps 16-byte alignment

.loop:
    lea rcx, [sub_basic_menu]
    call [printf]

    lea rcx, [prompt_choice]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    mov rbx, rdx                ; rbx = choice
    cmp rbx, 0
    je .exit_menu
    cmp rbx, 5
    je .do_modulo
    cmp rbx, 1
    jl .invalid
    cmp rbx, 4
    jg .invalid

    ; Read two floating-point numbers (for +, -, *, /)
    lea rcx, [prompt_first]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    lea rcx, [prompt_second]
    lea rdx, [num_b]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    cmp rbx, 1
    je .do_add
    cmp rbx, 2
    je .do_sub
    cmp rbx, 3
    je .do_mul
    jmp .do_div

.do_add:
    fld qword [num_a]
    fld qword [num_b]
    faddp st1, st0
    fstp qword [num_res]
    lea rbx, [op_add]
    jmp .finish_fp

.do_sub:
    fld qword [num_a]
    fld qword [num_b]
    fsubp st1, st0
    fstp qword [num_res]
    lea rbx, [op_sub]
    jmp .finish_fp

.do_mul:
    fld qword [num_a]
    fld qword [num_b]
    fmulp st1, st0
    fstp qword [num_res]
    lea rbx, [op_mul]
    jmp .finish_fp

.do_div:
    fld qword [num_b]
    ftst
    fstsw ax
    fstp st0                    ; clean FPU stack
    test ah, 0x40               ; C3=1 => num_b == 0.0
    jnz .err_div_zero

    fld qword [num_a]
    fld qword [num_b]
    fdivp st1, st0
    fstp qword [num_res]
    lea rbx, [op_div]

.finish_fp:
    call format_bin_fp_and_record
    jmp .exit_menu

.err_div_zero:
    lea rcx, [msg_div_zero]
    call [printf]
    call wait_enter
    jmp .loop

.do_modulo:
    lea rcx, [prompt_int1]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop
    mov [int_a], rdx

    lea rcx, [prompt_int2]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop
    mov [int_b], rdx

    test rdx, rdx
    jz .err_div_zero

    mov rax, [int_a]
    cqo
    idiv qword [int_b]
    mov [int_res], rdx          ; remainder in rdx

    ; sprintf(last_expr, "%lld %% %lld", int_a, int_b) -> use dedicated fmt_mod_expr
    lea rcx, [last_expr]
    lea rdx, [fmt_mod_expr]
    mov r8, [int_a]
    mov r9, [int_b]
    call [sprintf]

    call record_result_int
    call wait_enter
    jmp .exit_menu

.invalid:
    lea rcx, [msg_invalid_opt]
    call [printf]
    jmp .loop

.exit_menu:
    add rsp, 40
    pop rbx
    pop rbp
    ret

; Clean helper used by Basic Arithmetic to format 2-double expressions
; Input: rbx = pointer to operator string ("+", "-", "*", "/")
format_bin_fp_and_record:
    push rbp
    mov rbp, rsp
    sub rsp, 48                 ; 32 shadow + 16 for 5th arg

    lea rcx, [last_expr]
    lea rdx, [fmt_expr_2]
    movsd xmm2, qword [num_a]
    mov r8, qword [num_a]
    mov r9, rbx
    mov rax, [num_b]
    mov [rsp+32], rax
    call [sprintf]

    call record_result_dbl
    call wait_enter

    add rsp, 48
    pop rbp
    ret

; ============================================================================
; 2. SCIENTIFIC & TRIGONOMETRIC MENU (x87 FPU)
; ============================================================================
menu_scientific:
    push rbp
    mov rbp, rsp
    push rbx
    sub rsp, 40

.loop:
    lea rcx, [sub_sci_menu]
    call [printf]

    lea rcx, [prompt_choice]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    mov rbx, rdx
    cmp rbx, 0
    je .exit_menu
    cmp rbx, 1
    je .sci_pow
    cmp rbx, 2
    je .sci_sqrt
    cmp rbx, 3
    je .sci_fact
    cmp rbx, 4
    je .sci_sin
    cmp rbx, 5
    je .sci_cos
    cmp rbx, 6
    je .sci_tan
    cmp rbx, 7
    je .sci_ln
    cmp rbx, 8
    je .sci_log10
    cmp rbx, 9
    je .sci_pct

    lea rcx, [msg_invalid_opt]
    call [printf]
    jmp .loop

; --- Power: x^y ---
.sci_pow:
    lea rcx, [prompt_base_x]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    lea rcx, [prompt_exp_y]
    lea rdx, [num_b]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    call compute_power          ; returns rax = 1 if ok, 0 if domain error
    test rax, rax
    jz .sci_err_wait

    sub rsp, 16
    lea rcx, [last_expr]
    lea rdx, [fmt_expr_pow]
    movsd xmm2, qword [num_a]
    mov r8, qword [num_a]
    movsd xmm3, qword [num_b]
    mov r9, qword [num_b]
    call [sprintf]
    add rsp, 16

    call record_result_dbl
    call wait_enter
    jmp .exit_menu

; --- Square Root: sqrt(x) ---
.sci_sqrt:
    lea rcx, [prompt_val]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    fld qword [num_a]
    ftst
    fstsw ax
    test ah, 0x01               ; C0=1 => num_a < 0.0
    jnz .err_neg_sqrt

    fsqrt
    fstp qword [num_res]

    lea r8, [fn_sqrt]
    call format_unary_fp_and_record
    jmp .exit_menu

.err_neg_sqrt:
    fstp st0
    lea rcx, [msg_neg_sqrt]
    call [printf]
    jmp .sci_err_wait

; --- Factorial: n! ---
.sci_fact:
    lea rcx, [prompt_fact]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    cmp rdx, 0
    jl .err_fact_range
    cmp rdx, 20
    jg .err_fact_range

    mov [int_a], rdx
    mov rax, 1
    mov rcx, 2
.fact_loop:
    cmp rcx, [int_a]
    jg .fact_done
    mul rcx                     ; note: mul clobbers rdx (rdx:rax = rax * rcx)
    inc rcx
    jmp .fact_loop
.fact_done:
    mov [int_res], rax

    lea rcx, [last_expr]
    lea rdx, [fmt_expr_fact]
    mov r8, [int_a]
    call [sprintf]

    call record_result_int
    call wait_enter
    jmp .exit_menu

.err_fact_range:
    lea rcx, [msg_fact_range]
    call [printf]
    jmp .sci_err_wait

; --- sin(deg) ---
.sci_sin:
    lea rcx, [prompt_deg]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    call deg_to_rad
    fsin
    call snap_tiny_zero
    fstp qword [num_res]

    lea r8, [fn_sin]
    call format_unary_fp_and_record
    jmp .exit_menu

; --- cos(deg) ---
.sci_cos:
    lea rcx, [prompt_deg]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    call deg_to_rad
    fcos
    call snap_tiny_zero
    fstp qword [num_res]

    lea r8, [fn_cos]
    call format_unary_fp_and_record
    jmp .exit_menu

; --- tan(deg) ---
.sci_tan:
    lea rcx, [prompt_deg]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    call deg_to_rad
    fld st0                     ; ST0 = rad, ST1 = rad
    fcos
    fabs
    fcomp qword [const_eps]
    fstsw ax
    test ah, 0x01               ; C0=1 => |cos| < eps
    jnz .err_tan_undef

    fptan                       ; ST0 = 1.0, ST1 = tan(rad)
    fstp st0                    ; pop 1.0
    call snap_tiny_zero
    fstp qword [num_res]

    lea r8, [fn_tan]
    call format_unary_fp_and_record
    jmp .exit_menu

.err_tan_undef:
    fstp st0                    ; pop rad
    lea rcx, [msg_tan_undef]
    call [printf]
    jmp .sci_err_wait

; --- ln(x) ---
.sci_ln:
    lea rcx, [prompt_val]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    fld qword [num_a]
    ftst
    fstsw ax
    test ah, 0x41               ; C3|C0 => num_a <= 0.0
    jnz .err_log_domain

    fldln2
    fxch
    fyl2x
    fstp qword [num_res]

    lea r8, [fn_ln]
    call format_unary_fp_and_record
    jmp .exit_menu

; --- log10(x) ---
.sci_log10:
    lea rcx, [prompt_val]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    fld qword [num_a]
    ftst
    fstsw ax
    test ah, 0x41               ; C3|C0 => num_a <= 0.0
    jnz .err_log_domain

    fldlg2
    fxch
    fyl2x
    fstp qword [num_res]

    lea r8, [fn_log10]
    call format_unary_fp_and_record
    jmp .exit_menu

.err_log_domain:
    fstp st0
    lea rcx, [msg_log_domain]
    call [printf]
    jmp .sci_err_wait

; --- Percentage: x% of y ---
.sci_pct:
    lea rcx, [prompt_pct_x]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    lea rcx, [prompt_pct_y]
    lea rdx, [num_b]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    fld qword [num_a]
    fld qword [const_100]
    fdivp st1, st0
    fld qword [num_b]
    fmulp st1, st0
    fstp qword [num_res]

    lea rcx, [last_expr]
    lea rdx, [fmt_expr_pct]
    movsd xmm2, qword [num_a]
    mov r8, qword [num_a]
    movsd xmm3, qword [num_b]
    mov r9, qword [num_b]
    call [sprintf]

    call record_result_dbl
    call wait_enter
    jmp .exit_menu

.sci_err_wait:
    call wait_enter
    jmp .loop

.exit_menu:
    add rsp, 40
    pop rbx
    pop rbp
    ret

; Helper: pushes num_a converted from degrees to radians onto FPU ST(0)
deg_to_rad:
    fld qword [num_a]
    fldpi
    fmulp st1, st0
    fld qword [const_180]
    fdivp st1, st0
    ret

; Helper: snaps ST(0) to 0.0 if |ST(0)| < const_eps
snap_tiny_zero:
    fld st0
    fabs
    fcomp qword [const_eps]
    fstsw ax
    test ah, 0x01               ; C0=1 => |ST(0)| < eps
    jz .keep
    fstp st0
    fldz
.keep:
    ret

; Helper: formats unary fn(num_a) and records result. Input: r8 = function name ptr
format_unary_fp_and_record:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    lea rcx, [last_expr]
    lea rdx, [fmt_expr_1]
    ; r8 already holds fn name
    movsd xmm3, qword [num_a]
    mov r9, qword [num_a]
    call [sprintf]

    call record_result_dbl
    call wait_enter

    add rsp, 32
    pop rbp
    ret

; Helper: computes [num_a]^[num_b] -> [num_res]. Returns rax=1 ok, 0 err
compute_power:
    push rbp
    mov rbp, rsp
    push rbx
    sub rsp, 40

    xor ebx, ebx                ; sign flag (0 = positive result, 1 = negate)

    ; Check if base x == 0
    fld qword [num_a]
    ftst
    fstsw ax
    test ah, 0x40               ; C3=1 => x == 0
    jnz .base_zero
    test ah, 0x01               ; C0=0 => x > 0
    jz .base_pos

    ; Base x < 0: check if exponent y is an integer
    fstp st0                    ; pop x
    fld qword [num_b]
    fld st0
    frndint
    fcomp st1
    fstsw ax
    fstp st0                    ; pop y
    test ah, 0x40               ; C3=1 => frndint(y) == y
    jz .err_neg_base_frac

    ; Check if integer y is odd
    cvttsd2si rax, qword [num_b]
    test rax, 1
    jz .abs_base
    mov ebx, 1
.abs_base:
    fld qword [num_a]
    fabs
    jmp .do_pow_pos

.base_zero:
    fstp st0                    ; pop x
    fld qword [num_b]
    ftst
    fstsw ax
    fstp st0
    test ah, 0x01               ; C0=1 => y < 0
    jnz .err_zero_neg
    test ah, 0x40               ; C3=1 => y == 0
    jnz .res_one                ; 0^0 = 1
    fldz
    fstp qword [num_res]
    mov rax, 1
    jmp .done

.res_one:
    fld1
    fstp qword [num_res]
    mov rax, 1
    jmp .done

.base_pos:
    ; ST(0) = x > 0
.do_pow_pos:
    fld qword [num_b]           ; ST0 = y, ST1 = |x|
    fxch                        ; ST0 = |x|, ST1 = y
    fyl2x                       ; ST0 = y * log2(|x|) = z
    fld st0                     ; ST0 = z, ST1 = z
    frndint                     ; ST0 = round(z), ST1 = z
    fsub st1, st0               ; ST0 = round(z), ST1 = frac in [-0.5, 0.5]
    fxch                        ; ST0 = frac, ST1 = round(z)
    f2xm1                       ; ST0 = 2^frac - 1
    fld1
    faddp st1, st0              ; ST0 = 2^frac, ST1 = round(z)
    fscale                      ; ST0 = 2^z = |x|^y, ST1 = round(z)
    fstp st1                    ; ST0 = |x|^y

    test ebx, ebx
    jz .store_ok
    fchs
.store_ok:
    fstp qword [num_res]
    mov rax, 1
    jmp .done

.err_neg_base_frac:
    lea rcx, [msg_pow_domain]
    call [printf]
    xor eax, eax
    jmp .done

.err_zero_neg:
    lea rcx, [msg_pow_0_neg]
    call [printf]
    xor eax, eax

.done:
    add rsp, 40
    pop rbx
    pop rbp
    ret

; ============================================================================
; 3. NUMBER SYSTEM CONVERTER & 32-BIT VISUAL BIT MAP
; ============================================================================
menu_converter:
    push rbp
    mov rbp, rsp
    push rbx
    sub rsp, 40

.loop:
    lea rcx, [sub_conv_menu]
    call [printf]

    lea rcx, [prompt_choice]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    mov rbx, rdx
    cmp rbx, 0
    je .exit_menu
    cmp rbx, 1
    je .conv_dec
    cmp rbx, 2
    je .conv_bin
    cmp rbx, 3
    je .conv_hex
    cmp rbx, 4
    je .conv_oct

    lea rcx, [msg_invalid_opt]
    call [printf]
    jmp .loop

.conv_dec:
    lea rcx, [prompt_dec]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop
    mov [int_res], rdx
    lea rcx, [last_expr]
    lea rdx, [fmt_conv_dec]
    mov r8, [int_res]
    call [sprintf]
    jmp .show_conv

.conv_bin:
    lea rcx, [fmt_str]
    lea rdx, [prompt_bin]
    call [printf]
    call read_line
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .invalid_bin

    xor rdx, rdx
    lea rsi, [line_buf]
    xor rcx, rcx
.bin_parse:
    mov al, [rsi + rcx]
    test al, al
    jz .bin_ok
    cmp al, '0'
    je .bin_zero
    cmp al, '1'
    je .bin_one
    jmp .invalid_bin
.bin_zero:
    shl rdx, 1
    inc rcx
    jmp .bin_parse
.bin_one:
    shl rdx, 1
    or rdx, 1
    inc rcx
    jmp .bin_parse
.invalid_bin:
    lea rcx, [msg_invalid_num]
    call [printf]
    jmp .loop
.bin_ok:
    mov [int_res], rdx
    lea rcx, [last_expr]
    lea rdx, [fmt_conv_bin]
    lea r8, [line_buf]
    call [sprintf]
    jmp .show_conv

.conv_hex:
    lea rcx, [fmt_str]
    lea rdx, [prompt_hex_in]
    call [printf]
    call read_line
    cmp rax, -1
    je .exit_menu

    lea rcx, [line_buf]
    lea rdx, [fmt_hex_strict]
    lea r8, [int_res]
    lea r9, [tmp_char]
    call [sscanf]
    cmp eax, 1
    jne .invalid_bin

    lea rcx, [last_expr]
    lea rdx, [fmt_conv_hex]
    mov r8, [int_res]
    call [sprintf]
    jmp .show_conv

.conv_oct:
    lea rcx, [fmt_str]
    lea rdx, [prompt_oct_in]
    call [printf]
    call read_line
    cmp rax, -1
    je .exit_menu

    lea rcx, [line_buf]
    lea rdx, [fmt_oct_strict]
    lea r8, [int_res]
    lea r9, [tmp_char]
    call [sscanf]
    cmp eax, 1
    jne .invalid_bin

    lea rcx, [last_expr]
    lea rdx, [fmt_conv_oct]
    mov r8, [int_res]
    call [sprintf]

.show_conv:
    call print_number_visual
    call record_result_int
    call wait_enter
    jmp .exit_menu

.exit_menu:
    add rsp, 40
    pop rbx
    pop rbp
    ret

print_number_visual:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    lea rcx, [conv_hdr]
    call [printf]
    lea rcx, [conv_dec_line]
    mov rdx, [int_res]
    call [printf]
    lea rcx, [conv_udec_line]
    mov rdx, [int_res]
    call [printf]
    lea rcx, [conv_hex_line]
    mov rdx, [int_res]
    call [printf]
    lea rcx, [conv_oct_line]
    mov rdx, [int_res]
    call [printf]

    lea rcx, [conv_bin_pre]
    call [printf]
    mov ecx, dword [int_res]
    call print_binary_32
    lea rcx, [conv_bin_post]
    call [printf]

    lea rcx, [conv_bit_idx]
    call [printf]
    lea rcx, [conv_ftr]
    call [printf]

    add rsp, 32
    pop rbp
    ret

; ============================================================================
; 4. BITWISE & ALU VISUALIZER MENU
; ============================================================================
menu_bitwise:
    push rbp
    mov rbp, rsp
    push rbx
    sub rsp, 40

.loop:
    lea rcx, [sub_bit_menu]
    call [printf]

    lea rcx, [prompt_choice]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    mov rbx, rdx
    cmp rbx, 0
    je .exit_menu
    cmp rbx, 1
    jl .invalid
    cmp rbx, 6
    jg .invalid

    lea rcx, [prompt_int1]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop
    mov [int_a], rdx

    cmp rbx, 4                  ; NOT is unary
    je .do_not

    cmp rbx, 5                  ; SHL / SHR take shift count 0..31
    jge .read_shift_cnt

    lea rcx, [prompt_int2]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop
    mov [int_b], rdx
    jmp .dispatch_bit

.read_shift_cnt:
    lea rcx, [prompt_shift]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop
    cmp rdx, 0
    jl .err_shift
    cmp rdx, 31
    jg .err_shift
    mov [int_b], rdx
    jmp .dispatch_bit

.err_shift:
    lea rcx, [msg_shift_range]
    call [printf]
    call wait_enter
    jmp .loop

.dispatch_bit:
    mov rax, [int_a]
    mov rdx, [int_b]

    cmp rbx, 1
    je .do_and
    cmp rbx, 2
    je .do_or
    cmp rbx, 3
    je .do_xor
    cmp rbx, 5
    je .do_shl
    jmp .do_shr

.do_and:
    and rax, rdx
    mov [int_res], rax
    lea r8, [op_and]
    jmp .finish_bit_bin

.do_or:
    or rax, rdx
    mov [int_res], rax
    lea r8, [op_or]
    jmp .finish_bit_bin

.do_xor:
    xor rax, rdx
    mov [int_res], rax
    lea r8, [op_xor]
    jmp .finish_bit_bin

.do_shl:
    mov cl, dl
    shl eax, cl                 ; 32-bit shift for clean 32-bit visual map
    cdqe                        ; sign-extend eax -> rax
    mov [int_res], rax
    lea r8, [op_shl]
    jmp .finish_bit_bin

.do_shr:
    mov cl, dl
    shr eax, cl                 ; zero-extends 32-bit result into rax
    mov [int_res], rax
    lea r8, [op_shr]
    jmp .finish_bit_bin

.do_not:
    mov eax, dword [int_a]
    not eax
    cdqe                        ; sign-extend eax -> rax
    mov [int_res], rax

    lea rcx, [last_expr]
    lea rdx, [fmt_not_expr]
    mov r8, [int_a]
    call [sprintf]

    call print_bitwise_visual_unary
    call record_result_int
    call wait_enter
    jmp .exit_menu

.finish_bit_bin:
    sub rsp, 16
    lea rcx, [last_expr]
    lea rdx, [fmt_bit_expr]
    mov r9, r8                  ; r9 = op string (4th arg)
    mov r8, [int_a]             ; r8 = int_a (3rd arg)
    mov rax, [int_b]
    mov [rsp+32], rax           ; 5th arg = int_b
    call [sprintf]
    add rsp, 16

    call print_bitwise_visual_binary
    call record_result_int
    call wait_enter
    jmp .exit_menu

.invalid:
    lea rcx, [msg_invalid_opt]
    call [printf]
    jmp .loop

.exit_menu:
    add rsp, 40
    pop rbx
    pop rbp
    ret

print_bitwise_visual_binary:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    lea rcx, [bit_vis_hdr]
    call [printf]

    lea rcx, [bit_vis_op_a]
    call [printf]
    mov ecx, dword [int_a]
    call print_binary_32
    lea rcx, [bit_vis_dec_hex]
    mov rdx, [int_a]
    mov r8d, dword [int_a]
    call [printf]

    lea rcx, [bit_vis_op_b]
    call [printf]
    mov ecx, dword [int_b]
    call print_binary_32
    lea rcx, [bit_vis_dec_hex]
    mov rdx, [int_b]
    mov r8d, dword [int_b]
    call [printf]

    lea rcx, [bit_vis_sep]
    call [printf]

    lea rcx, [bit_vis_res]
    call [printf]
    mov ecx, dword [int_res]
    call print_binary_32
    lea rcx, [bit_vis_dec_hex]
    mov rdx, [int_res]
    mov r8d, dword [int_res]
    call [printf]

    lea rcx, [bit_vis_ftr]
    call [printf]

    add rsp, 32
    pop rbp
    ret

print_bitwise_visual_unary:
    push rbp
    mov rbp, rsp
    sub rsp, 32

    lea rcx, [bit_vis_hdr]
    call [printf]

    lea rcx, [bit_vis_op_a]
    call [printf]
    mov ecx, dword [int_a]
    call print_binary_32
    lea rcx, [bit_vis_dec_hex]
    mov rdx, [int_a]
    mov r8d, dword [int_a]
    call [printf]

    lea rcx, [bit_vis_sep]
    call [printf]

    lea rcx, [bit_vis_res]
    call [printf]
    mov ecx, dword [int_res]
    call print_binary_32
    lea rcx, [bit_vis_dec_hex]
    mov rdx, [int_res]
    mov r8d, dword [int_res]
    call [printf]

    lea rcx, [bit_vis_ftr]
    call [printf]

    add rsp, 32
    pop rbp
    ret

; ============================================================================
; 5. ADVANCED MATH UTILITIES (Quadratic Solver, Prime Check, Fibonacci)
; ============================================================================
menu_advanced:
    push rbp
    mov rbp, rsp
    push rbx
    push r12
    push r13
    sub rsp, 40

.loop:
    lea rcx, [sub_adv_menu]
    call [printf]

    lea rcx, [prompt_choice]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    mov rbx, rdx
    cmp rbx, 0
    je .exit_menu
    cmp rbx, 1
    je .do_quadratic
    cmp rbx, 2
    je .do_prime
    cmp rbx, 3
    je .do_fib

    lea rcx, [msg_invalid_opt]
    call [printf]
    jmp .loop

; --- Quadratic Solver: ax^2 + bx + c = 0 ---
.do_quadratic:
    lea rcx, [prompt_qa]
    lea rdx, [num_a]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    fld qword [num_a]
    ftst
    fstsw ax
    fstp st0
    test ah, 0x40               ; C3=1 => a == 0
    jnz .err_quad_a_zero

    lea rcx, [prompt_qb]
    lea rdx, [num_b]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    lea rcx, [prompt_qc]
    lea rdx, [num_c]
    call read_double
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    sub rsp, 16
    lea rcx, [quad_hdr]
    movsd xmm1, qword [num_a]
    mov rdx, qword [num_a]
    movsd xmm2, qword [num_b]
    mov r8, qword [num_b]
    movsd xmm3, qword [num_c]
    mov r9, qword [num_c]
    call [printf]
    add rsp, 16

    ; Compute D = b^2 - 4ac
    fld qword [num_b]
    fmul st0, st0               ; b^2
    fld qword [const_4]
    fld qword [num_a]
    fmulp st1, st0
    fld qword [num_c]
    fmulp st1, st0              ; 4ac
    fsubp st1, st0              ; b^2 - 4ac
    fst qword [fpu_tmp]         ; D in fpu_tmp, still on ST(0)

    lea rcx, [quad_disc]
    movsd xmm1, qword [fpu_tmp]
    mov rdx, qword [fpu_tmp]
    call [printf]

    ; Compute 2a into fpu_tmp2
    fld qword [const_2]
    fld qword [num_a]
    fmulp st1, st0
    fstp qword [fpu_tmp2]

    fld qword [fpu_tmp]
    ftst
    fstsw ax
    test ah, 0x01               ; C0=1 => D < 0
    jnz .quad_complex
    test ah, 0x40               ; C3=1 => D == 0
    jnz .quad_one_real

    ; D > 0: x1 = (-b + sqrt(D)) / 2a, x2 = (-b - sqrt(D)) / 2a
    fsqrt                       ; ST0 = sqrt(D)
    fst qword [fpu_tmp]         ; store sqrt(D)
    fld qword [num_b]
    fchs                        ; -b
    fadd st0, st1               ; -b + sqrt(D)
    fdiv qword [fpu_tmp2]       ; x1
    fstp qword [num_res]        ; x1 -> num_res

    fld qword [num_b]
    fchs                        ; -b
    fsubrp st1, st0             ; -b - sqrt(D) (and pop sqrt(D))
    fdiv qword [fpu_tmp2]       ; x2
    fstp qword [fpu_tmp]        ; x2 -> fpu_tmp

    lea rcx, [quad_two_real]
    movsd xmm1, qword [num_res]
    mov rdx, qword [num_res]
    movsd xmm2, qword [fpu_tmp]
    mov r8, qword [fpu_tmp]
    call [printf]

    lea rcx, [last_expr]
    lea rdx, [fmt_quad_expr]
    movsd xmm2, qword [num_a]
    mov r8, qword [num_a]
    call [sprintf]
    lea rcx, [last_result_str]
    lea rdx, [fmt_quad_res2]
    movsd xmm2, qword [num_res]
    mov r8, qword [num_res]
    movsd xmm3, qword [fpu_tmp]
    mov r9, qword [fpu_tmp]
    call [sprintf]
    mov byte [last_int_valid], 0
    mov rax, [num_res]
    mov [last_dbl_val], rax
    call add_history
    call wait_enter
    jmp .exit_menu

.quad_one_real:
    fstp st0                    ; pop D=0
    fld qword [num_b]
    fchs
    fdiv qword [fpu_tmp2]
    fstp qword [num_res]

    lea rcx, [quad_one_real]
    movsd xmm1, qword [num_res]
    mov rdx, qword [num_res]
    call [printf]

    lea rcx, [last_expr]
    lea rdx, [fmt_quad_expr]
    movsd xmm2, qword [num_a]
    mov r8, qword [num_a]
    call [sprintf]
    call record_result_dbl
    call wait_enter
    jmp .exit_menu

.quad_complex:
    fchs                        ; -D > 0
    fsqrt                       ; sqrt(-D)
    fdiv qword [fpu_tmp2]       ; imag = sqrt(-D)/(2a)
    fstp qword [fpu_tmp]

    fld qword [num_b]
    fchs
    fdiv qword [fpu_tmp2]       ; real = -b/(2a)
    fstp qword [num_res]

    sub rsp, 16
    lea rcx, [quad_complex]
    movsd xmm1, qword [num_res]
    mov rdx, qword [num_res]
    movsd xmm2, qword [fpu_tmp]
    mov r8, qword [fpu_tmp]
    movsd xmm3, qword [num_res]
    mov r9, qword [num_res]
    mov rax, [fpu_tmp]
    mov [rsp+32], rax
    call [printf]
    add rsp, 16

    lea rcx, [last_expr]
    lea rdx, [fmt_quad_expr]
    movsd xmm2, qword [num_a]
    mov r8, qword [num_a]
    call [sprintf]
    lea rcx, [last_result_str]
    lea rdx, [fmt_quad_cplx_s]
    movsd xmm2, qword [num_res]
    mov r8, qword [num_res]
    movsd xmm3, qword [fpu_tmp]
    mov r9, qword [fpu_tmp]
    call [sprintf]
    mov byte [last_int_valid], 0
    mov rax, [num_res]
    mov [last_dbl_val], rax
    call add_history
    call wait_enter
    jmp .exit_menu

.err_quad_a_zero:
    lea rcx, [msg_quad_not]
    call [printf]
    call wait_enter
    jmp .loop

; --- Prime Number Checker ---
.do_prime:
    lea rcx, [prompt_prime]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    cmp rdx, 2
    jl .err_prime_range

    mov [int_a], rdx
    mov rcx, 2
.prime_loop:
    mov rax, rcx
    mul rcx                     ; rax = rcx * rcx
    cmp rax, [int_a]
    jg .is_prime

    mov rax, [int_a]
    xor rdx, rdx
    div rcx
    test rdx, rdx
    jz .not_prime
    inc rcx
    jmp .prime_loop

.is_prime:
    lea rcx, [prime_is]
    mov rdx, [int_a]
    call [printf]

    lea rcx, [last_expr]
    lea rdx, [fmt_prime_expr]
    mov r8, [int_a]
    call [sprintf]
    lea rcx, [last_result_str]
    lea rdx, [str_prime_yes]
    call [sprintf]
    mov rax, [int_a]
    mov [last_int_val], rax
    mov byte [last_int_valid], 1
    call add_history
    call wait_enter
    jmp .exit_menu

.not_prime:
    mov [int_b], rcx            ; smallest factor
    lea rcx, [prime_not]
    mov rdx, [int_a]
    mov r8, [int_b]
    call [printf]

    lea rcx, [last_expr]
    lea rdx, [fmt_prime_expr]
    mov r8, [int_a]
    call [sprintf]
    lea rcx, [last_result_str]
    lea rdx, [fmt_prime_no]
    mov r8, [int_b]
    call [sprintf]
    mov rax, [int_a]
    mov [last_int_val], rax
    mov byte [last_int_valid], 1
    call add_history
    call wait_enter
    jmp .exit_menu

.err_prime_range:
    lea rcx, [msg_prime_range]
    call [printf]
    call wait_enter
    jmp .loop

; --- Fibonacci Sequence Generator ---
.do_fib:
    lea rcx, [prompt_fib]
    call read_int
    cmp rax, -1
    je .exit_menu
    test rax, rax
    jz .loop

    cmp rdx, 1
    jl .err_fib_range
    cmp rdx, 45
    jg .err_fib_range

    mov [int_a], rdx
    lea rcx, [fib_hdr]
    call [printf]

    xor r12, r12                ; f0 = 0
    mov r13, 1                  ; f1 = 1
    xor rbx, rbx                ; index i = 0
.fib_loop:
    cmp rbx, [int_a]
    jge .fib_done

    lea rcx, [fib_item]
    mov rdx, r12
    call [printf]

    mov [int_res], r12          ; track last printed term
    mov rax, r12
    add rax, r13
    mov r12, r13
    mov r13, rax

    inc rbx
    jmp .fib_loop

.fib_done:
    lea rcx, [newline_str]
    call [printf]

    lea rcx, [last_expr]
    lea rdx, [fmt_fib_expr]
    mov r8, [int_a]
    call [sprintf]

    call record_result_int
    call wait_enter
    jmp .exit_menu

.err_fib_range:
    lea rcx, [msg_fib_range]
    call [printf]
    call wait_enter
    jmp .loop

.exit_menu:
    add rsp, 40
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret

section '.data' data readable writeable
    fmt_mod_expr    db '%lld %% %lld', 0
    fmt_bit_expr    db '%lld %s %lld', 0
    fmt_not_expr    db 'NOT %lld', 0
    fmt_conv_dec    db 'DEC(%lld)', 0
    fmt_conv_bin    db 'BIN(%s)', 0
    fmt_conv_hex    db 'HEX(0x%llX)', 0
    fmt_conv_oct    db 'OCT(%llo)', 0
    fmt_hex_strict  db '%llX %c', 0
    fmt_oct_strict  db '%llo %c', 0
    fmt_quad_expr   db 'Quad(a=%.4g)', 0
    fmt_quad_res2   db 'x1=%.4g, x2=%.4g', 0
    fmt_quad_cplx_s db '%.4g +/- %.4gi', 0
    fmt_prime_expr  db 'isPrime(%lld)', 0
    str_prime_yes   db 'PRIME', 0
    fmt_prime_no    db 'Composite (factor %lld)', 0
    fmt_fib_expr    db 'Fib(%lld)', 0
