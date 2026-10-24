char **__environ;

void __init_libc(long *sp)
{
    int argc = *sp;
    char **argv = (char **)(sp + 1);
    char **envp = argv + argc + 1;
    __environ = envp;
}
