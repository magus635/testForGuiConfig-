[!INCLUDE "../SoAd_Common.m"!][!//
[!CALL "SoAd_CollectModel"!][!//
[!NOCODE!][!//
  [!MACRO "SoAd_LookupMap", "p_map", "p_key", "p_default"!][!//
    [!CALL "SoAd_MapGet", "p_map" = "$p_map", "p_key" = "$p_key"!][!//
    [!IF "$soad_map_val = ''"!][!VAR "soad_map_val" = "$p_default"!][!ENDIF!][!//
  [!ENDMACRO!][!//
  [!// Find index of a key inside a '|k0|k1|...|' ordered list
  [!MACRO "SoAd_ListIndex", "p_list", "p_key"!][!//
    [!VAR "soad_list_idx" = "num:i(-1)"!][!//
    [!VAR "li_scan" = "num:i(0)"!][!//
    [!LOOP "text:split($p_list, '|')"!][!//
      [!IF "string(.) != ''"!][!//
        [!IF "string(.) = $p_key"!][!VAR "soad_list_idx" = "num:i($li_scan)"!][!ENDIF!][!//
        [!VAR "li_scan" = "num:i($li_scan + 1)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDMACRO!][!//
  [!// Reverse-lookup upper-layer symbolic name for TX confirmation / trigger transmit
  [!MACRO "SoAd_FindUlTxSymName", "p_ul_name", "p_ecuc_pdu_name"!][!//
    [!VAR "soad_ul_tx_sym" = "'0u'"!][!//
    [!IF "$p_ul_name = 'UdpNm' and node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig)"!][!//
      [!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
        [!IF "node:exists(UdpNmTxPdu/UdpNmTxPduRef)"!][!//
          [!CALL "SoAd_LastSegment", "p_path" = "string(UdpNmTxPdu/UdpNmTxPduRef)"!][!//
          [!IF "$soad_last_seg = $p_ecuc_pdu_name"!][!//
            [!VAR "soad_ul_tx_sym" = "concat('UdpNmConf_UdpNmTxPdu_', node:name(UdpNmTxPdu))"!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
    [!ELSEIF "$p_ul_name = 'PduR'"!][!//
      [!VAR "soad_ul_tx_sym" = "concat('PduRConf_PduRDestPdu_', $p_ecuc_pdu_name)"!][!//
    [!ELSEIF "node:exists(as:modconf($p_ul_name)/CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerTxPdu)"!][!//
      [!LOOP "as:modconf($p_ul_name)/CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerTxPdu/*"!][!//
        [!IF "node:exists(CddSoAdUpperLayerPduRef)"!][!//
          [!CALL "SoAd_LastSegment", "p_path" = "string(CddSoAdUpperLayerPduRef)"!][!//
          [!IF "$soad_last_seg = $p_ecuc_pdu_name"!][!//
            [!VAR "soad_ul_tx_sym" = "concat($p_ul_name, 'Conf_CddSoAdUpperLayerTxPdu_', node:name(.))"!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  [!ENDMACRO!][!//
  [!// Reverse-lookup upper-layer symbolic name for RX PDU
  [!MACRO "SoAd_FindUlRxSymName", "p_ul_name", "p_ecuc_pdu_name"!][!//
    [!VAR "soad_ul_rx_sym" = "'0u'"!][!//
    [!IF "$p_ul_name = 'UdpNm' and node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig)"!][!//
      [!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
        [!LOOP "UdpNmRxPdu/*"!][!//
          [!IF "node:exists(UdpNmRxPduRef)"!][!//
            [!CALL "SoAd_LastSegment", "p_path" = "string(UdpNmRxPduRef)"!][!//
            [!IF "$soad_last_seg = $p_ecuc_pdu_name"!][!//
              [!VAR "soad_ul_rx_sym" = "concat('UdpNmConf_UdpNmRxPdu_', node:name(.))"!][!//
            [!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDLOOP!][!//
    [!ELSEIF "$p_ul_name = 'PduR'"!][!//
      [!VAR "soad_ul_rx_sym" = "concat('PduRConf_PduRSrcPdu_', $p_ecuc_pdu_name)"!][!//
    [!ELSEIF "node:exists(as:modconf($p_ul_name)/CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerRxPdu)"!][!//
      [!LOOP "as:modconf($p_ul_name)/CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerRxPdu/*"!][!//
        [!IF "node:exists(CddSoAdUpperLayerPduRef)"!][!//
          [!CALL "SoAd_LastSegment", "p_path" = "string(CddSoAdUpperLayerPduRef)"!][!//
          [!IF "$soad_last_seg = $p_ecuc_pdu_name"!][!//
            [!VAR "soad_ul_rx_sym" = "concat($p_ul_name, 'Conf_CddSoAdUpperLayerRxPdu_', node:name(.))"!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  [!ENDMACRO!][!//
  [!// Find UpperLayer index owning a given EcuC PDU short name
  [!MACRO "SoAd_FindUlForPdu", "p_ecuc_pdu_name", "p_dir"!][!//
    [!VAR "soad_found_ul_idx" = "num:i(0)"!][!//
    [!VAR "soad_found_ul_name" = "''"!][!//
    [!VAR "u_scan" = "num:i(0)"!][!//
    [!LOOP "as:modconf('SoAd')/SoAdBswModules/*"!][!//
      [!VAR "u_nm" = "node:name(.)"!][!//
      [!IF "$p_dir = 'TX'"!][!//
        [!CALL "SoAd_FindUlTxSymName", "p_ul_name" = "$u_nm", "p_ecuc_pdu_name" = "$p_ecuc_pdu_name"!][!//
        [!IF "$soad_ul_tx_sym != '0u'"!][!//
          [!VAR "soad_found_ul_idx" = "num:i($u_scan)"!][!//
          [!VAR "soad_found_ul_name" = "$u_nm"!][!//
        [!ELSEIF "node:exists(as:modconf($u_nm)/CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerTxPdu)"!][!//
          [!LOOP "as:modconf($u_nm)/CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerTxPdu/*"!][!//
            [!IF "node:exists(CddSoAdUpperLayerPduRef)"!][!//
              [!CALL "SoAd_LastSegment", "p_path" = "string(CddSoAdUpperLayerPduRef)"!][!//
              [!IF "$soad_last_seg = $p_ecuc_pdu_name"!][!//
                [!VAR "soad_found_ul_idx" = "num:i($u_scan)"!][!//
                [!VAR "soad_found_ul_name" = "$u_nm"!][!//
              [!ENDIF!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
      [!ELSE!][!//
        [!CALL "SoAd_FindUlRxSymName", "p_ul_name" = "$u_nm", "p_ecuc_pdu_name" = "$p_ecuc_pdu_name"!][!//
        [!IF "$soad_ul_rx_sym != '0u'"!][!//
          [!VAR "soad_found_ul_idx" = "num:i($u_scan)"!][!//
          [!VAR "soad_found_ul_name" = "$u_nm"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
      [!VAR "u_scan" = "num:i($u_scan + 1)"!][!//
    [!ENDLOOP!][!//
    [!// Fallback for CDD/StartApplicationEth Tx PDU whose ref name is 'CddSoAdUpperLayerPduRef' or 'PduRef'
    [!IF "$soad_found_ul_name = '' and $p_dir = 'TX'"!][!//
      [!VAR "u_scan" = "num:i(0)"!][!//
      [!LOOP "as:modconf('SoAd')/SoAdBswModules/*"!][!//
        [!VAR "u_nm" = "node:name(.)"!][!//
        [!IF "$soad_found_ul_name = '' and node:exists(as:modconf($u_nm)/CddComStackContribution/CddSoAdUpperLayerContribution)"!][!//
          [!LOOP "as:modconf($u_nm)/CddComStackContribution/CddSoAdUpperLayerContribution/*"!][!//
            [!IF "node:name(.) = $p_ecuc_pdu_name"!][!//
              [!VAR "soad_found_ul_idx" = "num:i($u_scan)"!][!//
              [!VAR "soad_found_ul_name" = "$u_nm"!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
        [!VAR "u_scan" = "num:i($u_scan + 1)"!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  [!ENDMACRO!][!//
  [!// EventQueueMgmt order: TpRxSoCon, StateSoCon, SoConModeChg, TpTxSoCon, IfUdpPduRoute, IfTxRouteGrp
  [!VAR "soad_eq_off" = "num:i(0)"!][!//
  [!VAR "soad_eq_tprx_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_EventQueueTpRxSoConConfig > 0"!][!VAR "soad_eq_tprx_mgmt" = "num:i($soad_eq_off)"!][!VAR "soad_eq_off" = "num:i($soad_eq_off + 1)"!][!ENDIF!][!//
  [!VAR "soad_eq_state_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_EventQueueStateSoConConfig > 0"!][!VAR "soad_eq_state_mgmt" = "num:i($soad_eq_off)"!][!VAR "soad_eq_off" = "num:i($soad_eq_off + 1)"!][!ENDIF!][!//
  [!VAR "soad_eq_mode_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_EventQueueSoConModeChgConfig > 0"!][!VAR "soad_eq_mode_mgmt" = "num:i($soad_eq_off)"!][!VAR "soad_eq_off" = "num:i($soad_eq_off + 1)"!][!ENDIF!][!//
  [!VAR "soad_eq_tptx_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_EventQueueTpTxSoConConfig > 0"!][!VAR "soad_eq_tptx_mgmt" = "num:i($soad_eq_off)"!][!VAR "soad_eq_off" = "num:i($soad_eq_off + 1)"!][!ENDIF!][!//
  [!VAR "soad_eq_ifudp_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_EventQueueIfUdpPduRouteConfig > 0"!][!VAR "soad_eq_ifudp_mgmt" = "num:i($soad_eq_off)"!][!VAR "soad_eq_off" = "num:i($soad_eq_off + 1)"!][!ENDIF!][!//
  [!VAR "soad_eq_ifrg_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_EventQueueIfTxRouteGrpConfig > 0"!][!VAR "soad_eq_ifrg_mgmt" = "num:i($soad_eq_off)"!][!VAR "soad_eq_off" = "num:i($soad_eq_off + 1)"!][!ENDIF!][!//
  [!// TimeoutListMgmt order: NPduUdpTx, TcpAutoConnect, UdpAlive
  [!VAR "soad_tl_off" = "num:i(0)"!][!//
  [!VAR "soad_tl_npdu_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_TimeoutListNPduUdpTxConfig > 0"!][!VAR "soad_tl_npdu_mgmt" = "num:i($soad_tl_off)"!][!VAR "soad_tl_off" = "num:i($soad_tl_off + 1)"!][!ENDIF!][!//
  [!VAR "soad_tl_ac_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_TimeoutListTcpAutoConnectConfig > 0"!][!VAR "soad_tl_ac_mgmt" = "num:i($soad_tl_off)"!][!VAR "soad_tl_off" = "num:i($soad_tl_off + 1)"!][!ENDIF!][!//
  [!VAR "soad_tl_alive_mgmt" = "num:i(-1)"!][!IF "$soad_cnt_TimeoutListUdpAliveConfig > 0"!][!VAR "soad_tl_alive_mgmt" = "num:i($soad_tl_off)"!][!VAR "soad_tl_off" = "num:i($soad_tl_off + 1)"!][!ENDIF!][!//
  [!// Build TcpIpCtrl ordered index map & LocalAddr ordered index map
  [!VAR "soad_ctrl_idx_map" = "'|'"!][!//
  [!VAR "soad_la_idx_map" = "'|'"!][!//
  [!VAR "soad_la_dom_map" = "'|'"!][!//
  [!VAR "soad_la_ctrl_map" = "'|'"!][!//
  [!VAR "soad_ctrl_scan" = "num:i(0)"!][!//
  [!VAR "soad_la_scan" = "num:i(0)"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr)"!][!//
    [!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
      [!VAR "la_nm" = "node:name(.)"!][!//
      [!IF "contains($soad_used_localaddr_keys, concat('|', $la_nm, '|'))"!][!//
        [!VAR "soad_la_idx_map" = "concat($soad_la_idx_map, $la_nm, '=', num:i($soad_la_scan), '|')"!][!//
        [!VAR "la_dom" = "'TCPIP_AF_INET'"!][!IF "node:exists(TcpIpDomainType)"!][!VAR "la_dom" = "string(TcpIpDomainType)"!][!ENDIF!][!//
        [!VAR "soad_la_dom_map" = "concat($soad_la_dom_map, $la_nm, '=', $la_dom, '|')"!][!//
        [!IF "node:exists(TcpIpCtrlRef)"!][!//
          [!CALL "SoAd_LastSegment", "p_path" = "string(TcpIpCtrlRef)"!][!//
          [!VAR "c_nm" = "$soad_last_seg"!][!//
          [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_ctrl_idx_map", "p_key" = "$c_nm"!][!//
          [!IF "$soad_map_has = 'false'"!][!//
            [!VAR "soad_ctrl_idx_map" = "concat($soad_ctrl_idx_map, $c_nm, '=', num:i($soad_ctrl_scan), '|')"!][!//
            [!VAR "soad_ctrl_scan" = "num:i($soad_ctrl_scan + 1)"!][!//
          [!ENDIF!][!//
          [!CALL "SoAd_MapGet", "p_map" = "$soad_ctrl_idx_map", "p_key" = "$c_nm"!][!//
          [!VAR "soad_la_ctrl_map" = "concat($soad_la_ctrl_map, $la_nm, '=', $soad_map_val, '|')"!][!//
        [!ENDIF!][!//
        [!VAR "soad_la_scan" = "num:i($soad_la_scan + 1)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!// Build flat ordered PduRouteDest index list by SoCon (for PduRouteDestBySoConInd & SoCon)
  [!VAR "soad_prd_socon_list" = "'|'"!][!//
  [!VAR "soad_prd_scan" = "num:i(0)"!][!//
  [!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*, 'SoAdTxPduId')"!][!//
    [!LOOP "SoAdPduRouteDest/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxSocketConnOrSocketConnBundleRef)"!][!//
      [!VAR "tk" = "$soad_last_seg"!][!//
      [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!][!//
      [!IF "$soad_map_has = 'true'"!][!//
        [!VAR "soad_prd_socon_list" = "concat($soad_prd_socon_list, $tk, '=', num:i($soad_prd_scan), '|')"!][!//
        [!VAR "soad_prd_scan" = "num:i($soad_prd_scan + 1)"!][!//
      [!ELSE!][!//
        [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
          [!IF "node:name(.) = $tk"!][!//
            [!LOOP "SoAdSocketConnection/*"!][!//
              [!VAR "soad_prd_socon_list" = "concat($soad_prd_socon_list, node:name(.), '=', num:i($soad_prd_scan), '|')"!][!//
              [!VAR "soad_prd_scan" = "num:i($soad_prd_scan + 1)"!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDLOOP!][!//
  [!// Build ordered RouteGrp name list & RouteGrpSoCon pairs
  [!VAR "soad_rg_idx_map" = "'|'"!][!//
  [!VAR "soad_rg_scan" = "num:i(0)"!][!//
  [!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdRoutingGroup/*, 'SoAdRoutingGroupId')"!][!//
    [!VAR "soad_rg_idx_map" = "concat($soad_rg_idx_map, node:name(.), '=', num:i($soad_rg_scan), '|')"!][!//
    [!VAR "soad_rg_scan" = "num:i($soad_rg_scan + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDNOCODE!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: SoAd_Lcfg.c
 *            Module: SoAd
 *         Generator: Pure EB Template (If_AsrIfSoAd 23.4.0)
 *********************************************************************************************************************/

#define SOAD_LCFG_SOURCE

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "SoAd.h"
#include "SoAd_Priv.h"
#include "[!"$soad_api_pfx"!].h"
[!LOOP "as:modconf('SoAd')/SoAdBswModules/*"!][!//
  [!VAR "bm_nm" = "node:name(.)"!][!//
  [!IF "$bm_nm = 'PduR'"!][!//
#include "PduR_SoAd.h"
  [!ELSEIF "$bm_nm = 'Xcp'"!][!//
#include "TcpIpXcp_Cbk.h"
  [!ELSE!][!//
#include "[!"$bm_nm"!]_Cbk.h"
  [!ENDIF!][!//
[!ENDLOOP!][!//

# include "SoAd_Lcfg.h"

/**********************************************************************************************************************
 *  LOCAL CONSTANT MACROS
 *********************************************************************************************************************/
#if defined (STATIC)
#else
# define STATIC static
#endif

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!IF "$soad_cnt_DhcpEventCbk > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_DhcpEventCbkType, SOAD_CONST) SoAd_DhcpEventCbk[[!"num:i($soad_cnt_DhcpEventCbk)"!]] = {
[!VAR "dc_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdGeneral/SoAdDhcpEventCallback/*"!][!//
  [!"string(SoAdDhcpEventCbkName)"!][!IF "num:i($dc_i + 1) < $soad_cnt_DhcpEventCbk"!],[!ENDIF!]
  [!VAR "dc_i" = "num:i($dc_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueIdent > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_EventQueueIdentType, SOAD_CONST) SoAd_EventQueueIdent[[!"num:i($soad_cnt_EventQueueIdent)"!]] = {
[!VAR "eqi" = "num:i(0)"!][!//
[!VAR "eq_flag_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
  [!VAR "inst_ref_k" = "'|'"!][!LOOP "SoAdSocketConnectionGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!VAR "inst_ref_k" = "concat($inst_ref_k, $soad_last_seg, '|')"!][!ENDLOOP!][!//
  [!VAR "inst_sc_cnt" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
    [!IF "contains($inst_ref_k, concat('|', node:name(.), '|'))"!][!//
      [!LOOP "SoAdSocketConnection/*"!][!VAR "inst_sc_cnt" = "num:i($inst_sc_cnt + 1)"!][!ENDLOOP!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "fl_s" = "num:i($eq_flag_off)"!][!VAR "fl_e" = "num:i($eq_flag_off + $inst_sc_cnt)"!][!VAR "eq_flag_off" = "num:i($fl_e)"!][!//
  [!VAR "s_ifrg" = "'SOAD_NO_EVENTQUEUEIFTXROUTEGRPCONFIGIDXOFEVENTQUEUEIDENT'"!][!IF "$soad_cnt_EventQueueIfTxRouteGrpConfig > 0"!][!VAR "s_ifrg" = "'0u'"!][!ENDIF!][!//
  [!VAR "s_ifudp" = "'SOAD_NO_EVENTQUEUEIFUDPPDUROUTECONFIGIDXOFEVENTQUEUEIDENT'"!][!IF "$soad_cnt_EventQueueIfUdpPduRouteConfig > 0"!][!VAR "s_ifudp" = "'0u'"!][!ENDIF!][!//
  [!VAR "s_mode" = "'SOAD_NO_EVENTQUEUESOCONMODECHGCONFIGIDXOFEVENTQUEUEIDENT'"!][!IF "$soad_cnt_EventQueueSoConModeChgConfig > 0"!][!VAR "s_mode" = "concat(num:i($eqi), 'u')"!][!ENDIF!][!//
  [!VAR "s_state" = "concat(num:i($eqi), 'u')"!][!//
  [!VAR "s_tprx" = "'SOAD_NO_EVENTQUEUETPRXSOCONCONFIGIDXOFEVENTQUEUEIDENT'"!][!IF "$soad_cnt_EventQueueTpRxSoConConfig > 0"!][!VAR "s_tprx" = "'0u'"!][!ENDIF!][!//
  [!VAR "s_tptx" = "'SOAD_NO_EVENTQUEUETPTXSOCONCONFIGIDXOFEVENTQUEUEIDENT'"!][!IF "$soad_cnt_EventQueueTpTxSoConConfig > 0"!][!VAR "s_tptx" = "'0u'"!][!ENDIF!][!//
  { [!"num:i($fl_e)"!]u, [!"num:i($fl_s)"!]u, [!"$s_ifrg"!], [!"$s_ifudp"!], [!"$s_mode"!], [!"$s_state"!], [!"$s_tprx"!], [!"$s_tptx"!] }[!IF "num:i($eqi + 1) < $soad_cnt_EventQueueIdent"!],[!ENDIF!]
  [!VAR "eqi" = "num:i($eqi + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueIfTxRouteGrpConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_EventQueueIfTxRouteGrpConfigType, SOAD_CONST) SoAd_EventQueueIfTxRouteGrpConfig[1] = {
  { [!"num:i($soad_cnt_EventQueueIfTxRouteGrp)"!]u, 0u, [!"num:i($soad_eq_ifrg_mgmt)"!]u, 0u, [!"num:i($soad_cnt_EventQueueIfTxRouteGrp)"!]u }
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueIfUdpPduRouteConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_EventQueueIfUdpPduRouteConfigType, SOAD_CONST) SoAd_EventQueueIfUdpPduRouteConfig[1] = {
  { [!"num:i($soad_cnt_EventQueueIfUdpPduRoute)"!]u, 0u, [!"num:i($soad_eq_ifudp_mgmt)"!]u, 0u, [!"num:i($soad_cnt_EventQueueIfUdpPduRoute)"!]u }
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueSoConModeChgConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_EventQueueSoConModeChgConfigType, SOAD_CONST) SoAd_EventQueueSoConModeChgConfig[[!"num:i($soad_cnt_EventQueueSoConModeChgConfig)"!]] = {
[!VAR "mc_i" = "num:i(0)"!][!VAR "mc_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
  [!VAR "ir" = "'|'"!][!LOOP "SoAdSocketConnectionGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!VAR "ir" = "concat($ir, $soad_last_seg, '|')"!][!ENDLOOP!][!//
  [!VAR "isc" = "num:i(0)"!][!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!IF "contains($ir, concat('|', node:name(.), '|'))"!][!LOOP "SoAdSocketConnection/*"!][!VAR "isc" = "num:i($isc + 1)"!][!ENDLOOP!][!ENDIF!][!ENDLOOP!][!//
  { [!"num:i($soad_eq_mode_mgmt)"!]u, [!"num:i($mc_off + $isc)"!]u, [!"num:i($mc_off)"!]u, 0u, [!"num:i($isc)"!]u }[!IF "num:i($mc_i + 1) < $soad_cnt_EventQueueSoConModeChgConfig"!],[!ENDIF!]
  [!VAR "mc_off" = "num:i($mc_off + $isc)"!][!VAR "mc_i" = "num:i($mc_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueStateSoConConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_EventQueueStateSoConConfigType, SOAD_CONST) SoAd_EventQueueStateSoConConfig[[!"num:i($soad_cnt_EventQueueStateSoConConfig)"!]] = {
[!VAR "sc_i" = "num:i(0)"!][!VAR "sc_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
  [!VAR "ir" = "'|'"!][!LOOP "SoAdSocketConnectionGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!VAR "ir" = "concat($ir, $soad_last_seg, '|')"!][!ENDLOOP!][!//
  [!VAR "isc" = "num:i(0)"!][!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!IF "contains($ir, concat('|', node:name(.), '|'))"!][!LOOP "SoAdSocketConnection/*"!][!VAR "isc" = "num:i($isc + 1)"!][!ENDLOOP!][!ENDIF!][!ENDLOOP!][!//
  { [!"num:i($soad_eq_state_mgmt)"!]u, [!"num:i($sc_off + $isc)"!]u, [!"num:i($sc_off)"!]u, 0u, [!"num:i($isc)"!]u }[!IF "num:i($sc_i + 1) < $soad_cnt_EventQueueStateSoConConfig"!],[!ENDIF!]
  [!VAR "sc_off" = "num:i($sc_off + $isc)"!][!VAR "sc_i" = "num:i($sc_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueTpRxSoConConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_EventQueueTpRxSoConConfigType, SOAD_CONST) SoAd_EventQueueTpRxSoConConfig[1] = {
  { [!"num:i($soad_eq_tprx_mgmt)"!]u, [!"num:i($soad_cnt_EventQueueTpRxSoCon)"!]u, 0u, 0u, [!"num:i($soad_cnt_EventQueueTpRxSoCon)"!]u }
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueTpTxSoConConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_EventQueueTpTxSoConConfigType, SOAD_CONST) SoAd_EventQueueTpTxSoConConfig[1] = {
  { [!"num:i($soad_eq_tptx_mgmt)"!]u, [!"num:i($soad_cnt_EventQueueTpTxSoCon)"!]u, 0u, 0u, [!"num:i($soad_cnt_EventQueueTpTxSoCon)"!]u }
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_InstanceType, SOAD_CONST) SoAd_Instance[[!"num:i($soad_cnt_Instance)"!]] = {
[!VAR "in_i" = "num:i(0)"!][!VAR "bm_off" = "num:i(0)"!][!VAR "tb_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
  [!VAR "ir" = "'|'"!][!LOOP "SoAdSocketConnectionGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!VAR "ir" = "concat($ir, $soad_last_seg, '|')"!][!ENDLOOP!][!//
  [!VAR "bm_mx" = "num:i(1)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
    [!IF "contains($ir, concat('|', node:name(.), '|'))"!][!//
      [!VAR "gc" = "num:i(0)"!][!LOOP "SoAdSocketConnection/*"!][!VAR "gc" = "num:i($gc + 1)"!][!ENDLOOP!][!//
      [!IF "$gc > $bm_mx"!][!VAR "bm_mx" = "num:i($gc)"!][!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "tb_cnt" = "num:i(0)"!][!LOOP "SoAdIfTriggerTransmitConfig/SoAdIfTriggerTransmitBuffer/*"!][!VAR "tb_cnt" = "num:i($tb_cnt + 1)"!][!ENDLOOP!][!//
  [!VAR "tb_s" = "'SOAD_NO_TRIGGERBUFCONFIGSTARTIDXOFINSTANCE'"!][!VAR "tb_e" = "'SOAD_NO_TRIGGERBUFCONFIGENDIDXOFINSTANCE'"!][!//
  [!IF "$tb_cnt > 0"!][!VAR "tb_s" = "concat(num:i($tb_off), 'u')"!][!VAR "tb_e" = "concat(num:i($tb_off + $tb_cnt), 'u')"!][!VAR "tb_off" = "num:i($tb_off + $tb_cnt)"!][!ENDIF!][!//
  { [!"num:i($bm_off + $bm_mx)"!]u, [!"num:i($bm_off)"!]u, [!"num:i($in_i)"!]u, SOAD_NO_IPFRAGBUFCONFIGENDIDXOFINSTANCE, SOAD_NO_IPFRAGBUFCONFIGSTARTIDXOFINSTANCE, [!"num:i($in_i)"!]u, [!"$tb_e"!], [!"$tb_s"!] }[!IF "num:i($in_i + 1) < $soad_cnt_Instance"!],[!ENDIF!]
  [!VAR "bm_off" = "num:i($bm_off + $bm_mx)"!][!VAR "in_i" = "num:i($in_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_InstanceMapType, SOAD_CONST) SoAd_InstanceMap[[!"num:i($soad_cnt_InstanceMap)"!]] = {
[!VAR "im_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
  { [!"num:i($im_i)"!]u, 0u }[!IF "num:i($im_i + 1) < $soad_cnt_InstanceMap"!],[!ENDIF!]
  [!VAR "im_i" = "num:i($im_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_LocalAddrType, SOAD_CONST) SoAd_LocalAddr[[!"num:i($soad_cnt_LocalAddr)"!]] = {
[!VAR "la_i" = "num:i(0)"!][!VAR "grp_off" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
  [!VAR "la_nm" = "node:name(.)"!][!//
  [!IF "contains($soad_used_localaddr_keys, concat('|', $la_nm, '|'))"!][!//
    [!VAR "g_cnt" = "num:i(0)"!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdSocketLocalAddressRef)"!][!//
      [!IF "$soad_last_seg = $la_nm"!][!VAR "g_cnt" = "num:i($g_cnt + 1)"!][!ENDIF!][!//
    [!ENDLOOP!][!//
    [!CALL "SoAd_MapGet", "p_map" = "$soad_la_ctrl_map", "p_key" = "$la_nm"!][!//
    [!VAR "lc_idx" = "$soad_map_val"!][!//
    [!VAR "l_dom" = "'SOAD_AF_INET'"!][!IF "node:exists(TcpIpDomainType) and string(TcpIpDomainType) = 'TCPIP_AF_INET6'"!][!VAR "l_dom" = "'SOAD_AF_INET6'"!][!ENDIF!][!//
  { [!"num:i($grp_off + $g_cnt)"!]u, [!"num:i($grp_off)"!]u, [!"$lc_idx"!]u, [!"$l_dom"!], TcpIpConf_TcpIpLocalAddr_[!"$la_nm"!] }[!IF "num:i($la_i + 1) < $soad_cnt_LocalAddr"!],[!ENDIF!]
    [!VAR "grp_off" = "num:i($grp_off + $g_cnt)"!][!VAR "la_i" = "num:i($la_i + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_LocalAddrByTcpIpCtrlIndType, SOAD_CONST) SoAd_LocalAddrByTcpIpCtrlInd[[!"num:i($soad_cnt_LocalAddrByTcpIpCtrlInd)"!]] = {
[!VAR "li" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
  [!IF "contains($soad_used_localaddr_keys, concat('|', node:name(.), '|'))"!][!//
  [!"num:i($li)"!]u[!IF "num:i($li + 1) < $soad_cnt_LocalAddrByTcpIpCtrlInd"!],[!ENDIF!]
    [!VAR "li" = "num:i($li + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_LocalAddrIdMapType, SOAD_CONST) SoAd_LocalAddrIdMap[[!"num:i($soad_cnt_LocalAddrIdMap)"!]] = {
[!VAR "lm_i" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
  [!VAR "la_nm" = "node:name(.)"!][!//
  [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_la_idx_map", "p_key" = "$la_nm"!][!//
  [!IF "$soad_map_has = 'true'"!][!//
    [!CALL "SoAd_MapGet", "p_map" = "$soad_la_idx_map", "p_key" = "$la_nm"!][!//
  { FALSE, [!"$soad_map_val"!]u, 0u }[!IF "num:i($lm_i + 1) < $soad_cnt_LocalAddrIdMap"!],[!ENDIF!]
  [!ELSE!][!//
  { FALSE, SOAD_NO_PARTITIONSPECIFICLOCALADDRIDXOFLOCALADDRIDMAP, SOAD_NO_PARTITIONSPECIFICLOCALADDRPARTITIONIDXOFLOCALADDRIDMAP }[!IF "num:i($lm_i + 1) < $soad_cnt_LocalAddrIdMap"!],[!ENDIF!]
  [!ENDIF!][!//
  [!VAR "lm_i" = "num:i($lm_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_NPduUdpTx > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_NPduUdpTxType, SOAD_CONST) SoAd_NPduUdpTx[[!"num:i($soad_cnt_NPduUdpTx)"!]] = {
[!VAR "np_i" = "num:i(0)"!][!VAR "np_b_off" = "num:i(0)"!][!VAR "np_q_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!VAR "g_np_b" = "num:i(64)"!][!VAR "g_np_q" = "num:i(2)"!][!//
  [!LOOP "SoAdSocketProtocol/*"!][!//
    [!IF "node:exists(SoAdSocketnPduUdpTxBufferMin) and num:i(SoAdSocketnPduUdpTxBufferMin) > 0"!][!VAR "g_np_b" = "num:i(SoAdSocketnPduUdpTxBufferMin)"!][!ENDIF!][!//
    [!IF "node:exists(SoAdSocketnPduUdpTxQueueSize) and num:i(SoAdSocketnPduUdpTxQueueSize) > 0"!][!VAR "g_np_q" = "num:i(SoAdSocketnPduUdpTxQueueSize)"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!LOOP "SoAdSocketConnection/*"!][!//
    [!VAR "nk" = "node:name(.)"!][!//
    [!IF "contains($soad_npdu_socon_keys, concat('|', $nk, '|'))"!][!//
      [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$nk"!][!//
  { [!"num:i($np_b_off + $g_np_b)"!]u, [!"num:i($np_b_off)"!]u, [!"num:i($np_q_off + $g_np_q)"!]u, [!"num:i($np_q_off)"!]u, [!"$soad_map_val"!]u }[!IF "num:i($np_i + 1) < $soad_cnt_NPduUdpTx"!],[!ENDIF!]
      [!VAR "np_b_off" = "num:i($np_b_off + $g_np_b)"!][!VAR "np_q_off" = "num:i($np_q_off + $g_np_q)"!][!VAR "np_i" = "num:i($np_i + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_PartitionIdentifiersType, SOAD_CONST) SoAd_PartitionIdentifiers[1] = {
  { SOAD_NO_OS_APPL_MAPPED, 0u }
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_PduRouteType, SOAD_CONST) SoAd_PduRoute[[!"num:i($soad_cnt_PduRoute)"!]] = {
[!VAR "pr_i" = "num:i(0)"!][!VAR "prd_off" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*, 'SoAdTxPduId')"!][!//
  [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxPduRef)"!][!//
  [!VAR "ecuc_pdu" = "$soad_last_seg"!][!//
  [!CALL "SoAd_FindUlForPdu", "p_ecuc_pdu_name" = "$ecuc_pdu", "p_dir" = "'TX'"!][!//
  [!VAR "ul_idx" = "num:i($soad_found_ul_idx)"!][!//
  [!VAR "ul_nm" = "$soad_found_ul_name"!][!//
  [!VAR "ul_api" = "'SOAD_UL_API_IF'"!][!IF "string(SoAdTxUpperLayerType) = 'TP'"!][!VAR "ul_api" = "'SOAD_UL_API_TP'"!][!ENDIF!][!//
  [!VAR "tx_conf_en" = "'FALSE'"!][!//
  [!VAR "trig_tx" = "'FALSE'"!][!//
  [!IF "node:exists(SoAdTxIfTriggerTransmit) and SoAdTxIfTriggerTransmit = 'true'"!][!VAR "trig_tx" = "'TRUE'"!][!ENDIF!][!//
  [!IF "$ul_nm != ''"!][!//
    [!LOOP "as:modconf('SoAd')/SoAdBswModules/*"!][!//
      [!IF "node:name(.) = $ul_nm"!][!//
        [!IF "string(SoAdTxUpperLayerType) = 'TP'"!][!VAR "tx_conf_en" = "'TRUE'"!][!//
        [!ELSEIF "node:exists(SoAdIfTxConfirmation) and SoAdIfTxConfirmation = 'true'"!][!VAR "tx_conf_en" = "'TRUE'"!][!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!VAR "tx_sym" = "'0u'"!][!//
  [!IF "($tx_conf_en = 'TRUE' or $trig_tx = 'TRUE') and $ul_nm != ''"!][!//
    [!CALL "SoAd_FindUlTxSymName", "p_ul_name" = "$ul_nm", "p_ecuc_pdu_name" = "$ecuc_pdu"!][!//
    [!VAR "tx_sym" = "$soad_ul_tx_sym"!][!//
  [!ENDIF!][!//
  [!VAR "trig_mode" = "'SOAD_IF_TRIGGER_TRANSMIT_MODE_NONE'"!][!//
  [!IF "$trig_tx = 'TRUE'"!][!VAR "trig_mode" = "'SOAD_IF_TRIGGER_TRANSMIT_MODE_SINGLE'"!][!ENDIF!][!//
  [!VAR "tx_opt" = "'FALSE'"!][!IF "node:exists(SoAdTxIfOptimized) and SoAdTxIfOptimized = 'true'"!][!VAR "tx_opt" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "if_opt" = "'FALSE'"!][!IF "node:exists(SoAdTxIfOptimisticTransmit) and SoAdTxIfOptimisticTransmit = 'true'"!][!VAR "if_opt" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "all_hdr" = "'TRUE'"!][!VAR "dest_cnt" = "num:i(0)"!][!//
  [!LOOP "SoAdPduRouteDest/*"!][!//
    [!IF "not(node:exists(SoAdTxPduHeaderId))"!][!VAR "all_hdr" = "'FALSE'"!][!ENDIF!][!//
    [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxSocketConnOrSocketConnBundleRef)"!][!//
    [!VAR "tk" = "$soad_last_seg"!][!//
    [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!][!//
    [!IF "$soad_map_has = 'true'"!][!VAR "dest_cnt" = "num:i($dest_cnt + 1)"!][!//
    [!ELSE!][!//
      [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
        [!IF "node:name(.) = $tk"!][!LOOP "SoAdSocketConnection/*"!][!VAR "dest_cnt" = "num:i($dest_cnt + 1)"!][!ENDLOOP!][!ENDIF!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!IF "$dest_cnt = 0"!][!VAR "all_hdr" = "'FALSE'"!][!ENDIF!][!//
  { [!"$tx_sym"!], [!"$all_hdr"!], [!"$if_opt"!], FALSE, [!"$tx_conf_en"!], [!"$tx_opt"!], [!"num:i($prd_off + $dest_cnt)"!]u, [!"num:i($prd_off)"!]u, [!"num:i($ul_idx)"!]u, [!"$trig_mode"!], [!"$ul_api"!] }[!IF "num:i($pr_i + 1) < $soad_cnt_PduRoute"!],[!ENDIF!]
  [!VAR "prd_off" = "num:i($prd_off + $dest_cnt)"!][!VAR "pr_i" = "num:i($pr_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_PduRouteDestType, SOAD_CONST) SoAd_PduRouteDest[[!"num:i($soad_cnt_PduRouteDest)"!]] = {
[!VAR "pd_i" = "num:i(0)"!][!VAR "pr_i" = "num:i(0)"!][!VAR "txrg_off" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*, 'SoAdTxPduId')"!][!//
  [!LOOP "SoAdPduRouteDest/*"!][!//
    [!VAR "hdr_id" = "'0x00u'"!][!IF "node:exists(SoAdTxPduHeaderId)"!][!VAR "hdr_id" = "concat(num:i(SoAdTxPduHeaderId), 'u')"!][!ENDIF!][!//
    [!VAR "tr_to" = "'0u'"!][!//
    [!IF "node:exists(SoAdTxUdpTriggerTimeout) and number(SoAdTxUdpTriggerTimeout) > 0"!][!//
      [!CALL "SoAd_SecToCyclesFloor", "p_sec" = "SoAdTxUdpTriggerTimeout", "p_period_ms" = "$soad_period_ms"!][!VAR "tr_to" = "concat(num:i($soad_cyc), 'u')"!][!//
    [!ENDIF!][!//
    [!VAR "tr_m" = "'SOAD_TX_UDP_TRIGGER_ALWAYS'"!][!IF "node:exists(SoAdTxUdpTriggerMode) and string(SoAdTxUdpTriggerMode) = 'TRIGGER_NEVER'"!][!VAR "tr_m" = "'SOAD_TX_UDP_TRIGGER_NEVER'"!][!ENDIF!][!//
    [!VAR "rg_c" = "num:i(0)"!][!LOOP "SoAdTxRoutingGroupRef/*"!][!VAR "rg_c" = "num:i($rg_c + 1)"!][!ENDLOOP!][!//
    [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxSocketConnOrSocketConnBundleRef)"!][!//
    [!VAR "tk" = "$soad_last_seg"!][!//
    [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!][!//
    [!IF "$soad_map_has = 'true'"!][!//
      [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!][!VAR "sc_ix" = "$soad_map_val"!][!//
      [!VAR "rgs" = "'SOAD_NO_ROUTEGRPSOCONBYPDUROUTEDESTINDSTARTIDXOFPDUROUTEDEST'"!][!VAR "rge" = "'SOAD_NO_ROUTEGRPSOCONBYPDUROUTEDESTINDENDIDXOFPDUROUTEDEST'"!][!//
      [!IF "$rg_c > 0"!][!VAR "rgs" = "concat(num:i($txrg_off), 'u')"!][!VAR "rge" = "concat(num:i($txrg_off + $rg_c), 'u')"!][!VAR "txrg_off" = "num:i($txrg_off + $rg_c)"!][!ENDIF!][!//
  { [!"num:i($pr_i)"!]u, [!"$rge"!], [!"$rgs"!], [!"$sc_ix"!]u, [!"$hdr_id"!], [!"$tr_to"!], [!"$tr_m"!] }[!IF "num:i($pd_i + 1) < $soad_cnt_PduRouteDest"!],[!ENDIF!]
      [!VAR "pd_i" = "num:i($pd_i + 1)"!][!//
    [!ELSE!][!//
      [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
        [!IF "node:name(.) = $tk"!][!//
          [!LOOP "SoAdSocketConnection/*"!][!//
            [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "node:name(.)"!][!VAR "sc_ix" = "$soad_map_val"!][!//
            [!VAR "rgs" = "'SOAD_NO_ROUTEGRPSOCONBYPDUROUTEDESTINDSTARTIDXOFPDUROUTEDEST'"!][!VAR "rge" = "'SOAD_NO_ROUTEGRPSOCONBYPDUROUTEDESTINDENDIDXOFPDUROUTEDEST'"!][!//
            [!IF "$rg_c > 0"!][!VAR "rgs" = "concat(num:i($txrg_off), 'u')"!][!VAR "rge" = "concat(num:i($txrg_off + $rg_c), 'u')"!][!VAR "txrg_off" = "num:i($txrg_off + $rg_c)"!][!ENDIF!][!//
  { [!"num:i($pr_i)"!]u, [!"$rge"!], [!"$rgs"!], [!"$sc_ix"!]u, [!"$hdr_id"!], [!"$tr_to"!], [!"$tr_m"!] }[!IF "num:i($pd_i + 1) < $soad_cnt_PduRouteDest"!],[!ENDIF!]
            [!VAR "pd_i" = "num:i($pd_i + 1)"!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "pr_i" = "num:i($pr_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_PduRouteDestBySoConIndType, SOAD_CONST) SoAd_PduRouteDestBySoConInd[[!"num:i($soad_cnt_PduRouteDestBySoConInd)"!]] = {
[!VAR "bi" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*/SoAdSocketConnection/*"!][!//
  [!VAR "sc_nm" = "node:name(.)"!][!//
  [!LOOP "text:split($soad_prd_socon_list, '|')"!][!//
    [!IF "string(.) != '' and substring-before(., '=') = $sc_nm"!][!//
  [!"substring-after(., '=')"!]u[!IF "num:i($bi + 1) < $soad_cnt_PduRouteDestBySoConInd"!],[!ENDIF!]
      [!VAR "bi" = "num:i($bi + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_PduRouteDestInd > 0"!][!//
#define SOAD_START_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_PduRouteDestIndType, SOAD_CONST) SoAd_PduRouteDestInd[[!"num:i($soad_cnt_PduRouteDestInd)"!]] = {
[!VAR "pri_i" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdRoutingGroup/*, 'SoAdRoutingGroupId')"!][!//
  [!VAR "rg_nm" = "node:name(.)"!][!VAR "pd_scan" = "num:i(0)"!][!//
  [!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*, 'SoAdTxPduId')"!][!//
    [!LOOP "SoAdPduRouteDest/*"!][!//
      [!VAR "rh" = "'false'"!][!LOOP "SoAdTxRoutingGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!IF "$soad_last_seg = $rg_nm"!][!VAR "rh" = "'true'"!][!ENDIF!][!ENDLOOP!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxSocketConnOrSocketConnBundleRef)"!][!VAR "tk" = "$soad_last_seg"!][!//
      [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!][!//
      [!IF "$soad_map_has = 'true'"!][!//
        [!IF "$rh = 'true'"!][!"num:i($pd_scan)"!]u[!IF "num:i($pri_i + 1) < $soad_cnt_PduRouteDestInd"!],[!ENDIF!][!VAR "pri_i" = "num:i($pri_i + 1)"!][!ENDIF!][!//
        [!VAR "pd_scan" = "num:i($pd_scan + 1)"!][!//
      [!ELSE!][!//
        [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
          [!IF "node:name(.) = $tk"!][!//
            [!LOOP "SoAdSocketConnection/*"!][!//
              [!IF "$rh = 'true'"!][!"num:i($pd_scan)"!]u[!IF "num:i($pri_i + 1) < $soad_cnt_PduRouteDestInd"!],[!ENDIF!][!VAR "pri_i" = "num:i($pri_i + 1)"!][!ENDIF!][!//
              [!VAR "pd_scan" = "num:i($pd_scan + 1)"!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RemAddrIpV4 > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RemAddrIpV4Type, SOAD_CONST) SoAd_RemAddrIpV4[[!"num:i($soad_cnt_RemAddrIpV4)"!]] = {
[!VAR "ra_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdSocketLocalAddressRef)"!][!//
  [!CALL "SoAd_MapGet", "p_map" = "$soad_la_dom_map", "p_key" = "$soad_last_seg"!][!//
  [!IF "$soad_map_val != 'TCPIP_AF_INET6'"!][!//
    [!LOOP "SoAdSocketConnection/*"!][!//
      [!IF "node:exists(SoAdSocketRemoteAddress)"!][!//
        [!VAR "ip_s" = "'0.0.0.0'"!][!IF "node:exists(SoAdSocketRemoteAddress/SoAdSocketRemoteIpAddress) and string(SoAdSocketRemoteAddress/SoAdSocketRemoteIpAddress) != ''"!][!VAR "ip_s" = "string(SoAdSocketRemoteAddress/SoAdSocketRemoteIpAddress)"!][!ENDIF!][!//
        [!VAR "pt_v" = "num:i(0)"!][!IF "node:exists(SoAdSocketRemoteAddress/SoAdSocketRemotePort)"!][!VAR "pt_v" = "num:i(SoAdSocketRemoteAddress/SoAdSocketRemotePort)"!][!ENDIF!][!//
        [!CALL "SoAd_EncodeIpv4", "p_ip" = "$ip_s", "p_endian" = "$soad_byte_order"!][!//
        [!CALL "SoAd_EncodePort", "p_port" = "$pt_v", "p_endian" = "$soad_byte_order"!][!//
  { [!"$soad_ipv4_hex"!], [!"$soad_port_hex"!] }[!IF "num:i($ra_i + 1) < $soad_cnt_RemAddrIpV4"!],[!ENDIF!]
        [!VAR "ra_i" = "num:i($ra_i + 1)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RemAddrIpV6 > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RemAddrIpV6Type, SOAD_CONST) SoAd_RemAddrIpV6[[!"num:i($soad_cnt_RemAddrIpV6)"!]] = {
[!VAR "ra6_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdSocketLocalAddressRef)"!][!//
  [!CALL "SoAd_MapGet", "p_map" = "$soad_la_dom_map", "p_key" = "$soad_last_seg"!][!//
  [!IF "$soad_map_val = 'TCPIP_AF_INET6'"!][!//
    [!LOOP "SoAdSocketConnection/*"!][!//
      [!IF "node:exists(SoAdSocketRemoteAddress)"!][!//
        [!VAR "pt_v" = "num:i(0)"!][!IF "node:exists(SoAdSocketRemoteAddress/SoAdSocketRemotePort)"!][!VAR "pt_v" = "num:i(SoAdSocketRemoteAddress/SoAdSocketRemotePort)"!][!ENDIF!][!//
        [!CALL "SoAd_EncodePort", "p_port" = "$pt_v", "p_endian" = "$soad_byte_order"!][!//
  { { { 0xFEu, 0x80u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x01u } }, [!"$soad_port_hex"!] }[!IF "num:i($ra6_i + 1) < $soad_cnt_RemAddrIpV6"!],[!ENDIF!]
        [!VAR "ra6_i" = "num:i($ra6_i + 1)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RouteGrp > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RouteGrpType, SOAD_CONST) SoAd_RouteGrp[[!"num:i($soad_cnt_RouteGrp)"!]] = {
[!VAR "rg_i" = "num:i(0)"!][!VAR "rgs_off" = "num:i(0)"!][!VAR "pd_off" = "num:i(0)"!][!VAR "sr_off" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdRoutingGroup/*, 'SoAdRoutingGroupId')"!][!//
  [!VAR "rg_nm" = "node:name(.)"!][!//
  [!VAR "en_init" = "'FALSE'"!][!IF "node:exists(SoAdRoutingGroupIsEnabledAtInit) and SoAdRoutingGroupIsEnabledAtInit = 'true'"!][!VAR "en_init" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "tx_trig" = "'FALSE'"!][!IF "node:exists(SoAdRoutingGroupTxTriggerable) and SoAdRoutingGroupTxTriggerable = 'true'"!][!VAR "tx_trig" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "c_pd" = "num:i(0)"!][!//
  [!VAR "c_sr" = "num:i(0)"!][!//
  [!VAR "rg_sc_k" = "'|'"!][!VAR "c_sc" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*/SoAdPduRouteDest/*"!][!//
    [!VAR "rh" = "'false'"!][!LOOP "SoAdTxRoutingGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!IF "$soad_last_seg = $rg_nm"!][!VAR "rh" = "'true'"!][!ENDIF!][!ENDLOOP!][!//
    [!IF "$rh = 'true'"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxSocketConnOrSocketConnBundleRef)"!][!VAR "tk" = "$soad_last_seg"!][!//
      [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!][!//
      [!IF "$soad_map_has = 'true'"!][!//
        [!VAR "c_pd" = "num:i($c_pd + 1)"!][!//
        [!IF "not(contains($rg_sc_k, concat('|', $tk, '|')))"!][!VAR "rg_sc_k" = "concat($rg_sc_k, $tk, '|')"!][!VAR "c_sc" = "num:i($c_sc + 1)"!][!ENDIF!][!//
      [!ELSE!][!//
        [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
          [!IF "node:name(.) = $tk"!][!//
            [!LOOP "SoAdSocketConnection/*"!][!//
              [!VAR "c_pd" = "num:i($c_pd + 1)"!][!//
              [!IF "not(contains($rg_sc_k, concat('|', node:name(.), '|')))"!][!VAR "rg_sc_k" = "concat($rg_sc_k, node:name(.), '|')"!][!VAR "c_sc" = "num:i($c_sc + 1)"!][!ENDIF!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*"!][!//
    [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxSocketConnOrSocketConnBundleRef)"!][!VAR "rk" = "$soad_last_seg"!][!//
    [!VAR "rh" = "'false'"!][!LOOP "SoAdSocketRouteDest/*/SoAdRxRoutingGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!IF "$soad_last_seg = $rg_nm"!][!VAR "rh" = "'true'"!][!ENDIF!][!ENDLOOP!][!//
    [!IF "$rh = 'true'"!][!//
      [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$rk"!][!//
      [!IF "$soad_map_has = 'true'"!][!//
        [!VAR "c_sr" = "num:i($c_sr + 1)"!][!//
        [!IF "not(contains($rg_sc_k, concat('|', $rk, '|')))"!][!VAR "rg_sc_k" = "concat($rg_sc_k, $rk, '|')"!][!VAR "c_sc" = "num:i($c_sc + 1)"!][!ENDIF!][!//
      [!ELSE!][!//
        [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
          [!IF "node:name(.) = $rk"!][!//
            [!LOOP "SoAdSocketConnection/*"!][!//
              [!VAR "c_sr" = "num:i($c_sr + 1)"!][!//
              [!IF "not(contains($rg_sc_k, concat('|', node:name(.), '|')))"!][!VAR "rg_sc_k" = "concat($rg_sc_k, node:name(.), '|')"!][!VAR "c_sc" = "num:i($c_sc + 1)"!][!ENDIF!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "ps" = "'SOAD_NO_PDUROUTEDESTINDSTARTIDXOFROUTEGRP'"!][!VAR "pe" = "'SOAD_NO_PDUROUTEDESTINDENDIDXOFROUTEGRP'"!][!IF "$c_pd > 0"!][!VAR "ps" = "concat(num:i($pd_off), 'u')"!][!VAR "pe" = "concat(num:i($pd_off + $c_pd), 'u')"!][!VAR "pd_off" = "num:i($pd_off + $c_pd)"!][!ENDIF!][!//
  [!VAR "ss" = "'SOAD_NO_SOCKETROUTEINDSTARTIDXOFROUTEGRP'"!][!VAR "se" = "'SOAD_NO_SOCKETROUTEINDENDIDXOFROUTEGRP'"!][!IF "$c_sr > 0"!][!VAR "ss" = "concat(num:i($sr_off), 'u')"!][!VAR "se" = "concat(num:i($sr_off + $c_sr), 'u')"!][!VAR "sr_off" = "num:i($sr_off + $c_sr)"!][!ENDIF!][!//
  [!VAR "rs" = "'SOAD_NO_ROUTEGRPSOCONSTARTIDXOFROUTEGRP'"!][!VAR "re" = "'SOAD_NO_ROUTEGRPSOCONENDIDXOFROUTEGRP'"!][!IF "$c_sc > 0"!][!VAR "rs" = "concat(num:i($rgs_off), 'u')"!][!VAR "re" = "concat(num:i($rgs_off + $c_sc), 'u')"!][!VAR "rgs_off" = "num:i($rgs_off + $c_sc)"!][!ENDIF!][!//
  { [!"$en_init"!], FALSE, [!"$tx_trig"!], [!"$pe"!], [!"$ps"!], [!"$re"!], [!"$rs"!], [!"$se"!], [!"$ss"!] }[!IF "num:i($rg_i + 1) < $soad_cnt_RouteGrp"!],[!ENDIF!]
  [!VAR "rg_i" = "num:i($rg_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RouteGrpIdMapType, SOAD_CONST) SoAd_RouteGrpIdMap[[!"num:i($soad_cnt_RouteGrpIdMap)"!]] = {
[!VAR "rgm_i" = "num:i(0)"!][!//
[!FOR "id_v" = "0" TO "$soad_max_rg_id"!][!//
  [!VAR "found_rg" = "num:i(-1)"!][!VAR "scan_rg" = "num:i(0)"!][!//
  [!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdRoutingGroup/*, 'SoAdRoutingGroupId')"!][!//
    [!IF "num:i(SoAdRoutingGroupId) = $id_v"!][!VAR "found_rg" = "num:i($scan_rg)"!][!ENDIF!][!//
    [!VAR "scan_rg" = "num:i($scan_rg + 1)"!][!//
  [!ENDLOOP!][!//
  [!IF "$found_rg >= 0"!]{ FALSE, [!"num:i($found_rg)"!]u, 0u }[!ELSE!]{ TRUE, 0u, 0u }[!ENDIF!][!IF "num:i($rgm_i + 1) < $soad_cnt_RouteGrpIdMap"!],[!ENDIF!]
  [!VAR "rgm_i" = "num:i($rgm_i + 1)"!][!//
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RouteGrpSoCon > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RouteGrpSoConType, SOAD_CONST) SoAd_RouteGrpSoCon[[!"num:i($soad_cnt_RouteGrpSoCon)"!]] = {
[!VAR "rgs_i" = "num:i(0)"!][!VAR "rg_ix" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdRoutingGroup/*, 'SoAdRoutingGroupId')"!][!//
  [!VAR "rg_nm" = "node:name(.)"!][!VAR "rg_sc_k" = "'|'"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*/SoAdPduRouteDest/*"!][!//
    [!VAR "rh" = "'false'"!][!LOOP "SoAdTxRoutingGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!IF "$soad_last_seg = $rg_nm"!][!VAR "rh" = "'true'"!][!ENDIF!][!ENDLOOP!][!//
    [!IF "$rh = 'true'"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxSocketConnOrSocketConnBundleRef)"!][!VAR "tk" = "$soad_last_seg"!][!//
      [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!][!//
      [!IF "$soad_map_has = 'true'"!][!//
        [!IF "not(contains($rg_sc_k, concat('|', $tk, '|')))"!][!VAR "rg_sc_k" = "concat($rg_sc_k, $tk, '|')"!][!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!]{ [!"num:i($rg_ix)"!]u, [!"$soad_map_val"!]u }[!IF "num:i($rgs_i + 1) < $soad_cnt_RouteGrpSoCon"!],[!ENDIF!][!VAR "rgs_i" = "num:i($rgs_i + 1)"!][!ENDIF!][!//
      [!ELSE!][!//
        [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
          [!IF "node:name(.) = $tk"!][!//
            [!LOOP "SoAdSocketConnection/*"!][!//
              [!IF "not(contains($rg_sc_k, concat('|', node:name(.), '|')))"!][!VAR "rg_sc_k" = "concat($rg_sc_k, node:name(.), '|')"!][!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "node:name(.)"!]{ [!"num:i($rg_ix)"!]u, [!"$soad_map_val"!]u }[!IF "num:i($rgs_i + 1) < $soad_cnt_RouteGrpSoCon"!],[!ENDIF!][!VAR "rgs_i" = "num:i($rgs_i + 1)"!][!ENDIF!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*"!][!//
    [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxSocketConnOrSocketConnBundleRef)"!][!VAR "rk" = "$soad_last_seg"!][!//
    [!VAR "rh" = "'false'"!][!LOOP "SoAdSocketRouteDest/*/SoAdRxRoutingGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!IF "$soad_last_seg = $rg_nm"!][!VAR "rh" = "'true'"!][!ENDIF!][!ENDLOOP!][!//
    [!IF "$rh = 'true'"!][!//
      [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$rk"!][!//
      [!IF "$soad_map_has = 'true'"!][!//
        [!IF "not(contains($rg_sc_k, concat('|', $rk, '|')))"!][!VAR "rg_sc_k" = "concat($rg_sc_k, $rk, '|')"!][!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$rk"!]{ [!"num:i($rg_ix)"!]u, [!"$soad_map_val"!]u }[!IF "num:i($rgs_i + 1) < $soad_cnt_RouteGrpSoCon"!],[!ENDIF!][!VAR "rgs_i" = "num:i($rgs_i + 1)"!][!ENDIF!][!//
      [!ELSE!][!//
        [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
          [!IF "node:name(.) = $rk"!][!//
            [!LOOP "SoAdSocketConnection/*"!][!//
              [!IF "not(contains($rg_sc_k, concat('|', node:name(.), '|')))"!][!VAR "rg_sc_k" = "concat($rg_sc_k, node:name(.), '|')"!][!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "node:name(.)"!]{ [!"num:i($rg_ix)"!]u, [!"$soad_map_val"!]u }[!IF "num:i($rgs_i + 1) < $soad_cnt_RouteGrpSoCon"!],[!ENDIF!][!VAR "rgs_i" = "num:i($rgs_i + 1)"!][!ENDIF!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "rg_ix" = "num:i($rg_ix + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RouteGrpSoConByPduRouteDestInd > 0"!][!//
#define SOAD_START_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RouteGrpSoConByPduRouteDestIndType, SOAD_CONST) SoAd_RouteGrpSoConByPduRouteDestInd[[!"num:i($soad_cnt_RouteGrpSoConByPduRouteDestInd)"!]] = {
[!FOR "k" = "0" TO "$soad_cnt_RouteGrpSoConByPduRouteDestInd - 1"!][!//
  0u[!IF "num:i($k + 1) < $soad_cnt_RouteGrpSoConByPduRouteDestInd"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RouteGrpSoConBySocketRouteDestInd > 0"!][!//
#define SOAD_START_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RouteGrpSoConBySocketRouteDestIndType, SOAD_CONST) SoAd_RouteGrpSoConBySocketRouteDestInd[[!"num:i($soad_cnt_RouteGrpSoConBySocketRouteDestInd)"!]] = {
[!FOR "k" = "0" TO "$soad_cnt_RouteGrpSoConBySocketRouteDestInd - 1"!][!//
  0u[!IF "num:i($k + 1) < $soad_cnt_RouteGrpSoConBySocketRouteDestInd"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RxBufferConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RxBufferConfigType, SOAD_CONST) SoAd_RxBufferConfig[[!"num:i($soad_cnt_RxBufferConfig)"!]] = {
[!VAR "rb_i" = "num:i(0)"!][!VAR "if_off" = "num:i(0)"!][!VAR "tp_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!VAR "g_tprx" = "num:i(512)"!][!IF "node:exists(SoAdSocketTpRxBufferMin)"!][!VAR "g_tprx" = "num:i(SoAdSocketTpRxBufferMin)"!][!ENDIF!][!//
  [!VAR "g_hdr_sz" = "num:i(0)"!][!IF "node:exists(SoAdPduHeaderEnable) and SoAdPduHeaderEnable = 'true'"!][!VAR "g_hdr_sz" = "num:i(8)"!][!ENDIF!][!//
  [!LOOP "SoAdSocketConnection/*"!][!//
    [!VAR "rb_k" = "node:name(.)"!][!//
    [!IF "contains($soad_rxbuf_socon_keys, concat('|', $rb_k, '|'))"!][!//
      [!VAR "is_s" = "'SOAD_NO_IFRXBUFFERSTARTIDXOFRXBUFFERCONFIG'"!][!VAR "is_e" = "'SOAD_NO_IFRXBUFFERENDIDXOFRXBUFFERCONFIG'"!][!//
      [!VAR "ts_s" = "'SOAD_NO_TPRXBUFFERSTARTIDXOFRXBUFFERCONFIG'"!][!VAR "ts_e" = "'SOAD_NO_TPRXBUFFERENDIDXOFRXBUFFERCONFIG'"!][!//
      [!IF "contains($soad_tp_rx_socon_keys, concat('|', $rb_k, '|'))"!][!//
        [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_is_tcp_map", "p_key" = "$rb_k"!][!//
        [!VAR "ts_len" = "$g_tprx"!][!IF "$soad_map_val = 'true'"!][!VAR "ts_len" = "$g_hdr_sz"!][!ENDIF!][!//
        [!IF "$ts_len > 0"!][!VAR "ts_s" = "concat(num:i($tp_off), 'u')"!][!VAR "ts_e" = "concat(num:i($tp_off + $ts_len), 'u')"!][!VAR "tp_off" = "num:i($tp_off + $ts_len)"!][!ENDIF!][!//
      [!ELSE!][!//
        [!VAR "if_len" = "num:i(64 + $g_hdr_sz)"!][!//
        [!VAR "is_s" = "concat(num:i($if_off), 'u')"!][!VAR "is_e" = "concat(num:i($if_off + $if_len), 'u')"!][!VAR "if_off" = "num:i($if_off + $if_len)"!][!//
      [!ENDIF!][!//
  { [!"$is_e"!], [!"$is_s"!], SOAD_NO_METADATARXBUFFERENDIDXOFRXBUFFERCONFIG, SOAD_NO_METADATARXBUFFERSTARTIDXOFRXBUFFERCONFIG, [!"$ts_e"!], [!"$ts_s"!] }[!IF "num:i($rb_i + 1) < $soad_cnt_RxBufferConfig"!],[!ENDIF!]
      [!VAR "rb_i" = "num:i($rb_i + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_RxPduIdIdMapType, SOAD_CONST) SoAd_RxPduIdIdMap[[!"num:i($soad_cnt_RxPduIdIdMap)"!]] = {
[!VAR "rxm_i" = "num:i(0)"!][!//
[!FOR "id_v" = "0" TO "$soad_max_rx_pdu_id"!][!//
  [!VAR "found_rd" = "num:i(-1)"!][!VAR "scan_rd" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*/SoAdSocketRouteDest/*"!][!//
    [!IF "num:i(SoAdRxPduId) = $id_v"!][!VAR "found_rd" = "num:i($scan_rd)"!][!ENDIF!][!//
    [!VAR "scan_rd" = "num:i($scan_rd + 1)"!][!//
  [!ENDLOOP!][!//
  [!IF "$found_rd >= 0"!]{ FALSE, [!"num:i($found_rd)"!]u, 0u }[!ELSE!]{ TRUE, 0u, 0u }[!ENDIF!][!IF "num:i($rxm_i + 1) < $soad_cnt_RxPduIdIdMap"!],[!ENDIF!]
  [!VAR "rxm_i" = "num:i($rxm_i + 1)"!][!//
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_ShutdownFinishedCbk > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_ShutdownFinishedCbkType, SOAD_CONST) SoAd_ShutdownFinishedCbk[[!"num:i($soad_cnt_ShutdownFinishedCbk)"!]] = {
[!VAR "sf_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdGeneral/SoAdShutdownFinishedCallback/*"!][!//
  [!"string(SoAdShutdownFinishedCbkName)"!][!IF "num:i($sf_i + 1) < $soad_cnt_ShutdownFinishedCbk"!],[!ENDIF!]
  [!VAR "sf_i" = "num:i($sf_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SoConType, SOAD_CONST) SoAd_SoCon[[!"num:i($soad_cnt_SoCon)"!]] = {
[!VAR "sc_i" = "num:i(0)"!][!VAR "grp_i" = "num:i(0)"!][!VAR "sock_off" = "num:i(0)"!][!//
[!VAR "ra4_off" = "num:i(0)"!][!VAR "ra6_off" = "num:i(0)"!][!VAR "rcv_off" = "num:i(0)"!][!//
[!VAR "mcq_off" = "num:i(0)"!][!VAR "prd_off2" = "num:i(0)"!][!VAR "sr_off2" = "num:i(0)"!][!//
[!VAR "rxm_off" = "num:i(0)"!][!VAR "txm_off" = "num:i(0)"!][!VAR "tq_off" = "num:i(0)"!][!//
[!VAR "rb_off2" = "num:i(0)"!][!VAR "rbsm_off" = "num:i(0)"!][!VAR "rbss_off" = "num:i(0)"!][!//
[!VAR "np_off2" = "num:i(0)"!][!VAR "tptxb_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdSocketLocalAddressRef)"!][!//
  [!CALL "SoAd_MapGet", "p_map" = "$soad_la_dom_map", "p_key" = "$soad_last_seg"!][!//
  [!VAR "g_dom" = "$soad_map_val"!][!//
  [!VAR "g_tcp" = "'false'"!][!VAR "g_init" = "'false'"!][!//
  [!LOOP "SoAdSocketProtocol/*"!][!//
    [!IF "node:exists(SoAdSocketTcpInitiate)"!][!VAR "g_tcp" = "'true'"!][!IF "SoAdSocketTcpInitiate = 'true'"!][!VAR "g_init" = "'true'"!][!ENDIF!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!IF "$g_tcp = 'false'"!][!//
    [!VAR "g_sock_idx" = "num:i($sock_off)"!][!VAR "sock_off" = "num:i($sock_off + 1)"!][!//
  [!ELSE!][!//
    [!IF "$g_init = 'false'"!][!VAR "sock_off" = "num:i($sock_off + 1)"!][!ENDIF!][!//
  [!ENDIF!][!//
  [!LOOP "SoAdSocketConnection/*"!][!//
    [!VAR "sc_nm" = "node:name(.)"!][!//
    [!VAR "sc_id" = "num:i(SoAdSocketId)"!][!//
    [!IF "$g_tcp = 'false'"!][!VAR "my_sock" = "num:i($g_sock_idx)"!][!ELSE!][!VAR "my_sock" = "num:i($sock_off)"!][!VAR "sock_off" = "num:i($sock_off + 1)"!][!ENDIF!][!//
    [!VAR "s_mcq_s" = "'SOAD_NO_MODECHGQUEUESTARTIDXOFSOCON'"!][!VAR "s_mcq_e" = "'SOAD_NO_MODECHGQUEUEENDIDXOFSOCON'"!][!//
    [!IF "$soad_mode_chg_q_sz > 0"!][!VAR "s_mcq_s" = "concat(num:i($mcq_off), 'u')"!][!VAR "s_mcq_e" = "concat(num:i($mcq_off + $soad_mode_chg_q_sz), 'u')"!][!VAR "mcq_off" = "num:i($mcq_off + $soad_mode_chg_q_sz)"!][!ENDIF!][!//
    [!VAR "s_ra4" = "'SOAD_NO_REMADDRIPV4IDXOFSOCON'"!][!VAR "s_ra6" = "'SOAD_NO_REMADDRIPV6IDXOFSOCON'"!][!//
    [!VAR "ra_state" = "'SOAD_SOCON_IP_NOT_PORT_NOT'"!][!//
    [!IF "node:exists(SoAdSocketRemoteAddress)"!][!//
      [!IF "$g_dom = 'TCPIP_AF_INET6'"!][!VAR "s_ra6" = "concat(num:i($ra6_off), 'u')"!][!VAR "ra6_off" = "num:i($ra6_off + 1)"!][!ELSE!][!VAR "s_ra4" = "concat(num:i($ra4_off), 'u')"!][!VAR "ra4_off" = "num:i($ra4_off + 1)"!][!ENDIF!][!//
      [!VAR "ip_part" = "'IP_SET'"!][!IF "not(node:exists(SoAdSocketRemoteAddress/SoAdSocketRemoteIpAddress)) or string(SoAdSocketRemoteAddress/SoAdSocketRemoteIpAddress) = ''"!][!VAR "ip_part" = "'IP_ANY'"!][!ENDIF!][!//
      [!IF "node:exists(SoAdSocketRemoteAddress/SoAdSocketRemoteIpAddressNotSet) and SoAdSocketRemoteAddress/SoAdSocketRemoteIpAddressNotSet = 'true'"!][!VAR "ip_part" = "'IP_NOT'"!][!ENDIF!][!//
      [!VAR "pt_part" = "'PORT_SET'"!][!IF "not(node:exists(SoAdSocketRemoteAddress/SoAdSocketRemotePort)) or num:i(SoAdSocketRemoteAddress/SoAdSocketRemotePort) = 0"!][!VAR "pt_part" = "'PORT_ANY'"!][!ENDIF!][!//
      [!IF "node:exists(SoAdSocketRemoteAddress/SoAdSocketRemotePortNotSet) and SoAdSocketRemoteAddress/SoAdSocketRemotePortNotSet = 'true'"!][!VAR "pt_part" = "'PORT_NOT'"!][!ENDIF!][!//
      [!VAR "ra_state" = "concat('SOAD_SOCON_', $ip_part, '_', $pt_part)"!][!//
    [!ENDIF!][!//
    [!VAR "s_rcv" = "'SOAD_NO_REMADDRRCVIDXOFSOCON'"!][!//
    [!IF "node:exists(SoAdSocketGetReceivedRemoteAddressEnabled) and SoAdSocketGetReceivedRemoteAddressEnabled = 'true'"!][!VAR "s_rcv" = "concat(num:i($rcv_off), 'u')"!][!VAR "rcv_off" = "num:i($rcv_off + 1)"!][!ENDIF!][!//
    [!// Count PduRouteDest targeting this SoCon
    [!VAR "my_prd_c" = "num:i(0)"!][!//
    [!LOOP "text:split($soad_prd_socon_list, '|')"!][!//
      [!IF "string(.) != '' and substring-before(., '=') = $sc_nm"!][!VAR "my_prd_c" = "num:i($my_prd_c + 1)"!][!ENDIF!][!//
    [!ENDLOOP!][!//
    [!VAR "s_prd_s" = "'SOAD_NO_PDUROUTEDESTBYSOCONINDSTARTIDXOFSOCON'"!][!VAR "s_prd_e" = "'SOAD_NO_PDUROUTEDESTBYSOCONINDENDIDXOFSOCON'"!][!//
    [!IF "$my_prd_c > 0"!][!VAR "s_prd_s" = "concat(num:i($prd_off2), 'u')"!][!VAR "s_prd_e" = "concat(num:i($prd_off2 + $my_prd_c), 'u')"!][!VAR "prd_off2" = "num:i($prd_off2 + $my_prd_c)"!][!ENDIF!][!//
    [!VAR "s_txm" = "'SOAD_NO_TXMGTIDXOFSOCON'"!][!IF "contains($soad_txmgt_socon_keys, concat('|', $sc_nm, '|'))"!][!VAR "s_txm" = "concat(num:i($txm_off), 'u')"!][!VAR "txm_off" = "num:i($txm_off + 1)"!][!ENDIF!][!//
    [!VAR "s_rxm" = "'SOAD_NO_RXMGTIDXOFSOCON'"!][!IF "contains($soad_rxmgt_socon_keys, concat('|', $sc_nm, '|'))"!][!VAR "s_rxm" = "concat(num:i($rxm_off), 'u')"!][!VAR "rxm_off" = "num:i($rxm_off + 1)"!][!ENDIF!][!//
    [!VAR "s_tq" = "'SOAD_NO_TCPTXQUEUEIDXOFSOCON'"!][!IF "$g_tcp = 'true'"!][!VAR "s_tq" = "concat(num:i($tq_off), 'u')"!][!VAR "tq_off" = "num:i($tq_off + 1)"!][!ENDIF!][!//
    [!VAR "s_np" = "'SOAD_NO_NPDUUDPTXIDXOFSOCON'"!][!IF "contains($soad_npdu_socon_keys, concat('|', $sc_nm, '|'))"!][!VAR "s_np" = "concat(num:i($np_off2), 'u')"!][!VAR "np_off2" = "num:i($np_off2 + 1)"!][!ENDIF!][!//
    [!VAR "s_tptxb" = "'SOAD_NO_TPTXBUFFERCONFIGIDXOFSOCON'"!][!IF "contains($soad_tp_txbuf_socon_keys, concat('|', $sc_nm, '|'))"!][!VAR "s_tptxb" = "concat(num:i($tptxb_off), 'u')"!][!VAR "tptxb_off" = "num:i($tptxb_off + 1)"!][!ENDIF!][!//
    [!VAR "s_rb" = "'SOAD_NO_RXBUFFERCONFIGIDXOFSOCON'"!][!IF "contains($soad_rxbuf_socon_keys, concat('|', $sc_nm, '|'))"!][!VAR "s_rb" = "concat(num:i($rb_off2), 'u')"!][!VAR "rb_off2" = "num:i($rb_off2 + 1)"!][!ENDIF!][!//
    [!VAR "s_rbsm" = "'SOAD_NO_RXBUFSTRUCTMGTIDXOFSOCON'"!][!VAR "s_rbss" = "'SOAD_NO_RXBUFSTRUCTSEGSTARTIDXOFSOCON'"!][!VAR "s_rbse" = "'SOAD_NO_RXBUFSTRUCTSEGENDIDXOFSOCON'"!][!//
    [!IF "contains($soad_tcp_rx_socon_keys, concat('|', $sc_nm, '|'))"!][!//
      [!VAR "s_rbsm" = "concat(num:i($rbsm_off), 'u')"!][!VAR "rbsm_off" = "num:i($rbsm_off + 1)"!][!//
      [!VAR "s_rbss" = "concat(num:i($rbss_off), 'u')"!][!VAR "s_rbse" = "concat(num:i($rbss_off + $soad_rx_tcp_seg_max), 'u')"!][!VAR "rbss_off" = "num:i($rbss_off + $soad_rx_tcp_seg_max)"!][!//
    [!ENDIF!][!//
    [!VAR "my_sr_c" = "num:i(0)"!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxSocketConnOrSocketConnBundleRef)"!][!//
      [!VAR "rk" = "$soad_last_seg"!][!//
      [!IF "$rk = $sc_nm or $rk = node:name(../../../../..)"!][!VAR "my_sr_c" = "num:i($my_sr_c + 1)"!][!ENDIF!][!//
    [!ENDLOOP!][!//
    [!// Accurate SocketRoute count check using parent group name
    [!VAR "par_grp_nm" = "node:name(../..)"!][!//
    [!VAR "my_sr_c" = "num:i(0)"!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxSocketConnOrSocketConnBundleRef)"!][!//
      [!IF "$soad_last_seg = $sc_nm or $soad_last_seg = $par_grp_nm"!][!VAR "my_sr_c" = "num:i($my_sr_c + 1)"!][!ENDIF!][!//
    [!ENDLOOP!][!//
    [!VAR "s_sr_s" = "'SOAD_NO_SOCKETROUTESTARTIDXOFSOCON'"!][!VAR "s_sr_e" = "'SOAD_NO_SOCKETROUTEENDIDXOFSOCON'"!][!//
    [!IF "$my_sr_c > 0"!][!VAR "s_sr_s" = "concat(num:i($sr_off2), 'u')"!][!VAR "s_sr_e" = "concat(num:i($sr_off2 + $my_sr_c), 'u')"!][!VAR "sr_off2" = "num:i($sr_off2 + $my_sr_c)"!][!ENDIF!][!//
  { SOAD_NO_IPFRAGMGTIDXOFSOCON, SOAD_NO_LOCALIPADDRASSIGNMENTCHGCBKINDENDIDXOFSOCON, SOAD_NO_LOCALIPADDRASSIGNMENTCHGCBKINDSTARTIDXOFSOCON, [!"$s_mcq_e"!], [!"$s_mcq_s"!], [!"$s_np"!], [!"$s_prd_e"!], [!"$s_prd_s"!], [!"$s_ra4"!], [!"$s_ra6"!], [!"$s_rcv"!], [!"$s_rbsm"!], [!"$s_rbse"!], [!"$s_rbss"!], [!"$s_rb"!], [!"$s_rxm"!], [!"num:i($grp_i)"!]u, [!"num:i($sc_id)"!]u, SOAD_NO_SOCONMODECHGCBKINDENDIDXOFSOCON, SOAD_NO_SOCONMODECHGCBKINDSTARTIDXOFSOCON, [!"num:i($my_sock)"!]u, [!"$s_sr_e"!], [!"$s_sr_s"!], [!"$s_tq"!], [!"$s_tptxb"!], [!"$s_txm"!], [!"$ra_state"!] }[!IF "num:i($sc_i + 1) < $soad_cnt_SoCon"!],[!ENDIF!]
    [!VAR "sc_i" = "num:i($sc_i + 1)"!][!//
  [!ENDLOOP!][!//
  [!VAR "grp_i" = "num:i($grp_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SoConGrpType, SOAD_CONST) SoAd_SoConGrp[[!"num:i($soad_cnt_SoConGrp)"!]] = {
[!VAR "gi" = "num:i(0)"!][!VAR "sco" = "num:i(0)"!][!VAR "scko" = "num:i(0)"!][!VAR "tcpo" = "num:i(0)"!][!VAR "udpo" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!VAR "g_nm" = "node:name(.)"!][!//
  [!VAR "bm_ph" = "'FALSE'"!][!IF "node:exists(SoAdBestMatchWithPduHeaderEnabled) and SoAdBestMatchWithPduHeaderEnabled = 'true'"!][!VAR "bm_ph" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "bm_sr" = "'FALSE'"!][!IF "node:exists(SoAdBestMatchWithSockRouteEnabled) and SoAdBestMatchWithSockRouteEnabled = 'true'"!][!VAR "bm_sr" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "maf" = "'FALSE'"!][!IF "node:exists(SoAdSocketMsgAcceptanceFilterEnabled) and SoAdSocketMsgAcceptanceFilterEnabled = 'true'"!][!VAR "maf" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "phdr" = "'FALSE'"!][!IF "node:exists(SoAdPduHeaderEnable) and SoAdPduHeaderEnable = 'true'"!][!VAR "phdr" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "auto_s" = "'FALSE'"!][!IF "node:exists(SoAdSocketAutomaticSoConSetup) and SoAdSocketAutomaticSoConSetup = 'true'"!][!VAR "auto_s" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "auto_k" = "'FALSE'"!][!IF "node:exists(SoAdSocketAutomaticSoConSetupKeepOnline) and SoAdSocketAutomaticSoConSetupKeepOnline = 'true'"!][!VAR "auto_k" = "'TRUE'"!][!ENDIF!][!//
  [!VAR "fprio" = "'SOAD_NO_FRAMEPRIORITYOFSOCONGRP'"!][!IF "node:exists(SoAdSocketFramePriority)"!][!VAR "fprio" = "concat(num:i(SoAdSocketFramePriority), 'u')"!][!ENDIF!][!//
  [!VAR "lport" = "num:i(0)"!][!IF "node:exists(SoAdSocketLocalPort)"!][!VAR "lport" = "num:i(SoAdSocketLocalPort)"!][!ENDIF!][!//
  [!CALL "SoAd_EncodePort", "p_port" = "$lport", "p_endian" = "$soad_byte_order"!][!//
  [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdSocketLocalAddressRef)"!][!CALL "SoAd_MapGet", "p_map" = "$soad_la_idx_map", "p_key" = "$soad_last_seg"!][!VAR "la_ix" = "$soad_map_val"!][!//
  [!VAR "my_in" = "num:i(0)"!][!VAR "in_s" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
    [!LOOP "SoAdSocketConnectionGroupRef/*"!][!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!IF "$soad_last_seg = $g_nm"!][!VAR "my_in" = "num:i($in_s)"!][!ENDIF!][!ENDLOOP!][!//
    [!VAR "in_s" = "num:i($in_s + 1)"!][!//
  [!ENDLOOP!][!//
  [!VAR "g_sc_c" = "num:i(0)"!][!LOOP "SoAdSocketConnection/*"!][!VAR "g_sc_c" = "num:i($g_sc_c + 1)"!][!ENDLOOP!][!//
  [!VAR "g_tcp" = "'false'"!][!VAR "g_init" = "'false'"!][!//
  [!LOOP "SoAdSocketProtocol/*"!][!IF "node:exists(SoAdSocketTcpInitiate)"!][!VAR "g_tcp" = "'true'"!][!IF "SoAdSocketTcpInitiate = 'true'"!][!VAR "g_init" = "'true'"!][!ENDIF!][!ENDIF!][!ENDLOOP!][!//
  [!VAR "s_sck" = "'SOAD_NO_SOCKETIDXOFSOCONGRP'"!][!VAR "s_tcp" = "'SOAD_NO_SOCKETTCPIDXOFSOCONGRP'"!][!VAR "s_udp" = "'SOAD_NO_SOCKETUDPIDXOFSOCONGRP'"!][!//
  [!IF "$g_tcp = 'true'"!][!//
    [!VAR "s_tcp" = "concat(num:i($tcpo), 'u')"!][!VAR "tcpo" = "num:i($tcpo + 1)"!][!//
    [!IF "$g_init = 'false'"!][!VAR "s_sck" = "concat(num:i($scko), 'u')"!][!VAR "scko" = "num:i($scko + 1)"!][!ENDIF!][!//
    [!VAR "scko" = "num:i($scko + $g_sc_c)"!][!//
  [!ELSE!][!//
    [!VAR "s_udp" = "concat(num:i($udpo), 'u')"!][!VAR "udpo" = "num:i($udpo + 1)"!][!//
    [!VAR "s_sck" = "concat(num:i($scko), 'u')"!][!VAR "scko" = "num:i($scko + 1)"!][!//
  [!ENDIF!][!//
  { [!"$bm_ph"!], [!"$bm_sr"!], [!"$maf"!], [!"$phdr"!], [!"$auto_s"!], [!"$auto_k"!], [!"$fprio"!], [!"num:i($my_in)"!]u, [!"$la_ix"!]u, [!"num:i($sco + $g_sc_c)"!]u, [!"num:i($sco)"!]u, [!"$s_sck"!], [!"$s_tcp"!], [!"$s_udp"!], [!"translate($soad_port_hex, 'u', 'U')"!], SOAD_SOME_IP_MEAS_NONE }[!IF "num:i($gi + 1) < $soad_cnt_SoConGrp"!],[!ENDIF!]
  [!VAR "sco" = "num:i($sco + $g_sc_c)"!][!VAR "gi" = "num:i($gi + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SoConMapType, SOAD_CONST) SoAd_SoConMap[[!"num:i($soad_cnt_SoConMap)"!]] = {
[!VAR "sm_i" = "num:i(0)"!][!//
[!FOR "id_v" = "0" TO "$soad_max_socon_id"!][!//
  [!VAR "found_sc" = "num:i(-1)"!][!VAR "scan_sc" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*/SoAdSocketConnection/*"!][!//
    [!IF "num:i(SoAdSocketId) = $id_v"!][!VAR "found_sc" = "num:i($scan_sc)"!][!ENDIF!][!//
    [!VAR "scan_sc" = "num:i($scan_sc + 1)"!][!//
  [!ENDLOOP!][!//
  [!IF "$found_sc >= 0"!]{ FALSE, [!"num:i($found_sc)"!]u, 0u }[!ELSE!]{ TRUE, 0u, 0u }[!ENDIF!][!IF "num:i($sm_i + 1) < $soad_cnt_SoConMap"!],[!ENDIF!]
  [!VAR "sm_i" = "num:i($sm_i + 1)"!][!//
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_SoConModeChgCbk > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SoConModeChgCbkType, SOAD_CONST) SoAd_SoConModeChgCbk[[!"num:i($soad_cnt_SoConModeChgCbk)"!]] = {
[!VAR "mc_cbk_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdBswModules/*"!][!//
  [!IF "node:exists(SoAdSoConModeChg) and SoAdSoConModeChg = 'true'"!][!//
  [!"node:name(.)"!]_SoConModeChg[!IF "num:i($mc_cbk_i + 1) < $soad_cnt_SoConModeChgCbk"!],[!ENDIF!]
    [!VAR "mc_cbk_i" = "num:i($mc_cbk_i + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('SoAd')/SoAdGeneral/SoAdAdditionalSoConModeChgCallback/*"!][!//
  [!"string(SoAdAdditionalSoConModeChgCbkName)"!][!IF "num:i($mc_cbk_i + 1) < $soad_cnt_SoConModeChgCbk"!],[!ENDIF!]
  [!VAR "mc_cbk_i" = "num:i($mc_cbk_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_LocalIpAddrAssignmentChgCbk > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_LocalIpAddrAssignmentChgCbkType, SOAD_CONST) SoAd_LocalIpAddrAssignmentChgCbk[[!"num:i($soad_cnt_LocalIpAddrAssignmentChgCbk)"!]] = {
[!VAR "ip_cbk_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdBswModules/*"!][!//
  [!IF "node:exists(SoAdLocalIpAddrAssigmentChg) and SoAdLocalIpAddrAssigmentChg = 'true'"!][!//
  [!"node:name(.)"!]_LocalIpAddrAssignmentChg[!IF "num:i($ip_cbk_i + 1) < $soad_cnt_LocalIpAddrAssignmentChgCbk"!],[!ENDIF!]
    [!VAR "ip_cbk_i" = "num:i($ip_cbk_i + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('SoAd')/SoAdGeneral/SoAdAdditionalLocalIpAddrAssignmentChgCallback/*"!][!//
  [!"string(SoAdAdditionalLocalIpAddrAssignmentChgCbkName)"!][!IF "num:i($ip_cbk_i + 1) < $soad_cnt_LocalIpAddrAssignmentChgCbk"!],[!ENDIF!]
  [!VAR "ip_cbk_i" = "num:i($ip_cbk_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SocketType, SOAD_CONST) SoAd_Socket[[!"num:i($soad_cnt_Socket)"!]] = {
[!VAR "sk_i" = "num:i(0)"!][!VAR "sco2" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!VAR "g_sc_c" = "num:i(0)"!][!LOOP "SoAdSocketConnection/*"!][!VAR "g_sc_c" = "num:i($g_sc_c + 1)"!][!ENDLOOP!][!//
  [!VAR "g_tcp" = "'false'"!][!VAR "g_init" = "'false'"!][!//
  [!LOOP "SoAdSocketProtocol/*"!][!IF "node:exists(SoAdSocketTcpInitiate)"!][!VAR "g_tcp" = "'true'"!][!IF "SoAdSocketTcpInitiate = 'true'"!][!VAR "g_init" = "'true'"!][!ENDIF!][!ENDIF!][!ENDLOOP!][!//
  [!IF "$g_tcp = 'false'"!][!//
  { [!"num:i($sco2 + $g_sc_c)"!]u, [!"num:i($sco2)"!]u }[!IF "num:i($sk_i + 1) < $soad_cnt_Socket"!],[!ENDIF!]
    [!VAR "sk_i" = "num:i($sk_i + 1)"!][!//
  [!ELSE!][!//
    [!IF "$g_init = 'false'"!][!//
  { [!"num:i($sco2 + $g_sc_c)"!]u, [!"num:i($sco2)"!]u }[!IF "num:i($sk_i + 1) < $soad_cnt_Socket"!],[!ENDIF!]
      [!VAR "sk_i" = "num:i($sk_i + 1)"!][!//
    [!ENDIF!][!//
    [!FOR "d" = "0" TO "$g_sc_c - 1"!][!//
  { [!"num:i($sco2 + $d + 1)"!]u, [!"num:i($sco2 + $d)"!]u }[!IF "num:i($sk_i + 1) < $soad_cnt_Socket"!],[!ENDIF!]
      [!VAR "sk_i" = "num:i($sk_i + 1)"!][!//
    [!ENDFOR!][!//
  [!ENDIF!][!//
  [!VAR "sco2" = "num:i($sco2 + $g_sc_c)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_SocketRoute > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SocketRouteType, SOAD_CONST) SoAd_SocketRoute[[!"num:i($soad_cnt_SocketRoute)"!]] = {
[!VAR "sr_i" = "num:i(0)"!][!VAR "srd_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*"!][!//
  [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxSocketConnOrSocketConnBundleRef)"!][!VAR "rk" = "$soad_last_seg"!][!//
  [!VAR "m_id" = "'0x00u'"!][!VAR "s_id" = "'0x00u'"!][!//
  [!IF "node:exists(SoAdRxPduHeaderId)"!][!//
    [!VAR "hv" = "num:i(SoAdRxPduHeaderId)"!][!//
    [!VAR "m_id" = "concat(num:i($hv mod 65536), 'u')"!][!//
    [!VAR "s_id" = "concat(num:i(($hv - ($hv mod 65536)) div 65536), 'u')"!][!//
  [!ENDIF!][!//
  [!VAR "ul_api" = "'SOAD_UL_API_IF'"!][!VAR "rd_c" = "num:i(0)"!][!//
  [!LOOP "SoAdSocketRouteDest/*"!][!VAR "rd_c" = "num:i($rd_c + 1)"!][!IF "string(SoAdRxUpperLayerType) = 'TP'"!][!VAR "ul_api" = "'SOAD_UL_API_TP'"!][!ENDIF!][!ENDLOOP!][!//
  [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$rk"!][!//
  [!IF "$soad_map_has = 'true'"!][!//
    [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$rk"!][!//
  { FALSE, [!"$m_id"!], [!"$s_id"!], [!"$soad_map_val"!]u, [!"num:i($srd_off + $rd_c)"!]u, [!"num:i($srd_off)"!]u, [!"$ul_api"!] }[!IF "num:i($sr_i + 1) < $soad_cnt_SocketRoute"!],[!ENDIF!]
    [!VAR "srd_off" = "num:i($srd_off + $rd_c)"!][!VAR "sr_i" = "num:i($sr_i + 1)"!][!//
  [!ELSE!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
      [!IF "node:name(.) = $rk"!][!//
        [!LOOP "SoAdSocketConnection/*"!][!//
          [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_name_to_idx", "p_key" = "node:name(.)"!][!//
  { FALSE, [!"$m_id"!], [!"$s_id"!], [!"$soad_map_val"!]u, [!"num:i($srd_off + $rd_c)"!]u, [!"num:i($srd_off)"!]u, [!"$ul_api"!] }[!IF "num:i($sr_i + 1) < $soad_cnt_SocketRoute"!],[!ENDIF!]
          [!VAR "srd_off" = "num:i($srd_off + $rd_c)"!][!VAR "sr_i" = "num:i($sr_i + 1)"!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SocketRouteDestType, SOAD_CONST) SoAd_SocketRouteDest[[!"num:i($soad_cnt_SocketRouteDest)"!]] = {
[!VAR "srd_i" = "num:i(0)"!][!VAR "sr_ix" = "num:i(0)"!][!VAR "rxrg_off" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*"!][!//
  [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxSocketConnOrSocketConnBundleRef)"!][!VAR "rk" = "$soad_last_seg"!][!//
  [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$rk"!][!//
  [!IF "$soad_map_has = 'true'"!][!//
    [!LOOP "SoAdSocketRouteDest/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxPduRef)"!][!VAR "rpdu" = "$soad_last_seg"!][!//
      [!CALL "SoAd_FindUlForPdu", "p_ecuc_pdu_name" = "$rpdu", "p_dir" = "'RX'"!][!//
      [!CALL "SoAd_FindUlRxSymName", "p_ul_name" = "$soad_found_ul_name", "p_ecuc_pdu_name" = "$rpdu"!][!//
      [!VAR "rg_c" = "num:i(0)"!][!LOOP "SoAdRxRoutingGroupRef/*"!][!VAR "rg_c" = "num:i($rg_c + 1)"!][!ENDLOOP!][!//
      [!VAR "rgs" = "'SOAD_NO_ROUTEGRPSOCONBYSOCKETROUTEDESTINDSTARTIDXOFSOCKETROUTEDEST'"!][!VAR "rge" = "'SOAD_NO_ROUTEGRPSOCONBYSOCKETROUTEDESTINDENDIDXOFSOCKETROUTEDEST'"!][!//
      [!IF "$rg_c > 0"!][!VAR "rgs" = "concat(num:i($rxrg_off), 'u')"!][!VAR "rge" = "concat(num:i($rxrg_off + $rg_c), 'u')"!][!VAR "rxrg_off" = "num:i($rxrg_off + $rg_c)"!][!ENDIF!][!//
  { [!"$soad_ul_rx_sym"!], [!"$rge"!], [!"$rgs"!], [!"num:i($sr_ix)"!]u, [!"num:i($soad_found_ul_idx)"!]u }[!IF "num:i($srd_i + 1) < $soad_cnt_SocketRouteDest"!],[!ENDIF!]
      [!VAR "srd_i" = "num:i($srd_i + 1)"!][!//
    [!ENDLOOP!][!//
    [!VAR "sr_ix" = "num:i($sr_ix + 1)"!][!//
  [!ELSE!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
      [!IF "node:name(.) = $rk"!][!//
        [!LOOP "SoAdSocketConnection/*"!][!//
          [!VAR "sr_cur" = "num:i($sr_ix)"!][!VAR "sr_ix" = "num:i($sr_ix + 1)"!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!LOOP "SoAdSocketRouteDest/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxPduRef)"!][!VAR "rpdu" = "$soad_last_seg"!][!//
      [!CALL "SoAd_FindUlForPdu", "p_ecuc_pdu_name" = "$rpdu", "p_dir" = "'RX'"!][!//
      [!CALL "SoAd_FindUlRxSymName", "p_ul_name" = "$soad_found_ul_name", "p_ecuc_pdu_name" = "$rpdu"!][!//
      [!VAR "rg_c" = "num:i(0)"!][!LOOP "SoAdRxRoutingGroupRef/*"!][!VAR "rg_c" = "num:i($rg_c + 1)"!][!ENDLOOP!][!//
      [!VAR "sr_base" = "num:i($sr_ix - 1)"!][!//
      [!VAR "rgs" = "'SOAD_NO_ROUTEGRPSOCONBYSOCKETROUTEDESTINDSTARTIDXOFSOCKETROUTEDEST'"!][!VAR "rge" = "'SOAD_NO_ROUTEGRPSOCONBYSOCKETROUTEDESTINDENDIDXOFSOCKETROUTEDEST'"!][!//
      [!IF "$rg_c > 0"!][!VAR "rgs" = "concat(num:i($rxrg_off), 'u')"!][!VAR "rge" = "concat(num:i($rxrg_off + $rg_c), 'u')"!][!VAR "rxrg_off" = "num:i($rxrg_off + $rg_c)"!][!ENDIF!][!//
  { [!"$soad_ul_rx_sym"!], [!"$rge"!], [!"$rgs"!], [!"num:i($sr_base)"!]u, [!"num:i($soad_found_ul_idx)"!]u }[!IF "num:i($srd_i + 1) < $soad_cnt_SocketRouteDest"!],[!ENDIF!]
      [!VAR "srd_i" = "num:i($srd_i + 1)"!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_SocketRouteInd > 0"!][!//
#define SOAD_START_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SocketRouteIndType, SOAD_CONST) SoAd_SocketRouteInd[[!"num:i($soad_cnt_SocketRouteInd)"!]] = {
[!FOR "k" = "0" TO "$soad_cnt_SocketRouteInd - 1"!][!//
  0u[!IF "num:i($k + 1) < $soad_cnt_SocketRouteInd"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_SocketTcp > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SocketTcpType, SOAD_CONST) SoAd_SocketTcp[[!"num:i($soad_cnt_SocketTcp)"!]] = {
[!VAR "st_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!VAR "g_rx_min" = "num:i(512)"!][!IF "node:exists(SoAdSocketTpRxBufferMin)"!][!VAR "g_rx_min" = "num:i(SoAdSocketTpRxBufferMin)"!][!ENDIF!][!//
  [!LOOP "SoAdSocketProtocol/*"!][!//
    [!IF "node:exists(SoAdSocketTcpInitiate)"!][!//
      [!VAR "g_tx_min" = "num:i(512)"!][!IF "node:exists(SoAdSocketTcpTxBufferMin)"!][!VAR "g_tx_min" = "num:i(SoAdSocketTcpTxBufferMin)"!][!ENDIF!][!//
      [!VAR "t_imm" = "'FALSE'"!][!IF "node:exists(SoAdSocketTcpImmediateTpTxConfirmation) and SoAdSocketTcpImmediateTpTxConfirmation = 'true'"!][!VAR "t_imm" = "'TRUE'"!][!ENDIF!][!//
      [!VAR "t_ini" = "'FALSE'"!][!IF "SoAdSocketTcpInitiate = 'true'"!][!VAR "t_ini" = "'TRUE'"!][!ENDIF!][!//
      [!VAR "t_ka" = "'FALSE'"!][!IF "node:exists(SoAdSocketTcpKeepAlive) and SoAdSocketTcpKeepAlive = 'true'"!][!VAR "t_ka" = "'TRUE'"!][!ENDIF!][!//
      [!VAR "t_ac" = "'SOAD_NO_TCPAUTOCONNECTTIMEOUTOFSOCKETTCP'"!][!//
      [!IF "node:exists(SoAdSocketTcpAutoConnectTimeout) and number(SoAdSocketTcpAutoConnectTimeout) > 0"!][!//
        [!CALL "SoAd_SecToCyclesFloor", "p_sec" = "SoAdSocketTcpAutoConnectTimeout", "p_period_ms" = "$soad_period_ms"!][!VAR "t_ac" = "concat(num:i($soad_cyc), 'u')"!][!//
      [!ENDIF!][!//
      [!VAR "t_kai" = "'SOAD_NO_TCPKEEPALIVEINTERVALOFSOCKETTCP'"!][!VAR "t_kap" = "'SOAD_NO_TCPKEEPALIVEPROBESMAXOFSOCKETTCP'"!][!VAR "t_kat" = "'SOAD_NO_TCPKEEPALIVETIMEOFSOCKETTCP'"!][!//
      [!IF "$t_ka = 'TRUE'"!][!//
        [!IF "node:exists(SoAdSocketTcpKeepAliveInterval)"!][!VAR "t_kai" = "concat(num:i(SoAdSocketTcpKeepAliveInterval), 'u')"!][!ENDIF!][!//
        [!IF "node:exists(SoAdSocketTcpKeepAliveProbesMax)"!][!VAR "t_kap" = "concat(num:i(SoAdSocketTcpKeepAliveProbesMax), 'u')"!][!ENDIF!][!//
        [!IF "node:exists(SoAdSocketTcpKeepAliveTime)"!][!VAR "t_kat" = "concat(num:i(SoAdSocketTcpKeepAliveTime), 'u')"!][!ENDIF!][!//
      [!ENDIF!][!//
      [!VAR "t_msl" = "'SOAD_NO_TCPMSLOFSOCKETTCP'"!][!//
      [!IF "node:exists(SoAdSocketTcpMsl)"!][!VAR "t_msl" = "concat(num:i(number(SoAdSocketTcpMsl) * 1000.0 + 0.5), 'u')"!][!ENDIF!][!//
      [!VAR "t_nd" = "'SOAD_TCP_NO_DELAY_NOT_SPECIFIED'"!][!//
      [!IF "node:exists(SoAdSocketTcpNoDelay)"!][!//
        [!IF "SoAdSocketTcpNoDelay = 'true'"!][!VAR "t_nd" = "'SOAD_TCP_NO_DELAY_ENABLED'"!][!ELSE!][!VAR "t_nd" = "'SOAD_TCP_NO_DELAY_DISABLED'"!][!ENDIF!][!//
      [!ENDIF!][!//
  { [!"num:i($g_rx_min)"!]u, [!"num:i($g_tx_min)"!]u, [!"$t_imm"!], [!"$t_ini"!], [!"$t_ka"!], [!"$t_ac"!], [!"$t_kai"!], [!"$t_kap"!], [!"$t_kat"!], [!"$t_msl"!], SOAD_NO_TCPTLSCONIDOFSOCKETTCP, [!"$t_nd"!] }[!IF "num:i($st_i + 1) < $soad_cnt_SocketTcp"!],[!ENDIF!]
      [!VAR "st_i" = "num:i($st_i + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_SocketUdp > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_SocketUdpType, SOAD_CONST) SoAd_SocketUdp[[!"num:i($soad_cnt_SocketUdp)"!]] = {
[!VAR "su_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!LOOP "SoAdSocketProtocol/*"!][!//
    [!IF "not(node:exists(SoAdSocketTcpInitiate))"!][!//
      [!VAR "u_chc" = "'FALSE'"!][!IF "node:exists(SoAdSocketUdpChecksumChangeEnabled) and SoAdSocketUdpChecksumChangeEnabled = 'true'"!][!VAR "u_chc" = "'TRUE'"!][!ENDIF!][!//
      [!VAR "u_che" = "'TRUE'"!][!IF "node:exists(SoAdSocketUdpChecksumEnabled) and SoAdSocketUdpChecksumEnabled = 'false'"!][!VAR "u_che" = "'FALSE'"!][!ENDIF!][!//
      [!VAR "u_imm" = "'FALSE'"!][!IF "node:exists(SoAdSocketUdpImmediateIfTxConfirmation) and SoAdSocketUdpImmediateIfTxConfirmation = 'true'"!][!VAR "u_imm" = "'TRUE'"!][!ENDIF!][!//
      [!VAR "u_lis" = "'FALSE'"!][!IF "node:exists(SoAdSocketUdpListenOnly) and SoAdSocketUdpListenOnly = 'true'"!][!VAR "u_lis" = "'TRUE'"!][!ENDIF!][!//
      [!VAR "u_str" = "'FALSE'"!][!IF "node:exists(SoAdSocketUdpStrictHeaderLenCheckEnabled) and SoAdSocketUdpStrictHeaderLenCheckEnabled = 'true'"!][!VAR "u_str" = "'TRUE'"!][!ENDIF!][!//
      [!VAR "u_alv" = "num:i(0)"!][!IF "node:exists(SoAdSocketUdpAliveSupervisionTimeout) and number(SoAdSocketUdpAliveSupervisionTimeout) > 0"!][!CALL "SoAd_SecToCyclesCeil", "p_sec" = "SoAdSocketUdpAliveSupervisionTimeout", "p_period_ms" = "$soad_period_ms"!][!VAR "u_alv" = "num:i($soad_cyc)"!][!ENDIF!][!//
      [!VAR "u_iml" = "num:i(0)"!][!IF "node:exists(SoAdSocketUdpImmediateIfTxConfirmationListSize)"!][!VAR "u_iml" = "num:i(SoAdSocketUdpImmediateIfTxConfirmationListSize)"!][!ENDIF!][!//
      [!VAR "u_npb" = "num:i(0)"!][!IF "node:exists(SoAdSocketnPduUdpTxBufferMin)"!][!VAR "u_npb" = "num:i(SoAdSocketnPduUdpTxBufferMin)"!][!ENDIF!][!//
      [!VAR "u_npq" = "num:i(0)"!][!IF "node:exists(SoAdSocketnPduUdpTxQueueSize)"!][!VAR "u_npq" = "num:i(SoAdSocketnPduUdpTxQueueSize)"!][!ENDIF!][!//
      [!VAR "u_ret" = "num:i(0)"!][!IF "node:exists(SoAdSocketUdpAddressResolutionRetryQueueLimit)"!][!VAR "u_ret" = "num:i(SoAdSocketUdpAddressResolutionRetryQueueLimit)"!][!ENDIF!][!//
      [!VAR "u_trt" = "num:i(0)"!][!IF "node:exists(SoAdSocketUdpTriggerTimeout) and number(SoAdSocketUdpTriggerTimeout) > 0"!][!CALL "SoAd_SecToCyclesFloor", "p_sec" = "SoAdSocketUdpTriggerTimeout", "p_period_ms" = "$soad_period_ms"!][!VAR "u_trt" = "num:i($soad_cyc)"!][!ENDIF!][!//
  { [!"$u_chc"!], [!"$u_che"!], [!"$u_imm"!], [!"$u_lis"!], [!"$u_str"!], [!"num:i($u_alv)"!]u, [!"num:i($u_iml)"!]u, [!"num:i($u_npb)"!]u, [!"num:i($u_npq)"!]u, [!"num:i($u_ret)"!]u, [!"num:i($u_trt)"!]u }[!IF "num:i($su_i + 1) < $soad_cnt_SocketUdp"!],[!ENDIF!]
      [!VAR "su_i" = "num:i($su_i + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TcpIpCtrlType, SOAD_CONST) SoAd_TcpIpCtrl[[!"num:i($soad_cnt_TcpIpCtrl)"!]] = {
[!VAR "tc_i" = "num:i(0)"!][!//
[!LOOP "text:split($soad_used_ctrl_keys, '|')"!][!//
  [!IF "string(.) != ''"!][!//
    [!VAR "tc_nm" = "string(.)"!][!//
    [!VAR "tc_la_c" = "num:i(0)"!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr)"!][!//
      [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*"!][!//
        [!IF "contains($soad_used_localaddr_keys, concat('|', node:name(.), '|')) and node:exists(TcpIpCtrlRef)"!][!//
          [!CALL "SoAd_LastSegment", "p_path" = "string(TcpIpCtrlRef)"!][!//
          [!IF "$soad_last_seg = $tc_nm"!][!VAR "tc_la_c" = "num:i($tc_la_c + 1)"!][!ENDIF!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  { TRUE, [!"num:i($tc_la_c)"!]u, 0u }[!IF "num:i($tc_i + 1) < $soad_cnt_TcpIpCtrl"!],[!ENDIF!]
    [!VAR "tc_i" = "num:i($tc_i + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TcpKeepAliveGloballyEnabledType, SOAD_CONST) SoAd_TcpKeepAliveGloballyEnabled[1] = {
  [!IF "$soad_tcp_keepalive_any = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!]
};
#define SOAD_STOP_SEC_CONST_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_TcpTxQueue > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TcpTxQueueType, SOAD_CONST) SoAd_TcpTxQueue[[!"num:i($soad_cnt_TcpTxQueue)"!]] = {
[!VAR "tq_i" = "num:i(0)"!][!VAR "tq_o" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
  [!VAR "g_tcp" = "'false'"!][!LOOP "SoAdSocketProtocol/*"!][!IF "node:exists(SoAdSocketTcpInitiate)"!][!VAR "g_tcp" = "'true'"!][!ENDIF!][!ENDLOOP!][!//
  [!IF "$g_tcp = 'true'"!][!//
    [!LOOP "SoAdSocketConnection/*"!][!//
      [!VAR "qs" = "num:i(1)"!][!IF "node:exists(SoAdTcpTxQueueSize)"!][!VAR "qs" = "num:i(SoAdTcpTxQueueSize)"!][!ENDIF!][!//
  { [!"num:i($tq_o + $qs)"!]u, [!"num:i($tq_o)"!]u }[!IF "num:i($tq_i + 1) < $soad_cnt_TcpTxQueue"!],[!ENDIF!]
      [!VAR "tq_o" = "num:i($tq_o + $qs)"!][!VAR "tq_i" = "num:i($tq_i + 1)"!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TimeoutListIdentType, SOAD_CONST) SoAd_TimeoutListIdent[[!"num:i($soad_cnt_TimeoutListIdent)"!]] = {
[!VAR "tli" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
  [!VAR "s_np" = "'SOAD_NO_TIMEOUTLISTNPDUUDPTXCONFIGIDXOFTIMEOUTLISTIDENT'"!][!IF "$soad_cnt_TimeoutListNPduUdpTxConfig > 0"!][!VAR "s_np" = "'0u'"!][!ENDIF!][!//
  [!VAR "s_ac" = "'SOAD_NO_TIMEOUTLISTTCPAUTOCONNECTCONFIGIDXOFTIMEOUTLISTIDENT'"!][!CALL "SoAd_MapContainsKey", "p_map" = "$soad_autoconn_inst_map", "p_key" = "num:i($tli)"!][!IF "$soad_map_has = 'true'"!][!CALL "SoAd_MapGet", "p_map" = "$soad_autoconn_inst_map", "p_key" = "num:i($tli)"!][!VAR "s_ac" = "concat($soad_map_val, 'u')"!][!ENDIF!][!//
  [!VAR "s_al" = "'SOAD_NO_TIMEOUTLISTUDPALIVECONFIGIDXOFTIMEOUTLISTIDENT'"!][!CALL "SoAd_MapContainsKey", "p_map" = "$soad_alive_inst_map", "p_key" = "num:i($tli)"!][!IF "$soad_map_has = 'true'"!][!CALL "SoAd_MapGet", "p_map" = "$soad_alive_inst_map", "p_key" = "num:i($tli)"!][!VAR "s_al" = "concat($soad_map_val, 'u')"!][!ENDIF!][!//
  { [!"$s_np"!], [!"$s_ac"!], [!"$s_al"!] }[!IF "num:i($tli + 1) < $soad_cnt_TimeoutListIdent"!],[!ENDIF!]
  [!VAR "tli" = "num:i($tli + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_TimeoutListNPduUdpTxConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TimeoutListNPduUdpTxConfigType, SOAD_CONST) SoAd_TimeoutListNPduUdpTxConfig[1] = {
  { [!"num:i($soad_tl_npdu_mgmt)"!]u, [!"num:i($soad_cnt_TimeoutListNPduUdpTx)"!]u, 0u }
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TimeoutListTcpAutoConnectConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TimeoutListTcpAutoConnectConfigType, SOAD_CONST) SoAd_TimeoutListTcpAutoConnectConfig[[!"num:i($soad_cnt_TimeoutListTcpAutoConnectConfig)"!]] = {
[!FOR "k" = "0" TO "$soad_cnt_TimeoutListTcpAutoConnectConfig - 1"!][!//
  { [!"num:i($soad_tl_ac_mgmt)"!]u, [!"num:i($soad_cnt_TimeoutListTcpAutoConnect)"!]u, 0u }[!IF "num:i($k + 1) < $soad_cnt_TimeoutListTcpAutoConnectConfig"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TimeoutListUdpAliveConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TimeoutListUdpAliveConfigType, SOAD_CONST) SoAd_TimeoutListUdpAliveConfig[[!"num:i($soad_cnt_TimeoutListUdpAliveConfig)"!]] = {
[!FOR "k" = "0" TO "$soad_cnt_TimeoutListUdpAliveConfig - 1"!][!//
  { [!"num:i($soad_tl_alive_mgmt)"!]u, [!"num:i($soad_cnt_TimeoutListUdpAlive)"!]u, 0u }[!IF "num:i($k + 1) < $soad_cnt_TimeoutListUdpAliveConfig"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TpTxBufferConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TpTxBufferConfigType, SOAD_CONST) SoAd_TpTxBufferConfig[[!"num:i($soad_cnt_TpTxBufferConfig)"!]] = {
[!VAR "ttb_o" = "num:i(0)"!][!//
[!FOR "k" = "0" TO "$soad_cnt_TpTxBufferConfig - 1"!][!//
  { [!"num:i($ttb_o + 64)"!]u, [!"num:i($ttb_o)"!]u }[!IF "num:i($k + 1) < $soad_cnt_TpTxBufferConfig"!],[!ENDIF!]
  [!VAR "ttb_o" = "num:i($ttb_o + 64)"!][!//
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TriggerBufConfig > 0"!][!//
#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TriggerBufConfigType, SOAD_CONST) SoAd_TriggerBufConfig[[!"num:i($soad_cnt_TriggerBufConfig)"!]] = {
[!VAR "tb_i" = "num:i(0)"!][!VAR "tbo" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*/SoAdIfTriggerTransmitConfig/SoAdIfTriggerTransmitBuffer/*"!][!//
  [!VAR "sz" = "num:i(SoAdIfTriggerTransmitBufferSize)"!][!//
  { [!"num:i($tbo + $sz)"!]u, [!"num:i($tbo)"!]u }[!IF "num:i($tb_i + 1) < $soad_cnt_TriggerBufConfig"!],[!ENDIF!]
  [!VAR "tbo" = "num:i($tbo + $sz)"!][!VAR "tb_i" = "num:i($tb_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_TxPduIdMapType, SOAD_CONST) SoAd_TxPduIdMap[[!"num:i($soad_cnt_TxPduIdMap)"!]] = {
[!VAR "tm_i" = "num:i(0)"!][!//
[!FOR "id_v" = "0" TO "$soad_max_tx_pdu_id"!][!//
  [!VAR "found_pr" = "num:i(-1)"!][!VAR "scan_pr" = "num:i(0)"!][!//
  [!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*, 'SoAdTxPduId')"!][!//
    [!IF "num:i(SoAdTxPduId) = $id_v"!][!VAR "found_pr" = "num:i($scan_pr)"!][!ENDIF!][!//
    [!VAR "scan_pr" = "num:i($scan_pr + 1)"!][!//
  [!ENDLOOP!][!//
  [!IF "$found_pr >= 0"!]{ FALSE, [!"num:i($found_pr)"!]u, 0u }[!ELSE!]{ TRUE, 0u, 0u }[!ENDIF!][!IF "num:i($tm_i + 1) < $soad_cnt_TxPduIdMap"!],[!ENDIF!]
  [!VAR "tm_i" = "num:i($tm_i + 1)"!][!//
[!ENDFOR!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_UpperLayerType, SOAD_CONST) SoAd_UpperLayer[[!"num:i($soad_cnt_UpperLayer)"!]] = {
[!VAR "ul_i" = "num:i(0)"!][!//
[!LOOP "as:modconf('SoAd')/SoAdBswModules/*"!][!//
  [!VAR "un" = "node:name(.)"!][!//
  [!VAR "c_inf" = "''"!][!IF "not(node:exists(SoAdUseCallerInfix)) or SoAdUseCallerInfix = 'true'"!][!VAR "c_inf" = "'SoAd'"!][!ENDIF!][!//
  [!VAR "t_if" = "''"!][!VAR "t_tp" = "''"!][!IF "not(node:exists(SoAdUseTypeInfix)) or SoAdUseTypeInfix = 'true'"!][!VAR "t_if" = "'If'"!][!VAR "t_tp" = "'Tp'"!][!ENDIF!][!//
  [!VAR "has_if" = "'false'"!][!IF "node:exists(SoAdIf) and SoAdIf = 'true'"!][!VAR "has_if" = "'true'"!][!ENDIF!][!//
  [!VAR "has_tp" = "'false'"!][!IF "node:exists(SoAdTp) and SoAdTp = 'true'"!][!VAR "has_tp" = "'true'"!][!ENDIF!][!//
  [!VAR "has_tr" = "'false'"!][!IF "node:exists(SoAdIfTriggerTransmit) and SoAdIfTriggerTransmit = 'true'"!][!VAR "has_tr" = "'true'"!][!ENDIF!][!//
  [!VAR "has_tc" = "'false'"!][!IF "node:exists(SoAdIfTxConfirmation) and SoAdIfTxConfirmation = 'true'"!][!VAR "has_tc" = "'true'"!][!ENDIF!][!//
  [!// Check if this UL actually has any SocketRouteDest / PduRoute
  [!VAR "ul_has_if_rx" = "'false'"!][!VAR "ul_has_tp_rx" = "'false'"!][!VAR "ul_has_tp_tx" = "'false'"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*/SoAdSocketRouteDest/*"!][!//
    [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxPduRef)"!][!VAR "rp" = "$soad_last_seg"!][!//
    [!CALL "SoAd_FindUlForPdu", "p_ecuc_pdu_name" = "$rp", "p_dir" = "'RX'"!][!//
    [!IF "$soad_found_ul_name = $un"!][!//
      [!IF "string(SoAdRxUpperLayerType) = 'TP'"!][!VAR "ul_has_tp_rx" = "'true'"!][!ELSE!][!VAR "ul_has_if_rx" = "'true'"!][!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*"!][!//
    [!IF "string(SoAdTxUpperLayerType) = 'TP'"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxPduRef)"!][!VAR "tp" = "$soad_last_seg"!][!//
      [!CALL "SoAd_FindUlForPdu", "p_ecuc_pdu_name" = "$tp", "p_dir" = "'TX'"!][!//
      [!IF "$soad_found_ul_name = $un"!][!VAR "ul_has_tp_tx" = "'true'"!][!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "f_if_rx" = "'NULL_PTR'"!][!IF "$has_if = 'true' and $ul_has_if_rx = 'true'"!][!VAR "f_if_rx" = "concat($un, '_', $c_inf, $t_if, 'RxIndication')"!][!ENDIF!][!//
  [!VAR "f_if_tr" = "'NULL_PTR'"!][!IF "$has_tr = 'true'"!][!VAR "f_if_tr" = "concat($un, '_', $c_inf, $t_if, 'TriggerTransmit')"!][!ENDIF!][!//
  [!VAR "f_if_tc" = "'NULL_PTR'"!][!IF "$has_tc = 'true'"!][!VAR "f_if_tc" = "concat($un, '_', $c_inf, $t_if, 'TxConfirmation')"!][!ENDIF!][!//
  [!VAR "f_tp_crx" = "'NULL_PTR'"!][!VAR "f_tp_crxc" = "'NULL_PTR'"!][!VAR "f_tp_ctx" = "'NULL_PTR'"!][!VAR "f_tp_ctxc" = "'NULL_PTR'"!][!//
  [!VAR "f_tp_rxi" = "'NULL_PTR'"!][!VAR "f_tp_sor" = "'NULL_PTR'"!][!VAR "f_tp_sorc" = "'NULL_PTR'"!][!VAR "f_tp_txc" = "'NULL_PTR'"!][!//
  [!IF "$has_tp = 'true' and $ul_has_tp_rx = 'true'"!][!//
    [!IF "node:exists(SoAdTpCopyRxDataWithConstPointer) and SoAdTpCopyRxDataWithConstPointer = 'true'"!][!VAR "f_tp_crxc" = "concat($un, '_', $c_inf, $t_tp, 'CopyRxData')"!][!ELSE!][!VAR "f_tp_crx" = "concat($un, '_', $c_inf, $t_tp, 'CopyRxData')"!][!ENDIF!][!//
    [!IF "node:exists(SoAdTpStartOfReceptionWithConstPointer) and SoAdTpStartOfReceptionWithConstPointer = 'true'"!][!VAR "f_tp_sorc" = "concat($un, '_', $c_inf, $t_tp, 'StartOfReception')"!][!ELSE!][!VAR "f_tp_sor" = "concat($un, '_', $c_inf, $t_tp, 'StartOfReception')"!][!ENDIF!][!//
    [!VAR "f_tp_rxi" = "concat($un, '_', $c_inf, $t_tp, 'RxIndication')"!][!//
  [!ENDIF!][!//
  [!IF "$has_tp = 'true' and $ul_has_tp_tx = 'true'"!][!//
    [!IF "node:exists(SoAdTpCopyTxDataWithConstPointer) and SoAdTpCopyTxDataWithConstPointer = 'true'"!][!VAR "f_tp_ctxc" = "concat($un, '_', $c_inf, $t_tp, 'CopyTxData')"!][!ELSE!][!VAR "f_tp_ctx" = "concat($un, '_', $c_inf, $t_tp, 'CopyTxData')"!][!ENDIF!][!//
    [!VAR "f_tp_txc" = "concat($un, '_', $c_inf, $t_tp, 'TxConfirmation')"!][!//
  [!ENDIF!][!//
  { [!"$f_if_rx"!], [!"$f_if_tr"!], [!"$f_if_tc"!], [!"$f_tp_crx"!], [!"$f_tp_crxc"!], [!"$f_tp_ctx"!], [!"$f_tp_ctxc"!], [!"$f_tp_rxi"!], [!"$f_tp_sor"!], [!"$f_tp_sorc"!], [!"$f_tp_txc"!] }[!IF "num:i($ul_i + 1) < $soad_cnt_UpperLayer"!],[!ENDIF!]
  [!VAR "ul_i" = "num:i($ul_i + 1)"!][!//
[!ENDLOOP!][!//
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_BestMatchSoConIdxListType, SOAD_VAR_NO_INIT) SoAd_BestMatchSoConIdxList[[!"num:i($soad_cnt_BestMatchSoConIdxList)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_EventQueueFlagType, SOAD_VAR_NO_INIT) SoAd_EventQueueFlag[[!"num:i($soad_cnt_EventQueueFlag)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_EventQueueIfTxRouteGrp > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_EventQueueIfTxRouteGrpType, SOAD_VAR_NO_INIT) SoAd_EventQueueIfTxRouteGrp[[!"num:i($soad_cnt_EventQueueIfTxRouteGrp)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueIfUdpPduRoute > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_EventQueueIfUdpPduRouteType, SOAD_VAR_NO_INIT) SoAd_EventQueueIfUdpPduRoute[[!"num:i($soad_cnt_EventQueueIfUdpPduRoute)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_EventQueueMgmtType, SOAD_VAR_NO_INIT) SoAd_EventQueueMgmt[[!"num:i($soad_cnt_EventQueueMgmt)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_EventQueueSoConModeChg > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_EventQueueSoConModeChgType, SOAD_VAR_NO_INIT) SoAd_EventQueueSoConModeChg[[!"num:i($soad_cnt_EventQueueSoConModeChg)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueStateSoCon > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_EventQueueStateSoConType, SOAD_VAR_NO_INIT) SoAd_EventQueueStateSoCon[[!"num:i($soad_cnt_EventQueueStateSoCon)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueTpRxSoCon > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_EventQueueTpRxSoConType, SOAD_VAR_NO_INIT) SoAd_EventQueueTpRxSoCon[[!"num:i($soad_cnt_EventQueueTpRxSoCon)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_EventQueueTpTxSoCon > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_EventQueueTpTxSoConType, SOAD_VAR_NO_INIT) SoAd_EventQueueTpTxSoCon[[!"num:i($soad_cnt_EventQueueTpTxSoCon)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_IfRxBuffer > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_IfRxBufferType, SOAD_VAR_NO_INIT) SoAd_IfRxBuffer[[!"num:i($soad_cnt_IfRxBuffer)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_InstanceDynType, SOAD_VAR_NO_INIT) SoAd_InstanceDyn[[!"num:i($soad_cnt_InstanceDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_LocalAddrDynType, SOAD_VAR_NO_INIT) SoAd_LocalAddrDyn[[!"num:i($soad_cnt_LocalAddrDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_ModeChgQueue > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_ModeChgQueueType, SOAD_VAR_NO_INIT) SoAd_ModeChgQueue[[!"num:i($soad_cnt_ModeChgQueue)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_NPduUdpTxBuffer > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_NPduUdpTxBufferType, SOAD_VAR_NO_INIT) SoAd_NPduUdpTxBuffer[[!"num:i($soad_cnt_NPduUdpTxBuffer)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_NPduUdpTxDyn > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_NPduUdpTxDynType, SOAD_VAR_NO_INIT) SoAd_NPduUdpTxDyn[[!"num:i($soad_cnt_NPduUdpTxDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_NPduUdpTxQueue > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_NPduUdpTxQueueType, SOAD_VAR_NO_INIT) SoAd_NPduUdpTxQueue[[!"num:i($soad_cnt_NPduUdpTxQueue)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_PartitionDynType, SOAD_VAR_NO_INIT) SoAd_PartitionDyn[1];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_PduRouteDynType, SOAD_VAR_NO_INIT) SoAd_PduRouteDyn[[!"num:i($soad_cnt_PduRouteDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_RemAddrRcv > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_SockAddrInetXType, SOAD_VAR_NO_INIT) SoAd_RemAddrRcv[[!"num:i($soad_cnt_RemAddrRcv)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RouteGrpSoConDyn > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_RouteGrpSoConDynType, SOAD_VAR_NO_INIT) SoAd_RouteGrpSoConDyn[[!"num:i($soad_cnt_RouteGrpSoConDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RxBufStructMgt > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_RxBufStructMgtType, SOAD_VAR_NO_INIT) SoAd_RxBufStructMgt[[!"num:i($soad_cnt_RxBufStructMgt)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RxBufStructSeg > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_RxBufStructSegType, SOAD_VAR_NO_INIT) SoAd_RxBufStructSeg[[!"num:i($soad_cnt_RxBufStructSeg)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RxBufferConfigDyn > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_RxBufferConfigDynType, SOAD_VAR_NO_INIT) SoAd_RxBufferConfigDyn[[!"num:i($soad_cnt_RxBufferConfigDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_RxMgt > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_RxMgtType, SOAD_VAR_NO_INIT) SoAd_RxMgt[[!"num:i($soad_cnt_RxMgt)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_SoConDynType, SOAD_VAR_NO_INIT) SoAd_SoConDyn[[!"num:i($soad_cnt_SoConDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_SocketDynType, SOAD_VAR_NO_INIT) SoAd_SocketDyn[[!"num:i($soad_cnt_SocketDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_TcpTxQueueData > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TcpTxQueueDataType, SOAD_VAR_NO_INIT) SoAd_TcpTxQueueData[[!"num:i($soad_cnt_TcpTxQueueData)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TcpTxQueueMgt > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TcpTxQueueMgtType, SOAD_VAR_NO_INIT) SoAd_TcpTxQueueMgt[[!"num:i($soad_cnt_TcpTxQueueMgt)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TimeoutListMgmt > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TimeoutListMgmtType, SOAD_VAR_NO_INIT) SoAd_TimeoutListMgmt[[!"num:i($soad_cnt_TimeoutListMgmt)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TimeoutListNPduUdpTx > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TimeoutListNPduUdpTxType, SOAD_VAR_NO_INIT) SoAd_TimeoutListNPduUdpTx[[!"num:i($soad_cnt_TimeoutListNPduUdpTx)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TimeoutListNPduUdpTxMap > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TimeoutListNPduUdpTxMapType, SOAD_VAR_NO_INIT) SoAd_TimeoutListNPduUdpTxMap[[!"num:i($soad_cnt_TimeoutListNPduUdpTxMap)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TimeoutListTcpAutoConnect > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TimeoutListTcpAutoConnectType, SOAD_VAR_NO_INIT) SoAd_TimeoutListTcpAutoConnect[[!"num:i($soad_cnt_TimeoutListTcpAutoConnect)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TimeoutListTcpAutoConnectMapType, SOAD_VAR_NO_INIT) SoAd_TimeoutListTcpAutoConnectMap[[!"num:i($soad_cnt_TimeoutListTcpAutoConnectMap)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_TimeoutListUdpAlive > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TimeoutListUdpAliveType, SOAD_VAR_NO_INIT) SoAd_TimeoutListUdpAlive[[!"num:i($soad_cnt_TimeoutListUdpAlive)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TimeoutListUdpAliveMapType, SOAD_VAR_NO_INIT) SoAd_TimeoutListUdpAliveMap[[!"num:i($soad_cnt_TimeoutListUdpAliveMap)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_cnt_TpRxBuffer > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TpRxBufferType, SOAD_VAR_NO_INIT) SoAd_TpRxBuffer[[!"num:i($soad_cnt_TpRxBuffer)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TpTxBuffer > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TpTxBufferType, SOAD_VAR_NO_INIT) SoAd_TpTxBuffer[[!"num:i($soad_cnt_TpTxBuffer)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TpTxBufferConfigDyn > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TpTxBufferConfigDynType, SOAD_VAR_NO_INIT) SoAd_TpTxBufferConfigDyn[[!"num:i($soad_cnt_TpTxBufferConfigDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TriggerBuf > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TriggerBufType, SOAD_VAR_NO_INIT) SoAd_TriggerBuf[[!"num:i($soad_cnt_TriggerBuf)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_8
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TriggerBufConfigDyn > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TriggerBufConfigDynType, SOAD_VAR_NO_INIT) SoAd_TriggerBufConfigDyn[[!"num:i($soad_cnt_TriggerBufConfigDyn)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$soad_cnt_TxMgt > 0"!][!//
#define SOAD_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(SoAd_TxMgtType, SOAD_VAR_NO_INIT) SoAd_TxMgt[[!"num:i($soad_cnt_TxMgt)"!]];
#define SOAD_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_PCConfigsType, SOAD_CONST) SoAd_PCConfig = {
  { /* Index: 0 Keys: [Config] */
      SoAd_PCPartitionConfig
    , SoAd_PartitionIdentifiers
    , 1u
  }
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define SOAD_START_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(SoAd_PCPartitionConfigType, SOAD_CONST) SoAd_PCPartitionConfig[1] = {
  { /* Index: 0 Keys: [SoAd_PCPartitionConfig] */
      [!IF "$soad_cnt_BestMatchSoConIdxList > 0"!]SoAd_BestMatchSoConIdxList[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_DhcpEventCbk > 0"!]SoAd_DhcpEventCbk[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueFlag > 0"!]SoAd_EventQueueFlag[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueIdent > 0"!]SoAd_EventQueueIdent[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueIfTxRouteGrp > 0"!]SoAd_EventQueueIfTxRouteGrp[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueIfTxRouteGrpConfig > 0"!]SoAd_EventQueueIfTxRouteGrpConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueIfUdpPduRoute > 0"!]SoAd_EventQueueIfUdpPduRoute[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueIfUdpPduRouteConfig > 0"!]SoAd_EventQueueIfUdpPduRouteConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueMgmt > 0"!]SoAd_EventQueueMgmt[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueSoConModeChg > 0"!]SoAd_EventQueueSoConModeChg[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueSoConModeChgConfig > 0"!]SoAd_EventQueueSoConModeChgConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueStateSoCon > 0"!]SoAd_EventQueueStateSoCon[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueStateSoConConfig > 0"!]SoAd_EventQueueStateSoConConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueTpRxSoCon > 0"!]SoAd_EventQueueTpRxSoCon[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueTpRxSoConConfig > 0"!]SoAd_EventQueueTpRxSoConConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueTpTxSoCon > 0"!]SoAd_EventQueueTpTxSoCon[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_EventQueueTpTxSoConConfig > 0"!]SoAd_EventQueueTpTxSoConConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_IfRxBuffer > 0"!]SoAd_IfRxBuffer[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_Instance
    , SoAd_InstanceDyn
    , SoAd_InstanceMap
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , SoAd_LocalAddr
    , SoAd_LocalAddrByTcpIpCtrlInd
    , SoAd_LocalAddrDyn
    , SoAd_LocalAddrIdMap
    , [!IF "$soad_cnt_LocalIpAddrAssignmentChgCbk > 0"!]SoAd_LocalIpAddrAssignmentChgCbk[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , NULL_PTR
    , [!IF "$soad_cnt_ModeChgQueue > 0"!]SoAd_ModeChgQueue[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_NPduUdpTx > 0"!]SoAd_NPduUdpTx[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_NPduUdpTxBuffer > 0"!]SoAd_NPduUdpTxBuffer[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_NPduUdpTxDyn > 0"!]SoAd_NPduUdpTxDyn[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_NPduUdpTxQueue > 0"!]SoAd_NPduUdpTxQueue[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_PartitionDyn
    , SoAd_PduRoute
    , SoAd_PduRouteDest
    , SoAd_PduRouteDestBySoConInd
    , [!IF "$soad_cnt_PduRouteDestInd > 0"!]SoAd_PduRouteDestInd[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_PduRouteDyn
    , [!IF "$soad_cnt_RemAddrIpV4 > 0"!]SoAd_RemAddrIpV4[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RemAddrIpV6 > 0"!]SoAd_RemAddrIpV6[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RemAddrRcv > 0"!]SoAd_RemAddrRcv[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RouteGrp > 0"!]SoAd_RouteGrp[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RouteGrpIdMap > 0"!]SoAd_RouteGrpIdMap[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RouteGrpSoCon > 0"!]SoAd_RouteGrpSoCon[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RouteGrpSoConByPduRouteDestInd > 0"!]SoAd_RouteGrpSoConByPduRouteDestInd[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RouteGrpSoConBySocketRouteDestInd > 0"!]SoAd_RouteGrpSoConBySocketRouteDestInd[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RouteGrpSoConDyn > 0"!]SoAd_RouteGrpSoConDyn[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RxBufStructMgt > 0"!]SoAd_RxBufStructMgt[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RxBufStructSeg > 0"!]SoAd_RxBufStructSeg[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RxBufferConfig > 0"!]SoAd_RxBufferConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RxBufferConfigDyn > 0"!]SoAd_RxBufferConfigDyn[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_RxMgt > 0"!]SoAd_RxMgt[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_RxPduIdIdMap
    , [!IF "$soad_cnt_ShutdownFinishedCbk > 0"!]SoAd_ShutdownFinishedCbk[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_SoCon
    , SoAd_SoConDyn
    , SoAd_SoConGrp
    , SoAd_SoConMap
    , [!IF "$soad_cnt_SoConModeChgCbk > 0"!]SoAd_SoConModeChgCbk[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , SoAd_Socket
    , SoAd_SocketDyn
    , [!IF "$soad_cnt_SocketRoute > 0"!]SoAd_SocketRoute[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_SocketRouteDest > 0"!]SoAd_SocketRouteDest[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_SocketRouteInd > 0"!]SoAd_SocketRouteInd[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_SocketTcp > 0"!]SoAd_SocketTcp[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_SocketUdp > 0"!]SoAd_SocketUdp[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_TcpIpCtrl
    , SoAd_TcpKeepAliveGloballyEnabled
    , [!IF "$soad_cnt_TcpTxQueue > 0"!]SoAd_TcpTxQueue[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TcpTxQueueData > 0"!]SoAd_TcpTxQueueData[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TcpTxQueueMgt > 0"!]SoAd_TcpTxQueueMgt[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_TimeoutListIdent
    , [!IF "$soad_cnt_TimeoutListMgmt > 0"!]SoAd_TimeoutListMgmt[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TimeoutListNPduUdpTx > 0"!]SoAd_TimeoutListNPduUdpTx[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TimeoutListNPduUdpTxConfig > 0"!]SoAd_TimeoutListNPduUdpTxConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TimeoutListNPduUdpTxMap > 0"!]SoAd_TimeoutListNPduUdpTxMap[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TimeoutListTcpAutoConnect > 0"!]SoAd_TimeoutListTcpAutoConnect[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TimeoutListTcpAutoConnectConfig > 0"!]SoAd_TimeoutListTcpAutoConnectConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_TimeoutListTcpAutoConnectMap
    , [!IF "$soad_cnt_TimeoutListUdpAlive > 0"!]SoAd_TimeoutListUdpAlive[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TimeoutListUdpAliveConfig > 0"!]SoAd_TimeoutListUdpAliveConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_TimeoutListUdpAliveMap
    , [!IF "$soad_cnt_TpRxBuffer > 0"!]SoAd_TpRxBuffer[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TpTxBuffer > 0"!]SoAd_TpTxBuffer[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TpTxBufferConfig > 0"!]SoAd_TpTxBufferConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TpTxBufferConfigDyn > 0"!]SoAd_TpTxBufferConfigDyn[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TriggerBuf > 0"!]SoAd_TriggerBuf[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TriggerBufConfig > 0"!]SoAd_TriggerBufConfig[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TriggerBufConfigDyn > 0"!]SoAd_TriggerBufConfigDyn[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$soad_cnt_TxMgt > 0"!]SoAd_TxMgt[!ELSE!]NULL_PTR[!ENDIF!]
    , SoAd_TxPduIdMap
    , SoAd_UpperLayer
    , 0u
    , [!"num:i($soad_cnt_BestMatchSoConIdxList)"!]u
    , [!"num:i($soad_cnt_DhcpEventCbk)"!]u
    , [!"num:i($soad_cnt_EventQueueFlag)"!]u
    , [!"num:i($soad_cnt_EventQueueIdent)"!]u
    , [!"num:i($soad_cnt_EventQueueIfTxRouteGrp)"!]u
    , [!"num:i($soad_cnt_EventQueueIfTxRouteGrpConfig)"!]u
    , [!"num:i($soad_cnt_EventQueueIfUdpPduRoute)"!]u
    , [!"num:i($soad_cnt_EventQueueIfUdpPduRouteConfig)"!]u
    , [!"num:i($soad_cnt_EventQueueMgmt)"!]u
    , [!"num:i($soad_cnt_EventQueueSoConModeChg)"!]u
    , [!"num:i($soad_cnt_EventQueueSoConModeChgConfig)"!]u
    , [!"num:i($soad_cnt_EventQueueStateSoCon)"!]u
    , [!"num:i($soad_cnt_EventQueueStateSoConConfig)"!]u
    , [!"num:i($soad_cnt_EventQueueTpRxSoCon)"!]u
    , [!"num:i($soad_cnt_EventQueueTpRxSoConConfig)"!]u
    , [!"num:i($soad_cnt_EventQueueTpTxSoCon)"!]u
    , [!"num:i($soad_cnt_EventQueueTpTxSoConConfig)"!]u
    , [!"num:i($soad_cnt_IfRxBuffer)"!]u
    , [!"num:i($soad_cnt_Instance)"!]u
    , [!"num:i($soad_cnt_InstanceMap)"!]u
    , 0u
    , 0u
    , 0u
    , [!"num:i($soad_cnt_LocalAddr)"!]u
    , [!"num:i($soad_cnt_LocalAddrByTcpIpCtrlInd)"!]u
    , [!"num:i($soad_cnt_LocalAddrIdMap)"!]u
    , [!"num:i($soad_cnt_LocalIpAddrAssignmentChgCbk)"!]u
    , 0u
    , 0u
    , [!"num:i($soad_cnt_ModeChgQueue)"!]u
    , [!"num:i($soad_cnt_NPduUdpTx)"!]u
    , [!"num:i($soad_cnt_NPduUdpTxBuffer)"!]u
    , [!"num:i($soad_cnt_NPduUdpTxQueue)"!]u
    , [!"num:i($soad_cnt_PartitionDyn)"!]u
    , [!"num:i($soad_cnt_PduRoute)"!]u
    , [!"num:i($soad_cnt_PduRouteDest)"!]u
    , [!"num:i($soad_cnt_PduRouteDestBySoConInd)"!]u
    , [!"num:i($soad_cnt_PduRouteDestInd)"!]u
    , [!"num:i($soad_cnt_RemAddrIpV4)"!]u
    , [!"num:i($soad_cnt_RemAddrIpV6)"!]u
    , [!"num:i($soad_cnt_RemAddrRcv)"!]u
    , [!"num:i($soad_cnt_RouteGrp)"!]u
    , [!"num:i($soad_cnt_RouteGrpIdMap)"!]u
    , [!"num:i($soad_cnt_RouteGrpSoCon)"!]u
    , [!"num:i($soad_cnt_RouteGrpSoConByPduRouteDestInd)"!]u
    , [!"num:i($soad_cnt_RouteGrpSoConBySocketRouteDestInd)"!]u
    , [!"num:i($soad_cnt_RxBufStructMgt)"!]u
    , [!"num:i($soad_cnt_RxBufStructSeg)"!]u
    , [!"num:i($soad_cnt_RxBufferConfig)"!]u
    , [!"num:i($soad_cnt_RxMgt)"!]u
    , [!"num:i($soad_cnt_RxPduIdIdMap)"!]u
    , [!"num:i($soad_cnt_ShutdownFinishedCbk)"!]u
    , [!"num:i($soad_cnt_SoCon)"!]u
    , [!"num:i($soad_cnt_SoConGrp)"!]u
    , [!"num:i($soad_cnt_SoConMap)"!]u
    , [!"num:i($soad_cnt_SoConModeChgCbk)"!]u
    , 0u
    , [!"num:i($soad_cnt_Socket)"!]u
    , [!"num:i($soad_cnt_SocketRoute)"!]u
    , [!"num:i($soad_cnt_SocketRouteDest)"!]u
    , [!"num:i($soad_cnt_SocketRouteInd)"!]u
    , [!"num:i($soad_cnt_SocketTcp)"!]u
    , [!"num:i($soad_cnt_SocketUdp)"!]u
    , [!"num:i($soad_cnt_TcpIpCtrl)"!]u
    , [!"num:i($soad_cnt_TcpKeepAliveGloballyEnabled)"!]u
    , [!"num:i($soad_cnt_TcpTxQueue)"!]u
    , [!"num:i($soad_cnt_TcpTxQueueData)"!]u
    , [!"num:i($soad_cnt_TimeoutListIdent)"!]u
    , [!"num:i($soad_cnt_TimeoutListMgmt)"!]u
    , [!"num:i($soad_cnt_TimeoutListNPduUdpTx)"!]u
    , [!"num:i($soad_cnt_TimeoutListNPduUdpTxConfig)"!]u
    , [!"num:i($soad_cnt_TimeoutListNPduUdpTxMap)"!]u
    , [!"num:i($soad_cnt_TimeoutListTcpAutoConnect)"!]u
    , [!"num:i($soad_cnt_TimeoutListTcpAutoConnectConfig)"!]u
    , [!"num:i($soad_cnt_TimeoutListTcpAutoConnectMap)"!]u
    , [!"num:i($soad_cnt_TimeoutListUdpAlive)"!]u
    , [!"num:i($soad_cnt_TimeoutListUdpAliveConfig)"!]u
    , [!"num:i($soad_cnt_TimeoutListUdpAliveMap)"!]u
    , [!"num:i($soad_cnt_TpRxBuffer)"!]u
    , [!"num:i($soad_cnt_TpTxBuffer)"!]u
    , [!"num:i($soad_cnt_TpTxBufferConfig)"!]u
    , [!"num:i($soad_cnt_TriggerBuf)"!]u
    , [!"num:i($soad_cnt_TriggerBufConfig)"!]u
    , [!"num:i($soad_cnt_TxMgt)"!]u
    , [!"num:i($soad_cnt_TxPduIdMap)"!]u
    , [!"num:i($soad_cnt_UpperLayer)"!]u
  }
};
#define SOAD_STOP_SEC_CONST_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  GLOBAL DATA
 *********************************************************************************************************************/
#define SOAD_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/*! Pointer to the post-build configuration. */
P2CONST(SoAd_ConfigType, SOAD_VAR_CLEARED, SOAD_PBCFG) SoAd_ConfigDataPtr = NULL_PTR;

#define SOAD_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  GLOBAL FUNCTIONS
 *********************************************************************************************************************/
#define SOAD_START_SEC_CODE
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$soad_multi_inst = 'STD_OFF'"!][!//
  [!IF "$soad_single_main = 'STD_ON'"!][!//
FUNC(void, SOAD_CODE) SoAd_MainFunction(void)
{
  SoAd_MainFunctionInstance(0u);
}
  [!ELSE!][!//
FUNC(void, SOAD_CODE) SoAd_MainFunctionRx(void)
{
  SoAd_MainFunctionInstanceRx(0u);
}
FUNC(void, SOAD_CODE) SoAd_MainFunctionTx(void)
{
  SoAd_MainFunctionInstanceTx(0u);
}
FUNC(void, SOAD_CODE) SoAd_MainFunctionState(void)
{
  SoAd_MainFunctionInstanceState(0u);
}
  [!ENDIF!][!//
[!ELSE!][!//
  [!VAR "mf_i" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
    [!IF "$soad_single_main = 'STD_ON'"!][!//
FUNC(void, SOAD_CODE) SoAd_MainFunction_[!"node:name(.)"!](void)
{
  SoAd_MainFunctionInstance([!"num:i($mf_i)"!]u);
}
    [!ELSE!][!//
FUNC(void, SOAD_CODE) SoAd_MainFunctionRx_[!"node:name(.)"!](void)
{
  SoAd_MainFunctionInstanceRx([!"num:i($mf_i)"!]u);
}
FUNC(void, SOAD_CODE) SoAd_MainFunctionTx_[!"node:name(.)"!](void)
{
  SoAd_MainFunctionInstanceTx([!"num:i($mf_i)"!]u);
}
FUNC(void, SOAD_CODE) SoAd_MainFunctionState_[!"node:name(.)"!](void)
{
  SoAd_MainFunctionInstanceState([!"num:i($mf_i)"!]u);
}
    [!ENDIF!][!//
    [!VAR "mf_i" = "num:i($mf_i + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//

#define SOAD_STOP_SEC_CODE
#include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  END OF FILE: SoAd_Lcfg.c
 *********************************************************************************************************************/
