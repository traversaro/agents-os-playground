// What FTLC 0.5.3 needs to build ACE. Included at the end of ace/config.h.
#ifdef __FTLC__
// missing in FTLC's C library, with a switch in ACE
#define ACE_LACKS_SWAB
#define ACE_LACKS_IF_NAMEINDEX
#define ACE_LACKS_STRUCT_IF_NAMEINDEX
#define ACE_LACKS_IFREQ
#define ACE_LACKS_IFCONF
#define ACE_LACKS_GETHOSTBYADDR
#define ACE_LACKS_GETHOSTBYADDR_R
#define ACE_LACKS_GETPROTOBYNUMBER
#define ACE_LACKS_GETPROTOBYNUMBER_R
#define ACE_LACKS_TELLDIR
#define ACE_LACKS_SEEKDIR
#undef ACE_HAS_CLOCK_SETTIME
#undef ACE_HAS_NETLINK
#undef ACE_HAS_ICMP_SUPPORT
#define ACE_HAS_ICMP_SUPPORT 0
// missing, without one
#include <sys/select.h>
#include <netdb.h>
#ifndef NFDBITS
#define NFDBITS (8 * (int)sizeof(long))
#endif
#ifndef fd_mask
typedef long fd_mask;
#endif
#include <syslog.h>
#ifndef LOG_MASK
#define LOG_MASK(pri) (1 << (pri))
#define LOG_UPTO(pri) ((1 << ((pri) + 1)) - 1)
#endif
#ifndef h_addr
#define h_addr h_addr_list[0]
#endif
#ifndef IFF_UP
#define IFF_UP 0x1
#define IFF_BROADCAST 0x2
#define IFF_LOOPBACK 0x8
#define IFF_POINTOPOINT 0x10
#define IFF_MULTICAST 0x1000
#endif
#endif
