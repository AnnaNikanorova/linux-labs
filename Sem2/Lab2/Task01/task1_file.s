	.file	"task1_file.c"
	.text
	.section	.rodata
.LC0:
	.base64	"0J7RiNC40LHQutCwIGZvcmsA"
.LC1:
	.string	"r"
.LC2:
	.string	"data.txt"
	.align 8
.LC3:
	.base64	"W9CU0L7Rh9C10YDQvdC40Lkg0L/RgNC+0YbQtdGB0YFdINCf0YDQvtGH0LjRgtCw0L3QviDQuNC3INGE0LDQudC70LA6ICVzAA=="
	.align 8
.LC4:
	.base64	"W9CU0L7Rh9C10YDQvdC40Lkg0L/RgNC+0YbQtdGB0YFdINCd0LUg0YPQtNCw0LvQvtGB0Ywg0L7RgtC60YDRi9GC0Ywg0YTQsNC50Lsg0LTQu9GPINGH0YLQtdC90LjRjy4A"
.LC5:
	.string	"w"
	.align 8
.LC6:
	.base64	"0J/RgNC40LLQtdGCINC+0YIg0YDQvtC00LjRgtC10LvRjNGB0LrQvtCz0L4g0L/RgNC+0YbQtdGB0YHQsCEgUElEOiAlZAoA"
	.align 8
.LC7:
	.base64	"W9Cg0L7QtNC40YLQtdC70YzRgdC60LjQuSDQv9GA0L7RhtC10YHRgV0g0JTQsNC90L3Ri9C1INC30LDQv9C40YHQsNC90Ysg0LIg0YTQsNC50LsuAA=="
	.text
	.globl	main
	.type	main, @function
main:
.LFB6:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$304, %rsp
	movq	%fs:40, %rax
	movq	%rax, -8(%rbp)
	xorl	%eax, %eax
	call	fork@PLT
	movl	%eax, -292(%rbp)
	cmpl	$0, -292(%rbp)
	jns	.L2
	leaq	.LC0(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %eax
	jmp	.L3
.L2:
	cmpl	$0, -292(%rbp)
	jne	.L4
	movl	$1, %edi
	call	sleep@PLT
	leaq	.LC1(%rip), %rdx
	leaq	.LC2(%rip), %rax
	movq	%rdx, %rsi
	movq	%rax, %rdi
	call	fopen@PLT
	movq	%rax, -280(%rbp)
	cmpq	$0, -280(%rbp)
	je	.L5
	movq	-280(%rbp), %rdx
	leaq	-272(%rbp), %rax
	movl	$256, %esi
	movq	%rax, %rdi
	call	fgets@PLT
	testq	%rax, %rax
	je	.L6
	leaq	-272(%rbp), %rax
	leaq	.LC3(%rip), %rdx
	movq	%rax, %rsi
	movq	%rdx, %rdi
	movl	$0, %eax
	call	printf@PLT
.L6:
	movq	-280(%rbp), %rax
	movq	%rax, %rdi
	call	fclose@PLT
	jmp	.L7
.L5:
	leaq	.LC4(%rip), %rax
	movq	%rax, %rdi
	call	puts@PLT
	jmp	.L7
.L4:
	leaq	.LC5(%rip), %rdx
	leaq	.LC2(%rip), %rax
	movq	%rdx, %rsi
	movq	%rax, %rdi
	call	fopen@PLT
	movq	%rax, -288(%rbp)
	cmpq	$0, -288(%rbp)
	je	.L8
	call	getpid@PLT
	movl	%eax, %edx
	leaq	.LC6(%rip), %rcx
	movq	-288(%rbp), %rax
	movq	%rcx, %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movq	-288(%rbp), %rax
	movq	%rax, %rdi
	call	fclose@PLT
	leaq	.LC7(%rip), %rax
	movq	%rax, %rdi
	call	puts@PLT
.L8:
	movl	$2, %edi
	call	sleep@PLT
.L7:
	movl	$0, %eax
.L3:
	movq	-8(%rbp), %rdx
	subq	%fs:40, %rdx
	je	.L9
	call	__stack_chk_fail@PLT
.L9:
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE6:
	.size	main, .-main
	.ident	"GCC: (Ubuntu 15.2.0-16ubuntu1) 15.2.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
