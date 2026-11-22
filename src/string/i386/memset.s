.global memset
.type memset,@function
memset:
    pushl %edi
    movl 8(%esp), %edi
    movzbl 12(%esp), %eax
    movl 16(%esp), %ecx
    imul $0x01010101, %eax, %eax
    shrl $2, %ecx
    rep stosl
    movl 16(%esp), %ecx
    andl $3, %ecx
    rep stosb
    popl %edi
    movl 4(%esp), %eax
    retl
.size memset, . - memset
