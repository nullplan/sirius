#ifndef __SYS_SOCKET_H
#define __SYS_SOCKET_H

#include <sirius/types/socklen_t.h>
#include <sirius/types/sa_family_t.h>
#include <sirius/types/size_t.h>
#include <sirius/types/ssize_t.h>
#include <sirius/types/struct_iovec.h>
#include <bits/wordsize.h>
#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif
struct sockaddr {
    sa_family_t sa_family;
    char sa_data[14];
};

struct sockaddr_storage {
    sa_family_t ss_family;
    char __data[126 - sizeof (void *)];
    void *__align;
};

struct msghdr {
    void *msg_name;
    socklen_t msg_namelen;
    struct iovec *msg_iov;
    size_t msg_iovlen;
    void *msg_control;
    size_t msg_controllen;
    int msg_flags;
};

struct cmsghdr {
    size_t cmsg_len;
    int cmsg_level;
    int cmsg_type;
};

#define CMSG_DATA(cm) ((unsigned char *)(cm) + sizeof (struct cmsghdr))
#define CMSG_ALIGN(x) (((x) + sizeof (long) - 1) & -sizeof(long))
static inline struct cmsghdr *__cmsg_nxthdr(const struct msghdr *__mh, struct cmsghdr *__cm)
{
    size_t __off = (char *)__cm - (char *)(__mh->msg_control);
    if (__mh->msg_controllen < __off + CMSG_ALIGN(__cm->cmsg_len) + sizeof (struct cmsghdr))
        return 0;
    struct cmsghdr *__next = (struct cmsghdr *)((char *)__cm + CMSG_ALIGN(__cm->cmsg_len));
    if (__mh->msg_controllen < (char *)__next - (char *)(__mh->msg_control) + __next->cmsg_len)
        return 0;
    return __next;
}
#define CMSG_NXTHDR(mh, cm) __cmsg_nxthdr(mh, cm)
#define CMSG_FIRSTHDR(mh)   ((mh)->msg_control && (mh)->msg_controllen >= sizeof (struct cmsghdr)? \
        (struct cmsghdr *)((mh)->msg_control) ? 0)
#define CMSG_SPACE(len) (sizeof (struct cmsghdr) + CMSG_ALIGN(len))
#define CMSG_LEN(len)   (sizeof (struct cmsghdr) + (len))

struct linger {
    int l_onoff;
    int l_linger;
};

#define SOCK_STREAM     1
#define SOCK_DGRAM      2
#define SOCK_RAW        3
#define SOCK_RDM        4
#define SOCK_SEQPACKET  5
#define SOCK_DCCP       6
#define SOCK_PACKET     10

#define SOCK_NONBLOCK   0x00000800
#define SOCK_CLOEXEC    0x00080000

#define SOL_IP		0
#define SOL_SOCKET      1
#define SOL_TCP		6
#define SOL_UDP		17
#define SOL_IPV6	41
#define SOL_ICMPV6	58
#define SOL_SCTP	132
#define SOL_UDPLITE	136
#define SOL_RAW		255
#define SOL_IPX		256
#define SOL_AX25	257
#define SOL_ATALK	258
#define SOL_NETROM	259
#define SOL_ROSE	260
#define SOL_DECNET	261
#define	SOL_X25		262
#define SOL_PACKET	263
#define SOL_ATM		264
#define SOL_AAL		265
#define SOL_IRDA        266
#define SOL_NETBEUI	267
#define SOL_LLC		268
#define SOL_DCCP	269
#define SOL_NETLINK	270
#define SOL_TIPC	271
#define SOL_RXRPC	272
#define SOL_PPPOL2TP	273
#define SOL_BLUETOOTH	274
#define SOL_PNPIPE	275
#define SOL_RDS		276
#define SOL_IUCV	277
#define SOL_CAIF	278
#define SOL_ALG		279
#define SOL_NFC		280
#define SOL_KCM		281
#define SOL_TLS		282
#define SOL_XDP		283
#define SOL_MPTCP	284
#define SOL_MCTP	285
#define SOL_SMC		286
#define SOL_VSOCK	287

