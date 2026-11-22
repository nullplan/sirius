.global memmove
.type memmove,@function
memmove:
# copy backwards if src < dst < src + n ↔ 0 < dst - src < n
    movl 4(%esp), %eax
    subl 8(%esp), %eax
    je 98f
    cmpl 12(%esp), %eax
    jae 99f
# cannot use stringops here, because fast stringop opti doesn't work with set direction flag
    pushl %esi
    pushl %edi
    movl 12(%esp), %edi
    movl 16(%esp), %esi
    movl 20(%esp), %ecx
    cmpl $4, %ecx
    jb 2f
1:
    subl $4, %ecx
    movl (%esi, %ecx), %edx
    movl %edx, (%edi, %ecx)
    cmpl $4, %ecx
    jae 1b
2:
    testl %ecx, %ecx
    jz 2f
1:
    decl %ecx
    movb (%esi, %ecx), %dl
    movb %dl, (%edi, %ecx)
    jnz 1b
2:
    popl %edi
    popl %esi
98:
    movl 4(%esp), %eax
    retl
99:
.hidden __memcpy_fwd
    jmp __memcpy_fwd
.size memmove, . - memmove
