[!INCLUDE "../SoAd_Common.m"!][!//
[!CALL "SoAd_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: SoAd_GenTypes.h
 *            Module: SoAd
 *         Generator: Pure EB Template (If_AsrIfSoAd 23.4.0)
 *********************************************************************************************************************/

#if !defined (SOAD_GEN_TYPES_H)
# define SOAD_GEN_TYPES_H

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
# include "[!"$soad_api_pfx"!]_Types.h"

/**********************************************************************************************************************
 *  GLOBAL DATA TYPES AND STRUCTURES
 *********************************************************************************************************************/

typedef [!"$soad_api_pfx"!]_SocketIdType                        SoAd_SocketIdType; /*!< Socket identifier type. */
# define SOAD_INV_SOCKET_ID                       ([!"$soad_api_pfx_up"!]_INV_SOCKET_ID) /*!< Invalid socket identifier. */

typedef [!"$soad_api_pfx"!]_EventType                           SoAd_EventType; /*!< Socket event type. */
# define SOAD_TCP_RESET                           ([!"$soad_api_pfx_up"!]_TCP_RESET) /*!< TCP socket connection reset by remote. */
# define SOAD_TCP_CLOSED                          ([!"$soad_api_pfx_up"!]_TCP_CLOSED) /*!< TCP socket connection closed. */
# define SOAD_TCP_FIN_RECEIVED                    ([!"$soad_api_pfx_up"!]_TCP_FIN_RECEIVED) /*!< TCP socket connection received a FIN. */
# define SOAD_UDP_CLOSED                          ([!"$soad_api_pfx_up"!]_UDP_CLOSED) /*!< UDP socket closed. */
[!IF "$soad_vbsd_used = 'true'"!][!//
# define SOAD_TLS_HANDSHAKE_SUCCEEDED             5u /*!< TLS handshake successfully established. */
# define SOAD_TLS_EVENT_CLOSENOTIFY_RECEIVED      6u /*!< Received a TLS close notify. */
[!ELSE!][!//
# define SOAD_TLS_HANDSHAKE_SUCCEEDED             ([!"$soad_api_pfx_up"!]_TLS_HANDSHAKE_SUCCEEDED) /*!< TLS handshake successfully established. */
# define SOAD_TLS_EVENT_CLOSENOTIFY_RECEIVED      ([!"$soad_api_pfx_up"!]_TLS_EVENT_CLOSENOTIFY_RECEIVED) /*!< Received a TLS close notify. */
[!ENDIF!][!//

typedef [!"$soad_api_pfx"!]_DhcpEventType                       SoAd_DhcpEventType; /*!< DHCP event type. */
# define SOAD_DHCP_EVENT_TX_DISCOVER_SOLICIT      ([!"$soad_api_pfx_up"!]_DHCP_EVENT_TX_DISCOVER_SOLICIT)
# define SOAD_DHCP_EVENT_RX_OFFER_ADVERTISE       ([!"$soad_api_pfx_up"!]_DHCP_EVENT_RX_OFFER_ADVERTISE)
# define SOAD_DHCP_EVENT_TX_REQUEST               ([!"$soad_api_pfx_up"!]_DHCP_EVENT_TX_REQUEST)
# define SOAD_DHCP_EVENT_RX_ACK_REPLY             ([!"$soad_api_pfx_up"!]_DHCP_EVENT_RX_ACK_REPLY)
# define SOAD_DHCP_EVENT_TX_V6_CONFIRM            ([!"$soad_api_pfx_up"!]_DHCP_EVENT_TX_V6_CONFIRM)
# define SOAD_DHCP_EVENT_TX_V6_RENEW              ([!"$soad_api_pfx_up"!]_DHCP_EVENT_TX_V6_RENEW)
# define SOAD_DHCP_EVENT_TX_V6_REBIND             ([!"$soad_api_pfx_up"!]_DHCP_EVENT_TX_V6_REBIND)
# define SOAD_DHCP_EVENT_TX_V6_RELEASE            ([!"$soad_api_pfx_up"!]_DHCP_EVENT_TX_V6_RELEASE)
# define SOAD_DHCP_EVENT_TX_V6_DECLINE            ([!"$soad_api_pfx_up"!]_DHCP_EVENT_TX_V6_DECLINE)
# define SOAD_DHCP_EVENT_INVALID                  ([!"$soad_api_pfx_up"!]_DHCP_EVENT_INVALID)

typedef [!"$soad_api_pfx"!]_IpAddrStateType                     SoAd_IpAddrStateType; /*!< IP address state type. */
# define SOAD_IPADDR_STATE_ASSIGNED               ([!"$soad_api_pfx_up"!]_IPADDR_STATE_ASSIGNED) /*!< IP address is assigned. */
# define SOAD_IPADDR_STATE_ONHOLD                 ([!"$soad_api_pfx_up"!]_IPADDR_STATE_ONHOLD) /*!< IP address is not available. */
# define SOAD_IPADDR_STATE_UNASSIGNED             ([!"$soad_api_pfx_up"!]_IPADDR_STATE_UNASSIGNED) /*!< IP address is unassigned. */

typedef [!"$soad_api_pfx"!]_DomainType                          SoAd_DomainType; /*!< Socket domain type. */
# define SOAD_AF_INET                             ([!"$soad_api_pfx_up"!]_AF_INET) /*!< Domain type for IPv4. */
# define SOAD_AF_INET6                            ([!"$soad_api_pfx_up"!]_AF_INET6) /*!< Domain type for IPv6. */
# define SOAD_AF_INVALID                          ([!"$soad_api_pfx_up"!]_AF_UNDEFINED) /*!< Invalid domain type. */

typedef [!"$soad_api_pfx"!]_SockAddrType                        SoAd_SockAddrType; /*!< Generic socket address type. */
typedef [!"$soad_api_pfx"!]_SockAddrInetType                    SoAd_SockAddrInetType; /*!< IPv4 socket address type. */
typedef [!"$soad_api_pfx"!]_SockAddrInet6Type                   SoAd_SockAddrInet6Type; /*!< IPv6 socket address type. */

typedef [!"$soad_api_pfx"!]_ProtocolType                        SoAd_ProtocolType; /*!< Socket protocol type. */
# define SOAD_IPPROTO_TCP                         ([!"$soad_api_pfx_up"!]_IPPROTO_TCP) /*!< Protocol type for TCP. */
# define SOAD_IPPROTO_UDP                         ([!"$soad_api_pfx_up"!]_IPPROTO_UDP) /*!< Protocol type for UDP. */

typedef [!"$soad_api_pfx"!]_ParamIdType                         SoAd_ParamIdType; /*!< Parameter identifier type to change socket specific parameter. */
# define SOAD_PARAMID_TCP_RXWND_MAX               ([!"$soad_api_pfx_up"!]_PARAMID_TCP_RXWND_MAX) /*!< TCP Rx buffer size. */
# define SOAD_PARAMID_FRAMEPRIO                   ([!"$soad_api_pfx_up"!]_PARAMID_FRAMEPRIO) /*!< Frame priority (VLAN). */
# define SOAD_PARAMID_TCP_NAGLE                   ([!"$soad_api_pfx_up"!]_PARAMID_TCP_NAGLE) /*!< Indicates if nagle algorithm enabled. */
# define SOAD_PARAMID_TCP_KEEPALIVE               ([!"$soad_api_pfx_up"!]_PARAMID_TCP_KEEPALIVE) /*!< Indicates if keep alive enabled. */
# define SOAD_PARAMID_TTL                         ([!"$soad_api_pfx_up"!]_PARAMID_TTL) /*!< Time to live. */
# define SOAD_PARAMID_TCP_KEEPALIVE_TIME          ([!"$soad_api_pfx_up"!]_PARAMID_TCP_KEEPALIVE_TIME) /*!< Keep alive time. */
# define SOAD_PARAMID_TCP_KEEPALIVE_PROBES_MAX    ([!"$soad_api_pfx_up"!]_PARAMID_TCP_KEEPALIVE_PROBES_MAX) /*!< Number of keep alive probes. */
# define SOAD_PARAMID_TCP_KEEPALIVE_INTERVAL      ([!"$soad_api_pfx_up"!]_PARAMID_TCP_KEEPALIVE_INTERVAL) /*!< Interval time of keep alive probes. */
[!IF "$soad_vbsd_used = 'true'"!][!//
# define SOAD_PARAMID_UDP_CHECKSUM                0x0cU /*!< UDP checksum is used. */
# define SOAD_PARAMID_TLS_CONNECTION_ASSIGNMENT   0x0Du /*!< TLS handshake successfully established. */
# define SOAD_PARAMID_TCP_MSL                     0x8Au /*!< Socket specific MSL is used. */
[!ELSE!][!//
# define SOAD_PARAMID_UDP_CHECKSUM                ([!"$soad_api_pfx_up"!]_PARAMID_UDP_CHECKSUM) /*!< Indicates if UDP Checksum is enabled. */
# define SOAD_PARAMID_TLS_CONNECTION_ASSIGNMENT   ([!"$soad_api_pfx_up"!]_PARAMID_TLS_CONNECTION_ASSIGNMENT) /*!< TLS connection assignment. */
# define SOAD_PARAMID_TCP_MSL                     ([!"$soad_api_pfx_up"!]_PARAMID_TCP_MSL) /*!< Socket specific MSL assignment. */
[!ENDIF!][!//
# define SOAD_PARAMID_TCP_TXWND_MAX               ([!"$soad_api_pfx_up"!]_PARAMID_V_TCP_TXBUFSIZE) /*!< TCP Tx buffer size. */
# define SOAD_PARAMID_UDP_TXREQLISTSIZE           ([!"$soad_api_pfx_up"!]_PARAMID_V_UDP_TXREQLISTSIZE) /*!< UDP Tx request list size to store transmissions if TxConfirmation is required. */
# define SOAD_PARAMID_UDP_TXRETRYLISTSIZE         ([!"$soad_api_pfx_up"!]_PARAMID_V_UDP_TXRETRYLISTSIZE) /*!< UDP Tx retry list size to store transmissions if address resolution (e.g. ARP) is not yet finished. */

typedef [!"$soad_api_pfx"!]_IpAddrAssignmentType                SoAd_IpAddrAssignmentType; /*!< IP address assignment type. */
# define SOAD_IPADDR_ASSIGNMENT_STATIC            ([!"$soad_api_pfx_up"!]_IPADDR_ASSIGNMENT_STATIC) /*!< Static IP address. */
# define SOAD_IPADDR_ASSIGNMENT_LINKLOCAL_DOIP    ([!"$soad_api_pfx_up"!]_IPADDR_ASSIGNMENT_LINKLOCAL_DOIP) /*!< Link local IP address with parameters for DoIP use-case. */
# define SOAD_IPADDR_ASSIGNMENT_DHCP              ([!"$soad_api_pfx_up"!]_IPADDR_ASSIGNMENT_DHCP) /*!< DHCP IP address. */
# define SOAD_IPADDR_ASSIGNMENT_LINKLOCAL         ([!"$soad_api_pfx_up"!]_IPADDR_ASSIGNMENT_LINKLOCAL) /*!< Link local IP address. */
# define SOAD_IPADDR_ASSIGNMENT_IPV6_ROUTER       ([!"$soad_api_pfx_up"!]_IPADDR_ASSIGNMENT_IPV6_ROUTER) /*!< Dynamic configured IPv6 address by Router Advertisement. */

typedef [!"$soad_api_pfx"!]_LocalAddrIdType                     SoAd_LocalAddrIdType; /*!< Local address identifier type. */

#endif /* SOAD_GEN_TYPES_H */

/**********************************************************************************************************************
 *  END OF FILE: SoAd_GenTypes.h
 *********************************************************************************************************************/
