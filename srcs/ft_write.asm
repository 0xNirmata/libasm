section .text
global ft_write

ft_write:
	mov eax, 1
	syscall

	cmp rax, 0
	js .error
	ret

.error:
	neg rax
	mov rdi, rax
	call __errno_location wrt ..plt
	mov [rax], edi
	mov rax, -1

section .note.GNU-stack noalloc noexec nowrite progbits
