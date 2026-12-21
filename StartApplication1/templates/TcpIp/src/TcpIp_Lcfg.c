[!INCLUDE "../TcpIp_Common.m"!][!//
[!CALL "TcpIp_CollectModel"!][!//
[!NOCODE!][!//
  [!MACRO "TcpIp_IndexByCtrlName", "p_name"!][!//
    [!VAR "tcpip_ctrl_idx_found" = "num:i(0)"!][!//
    [!VAR "tcpip_scan_i" = "num:i(0)"!][!//
    [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpCtrl/*"!][!//
      [!IF "node:name(.) = $p_name"!][!VAR "tcpip_ctrl_idx_found" = "num:i($tcpip_scan_i)"!][!ENDIF!][!//
      [!VAR "tcpip_scan_i" = "num:i($tcpip_scan_i + 1)"!][!//
    [!ENDLOOP!][!//
  [!ENDMACRO!][!//
[!ENDNOCODE!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: TcpIp_Lcfg.c
 *            Module: TcpIp
 *         Generator: Pure EB Template (Tp_AsrTpTcpIp 17.08.01.0)
 *********************************************************************************************************************/

/* PRQA S 0828 EOF */ /* MD_MSR_1.1_828 */
/* PRQA S 1257 EOF */ /* MD_CSL_Rule10.3_OldValidLib */

/*lint -e552 */

#define TCPIP_LCFG_SOURCE

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "TcpIp_Lcfg.h"
#include "TcpIp_Cfg.h"
#include "TcpIp.h"
#include "Det.h"
[!IF "$tcpip_rand_hdr != ''"!][!//
#include "[!"$tcpip_rand_hdr"!]"
[!ENDIF!][!//
[!VAR "tcpip_owner_hdr_keys" = "'|'"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpSocketOwnerConfig/TcpIpSocketOwner/*, 'TcpIpSocketOwnerId')"!][!//
  [!IF "node:exists(TcpIpSocketOwnerHeaderFileName) and string(TcpIpSocketOwnerHeaderFileName) != ''"!][!//
    [!VAR "oh" = "string(TcpIpSocketOwnerHeaderFileName)"!][!//
    [!IF "not(contains($tcpip_owner_hdr_keys, concat('|', $oh, '|')))"!][!//
      [!VAR "tcpip_owner_hdr_keys" = "concat($tcpip_owner_hdr_keys, $oh, '|')"!][!//
#include "[!"$oh"!]"
    [!ENDIF!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  LOCAL CONSTANT MACROS
 *********************************************************************************************************************/
#if defined (STATIC)
#else
# define STATIC static
#endif

/**********************************************************************************************************************
  GLOBAL DATA
**********************************************************************************************************************/
#define TCPIP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

TCPIP_P2C(TcpIp_ConfigType) TcpIp_ConfigDataPtr = NULL_PTR;

#define TCPIP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/* PRQA S 0612 OBJECT_SIZE */ /* MD_TcpIp_0612_BufferSize */

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
#define TCPIP_START_SEC_CONST_8
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_AddrAssignmentCfgByPrioType, TCPIP_CONST) TcpIp_AddrAssignmentCfgByPrio[[!"num:i($tcpip_ctrl_cnt)"!]] = {
[!VAR "c_i" = "0"!][!//
[!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpCtrl/*"!][!//
  (TCPIP_IPADDR_ASSIGNMENT_STATIC | TCPIP_IPV4_ADDR_ASSIGNMENT_FLAG_AUTO_TRIGGER)[!IF "num:i($c_i + 1) < $tcpip_ctrl_cnt"!],[!ENDIF!]
  [!VAR "c_i" = "num:i($c_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_8
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_OsApplicationType, TCPIP_CONST) TcpIp_ApplicationIds[1] = {
  TCPIP_SINGLECORE_APPLID
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_arp_cfg_cnt > 0"!][!//
#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_ArpConfigType, TCPIP_CONST) TcpIp_ArpConfig[1] = {
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpTableEntryTimeout", "p_period_ms" = "$tcpip_period_ms"!][!VAR "arp_eto" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpRetryInterval", "p_period_ms" = "$tcpip_period_ms"!][!VAR "arp_ri" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpRetryTime", "p_period_ms" = "$tcpip_period_ms"!][!VAR "arp_rt" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpRequestTimeout", "p_period_ms" = "$tcpip_period_ms"!][!VAR "arp_req" = "$tcpip_cycles"!][!//
  [!VAR "arp_pq" = "'FALSE'"!][!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpPacketQueueEnabled) and as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpPacketQueueEnabled = 'true'"!][!VAR "arp_pq" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "arp_grat" = "0"!][!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpNumGratuitousARPonStartup)"!][!VAR "arp_grat" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpNumGratuitousARPonStartup)"!][!ENDIF!][!//
  [!VAR "arp_sz_v" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpTableSizeMax)"!][!//
  { [!"num:i($arp_eto)"!]u, [!"num:i($arp_ri)"!]u, [!"num:i($arp_rt)"!]u, [!"$arp_pq"!], [!"num:i($arp_grat)"!]u, [!"num:i($arp_req)"!]u, [!"num:i($arp_sz_v)"!]u }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$tcpip_def_mcast_cnt > 0"!][!//
#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_DefaultMulticastAddrV4Type, TCPIP_CONST) TcpIp_DefaultMulticastAddrV4[[!"num:i($tcpip_def_mcast_cnt)"!]] = {
[!VAR "dm_i" = "0"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
  [!IF "string(TcpIpAddressType) = 'TCPIP_MULTICAST' and node:exists(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) and string(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) != ''"!][!//
    [!CALL "TcpIp_EncodeIpv4", "p_ip" = "string(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress)", "p_endian" = "$tcpip_byte_order"!][!//
  { [!"$tcpip_ipv4_hex"!] }[!IF "num:i($dm_i + 1) < $tcpip_def_mcast_cnt"!],[!ENDIF!]
    [!VAR "dm_i" = "num:i($dm_i + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$tcpip_def_unicast_cnt > 0"!][!//
#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_DefaultUnicastAddrV4Type, TCPIP_CONST) TcpIp_DefaultUnicastAddrV4[[!"num:i($tcpip_def_unicast_cnt)"!]] = {
[!VAR "du_i" = "0"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
  [!IF "string(TcpIpAddressType) = 'TCPIP_UNICAST' and node:exists(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) and string(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) != ''"!][!//
    [!VAR "gw_str" = "'0.0.0.0'"!][!//
    [!IF "node:exists(TcpIpStaticIpAddressConfig/TcpIpDefaultRouter) and string(TcpIpStaticIpAddressConfig/TcpIpDefaultRouter) != ''"!][!VAR "gw_str" = "string(TcpIpStaticIpAddressConfig/TcpIpDefaultRouter)"!][!ENDIF!][!//
    [!CALL "TcpIp_EncodeIpv4", "p_ip" = "$gw_str", "p_endian" = "$tcpip_byte_order"!][!VAR "gw_hex" = "$tcpip_ipv4_hex"!][!//
    [!CALL "TcpIp_EncodeIpv4", "p_ip" = "string(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress)", "p_endian" = "$tcpip_byte_order"!][!VAR "ip_hex" = "$tcpip_ipv4_hex"!][!//
    [!CALL "TcpIp_EncodeNetmask", "p_prefix" = "TcpIpStaticIpAddressConfig/TcpIpNetmask", "p_endian" = "$tcpip_byte_order"!][!VAR "mk_hex" = "$tcpip_mask_hex"!][!//
  { [!"$gw_hex"!], [!"$ip_hex"!], [!"$mk_hex"!] }[!IF "num:i($du_i + 1) < $tcpip_def_unicast_cnt"!],[!ENDIF!]
    [!VAR "du_i" = "num:i($du_i + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_DuplicateAddrDetectionCbkType, TCPIP_CONST) TcpIp_DuplicateAddrDetectionFctPtr = NULL_PTR;
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_EthIfCtrlType, TCPIP_CONST) TcpIp_EthIfCtrl[[!"num:i($tcpip_ctrl_cnt)"!]] = {
[!VAR "c_i" = "0"!][!//
[!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpCtrl/*"!][!//
  { [!"num:i($c_i)"!]u }[!IF "num:i($c_i + 1) < $tcpip_ctrl_cnt"!],[!ENDIF!]
  [!VAR "c_i" = "num:i($c_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_icmpv4_en = 'STD_ON'"!][!//
#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_IcmpConfigType, TCPIP_CONST) TcpIp_IcmpConfig[1] = {
  { [!"num:i($tcpip_icmp_echo_len)"!]u, [!"num:i($tcpip_icmp_ttl)"!]u }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_IcmpMsgHandlerCbkType, TCPIP_CONST) TcpIp_IcmpMsgHandlerCbkFctPtr = NULL_PTR;
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_IpV4CtrlType, TCPIP_CONST) TcpIp_IpV4Ctrl[[!"num:i($tcpip_ctrl_cnt)"!]] = {
[!VAR "c_i" = "0"!][!//
[!VAR "arp_off" = "0"!][!//
[!VAR "buf_off" = "0"!][!//
[!VAR "icmp_off" = "0"!][!//
[!VAR "u_off" = "0"!][!//
[!VAR "m_off" = "0"!][!//
[!VAR "arp_sz_v" = "0"!][!//
[!IF "$tcpip_arp_cfg_cnt > 0"!][!VAR "arp_sz_v" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpTableSizeMax)"!][!ENDIF!][!//
[!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpCtrl/*"!][!//
  [!VAR "c_name" = "node:name(.)"!][!//
  [!VAR "ethif_snv" = "'0u'"!][!//
  [!VAR "c_mtu" = "1500"!][!//
  [!IF "node:exists(TcpIpEthIfCtrlRef)"!][!//
    [!CALL "TcpIp_LastSegment", "p_path" = "string(TcpIpEthIfCtrlRef)"!][!//
    [!VAR "ethif_name" = "$tcpip_last_seg"!][!//
    [!VAR "ethif_snv" = "concat('EthIfConf_EthIfController_', $ethif_name)"!][!//
    [!IF "node:exists(as:modconf('EthIf'))"!][!//
      [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
        [!IF "node:name(.) = $ethif_name and node:exists(EthIfCtrlMtu)"!][!//
          [!VAR "c_mtu" = "num:i(EthIfCtrlMtu)"!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "c_prio" = "0"!][!IF "node:exists(TcpIpIpFramePrioDefault)"!][!VAR "c_prio" = "num:i(TcpIpIpFramePrioDefault)"!][!ENDIF!][!//
  [!VAR "c_ttl" = "64"!][!//
  [!VAR "c_tos" = "0"!][!//
  [!IF "node:exists(TcpIpIpVXCtrl/TcpIpIpV4Ctrl/TcpIpIpDefaultTtl)"!][!VAR "c_ttl" = "num:i(TcpIpIpVXCtrl/TcpIpIpV4Ctrl/TcpIpIpDefaultTtl)"!][!ENDIF!][!//
  [!IF "node:exists(TcpIpIpVXCtrl/TcpIpIpV4Ctrl/TcpIpIpTypeOfServiceDefault)"!][!VAR "c_tos" = "num:i(TcpIpIpVXCtrl/TcpIpIpV4Ctrl/TcpIpIpTypeOfServiceDefault)"!][!ENDIF!][!//
  [!VAR "c_bcast_idx" = "0"!][!VAR "c_ucast_idx" = "0"!][!//
  [!VAR "la_scan" = "0"!][!//
  [!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
    [!CALL "TcpIp_LastSegment", "p_path" = "string(TcpIpCtrlRef)"!][!//
    [!IF "$tcpip_last_seg = $c_name"!][!//
      [!IF "string(TcpIpAddressType) = 'TCPIP_IPV4_BROADCAST'"!][!VAR "c_bcast_idx" = "num:i($la_scan)"!][!ENDIF!][!//
      [!IF "string(TcpIpAddressType) = 'TCPIP_UNICAST'"!][!VAR "c_ucast_idx" = "num:i($la_scan)"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!VAR "la_scan" = "num:i($la_scan + 1)"!][!//
  [!ENDLOOP!][!//
  [!VAR "arp_s" = "num:i($arp_off)"!][!VAR "arp_e" = "num:i($arp_off + $arp_sz_v)"!][!VAR "arp_off" = "$arp_e"!][!//
  [!VAR "buf_per" = "num:i($tcpip_tx_buf_total div $tcpip_ctrl_cnt)"!][!//
  [!VAR "buf_s" = "num:i($buf_off)"!][!VAR "buf_e" = "num:i($buf_off + $buf_per)"!][!VAR "buf_off" = "$buf_e"!][!//
  [!VAR "icmp_s" = "num:i($icmp_off)"!][!VAR "icmp_e" = "num:i($icmp_off + $tcpip_icmp_echo_len)"!][!VAR "icmp_off" = "$icmp_e"!][!//
  [!VAR "grat_str" = "'TCPIP_NO_GRATUITOUSARPIDXOFIPV4CTRL'"!][!//
  [!IF "$tcpip_grat_arp_cnt > 0"!][!VAR "grat_str" = "concat(num:i($c_i), 'u')"!][!ENDIF!][!//
  [!VAR "autoip_str" = "'TCPIP_NO_AUTOIPCONFIGIDXOFIPV4CTRL'"!][!//
  [!VAR "ll_str" = "'TCPIP_NO_LLADDRSTATEIDXOFIPV4CTRL'"!][!//
  [!VAR "sarp_str" = "'TCPIP_NO_STATICARPTABLEIDXOFIPV4CTRL'"!][!//
  [!IF "$tcpip_static_arp_tbl_cnt > 0 and node:exists(TcpIpIpVXCtrl/TcpIpIpV4Ctrl/TcpIpStaticArpTableRef)"!][!//
    [!CALL "TcpIp_LastSegment", "p_path" = "string(TcpIpIpVXCtrl/TcpIpIpV4Ctrl/TcpIpStaticArpTableRef)"!][!//
    [!VAR "sarp_ref_name" = "$tcpip_last_seg"!][!//
    [!VAR "sarp_scan" = "0"!][!//
    [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpStaticArpTable/*"!][!//
      [!IF "node:name(.) = $sarp_ref_name"!][!VAR "sarp_str" = "concat(num:i($sarp_scan), 'u')"!][!ENDIF!][!//
      [!VAR "sarp_scan" = "num:i($sarp_scan + 1)"!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!VAR "mc_s_str" = "'TCPIP_NO_MULTICASTADDRV4STARTIDXOFIPV4CTRL'"!][!//
  [!VAR "mc_e_str" = "'TCPIP_NO_MULTICASTADDRV4ENDIDXOFIPV4CTRL'"!][!//
  [!IF "$tcpip_mcast_cnt > 0"!][!//
    [!VAR "c_mc_cnt" = "0"!][!//
    [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*"!][!//
      [!CALL "TcpIp_LastSegment", "p_path" = "string(TcpIpCtrlRef)"!][!//
      [!IF "$tcpip_last_seg = $c_name and string(TcpIpAddressType) = 'TCPIP_MULTICAST'"!][!VAR "c_mc_cnt" = "num:i($c_mc_cnt + 1)"!][!ENDIF!][!//
    [!ENDLOOP!][!//
    [!IF "$c_mc_cnt > 0"!][!//
      [!VAR "mc_s_str" = "concat(num:i($m_off), 'u')"!][!//
      [!VAR "mc_e_str" = "concat(num:i($m_off + $c_mc_cnt), 'u')"!][!//
      [!VAR "m_off" = "num:i($m_off + $c_mc_cnt)"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  { [!"num:i($c_mtu)"!]u, [!"num:i($c_mtu)"!]u, [!"num:i($c_i + 1)"!]u, [!"num:i($c_i)"!]u, 0x04u, [!IF "$tcpip_arp_cfg_cnt > 0"!]0u[!ELSE!]TCPIP_NO_ARPCONFIGIDXOFIPV4CTRL[!ENDIF!], [!"num:i($arp_e)"!]u, [!"num:i($arp_s)"!]u, [!"$autoip_str"!], [!"num:i($buf_e)"!]u, [!"num:i($buf_s)"!]u, [!"num:i($c_ttl)"!]u, TCPIP_NO_DHCPCONFIGIDXOFIPV4CTRL, TCPIP_NO_DHCPSTATUSIDXOFIPV4CTRL, TCPIP_NO_DHCPUSEROPTIONENDIDXOFIPV4CTRL, TCPIP_NO_DHCPUSEROPTIONSTARTIDXOFIPV4CTRL, [!"$ethif_snv"!], TCPIP_NO_FRAGMENTATIONCONFIGIDXOFIPV4CTRL, [!"num:i($c_prio)"!]u, [!"$grat_str"!], [!"num:i($icmp_e)"!]u, [!"num:i($icmp_s)"!]u, [!"num:i($c_i)"!]u, [!"$ll_str"!], [!"num:i($c_bcast_idx)"!]u, [!"num:i($c_ucast_idx)"!]u, 0x00u, [!"$mc_e_str"!], [!"$mc_s_str"!], [!"$sarp_str"!], [!"num:i($c_tos)"!]u, [!"num:i($u_off)"!]u }[!IF "num:i($c_i + 1) < $tcpip_ctrl_cnt"!],[!ENDIF!]
  [!VAR "u_off" = "num:i($u_off + 1)"!][!//
  [!VAR "c_i" = "num:i($c_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_IpV4GeneralType, TCPIP_CONST) TcpIp_IpV4General[1] = {
  { TCPIP_NO_IPV4CTRLDEFAULTIDXOFIPV4GENERAL, [!IF "$tcpip_dhcpv4_en = 'STD_ON'"!][!"num:i($tcpip_user_sock_cnt + $tcpip_rst_sock_cnt + $tcpip_icmp_sock_cnt)"!]u[!ELSE!]TCPIP_NO_IPV4SOCKETDYNDHCPIDXOFIPV4GENERAL[!ENDIF!], [!IF "$tcpip_icmpv4_en = 'STD_ON'"!][!"num:i($tcpip_user_sock_cnt + $tcpip_rst_sock_cnt)"!]u[!ELSE!]TCPIP_NO_IPV4SOCKETDYNICMPIDXOFIPV4GENERAL[!ENDIF!], [!IF "$tcpip_tcp_en = 'STD_ON'"!][!"num:i($tcpip_user_sock_cnt)"!]u[!ELSE!]TCPIP_NO_IPV4SOCKETDYNTCPRSTIDXOFIPV4GENERAL[!ENDIF!] }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_LocalAddrV4Type, TCPIP_CONST) TcpIp_LocalAddrV4[[!"num:i($tcpip_local_addr_cnt)"!]] = {
[!VAR "la_i" = "0"!][!//
[!VAR "uc_off" = "0"!][!//
[!VAR "mc_off" = "0"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
  [!CALL "TcpIp_LastSegment", "p_path" = "string(TcpIpCtrlRef)"!][!//
  [!CALL "TcpIp_IndexByCtrlName", "p_name" = "$tcpip_last_seg"!][!//
  [!VAR "mc_idx_s" = "'TCPIP_NO_MULTICASTADDRV4IDXOFLOCALADDRV4'"!][!//
  [!VAR "uc_idx_s" = "'TCPIP_NO_UNICASTADDRV4IDXOFLOCALADDRV4'"!][!//
  [!IF "string(TcpIpAddressType) = 'TCPIP_UNICAST'"!][!//
    [!VAR "uc_idx_s" = "concat(num:i($uc_off), 'u')"!][!//
    [!VAR "uc_off" = "num:i($uc_off + 1)"!][!//
  [!ELSEIF "string(TcpIpAddressType) = 'TCPIP_MULTICAST'"!][!//
    [!VAR "mc_idx_s" = "concat(num:i($mc_off), 'u')"!][!//
    [!VAR "mc_off" = "num:i($mc_off + 1)"!][!//
  [!ENDIF!][!//
  { [!"num:i($tcpip_ctrl_idx_found)"!]u, [!"$mc_idx_s"!], [!"$uc_idx_s"!] }[!IF "num:i($la_i + 1) < $tcpip_local_addr_cnt"!],[!ENDIF!]
  [!VAR "la_i" = "num:i($la_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_mcast_cnt > 0"!][!//
#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_MulticastAddrV4Type, TCPIP_CONST) TcpIp_MulticastAddrV4[[!"num:i($tcpip_mcast_cnt)"!]] = {
[!VAR "m_i" = "0"!][!//
[!VAR "dm_off" = "0"!][!//
[!VAR "la_scan" = "0"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
  [!IF "string(TcpIpAddressType) = 'TCPIP_MULTICAST'"!][!//
    [!VAR "dm_s" = "'TCPIP_NO_DEFAULTMULTICASTADDRV4IDXOFMULTICASTADDRV4'"!][!//
    [!IF "node:exists(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) and string(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) != ''"!][!//
      [!VAR "dm_s" = "concat(num:i($dm_off), 'u')"!][!//
      [!VAR "dm_off" = "num:i($dm_off + 1)"!][!//
    [!ENDIF!][!//
  { [!"$dm_s"!], [!"num:i($la_scan)"!]u }[!IF "num:i($m_i + 1) < $tcpip_mcast_cnt"!],[!ENDIF!]
    [!VAR "m_i" = "num:i($m_i + 1)"!][!//
  [!ENDIF!][!//
  [!VAR "la_scan" = "num:i($la_scan + 1)"!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_GetRandomNumberType, TCPIP_CONST) TcpIp_RandomNumberFctPtr = [!"$tcpip_rand_fn"!];
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_SocketOwnerConfigType, TCPIP_CONST) TcpIp_SocketOwnerConfig[[!"num:i($tcpip_owner_cnt)"!]] = {
[!VAR "o_i" = "0"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpSocketOwnerConfig/TcpIpSocketOwner/*, 'TcpIpSocketOwnerId')"!][!//
  [!VAR "f_ctdd" = "'NULL_PTR'"!][!//
  [!VAR "f_ctd" = "'NULL_PTR'"!][!IF "node:exists(TcpIpSocketOwnerCopyTxDataName) and string(TcpIpSocketOwnerCopyTxDataName) != ''"!][!VAR "f_ctd" = "string(TcpIpSocketOwnerCopyTxDataName)"!][!ENDIF!][!//
  [!VAR "f_dhcp" = "'NULL_PTR'"!][!IF "node:exists(TcpIpSocketOwnerDhcpEventName) and string(TcpIpSocketOwnerDhcpEventName) != ''"!][!VAR "f_dhcp" = "string(TcpIpSocketOwnerDhcpEventName)"!][!ENDIF!][!//
  [!VAR "f_ip" = "'NULL_PTR'"!][!IF "node:exists(TcpIpSocketOwnerLocalIpAddrAssignmentChgName) and string(TcpIpSocketOwnerLocalIpAddrAssignmentChgName) != ''"!][!VAR "f_ip" = "string(TcpIpSocketOwnerLocalIpAddrAssignmentChgName)"!][!ENDIF!][!//
  [!VAR "f_rx" = "'NULL_PTR'"!][!IF "node:exists(TcpIpSocketOwnerRxIndicationName) and string(TcpIpSocketOwnerRxIndicationName) != ''"!][!VAR "f_rx" = "string(TcpIpSocketOwnerRxIndicationName)"!][!ENDIF!][!//
  [!VAR "f_acc" = "'NULL_PTR'"!][!IF "node:exists(TcpIpSocketOwnerTcpAcceptedName) and string(TcpIpSocketOwnerTcpAcceptedName) != ''"!][!VAR "f_acc" = "string(TcpIpSocketOwnerTcpAcceptedName)"!][!ENDIF!][!//
  [!VAR "f_con" = "'NULL_PTR'"!][!IF "node:exists(TcpIpSocketOwnerTcpConnectedName) and string(TcpIpSocketOwnerTcpConnectedName) != ''"!][!VAR "f_con" = "string(TcpIpSocketOwnerTcpConnectedName)"!][!ENDIF!][!//
  [!VAR "f_evt" = "'NULL_PTR'"!][!IF "node:exists(TcpIpSocketOwnerTcpIpEventName) and string(TcpIpSocketOwnerTcpIpEventName) != ''"!][!VAR "f_evt" = "string(TcpIpSocketOwnerTcpIpEventName)"!][!ENDIF!][!//
  [!VAR "f_txc" = "'NULL_PTR'"!][!IF "node:exists(TcpIpSocketOwnerTxConfirmationName) and string(TcpIpSocketOwnerTxConfirmationName) != ''"!][!VAR "f_txc" = "string(TcpIpSocketOwnerTxConfirmationName)"!][!ENDIF!][!//
  { [!"$f_ctdd"!], [!"$f_ctd"!], [!"$f_dhcp"!], [!"$f_ip"!], [!"$f_rx"!], [!"$f_acc"!], [!"$f_con"!], [!"$f_evt"!], NULL_PTR, NULL_PTR, NULL_PTR, [!"$f_txc"!] }[!IF "num:i($o_i + 1) < $tcpip_owner_cnt"!],[!ENDIF!]
  [!VAR "o_i" = "num:i($o_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_static_arp_entry_cnt > 0"!][!//
#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_StaticArpEntryType, TCPIP_CONST) TcpIp_StaticArpEntry[[!"num:i($tcpip_static_arp_entry_cnt)"!]] = {
[!VAR "se_i" = "0"!][!//
[!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpStaticArpTable/*"!][!//
  [!LOOP "TcpIpStaticArpEntry/*"!][!//
    [!CALL "TcpIp_EncodeIpv4", "p_ip" = "string(TcpIpStaticArpEntryIpAddr)", "p_endian" = "$tcpip_byte_order"!][!//
    [!VAR "mac_init" = "'0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u'"!][!//
    [!IF "node:exists(TcpIpStaticArpEntryPhysAddr) and string(TcpIpStaticArpEntryPhysAddr) != ''"!][!//
      [!VAR "mac_init" = "''"!][!//
      [!VAR "mac_idx" = "0"!][!//
      [!LOOP "text:split(translate(string(TcpIpStaticArpEntryPhysAddr), '-', ':'), ':')"!][!//
        [!VAR "mac_byte" = "translate(., 'abcdef', 'ABCDEF')"!][!//
        [!IF "$mac_idx > 0"!][!VAR "mac_init" = "concat($mac_init, ', ')"!][!ENDIF!][!//
        [!VAR "mac_init" = "concat($mac_init, '0x', $mac_byte, 'u')"!][!//
        [!VAR "mac_idx" = "num:i($mac_idx + 1)"!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  { [!"$tcpip_ipv4_hex"!], { { [!"$mac_init"!] } } }[!IF "num:i($se_i + 1) < $tcpip_static_arp_entry_cnt"!],[!ENDIF!]
    [!VAR "se_i" = "num:i($se_i + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_StaticArpTableType, TCPIP_CONST) TcpIp_StaticArpTable[[!"num:i($tcpip_static_arp_tbl_cnt)"!]] = {
[!VAR "st_i" = "0"!][!VAR "se_off" = "0"!][!//
[!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpStaticArpTable/*"!][!//
  [!VAR "cnt_e" = "0"!][!LOOP "TcpIpStaticArpEntry/*"!][!VAR "cnt_e" = "num:i($cnt_e + 1)"!][!ENDLOOP!][!//
  { [!"num:i($se_off + $cnt_e)"!]u, [!"num:i($se_off)"!]u }[!IF "num:i($st_i + 1) < $tcpip_static_arp_tbl_cnt"!],[!ENDIF!]
  [!VAR "se_off" = "num:i($se_off + $cnt_e)"!][!//
  [!VAR "st_i" = "num:i($st_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$tcpip_tcp_en = 'STD_ON'"!][!//
#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_TcpConfigType, TCPIP_CONST) TcpIp_TcpConfig[1] = {
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpKeepAliveTime", "p_period_ms" = "$tcpip_period_ms"!][!VAR "t_kat" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpFinWait2Timeout", "p_period_ms" = "$tcpip_period_ms"!][!VAR "t_fw2" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpMsl", "p_period_ms" = "$tcpip_period_ms"!][!VAR "t_msl" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpRetransmissionTimeoutMax", "p_period_ms" = "$tcpip_period_ms"!][!VAR "t_rtxm" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpUserTimeoutDef", "p_period_ms" = "$tcpip_period_ms"!][!VAR "t_utod" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpKeepAliveInterval", "p_period_ms" = "$tcpip_period_ms"!][!VAR "t_kai" = "$tcpip_cycles"!][!//
  [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpRetransmissionTimeout", "p_period_ms" = "$tcpip_period_ms"!][!VAR "t_rtx" = "$tcpip_cycles"!][!//
  [!VAR "t_pmax" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpPortMax)"!][!//
  [!VAR "t_pmin" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpPortMin)"!][!//
  [!VAR "t_norst" = "'FALSE'"!][!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpNoRstInvSocket) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpNoRstInvSocket = 'true'"!][!VAR "t_norst" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "t_kap" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpKeepAliveProbesMax)"!][!//
  [!VAR "t_nagle_s" = "'TCPIP_NO_NAGLETIMEOUTOFTCPCONFIG'"!][!//
  [!IF "$tcpip_tcp_nagle = 'STD_ON' and node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpNagleTimeout)"!][!//
    [!CALL "TcpIp_SecToCycles", "p_sec" = "as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpNagleTimeout", "p_period_ms" = "$tcpip_period_ms"!][!VAR "t_nagle_s" = "concat(num:i($tcpip_cycles), 'u')"!][!//
  [!ENDIF!][!//
  [!VAR "t_ttl" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpTtl)"!][!//
  { [!"num:i($t_kat)"!]u, [!"num:i($t_fw2)"!]u, [!"num:i($t_msl)"!]u, [!"num:i($t_pmax)"!]u, [!"num:i($t_pmin)"!]u, [!"num:i($t_rtxm)"!]u, [!"num:i($tcpip_tcp_mss)"!]u, [!"num:i($tcpip_tcp_mss)"!]u, [!"num:i($t_utod)"!]u, [!"$t_norst"!], [!"num:i($t_kai)"!]u, [!"num:i($t_kap)"!]u, [!"$t_nagle_s"!], [!"num:i($t_rtx)"!]u, [!"num:i($tcpip_tcp_ooo_avg)"!]u, [!"num:i($tcpip_tcp_ooo_max)"!]u, [!"num:i($tcpip_tcp_retry_q_sz)"!]u, [!"num:i($t_ttl)"!]u, TCPIP_NO_USERTIMEOUTMAXCYCLESOFTCPCONFIG, TCPIP_NO_USERTIMEOUTMINCYCLESOFTCPCONFIG }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_TcpRstHandlingType, TCPIP_CONST) TcpIp_TcpRstHandling[1] = {
  { [!"num:i($tcpip_tcp_rst_q_sz)"!]u, 0u }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_TcpRxBufferDescType, TCPIP_CONST) TcpIp_TcpRxBufferDesc[1] = {
  { [!"num:i($tcpip_tcp_rx_buf_sz)"!]u, [!"num:i($tcpip_tcp_rx_buf_sz)"!]u, 0u }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_TcpTxBufferDescType, TCPIP_CONST) TcpIp_TcpTxBufferDesc[1] = {
  { [!"num:i($tcpip_tcp_tx_buf_sz)"!]u, [!"num:i($tcpip_tcp_tx_buf_sz)"!]u, 0u }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_UdpConfigType, TCPIP_CONST) TcpIp_UdpConfig[1] = {
  { [!"num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpUdpConfig/TcpIpUdpPortMax)"!]u, [!"num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpUdpConfig/TcpIpUdpPortMin)"!]u }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_UnicastAddrV4Type, TCPIP_CONST) TcpIp_UnicastAddrV4[[!"num:i($tcpip_unicast_cnt)"!]] = {
[!VAR "uc_i" = "0"!][!VAR "du_off" = "0"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
  [!IF "string(TcpIpAddressType) = 'TCPIP_UNICAST'"!][!//
    [!VAR "du_s" = "'TCPIP_NO_DEFAULTUNICASTADDRV4IDXOFUNICASTADDRV4'"!][!//
    [!VAR "req_s" = "'TCPIP_NO_STATICUNICASTADDRV4REQUESTEDIDXOFUNICASTADDRV4'"!][!//
    [!IF "node:exists(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) and string(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) != ''"!][!//
      [!VAR "du_s" = "concat(num:i($du_off), 'u')"!][!//
      [!VAR "req_s" = "concat(num:i($du_off), 'u')"!][!//
      [!VAR "du_off" = "num:i($du_off + 1)"!][!//
    [!ENDIF!][!//
  { [!"$du_s"!], [!"$req_s"!] }[!IF "num:i($uc_i + 1) < $tcpip_unicast_cnt"!],[!ENDIF!]
    [!VAR "uc_i" = "num:i($uc_i + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_ApplicationDynType, TCPIP_VAR_NO_INIT) TcpIp_ApplicationDyn[1];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_arp_tbl_total > 0"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_ArpTableEntryUType, TCPIP_VAR_NO_INIT) TcpIp_ArpTableEntry;
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_Buf2TxReqMapUType, TCPIP_VAR_NO_INIT) TcpIp_Buf2TxReqMap;
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_EthIfCtrlDynType, TCPIP_VAR_NO_INIT) TcpIp_EthIfCtrlDyn[[!"num:i($tcpip_ctrl_cnt)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_grat_arp_cnt > 0"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_GratuitousArpType, TCPIP_VAR_NO_INIT) TcpIp_GratuitousArp[[!"num:i($tcpip_grat_arp_cnt)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$tcpip_icmpv4_en = 'STD_ON'"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_8
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_IcmpEchoReplyDataUType, TCPIP_VAR_NO_INIT) TcpIp_IcmpEchoReplyData;
#define TCPIP_STOP_SEC_VAR_NO_INIT_8
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_IcmpEchoReplyInfoUType, TCPIP_VAR_NO_INIT) TcpIp_IcmpEchoReplyInfo;
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_IpV4CtrlDynUType, TCPIP_VAR_NO_INIT) TcpIp_IpV4CtrlDyn;
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_IpV4SocketDynType, TCPIP_VAR_NO_INIT) TcpIp_IpV4SocketDyn[[!"num:i($tcpip_ipv4_sock_total)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_LocalAddrUType, TCPIP_VAR_NO_INIT) TcpIp_LocalAddr;
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_mcast_cnt > 0"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_MulticastAddrV4RequestedType, TCPIP_VAR_NO_INIT) TcpIp_MulticastAddrV4Requested[[!"num:i($tcpip_mcast_cnt)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$tcpip_tcp_en = 'STD_ON'"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_RstTxQueueBufferUType, TCPIP_VAR_NO_INIT) TcpIp_RstTxQueueBuffer;
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_SocketDynUType, TCPIP_VAR_NO_INIT) TcpIp_SocketDyn;
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_tcp_en = 'STD_ON'"!][!//
#define TCPIP_START_SEC_SOCKETTCPDYN_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
volatile VAR(TcpIp_SocketTcpDynType, TCPIP_VAR_NO_INIT) TcpIp_SocketTcpDyn[[!"num:i($tcpip_tcp_sock_max)"!]];
#define TCPIP_STOP_SEC_SOCKETTCPDYN_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_tcp_ooo = 'STD_ON'"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_SocketTcpOooDynType, TCPIP_VAR_NO_INIT) TcpIp_SocketTcpOooDyn[[!"num:i($tcpip_tcp_sock_max)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$tcpip_tcp_keepalive = 'STD_ON'"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_SocketTcpKeepAliveDynType, TCPIP_VAR_NO_INIT) TcpIp_SocketTcpKeepAliveDyn[[!"num:i($tcpip_tcp_sock_max)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$tcpip_tcp_nagle = 'STD_ON'"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_SocketTcpNagleDynType, TCPIP_VAR_NO_INIT) TcpIp_SocketTcpNagleDyn[[!"num:i($tcpip_tcp_sock_max)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!ENDIF!][!//

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_SocketUdpDynType, TCPIP_VAR_NO_INIT) TcpIp_SocketUdpDyn[[!"num:i($tcpip_udp_sock_max)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$tcpip_def_unicast_cnt > 0"!][!//
#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_StaticUnicastAddrV4RequestedUType, TCPIP_VAR_NO_INIT) TcpIp_StaticUnicastAddrV4Requested;
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$tcpip_tcp_en = 'STD_ON'"!][!//
[!IF "$tcpip_tcp_ooo = 'STD_ON' and $tcpip_tcp_ooo_total > 0"!][!//
#define TCPIP_START_SEC_TCPOOOQELEMENT_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_Tcp_RxPreBufEleType, TCPIP_VAR_NO_INIT) TcpIp_TcpOooQElement[[!"num:i($tcpip_tcp_ooo_total)"!]];
#define TCPIP_STOP_SEC_TCPOOOQELEMENT_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_TCPRETRYQELEMENT_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_Tcp_TxRetrQueueType, TCPIP_VAR_NO_INIT) TcpIp_TcpRetryQElement[[!"num:i($tcpip_tcp_retry_total)"!]];
#define TCPIP_STOP_SEC_TCPRETRYQELEMENT_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_TcpRstHandlingDynType, TCPIP_VAR_NO_INIT) TcpIp_TcpRstHandlingDyn[1];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_TCPRXBUFFER_VAR_NO_INIT_8
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_TcpRxBufferUType, TCPIP_VAR_NO_INIT) TcpIp_TcpRxBuffer;
#define TCPIP_STOP_SEC_TCPRXBUFFER_VAR_NO_INIT_8
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_TcpRxBufferDescDynType, TCPIP_VAR_NO_INIT) TcpIp_TcpRxBufferDescDyn[1];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_TCPTXBUFFER_VAR_NO_INIT_8
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_TcpTxBufferUType, TCPIP_VAR_NO_INIT) TcpIp_TcpTxBuffer;
#define TCPIP_STOP_SEC_TCPTXBUFFER_VAR_NO_INIT_8
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_TcpTxBufferDescDynType, TCPIP_VAR_NO_INIT) TcpIp_TcpTxBufferDescDyn[1];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_DListNodeType, TCPIP_VAR_NO_INIT) TcpIp_UdpTxRetryQueueElementChain[[!"num:i($tcpip_udp_retry_q_sz)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_Udp_RetryQueueElementType, TCPIP_VAR_NO_INIT) TcpIp_UdpTxRetryQueueElements[[!"num:i($tcpip_udp_retry_q_sz)"!]];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(TcpIp_DListDescType, TCPIP_VAR_NO_INIT) TcpIp_UdpTxRetryQueuePoolDesc[1];
#define TCPIP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define TCPIP_START_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(TcpIp_PCConfigsType, TCPIP_CONST) TcpIp_PCConfig = {
  { /* Index: 0 Keys: [Config] */
      [!IF "$tcpip_arp_cfg_cnt > 0"!]TcpIp_ArpConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$tcpip_arp_tbl_total > 0"!]TcpIp_ArpTableEntry.raw[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , [!IF "$tcpip_def_mcast_cnt > 0"!]TcpIp_DefaultMulticastAddrV4[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$tcpip_def_unicast_cnt > 0"!]TcpIp_DefaultUnicastAddrV4[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , [!IF "$tcpip_grat_arp_cnt > 0"!]TcpIp_GratuitousArp[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , [!IF "$tcpip_mcast_cnt > 0"!]TcpIp_MulticastAddrV4[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$tcpip_mcast_cnt > 0"!]TcpIp_MulticastAddrV4Requested[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , [!IF "$tcpip_static_arp_entry_cnt > 0"!]TcpIp_StaticArpEntry[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$tcpip_static_arp_tbl_cnt > 0"!]TcpIp_StaticArpTable[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$tcpip_def_unicast_cnt > 0"!]TcpIp_StaticUnicastAddrV4Requested.raw[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$tcpip_tcp_ooo = 'STD_ON' and $tcpip_tcp_ooo_total > 0"!]TcpIp_TcpOooQElement[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , TcpIp_UdpTxRetryQueueElementChain
    , TcpIp_UdpTxRetryQueueElements
    , TcpIp_UdpTxRetryQueuePoolDesc
    , TcpIp_UnicastAddrV4
    , [!"num:i($tcpip_arp_cfg_cnt)"!]u
    , [!"num:i($tcpip_arp_tbl_total)"!]u
    , 0u
    , [!"num:i($tcpip_def_mcast_cnt)"!]u
    , [!"num:i($tcpip_def_unicast_cnt)"!]u
    , 0u
    , 0u
    , 0u
    , 0u
    , [!"num:i($tcpip_grat_arp_cnt)"!]u
    , 0u
    , [!"num:i($tcpip_mcast_cnt)"!]u
    , 0u
    , 0u
    , 0u
    , [!"num:i($tcpip_static_arp_entry_cnt)"!]u
    , [!"num:i($tcpip_static_arp_tbl_cnt)"!]u
    , [!"num:i($tcpip_def_unicast_cnt)"!]u
    , [!"num:i($tcpip_tcp_ooo_total)"!]u
    , 0u
    , 0u
    , [!"num:i($tcpip_udp_retry_q_sz)"!]u
    , [!"num:i($tcpip_udp_retry_q_sz)"!]u
    , 1u
    , [!"num:i($tcpip_unicast_cnt)"!]u
  }
};
#define TCPIP_STOP_SEC_CONST_UNSPECIFIED
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/* PRQA L:OBJECT_SIZE */

#define TCPIP_START_SEC_CODE
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  GLOBAL FUNCTIONS
 *********************************************************************************************************************/
[!IF "$tcpip_single_main = 'STD_ON'"!][!//
FUNC(void, TCPIP_CODE) TcpIp_MainFunction(void)
{
  TcpIp_MultiPartitionMainFunction(TCPIP_SINGLECORE_APPLID);
}
[!ELSE!][!//
FUNC(void, TCPIP_CODE) TcpIp_MainFunctionRx(void)
{
  TcpIp_MultiPartitionMainFunctionRx(TCPIP_SINGLECORE_APPLID);
}
FUNC(void, TCPIP_CODE) TcpIp_MainFunctionTx(void)
{
  TcpIp_MultiPartitionMainFunctionTx(TCPIP_SINGLECORE_APPLID);
}
FUNC(void, TCPIP_CODE) TcpIp_MainFunctionState(void)
{
  TcpIp_MultiPartitionMainFunctionState(TCPIP_SINGLECORE_APPLID);
}
[!ENDIF!][!//

/**********************************************************************************************************************
 *  USER FUNCTIONS
 *********************************************************************************************************************/
/* TcpIp_<Up>GetSocket ----------------------------------------------------- */
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpSocketOwnerConfig/TcpIpSocketOwner/*, 'TcpIpSocketOwnerId')"!][!//
FUNC(Std_ReturnType, TCPIP_CODE) TcpIp_[!"node:name(.)"!]GetSocket(
    TcpIp_DomainType                                      Domain,
    TcpIp_ProtocolType                                    Protocol,
    P2VAR(TcpIp_SocketIdType, AUTOMATIC, TCPIP_APPL_DATA) SocketIdPtr)
{
    return TcpIp_GetSocketForUser(Domain, Protocol, SocketIdPtr, TcpIpConf_TcpIpSocketOwner_[!"node:name(.)"!]);
}
[!ENDLOOP!][!//

#define TCPIP_STOP_SEC_CODE
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  END OF FILE: TcpIp_Lcfg.c
 *********************************************************************************************************************/
