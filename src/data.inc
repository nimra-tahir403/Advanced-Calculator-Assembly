; ============================================================================
; data.inc - Constants, Strings, ANSI Visual UI & Memory Buffers (x86-64 FASM)
; ============================================================================

section '.data' data readable writeable

    ; --- Console & Runtime Handles ---
    hStdout         dq 0
    hStdin          dq 0
    console_mode    dd 0
    is_tty          db 0
    bytes_read      dd 0
    in_ch           db 0

    con_title       db 'COAL Project - Advanced Calculator (x86-64 Assembly)', 0

    ; --- Input & Formatting Buffers ---
    line_buf        rb 128
    temp_buf        rb 128
    last_expr       db 'Ready (No calculation yet)', 0
                    rb 100
    last_result_str db '0', 0
                    rb 126
    last_int_valid  db 1
    last_int_val    dq 0
    last_dbl_val    dq 0.0

    ; --- History Buffer (10 slots x 128 bytes = 1280 bytes) ---
    HISTORY_MAX     = 10
    history_count   dq 0
    history_buf     rb 1280

    ; --- Floating-Point Operands & Constants (x87 FPU) ---
    num_a           dq 0.0
    num_b           dq 0.0
    num_c           dq 0.0
    num_res         dq 0.0
    fpu_tmp         dq 0.0
    fpu_tmp2        dq 0.0
    fpu_cw_old      dw 0
    fpu_cw_trunc    dw 0

    const_180       dq 180.0
    const_100       dq 100.0
    const_2         dq 2.0
    const_4         dq 4.0
    const_eps       dq 0.0000000001
    const_zero      dq 0.0

    ; --- Integer Operands ---
    int_a           dq 0
    int_b           dq 0
    int_res         dq 0

    ; --- ANSI Control & Color Sequences ---
    ansi_cls        db 27, '[2J', 27, '[H', 0
    ansi_reset      db 27, '[0m', 0
    ansi_bold       db 27, '[1m', 0
    ansi_dim        db 27, '[90m', 0
    ansi_cyan       db 27, '[96m', 0
    ansi_green      db 27, '[92m', 0
    ansi_yellow     db 27, '[93m', 0
    ansi_red        db 27, '[91m', 0
    ansi_magenta    db 27, '[95m', 0
    ansi_white      db 27, '[97m', 0
    ansi_blue       db 27, '[94m', 0

    ; --- Scanf / Printf Format Strings ---
    fmt_str         db '%s', 0
    fmt_str_nl      db '%s', 13, 10, 0
    fmt_double      db '%lf', 0
    fmt_int64       db '%lld', 0
    fmt_hex         db '%llX', 0
    fmt_oct         db '%llo', 0
    fmt_res_dbl     db '%.6g', 0
    fmt_res_int     db '%lld', 0

    ; --- Visual Calculator UI Elements ---
    ui_top_border   db 27, '[96m', '╔══════════════════════════════════════════════════════════════════╗', 13, 10, 0
    ui_title_line   db '║   ', 27, '[1;97m', 'COAL ADVANCED CALCULATOR', 27, '[0;96m', '  │  ', 27, '[93m', 'x86-64 Assembly & x87 FPU Engine', 27, '[96m', '  ║', 13, 10, 0
    ui_sep_lcd      db '╠══════════════════════════════════════════════════════════════════╣', 13, 10, 0
    ui_lcd_hdr      db '║ ', 27, '[90m', 'LCD DISPLAY', 27, '[96m', '                                                      ║', 13, 10, 0
    ui_lcd_expr     db '║   ', 27, '[93m', 'EXPR   : ', 27, '[97m', '%-53s', 27, '[96m', ' ║', 13, 10, 0
    ui_lcd_res      db '║   ', 27, '[92m', 'RESULT : ', 27, '[1;92m', '%-53s', 27, '[0;96m', ' ║', 13, 10, 0
    ui_lcd_hex      db '║   ', 27, '[95m', 'HEX    : ', 27, '[97m', '0x%-16llX', 27, '[95m', '   OCT: ', 27, '[97m', '%-27llo', 27, '[96m', ' ║', 13, 10, 0
    ui_lcd_bin_pre  db '║   ', 27, '[94m', 'BIN(32): ', 0
    ui_lcd_bin_post db 27, '[96m', '               ║', 13, 10, 0
    ui_lcd_flt_info db '║   ', 27, '[90m', 'IEEE754: ', 27, '[97m', '0x%016llX', 27, '[90m', ' (64-bit FPU Double)               ', 27, '[96m', ' ║', 13, 10, 0

    ui_keypad_1     db '║  ', 27, '[90m', '┌───────┬───────┬───────┬───────┐   ┌────────┬────────┬────────┐', 27, '[96m', '║', 13, 10, 0
    ui_keypad_2     db '║  ', 27, '[90m', '│ ', 27, '[97m', '  7  ', 27, '[90m', ' │ ', 27, '[97m', '  8  ', 27, '[90m', ' │ ', 27, '[97m', '  9  ', 27, '[90m', ' │ ', 27, '[93m', '  ÷  ', 27, '[90m', ' │   │ ', 27, '[95m', ' sin() ', 27, '[90m', '│ ', 27, '[95m', ' cos() ', 27, '[90m', '│ ', 27, '[95m', ' tan() ', 27, '[90m', '│', 27, '[96m', '║', 13, 10, 0
    ui_keypad_3     db '║  ', 27, '[90m', '├───────┼───────┼───────┼───────┤   ├────────┼────────┼────────┤', 27, '[96m', '║', 13, 10, 0
    ui_keypad_4     db '║  ', 27, '[90m', '│ ', 27, '[97m', '  4  ', 27, '[90m', ' │ ', 27, '[97m', '  5  ', 27, '[90m', ' │ ', 27, '[97m', '  6  ', 27, '[90m', ' │ ', 27, '[93m', '  ×  ', 27, '[90m', ' │   │ ', 27, '[95m', '  x^y  ', 27, '[90m', '│ ', 27, '[95m', ' sqrt  ', 27, '[90m', '│ ', 27, '[95m', '  n!   ', 27, '[90m', '│', 27, '[96m', '║', 13, 10, 0
    ui_keypad_5     db '║  ', 27, '[90m', '├───────┼───────┼───────┼───────┤   ├────────┼────────┼────────┤', 27, '[96m', '║', 13, 10, 0
    ui_keypad_6     db '║  ', 27, '[90m', '│ ', 27, '[97m', '  1  ', 27, '[90m', ' │ ', 27, '[97m', '  2  ', 27, '[90m', ' │ ', 27, '[97m', '  3  ', 27, '[90m', ' │ ', 27, '[93m', '  -  ', 27, '[90m', ' │   │ ', 27, '[94m', '  AND  ', 27, '[90m', '│ ', 27, '[94m', '  OR   ', 27, '[90m', '│ ', 27, '[94m', '  XOR  ', 27, '[90m', '│', 27, '[96m', '║', 13, 10, 0
    ui_keypad_7     db '║  ', 27, '[90m', '├───────┼───────┼───────┼───────┤   ├────────┼────────┼────────┤', 27, '[96m', '║', 13, 10, 0
    ui_keypad_8     db '║  ', 27, '[90m', '│ ', 27, '[97m', '  0  ', 27, '[90m', ' │ ', 27, '[97m', '  .  ', 27, '[90m', ' │ ', 27, '[92m', '  =  ', 27, '[90m', ' │ ', 27, '[93m', '  +  ', 27, '[90m', ' │   │ ', 27, '[92m', '  BIN  ', 27, '[90m', '│ ', 27, '[92m', '  HEX  ', 27, '[90m', '│ ', 27, '[92m', '  OCT  ', 27, '[90m', '│', 27, '[96m', '║', 13, 10, 0
    ui_keypad_9     db '║  ', 27, '[90m', '└───────┴───────┴───────┴───────┘   └────────┴────────┴────────┘', 27, '[96m', '║', 13, 10, 0

    ui_menu_hdr     db '╠══════════════════════════════════════════════════════════════════╣', 13, 10
                    db '║  ', 27, '[1;97m', 'MAIN MENU', 27, '[0;96m', '                                                       ║', 13, 10
                    db '║   ', 27, '[93m', '[1]', 27, '[97m', ' Basic Arithmetic     (+, -, *, /, %%)                       ', 27, '[96m', '║', 13, 10
                    db '║   ', 27, '[93m', '[2]', 27, '[97m', ' Scientific & Trig    (x^y, sqrt, n!, sin/cos/tan, ln/log)  ', 27, '[96m', '║', 13, 10
                    db '║   ', 27, '[93m', '[3]', 27, '[97m', ' Number Base Converter & 32-Bit Visual Map                  ', 27, '[96m', '║', 13, 10
                    db '║   ', 27, '[93m', '[4]', 27, '[97m', ' Bitwise & ALU Logic  (AND, OR, XOR, NOT, SHL, SHR)         ', 27, '[96m', '║', 13, 10
                    db '║   ', 27, '[93m', '[5]', 27, '[97m', ' Advanced Math Tools  (Quadratic, Prime Check, Fibonacci)   ', 27, '[96m', '║', 13, 10
                    db '║   ', 27, '[93m', '[6]', 27, '[97m', ' Calculation History Log                                    ', 27, '[96m', '║', 13, 10
                    db '║   ', 27, '[91m', '[0]', 27, '[97m', ' Exit Calculator                                            ', 27, '[96m', '║', 13, 10
                    db '╚══════════════════════════════════════════════════════════════════╝', 27, '[0m', 13, 10, 0

    ; --- Sub-Menu Headers ---
    sub_basic_menu  db 13, 10, 27, '[96m', '┌── BASIC ARITHMETIC (x87 FPU / ALU) ──────────────────────────┐', 13, 10
                    db '│ ', 27, '[93m', '[1]', 27, '[97m', ' Addition (+)    ', 27, '[93m', '[2]', 27, '[97m', ' Subtraction (-)  ', 27, '[93m', '[3]', 27, '[97m', ' Multiply (*)   ', 27, '[96m', '│', 13, 10
                    db '│ ', 27, '[93m', '[4]', 27, '[97m', ' Division (/)    ', 27, '[93m', '[5]', 27, '[97m', ' Modulo (%%)       ', 27, '[91m', '[0]', 27, '[97m', ' Back           ', 27, '[96m', '│', 13, 10
                    db '└──────────────────────────────────────────────────────────────┘', 27, '[0m', 13, 10, 0

    sub_sci_menu    db 13, 10, 27, '[95m', '┌── SCIENTIFIC & TRIGONOMETRIC (x87 FPU) ──────────────────────┐', 13, 10
                    db '│ ', 27, '[93m', '[1]', 27, '[97m', ' Power (x^y)     ', 27, '[93m', '[2]', 27, '[97m', ' Square Root     ', 27, '[93m', '[3]', 27, '[97m', ' Factorial (n!)  ', 27, '[95m', '│', 13, 10
                    db '│ ', 27, '[93m', '[4]', 27, '[97m', ' sin(deg)        ', 27, '[93m', '[5]', 27, '[97m', ' cos(deg)        ', 27, '[93m', '[6]', 27, '[97m', ' tan(deg)       ', 27, '[95m', '│', 13, 10
                    db '│ ', 27, '[93m', '[7]', 27, '[97m', ' ln(x)           ', 27, '[93m', '[8]', 27, '[97m', ' log10(x)        ', 27, '[93m', '[9]', 27, '[97m', ' Percentage (%%) ', 27, '[95m', '│', 13, 10
                    db '│ ', 27, '[91m', '[0]', 27, '[97m', ' Back                                                      ', 27, '[95m', '│', 13, 10
                    db '└──────────────────────────────────────────────────────────────┘', 27, '[0m', 13, 10, 0

    sub_conv_menu   db 13, 10, 27, '[92m', '┌── NUMBER SYSTEM CONVERTER & BIT VISUALIZER ──────────────────┐', 13, 10
                    db '│ ', 27, '[93m', '[1]', 27, '[97m', ' Input Decimal     ', 27, '[93m', '[2]', 27, '[97m', ' Input Binary (e.g. 101101)         ', 27, '[92m', '│', 13, 10
                    db '│ ', 27, '[93m', '[3]', 27, '[97m', ' Input Hex (e.g. 2F)', 27, '[93m', '[4]', 27, '[97m', ' Input Octal (e.g. 75)   ', 27, '[91m', '[0]', 27, '[97m', ' Back ', 27, '[92m', '│', 13, 10
                    db '└──────────────────────────────────────────────────────────────┘', 27, '[0m', 13, 10, 0

    sub_bit_menu    db 13, 10, 27, '[94m', '┌── BITWISE & ALU VISUALIZER (CPU Instructions) ───────────────┐', 13, 10
                    db '│ ', 27, '[93m', '[1]', 27, '[97m', ' AND (&)     ', 27, '[93m', '[2]', 27, '[97m', ' OR (|)      ', 27, '[93m', '[3]', 27, '[97m', ' XOR (^)     ', 27, '[93m', '[4]', 27, '[97m', ' NOT (~)    ', 27, '[94m', '│', 13, 10
                    db '│ ', 27, '[93m', '[5]', 27, '[97m', ' SHL (<<)    ', 27, '[93m', '[6]', 27, '[97m', ' SHR (>>)    ', 27, '[91m', '[0]', 27, '[97m', ' Back                   ', 27, '[94m', '│', 13, 10
                    db '└──────────────────────────────────────────────────────────────┘', 27, '[0m', 13, 10, 0

    sub_adv_menu    db 13, 10, 27, '[93m', '┌── ADVANCED MATH UTILITIES ───────────────────────────────────┐', 13, 10
                    db '│ ', 27, '[93m', '[1]', 27, '[97m', ' Quadratic Equation Solver (ax^2 + bx + c = 0)             ', 27, '[93m', '│', 13, 10
                    db '│ ', 27, '[93m', '[2]', 27, '[97m', ' Prime Number Checker (with Factor Finder)                 ', 27, '[93m', '│', 13, 10
                    db '│ ', 27, '[93m', '[3]', 27, '[97m', ' Fibonacci Sequence Generator                              ', 27, '[93m', '│', 13, 10
                    db '│ ', 27, '[91m', '[0]', 27, '[97m', ' Back                                                      ', 27, '[93m', '│', 13, 10
                    db '└──────────────────────────────────────────────────────────────┘', 27, '[0m', 13, 10, 0

    ; --- Prompts & Messages ---
    prompt_choice   db 27, '[93m', 'Select option > ', 27, '[97m', 0
    prompt_first    db 'Enter first number  : ', 0
    prompt_second   db 'Enter second number : ', 0
    prompt_int1     db 'Enter integer A     : ', 0
    prompt_int2     db 'Enter integer B     : ', 0
    prompt_shift    db 'Enter shift count (0-31): ', 0
    prompt_val      db 'Enter value         : ', 0
    prompt_deg      db 'Enter angle (deg)   : ', 0
    prompt_pct_x    db 'Enter percentage (%) : ', 0
    prompt_pct_y    db 'Enter base value     : ', 0
    prompt_fact     db 'Enter integer n (0..20): ', 0
    prompt_base_x   db 'Enter base (x)      : ', 0
    prompt_exp_y    db 'Enter exponent (y)  : ', 0
    prompt_dec      db 'Enter Decimal integer  : ', 0
    prompt_bin      db 'Enter Binary (0/1 only): ', 0
    prompt_hex_in   db 'Enter Hex (e.g. 1A3F)  : ', 0
    prompt_oct_in   db 'Enter Octal (0-7 only) : ', 0
    prompt_qa       db 'Enter coefficient a : ', 0
    prompt_qb       db 'Enter coefficient b : ', 0
    prompt_qc       db 'Enter coefficient c : ', 0
    prompt_prime    db 'Enter integer (> 1) : ', 0
    prompt_fib      db 'Enter number of terms (1..45): ', 0
    prompt_enter    db 13, 10, 27, '[90m', 'Press [Enter] to return to dashboard...', 27, '[0m', 0

    msg_goodbye     db 13, 10, 27, '[96m', 'Thank you for using COAL Advanced Calculator! Goodbye.', 27, '[0m', 13, 10, 0
    msg_invalid_opt db 27, '[91m', '[!] Invalid choice. Please try again.', 27, '[0m', 13, 10, 0
    msg_invalid_num db 27, '[91m', '[!] Invalid numeric input. Please try again.', 27, '[0m', 13, 10, 0
    msg_div_zero    db 27, '[91m', '[!] Math Error: Division by zero is undefined!', 27, '[0m', 13, 10, 0
    msg_neg_sqrt    db 27, '[91m', '[!] Math Error: Square root of negative number!', 27, '[0m', 13, 10, 0
    msg_fact_range  db 27, '[91m', '[!] Range Error: Factorial supports 0 <= n <= 20 (64-bit limit).', 27, '[0m', 13, 10, 0
    msg_tan_undef   db 27, '[91m', '[!] Math Error: tan(angle) is undefined (cos = 0)!', 27, '[0m', 13, 10, 0
    msg_log_domain  db 27, '[91m', '[!] Domain Error: Logarithm requires x > 0!', 27, '[0m', 13, 10, 0
    msg_pow_domain  db 27, '[91m', '[!] Domain Error: Negative base requires an integer exponent!', 27, '[0m', 13, 10, 0
    msg_pow_0_neg   db 27, '[91m', '[!] Math Error: 0 raised to a negative power is undefined!', 27, '[0m', 13, 10, 0
    msg_shift_range db 27, '[91m', '[!] Range Error: Shift count must be 0..31.', 27, '[0m', 13, 10, 0
    msg_quad_not    db 27, '[91m', '[!] Coefficient a = 0: Not a quadratic equation (linear bx + c = 0).', 27, '[0m', 13, 10, 0
    msg_prime_range db 27, '[91m', '[!] Please enter an integer >= 2.', 27, '[0m', 13, 10, 0
    msg_fib_range   db 27, '[91m', '[!] Please enter terms between 1 and 45.', 27, '[0m', 13, 10, 0

    ; --- Visual Result Display Formats ---
    fmt_res_box     db 13, 10, 27, '[92m', '  ==> %s = %s', 27, '[0m', 13, 10, 0
    fmt_expr_2      db '%.6g %s %.6g', 0
    fmt_expr_2i     db '%lld %s %lld', 0
    fmt_expr_1      db '%s(%.6g)', 0
    fmt_expr_fact   db '%lld!', 0
    fmt_expr_pct    db '%.6g%% of %.6g', 0
    fmt_expr_pow    db '%.6g ^ %.6g', 0
    fmt_hist_entry  db '%s = %s', 0

    op_add          db '+', 0
    op_sub          db '-', 0
    op_mul          db '*', 0
    op_div          db '/', 0
    op_mod          db '%%', 0
    op_and          db 'AND', 0
    op_or           db 'OR', 0
    op_xor          db 'XOR', 0
    op_shl          db 'SHL', 0
    op_shr          db 'SHR', 0
    fn_sqrt         db 'sqrt', 0
    fn_sin          db 'sin', 0
    fn_cos          db 'cos', 0
    fn_tan          db 'tan', 0
    fn_ln           db 'ln', 0
    fn_log10        db 'log10', 0

    ; --- Number Converter & Bitwise Visual Strings ---
    bit_1_str       db 27, '[1;92m', '1', 0
    bit_0_str       db 27, '[90m', '0', 0
    bit_space       db ' ', 0
    newline_str     db 13, 10, 0

    conv_hdr        db 13, 10, 27, '[92m', '╔══ NUMBER SYSTEM VISUAL REPRESENTATION ═══════════════════════════╗', 13, 10, 0
    conv_dec_line   db '║  ', 27, '[93m', 'Decimal (Signed)   : ', 27, '[97m', '%-42lld', 27, '[92m', '║', 13, 10, 0
    conv_udec_line  db '║  ', 27, '[93m', 'Decimal (Unsigned) : ', 27, '[97m', '%-42llu', 27, '[92m', '║', 13, 10, 0
    conv_hex_line   db '║  ', 27, '[95m', 'Hexadecimal        : ', 27, '[97m', '0x%-40llX', 27, '[92m', '║', 13, 10, 0
    conv_oct_line   db '║  ', 27, '[94m', 'Octal              : ', 27, '[97m', '%-42llo', 27, '[92m', '║', 13, 10, 0
    conv_bin_pre    db '║  ', 27, '[96m', 'Binary (32-bit)    : ', 0
    conv_bin_post   db 27, '[92m', '   ║', 13, 10, 0
    conv_bit_idx    db '║  ', 27, '[90m', 'Bit Positions      : 31..28   23..20   15..12   7..4     3..0   ', 27, '[92m', '║', 13, 10, 0
    conv_ftr        db '╚══════════════════════════════════════════════════════════════════╝', 27, '[0m', 13, 10, 0

    bit_vis_hdr     db 13, 10, 27, '[94m', '╔══ BITWISE ALU OPERATION VISUALIZER ══════════════════════════════╗', 13, 10, 0
    bit_vis_op_a    db '║  ', 27, '[93m', 'Operand A : ', 0
    bit_vis_op_b    db '║  ', 27, '[93m', 'Operand B : ', 0
    bit_vis_res     db '║  ', 27, '[92m', 'Result    : ', 0
    bit_vis_dec_hex db 27, '[90m', '  (Dec: %lld, Hex: 0x%X)', 13, 10, 0
    bit_vis_sep     db '║  ', 27, '[90m', '            ───────────────────────────────────────             ', 27, '[94m', '║', 13, 10, 0
    bit_vis_ftr     db '╚══════════════════════════════════════════════════════════════════╝', 27, '[0m', 13, 10, 0

    ; --- Quadratic, Prime, Fibonacci Strings ---
    quad_hdr        db 13, 10, 27, '[93m', '--- Quadratic Solver: %.6gx^2 + %.6gx + %.6g = 0 ---', 27, '[0m', 13, 10, 0
    quad_disc       db 'Discriminant (D = b^2 - 4ac) = %.6g', 13, 10, 0
    quad_two_real   db 27, '[92m', 'Two Distinct Real Roots:', 13, 10, '  x1 = %.6g', 13, 10, '  x2 = %.6g', 27, '[0m', 13, 10, 0
    quad_one_real   db 27, '[92m', 'One Repeated Real Root:', 13, 10, '  x1 = x2 = %.6g', 27, '[0m', 13, 10, 0
    quad_complex    db 27, '[95m', 'Two Complex Conjugate Roots:', 13, 10, '  x1 = %.6g + %.6gi', 13, 10, '  x2 = %.6g - %.6gi', 27, '[0m', 13, 10, 0

    prime_is        db 27, '[92m', '[+] %lld IS a PRIME number!', 27, '[0m', 13, 10, 0
    prime_not       db 27, '[93m', '[-] %lld is NOT prime (smallest factor = %lld).', 27, '[0m', 13, 10, 0

    fib_hdr         db 13, 10, 27, '[96m', 'Fibonacci Sequence (%lld terms):', 27, '[97m', 13, 10, 0
    fib_item        db '%llu  ', 0

    ; --- History Table Strings ---
    hist_hdr        db 13, 10, 27, '[96m', '╔══ CALCULATION HISTORY LOG (Memory Buffer) ═══════════════════════╗', 13, 10, 0
    hist_empty      db '║  ', 27, '[90m', '(No calculations recorded yet in this session)                 ', 27, '[96m', '║', 13, 10, 0
    hist_row        db '║  ', 27, '[93m', '#%-2d ', 27, '[97m', '%-59s', 27, '[96m', '║', 13, 10, 0
    hist_ftr        db '╚══════════════════════════════════════════════════════════════════╝', 27, '[0m', 13, 10, 0
