global vector_asm
section .text

; edi = n
; xmm0 = a
; rsi = vector_x, rdx = vector_y
; rcx = vector_z
vector_asm:
    xor r8, r8                  ; i = 0

; 0 -> size
.loop:
    ; vector_x[i]
    movss   xmm1, [rsi + r8*4]  ; xmm1 <- vector_x[i]
    mulss   xmm1, xmm0          ; = vector_x[i] * A
    addss   xmm1, [rdx + r8*4]  ; + vector_y[i]
    movss   [rcx + r8*4], xmm1  ; store in vector_z[i], value already written inside

    ; i++, repeat if i < n
    inc     r8
    cmp     r8d, edi
    jl      .loop

.done:
    ret