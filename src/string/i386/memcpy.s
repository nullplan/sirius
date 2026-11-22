.global memcpy
.type memcpy,@function
.global __memcpy_fwd
.type __memcpy_fwd,@function
.hidden __memcpy_fwd
memcpy:
__memcpy_fwd:
    pushl %esi
    pushl %edi
    movl 12(%esp), %edi
    movl 16(%esp), %esi
    movl 20(%esp), %ecx
    shrl $2, %ecx
    rep movsl
    movl 20(%esp), %ecx
    andl $3, %ecx
    rep movsb
    movl 12(%esp), %eax
    popl %edi
    popl %esi
    retl
.size memcpy, . - memcpy
.size __memcpy_fwd, . - __memcpy_fwd