#define SO_DEBUG        1
#define SO_REUSEADDR    2
#define SO_TYPE         3
#define SO_ERROR        4
#define SO_DONTROUTE    5
#define SO_BROADCAST    6
#define SO_SNDBUF       7
#define SO_RCVBUF       8
#define SO_KEEPALIVE    9
#define SO_OOBINLINE    10
#define SO_NO_CHECK     11
#define SO_PRIORITY     12
#define SO_LINGER       13
#define SO_BSDCOMPAT    14
#define SO_REUSEPORT    15
#ifdef __powerpc__
#define SO_RCVLOWAT     16
#define SO_SNDLOWAT     17
#define SO_RCVTIMEO_OLD 18
#define SO_SNDTIMEO_OLD 19
#define SO_PASSCRED     20
#define SO_PEERCRED     21
#else
#define SO_PASSCRED     16
#define SO_PEERCRED     17
#define SO_RCVLOWAT     18
#define SO_SNDLOWAT     19
#define SO_RCVTIMEO_OLD 20
#define SO_SNDTIMEO_OLD 21
#endif
#define SO_SECURITY_AUTHENTICATION              22
#define SO_SECURITY_ENCRYPTION_TRANSPORT        23
#define SO_SECURITY_ENCRYPTION_NETWORK          24
#define SO_BINDTODEVICE 25
#define SO_ATTACH_FILTER        26
#define SO_DETACH_FILTER        27
#define SO_GET_FILTER           SO_ATTACH_FILTER
#define SO_PEERNAME             28
#define SO_ACCEPTCONN           30
#define SO_PEERSEC              31
#define SO_SNDBUFFORCE  32
#define SO_RCVBUFFORCE  33
#define SO_PASSSEC              34
#define SO_MARK                 36
#define SO_PROTOCOL             38
#define SO_DOMAIN               39
#define SO_RXQ_OVFL             40
#define SO_WIFI_STATUS          41
#define SCM_WIFI_STATUS SO_WIFI_STATUS
#define SO_PEEK_OFF             42
#define SO_NOFCS                43
#define SO_LOCK_FILTER          44
#define SO_SELECT_ERR_QUEUE     45
#define SO_BUSY_POLL            46
#define SO_MAX_PACING_RATE      47
#define SO_BPF_EXTENSIONS       48
#define SO_INCOMING_CPU         49
#define SO_ATTACH_BPF           50
#define SO_DETACH_BPF           SO_DETACH_FILTER
#define SO_ATTACH_REUSEPORT_CBPF        51
#define SO_ATTACH_REUSEPORT_EBPF        52
#define SO_CNX_ADVICE           53
#define SCM_TIMESTAMPING_OPT_STATS      54
#define SO_MEMINFO              55
#define SO_INCOMING_NAPI_ID     56
#define SO_COOKIE               57
#define SCM_TIMESTAMPING_PKTINFO        58
#define SO_PEERGROUPS           59
#define SO_ZEROCOPY             60
#define SO_TXTIME               61
#define SCM_TXTIME              SO_TXTIME
#define SO_BINDTOIFINDEX        62
#define SO_TIMESTAMP_OLD        29
#define SO_TIMESTAMPNS_OLD      35
#define SO_TIMESTAMPING_OLD     37
#define SO_TIMESTAMP_NEW        63
#define SO_TIMESTAMPNS_NEW      64
#define SO_TIMESTAMPING_NEW     65
#define SO_RCVTIMEO_NEW         66
#define SO_SNDTIMEO_NEW         67
#define SO_DETACH_REUSEPORT_BPF 68
#define SO_PREFER_BUSY_POLL     69
#define SO_BUSY_POLL_BUDGET     70
#define SO_NETNS_COOKIE         71
#define SO_BUF_LOCK             72
#define SO_RESERVE_MEM          73
#define SO_TXREHASH             74
#define SO_RCVMARK              75
#define SO_PASSPIDFD            76
#define SO_PEERPIDFD            77
#define SO_DEVMEM_LINEAR        78
#define SCM_DEVMEM_LINEAR       SO_DEVMEM_LINEAR
#define SO_DEVMEM_DMABUF        79
#define SCM_DEVMEM_DMABUF       SO_DEVMEM_DMABUF
#define SO_DEVMEM_DONTNEED      80
#define SCM_TS_OPT_ID           81
#define SO_RCVPRIORITY          82
#define SO_PASSRIGHTS           83
#define SO_INQ                  84
#define SCM_INQ                 SO_INQ

#if __WORDSIZE == 32
#define SO_RCVTIMEO SO_RCVTIMEO_NEW
#define SO_SNDTIMEO SO_SNDTIMEO_NEW
#define SO_TIMESTAMP SO_TIMESTAMP_NEW
#define SO_TIMESTAMPNS SO_TIMESTAMPNS_NEW
#define SO_TIMESTAMPING SO_TIMESTAMPING_NEW
#else
#define SO_RCVTIMEO SO_RCVTIMEO_OLD
#define SO_SNDTIMEO SO_SNDTIMEO_OLD
#define SO_TIMESTAMP SO_TIMESTAMP_OLD
#define SO_TIMESTAMPNS SO_TIMESTAMPNS_OLD
#define SO_TIMESTAMPING SO_TIMESTAMPING_OLD
#endif

#define SOMAXCONN       4096

