.intel_syntax noprefix

.global exit
.global print_str
.global read_input

exit:
        mov rax, 60
        mov rdi, 0 # status
        syscall

print_str:
        mov rax, 1
        mov rdx, rsi # count
        mov rsi, rdi # buf
        mov rdi, 1 # fd
        syscall
        ret

read_input:
        mov rax, 0
        mov rdx, rsi # count
        lea rsi, [rdi] # buf
        mov rdi, 0 # fd
        syscall
        ret
