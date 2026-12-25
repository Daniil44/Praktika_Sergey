# Модуль на ассемблере x86-64 (GAS): сдача в копейках, -1 если денег мало
    .intel_syntax noprefix
    .text
    .globl change_kop
change_kop:            # rdi = цена, rsi = внесено
    mov rax, rsi
    sub rax, rdi
    jge 1f
    mov rax, -1
1:  ret
    .section .note.GNU-stack,"",@progbits
