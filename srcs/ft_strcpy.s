section .text
global ft_strcpy

ft_strcpy:
	mov rax, rdi

.loop:
	mov r10b, [rsi]
	cmp r10b, 0x00
	je .end

	mov BYTE [rdi], r10b

	inc rdi
	inc rsi
	jmp .loop

.end:
	mov BYTE [rdi], 0x00
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
