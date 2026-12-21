[!INCLUDE "../TcpIp_Common.m"!][!//
[!CALL "TcpIp_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: TcpIp_Cfg.h
 *            Module: TcpIp
 *         Generator: Pure EB Template (Tp_AsrTpTcpIp 17.08.01.0)
 *********************************************************************************************************************/

#if !defined(TCPIP_CFG_H)
#define TCPIP_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "Std_Types.h"

/**********************************************************************************************************************
 *  GENERAL DEFINES
 *********************************************************************************************************************/
/**********************************************************************************************************************
 *  TCPIP SWITCH DEFINES
 *********************************************************************************************************************/
#define TCPIP_VERSION_INFO_API                     [!"$tcpip_ver_info"!]
#define TCPIP_DEV_ERROR_DETECT                     [!"$tcpip_dev_err_det"!]
#define TCPIP_DEV_ERROR_REPORT                     [!"$tcpip_dev_err_rpt"!]

#define TCPIP_SUPPORT_DHCPV4                       [!"$tcpip_dhcpv4_en"!]

#define TCPIP_SUPPORT_DHCPV6                       STD_OFF
#define TCPIP_SUPPORT_DHCPV6_OPTIONS               STD_OFF

#define TCPIP_SUPPORT_TCP                          [!"$tcpip_tcp_en"!]
#define TCPIP_SUPPORT_DNS                          STD_OFF
#define TCPIP_SUPPORT_DEM                          STD_OFF
#define TCPIP_SUPPORT_IPV4                         [!"$tcpip_ipv4_en"!]
#define TCPIP_SUPPORT_IPV6                         [!"$tcpip_ipv6_en"!]
#define TCPIP_SUPPORT_SOAD                         [!"$tcpip_soad_en"!]
#define TCPIP_SUPPORT_ICMPV4                       [!"$tcpip_icmpv4_en"!]
#define TCPIP_SUPPORT_DHCPV4SERVER                 [!"$tcpip_dhcpv4srv_en"!]
#define TCPIP_SUPPORT_DIAG_ACCESS_EXTENSIONS       STD_OFF
#define TCPIP_SUPPORT_MEASUREMENT_DATA             STD_OFF
#define TCPIP_SUPPORT_SECURITY_EVENT_REPORTING     STD_OFF
#define TCPIP_SUPPORT_IPSEC                        STD_OFF

#define TCPIP_SUPPORT_ASRTLS                       STD_OFF
#define TCPIP_SUPPORT_ASRTLS_VERSION_1_2           STD_OFF
#define TCPIP_SUPPORT_ASRTLS_VERSION_1_3           STD_OFF
#define TCPIP_SUPPORT_ASRTLSSERVER                 STD_OFF
#define TCPIP_SUPPORT_ASRTLSSERVER_PSK             STD_OFF
#define TCPIP_SUPPORT_ASRTLSCLIENT                 STD_OFF
#define TCPIP_SUPPORT_ASRTLSCLIENT_PSK             STD_OFF
#define TCPIP_SUPPORT_ASRTLS_MASTER_SECRET_ACCESS  STD_OFF
#define TCPIP_SUPPORT_ASRTLS_SECRET_ACCESS         STD_OFF
#define TCPIP_SUPPORT_ASRTLS_SECRETS_NSS_FRAME     STD_OFF
#define TCPIP_SUPPORT_ASRTLS_ECC                   STD_OFF
#define TCPIP_SUPPORT_ASRTLS_ERROR_INDICATION      STD_OFF
#define TCPIP_SUPPORT_ASRTLS_USER_ERROR            STD_OFF

#define TCPIP_SINGLE_MAIN_FUNCTION_ENABLED         [!"$tcpip_single_main"!]

#define TCPIP_MULTICORE_SUPPORT_ENABLED            STD_OFF

#define TCPIP_SUPPORT_IP_ETHIF_ADDR_FILTER_API     [!"$tcpip_ethif_addr_filter"!]
#define TCPIP_SUPPORT_IP_ADDR_NVM_STORAGE          STD_OFF

#define TCPIP_SUPPORT_ICMPV4_DST_UNREACHABLE_MSG   STD_OFF

#define TCPIP_SUPPORT_ARP_DISCARDED_ENTRY_HANDLING STD_OFF

#define TCPIP_SUPPORT_TCP_USER_TIMEOUT_OPTION      [!"$tcpip_tcp_user_to"!]
#define TCPIP_SUPPORT_TCP_CONGESTION_CONTROL       [!"$tcpip_tcp_cc"!]
#define TCPIP_SUPPORT_TCP_TIMESTAMP_OPTION         [!"$tcpip_tcp_ts"!]
#define TCPIP_SUPPORT_TCP_SELECTIVE_ACK            [!"$tcpip_tcp_sack"!]
#define TCPIP_SUPPORT_TCP_KEEP_ALIVE               [!"$tcpip_tcp_keepalive"!]
#define TCPIP_SUPPORT_TCP_RX_OOO                   [!"$tcpip_tcp_ooo"!]
#define TCPIP_SUPPORT_TCP_NAGLE_TIMEOUT            [!"$tcpip_tcp_nagle"!]

#define TCPIP_TCP_DIAG_READ_ACK_SEQ_NUM_ENABLED    STD_OFF

#define TCPIP_TLS_CONNECTION_COUNT                 0u

#define TCPIP_MAIN_FCT_PERIOD_MSEC                 [!"num:i($tcpip_period_ms)"!]u

/**********************************************************************************************************************
  GLOBAL DATA TYPES - SIMPLE
**********************************************************************************************************************/
typedef [!"$tcpip_sock_id_type"!]  TcpIp_SocketIdType;
# define TCPIP_SOCKETID_INVALID     [!"$tcpip_sock_id_inv"!]
# define TCPIP_INV_SOCK_HND         (TCPIP_SOCKETID_INVALID)
# define TCPIP_INV_SOCKET_ID        (TCPIP_SOCKETID_INVALID)
typedef TcpIp_SocketIdType TcpIp_SockHndType;

/**********************************************************************************************************************
 *  SYMBOLIC NAME DEFINES (SNV)
 *********************************************************************************************************************/

/**
 * \defgroup TcpIpHandleIdsLocalAddr Handle IDs of handle space LocalAddr.
 * \brief Parameter: TcpIpAddrId
 * \{
 */
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'node:name(.)')"!][!//
#define TcpIpConf_TcpIpLocalAddr_[!"node:name(.)"!] [!"num:i(TcpIpAddrId)"!]u
[!ENDLOOP!][!//
/**\} */

/**
 * \defgroup TcpIpHandleIdsSocketOwner Handle IDs of handle space SocketOwner.
 * \brief Parameter: TcpIpSocketOwnerId
 * \{
 */
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpSocketOwnerConfig/TcpIpSocketOwner/*, 'TcpIpSocketOwnerId')"!][!//
#define TcpIpConf_TcpIpSocketOwner_[!"node:name(.)"!] [!"num:i(TcpIpSocketOwnerId)"!]u
[!ENDLOOP!][!//
/**\} */

/**********************************************************************************************************************
 *  MODULE SPECIFIC DEFINES
 *********************************************************************************************************************/
#ifndef TCPIP_USE_DUMMY_STATEMENT
#define TCPIP_USE_DUMMY_STATEMENT STD_ON
#endif
#ifndef TCPIP_DUMMY_STATEMENT
#define TCPIP_DUMMY_STATEMENT(v) (v)=(v)
#endif
#ifndef TCPIP_DUMMY_STATEMENT_CONST
#define TCPIP_DUMMY_STATEMENT_CONST(v) (void)(v)
#endif
#ifndef TCPIP_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define TCPIP_ATOMIC_BIT_ACCESS_IN_BITFIELD STD_OFF
#endif
#ifndef TCPIP_ATOMIC_VARIABLE_ACCESS
#define TCPIP_ATOMIC_VARIABLE_ACCESS 32u
#endif
#ifndef TCPIP_PROCESSOR_TONGXIN_THA6206
#define TCPIP_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef TCPIP_COMP_LLVMHIGHTEC
#define TCPIP_COMP_LLVMHIGHTEC
#endif
#ifndef TCPIP_GEN_GENERATOR_MSR
#define TCPIP_GEN_GENERATOR_MSR
#endif
#ifndef TCPIP_CPUTYPE_BITORDER_LSB2MSB
#define TCPIP_CPUTYPE_BITORDER_LSB2MSB
#endif
#ifndef TCPIP_CONFIGURATION_VARIANT_PRECOMPILE
#define TCPIP_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef TCPIP_CONFIGURATION_VARIANT_LINKTIME
#define TCPIP_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef TCPIP_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define TCPIP_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef TCPIP_CONFIGURATION_VARIANT
#define TCPIP_CONFIGURATION_VARIANT TCPIP_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef TCPIP_POSTBUILD_VARIANT_SUPPORT
#define TCPIP_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif

/* User Config File Start */

/* User Config File End */

#endif /* TCPIP_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: TcpIp_Cfg.h
 *********************************************************************************************************************/
