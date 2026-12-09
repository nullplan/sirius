struct shmid_ds {
    struct ipc_perm shm_perm;
    time_t shm_atime;
    time_t shm_dtime;
    time_t shm_ctime;
    size_t shm_segsz;
    int shm_cpid;
    int shm_lpid;
    unsigned long shm_nattch;
    unsigned long __unused[2];
    time_t shm_atime;
    time_t shm_dtime;
    time_t shm_ctime;
};