#define SCM_RIGHTS      1
#define SCM_CREDENTIALS 2
#define SCM_SECURITY    3
#define SCM_PIDFD       4

#define AF_UNSPEC       0
#define AF_UNIX         1
#define AF_LOCAL        1
#define AF_INET         2
#define AF_AX25         3
#define AF_IPX          4
#define AF_APPLETALK    5
#define AF_NETROM       6
#define AF_BRIDGE       7
#define AF_ATMPVC       8
#define AF_X25          9
#define AF_INET6        10
#define AF_ROSE         11
#define AF_DECnet       12
#define AF_NETBEUI      13
#define AF_SECURITY     14
#define AF_KEY          15
#define AF_NETLINK      16
#define AF_ROUTE        AF_NETLINK
#define AF_PACKET       17
#define AF_ASH          18
#define AF_ECONET       19
#define AF_ATMSVC       20
#define AF_RDS          21
#define AF_SNA          22
#define AF_IRDA         23
#define AF_PPPOX        24
#define AF_WANPIPE      25
#define AF_LLC          26
#define AF_IB           27
#define AF_MPLS         28
#define AF_CAN          29
#define AF_TIPC         30
#define AF_BLUETOOTH    31
#define AF_IUCV         32
#define AF_RXRPC        33
#define AF_ISDN         34
#define AF_PHONET       35
#define AF_IEEE802154   36
#define AF_CAIF         37
#define AF_ALG          38
#define AF_NFC          39
#define AF_VSOCK        40
#define AF_KCM          41
#define AF_QIPCRTR      42
#define AF_SMC          43
#define AF_XDP          44
#define AF_MCTP         45

#define MSG_OOB         1
#define MSG_PEEK        2
#define MSG_DONTROUTE   4
#define MSG_TRYHARD     4
#define MSG_CTRUNC      8
#define MSG_PROBE       0x10
#define MSG_TRUNC       0x20
#define MSG_DONTWAIT    0x40
#define MSG_EOR         0x80
#define MSG_WAITALL     0x100
#define MSG_FIN         0x200
#define MSG_SYN         0x400
#define MSG_CONFIRM     0x800
#define MSG_RST         0x1000
#define MSG_ERRQUEUE    0x2000
#define MSG_NOSIGNAL    0x4000
#define MSG_MORE        0x8000
#define MSG_WAITFORONE  0x10000
#define MSG_SENDPAGE_NOPOLICY 0x10000
#define MSG_BATCH       0x40000
#define MSG_EOF         MSG_FIN
#define MSG_NO_SHARED_FRAGS 0x80000
#define MSG_SENDPAGE_DECRYPTED  0x100000
#define MSG_SOCK_DEVMEM 0x2000000
#define MSG_ZEROCOPY    0x4000000
#define MSG_SPLICE_PAGES 0x8000000
#define MSG_FASTOPEN    0x20000000
#define MSG_CMSG_CLOEXEC 0x40000000

#define SHUT_RD     0
#define SHUT_WR     1
#define SHUT_RDWR   2

int     accept(int, struct sockaddr *__restrict, socklen_t *__restrict);
int     accept4(int, struct sockaddr *__restrict, socklen_t *__restrict, int);
int     bind(int, const struct sockaddr *, socklen_t);
int     connect(int, const struct sockaddr *, socklen_t);
int     getpeername(int, struct sockaddr *__restrict, socklen_t *__restrict);
int     getsockname(int, struct sockaddr *__restrict, socklen_t *__restrict);
int     getsockopt(int, int, int, void *__restrict, socklen_t *__restrict);
int     listen(int, int);
ssize_t recv(int, void *, size_t, int);
ssize_t recvfrom(int, void *__restrict, size_t, int, struct sockaddr *__restrict, socklen_t *__restrict);
ssize_t recvmsg(int, struct msghdr *, int);
ssize_t send(int, const void *, size_t, int);
ssize_t sendmsg(int, const struct msghdr *, int);
ssize_t sendto(int, const void *, size_t, int, const struct sockaddr *, socklen_t);
int     setsockopt(int, int, int, const void *, socklen_t);
int     shutdown(int, int);
int     sockatmark(int);
int     socket(int, int, int);
int     socketpair(int, int, int, int [2]);

#ifdef _GNU_SOURCE
#include <sirius/types/struct_timespec.h>
struct mmsghdr {
    struct msghdr msg_hdr;
    unsigned msg_len;
};

struct ucred {
    unsigned pid, uid, gid;
};

int recvmmsg(unsigned, int, struct mmsghdr *, unsigned, int, struct timespec *);
int sendmmsg(unsigned, int, struct mmsghdr *, unsigned, int);
#endif

#ifdef __cplusplus
}
#endif
#endif
