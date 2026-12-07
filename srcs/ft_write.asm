section .text
global ft_write

ft_write:
	mov eax, 1
	syscall

.end:
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
