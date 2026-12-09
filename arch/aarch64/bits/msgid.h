struct msqid_ds {
    struct ipc_perm msg_perm;
    time_t msg_stime;
    time_t msg_rtime;
    time_t msg_ctime;
    unsigned long __NSG(msg_cbytes);
    unsigned long msg_qnum;
    unsigned long msg_qbytes;
    int msg_lspid;
    int msg_lrpid;
    unsigned long __unused[2];
};
