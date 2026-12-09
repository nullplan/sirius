struct semid_ds {
    struct ipc_perm sem_perm;
    time_t sem_otime;
    long __pad1;
    time_t sem_ctime;
    long __pad2;
    unsigned long sem_nsems;
    long __unused[2];
};
