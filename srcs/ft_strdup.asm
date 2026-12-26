section .text
extern ft_strlen
extern ft_strcpy
extern malloc
global ft_strdup

ft_strdup:
	push rdi
	call ft_strlen
	inc rax
	mov rdi, rax
	call malloc wrt ..plt

	cmp rax, 0
	je .end

	mov rsi, [rsp]
	mov rdi, rax
	call ft_strcpy

.end:
	pop rdi
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
