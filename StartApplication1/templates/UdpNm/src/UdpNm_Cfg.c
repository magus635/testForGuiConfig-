[!INCLUDE "../UdpNm_Common.m"!][!//
[!CALL "UdpNm_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: UdpNm_Cfg.c
 *            Module: UdpNm
 *         Generator: AUTOSAR BSW Configurator (EB Template)
 *********************************************************************************************************************/

#define UDPNM_CFG_SOURCE

/**********************************************************************************************************************
 * MISRA JUSTIFICATION
 *********************************************************************************************************************/
/* PRQA S 0857 EOF */ /* MD_MSR_1.1_857 */
/* PRQA S 0779 EOF */ /* MD_CSL_0779 */

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "UdpNm_Cfg.h"
#if ( UDPNM_COM_USER_DATA_SUPPORT == STD_ON ) || defined ( UDPNM_PN_CALC_FEATURE_ENABLED )
#include "PduR_Cfg.h"
#endif
#include "SoAd_Cfg.h"
#include "Nm.h"
[!IF "$u_rtm = 'STD_ON'"!][!//
# include "Rtm.h"
[!ENDIF!][!//

/**********************************************************************************************************************
 *  GLOBAL DATA
 *********************************************************************************************************************/
#define UDPNM_START_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(UdpNm_ChannelConfigType, UDPNM_CONST) UdpNm_ChannelConfig[[!"num:i($u_ch_cnt)"!]] = {
[!VAR "c_idx" = "num:i(0)"!][!//
[!LOOP "text:split($u_ordered_ch_names, ',')"!][!//
[!VAR "cur_ch" = "."!][!//
[!CALL "UdpNm_MapGet", "p_map" = "$u_ch_name_to_comm_nm", "p_key" = "$cur_ch"!][!//
[!VAR "cur_cm" = "$udpnm_map_val"!][!//
[!CALL "UdpNm_MapGet", "p_map" = "$u_comm_name_to_gw", "p_key" = "$cur_cm"!][!//
[!VAR "cur_gw" = "$udpnm_map_val"!][!//
[!CALL "UdpNm_ResolveNmChannelSym", "p_comm_name" = "$cur_cm"!][!//
[!VAR "cur_nm_sym" = "$udpnm_nm_ch_sym"!][!//
[!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
[!IF "node:name(.) = $cur_ch"!][!//
[!VAR "p_us" = "num:i(number(UdpNmMainFunctionPeriod) * 1000000.0 + 0.5)"!][!//
[!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmMsgCycleTime)", "p_period_us" = "$p_us"!][!VAR "v_mcyc" = "$udpnm_ticks"!][!//
[!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmMsgTimeoutTime)", "p_period_us" = "$p_us"!][!VAR "v_mto" = "$udpnm_ticks"!][!//
[!IF "$u_passive = 'STD_ON'"!][!VAR "v_rmt" = "num:i(0)"!][!ELSE!][!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmRepeatMessageTime)", "p_period_us" = "$p_us"!][!VAR "v_rmt" = "$udpnm_ticks"!][!ENDIF!][!//
[!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmTimeoutTime)", "p_period_us" = "$p_us"!][!VAR "v_to" = "$udpnm_ticks"!][!//
[!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmWaitBusSleepTime)", "p_period_us" = "$p_us"!][!VAR "v_wbs" = "num:i($udpnm_ticks + 1)"!][!//
[!IF "$u_rem_sleep_ind = 'STD_ON'"!][!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmRemoteSleepIndTime)", "p_period_us" = "$p_us"!][!VAR "v_rsi" = "$udpnm_ticks"!][!ELSE!][!VAR "v_rsi" = "num:i(0)"!][!ENDIF!][!//
[!IF "node:exists(UdpNmImmediateNmCycleTime)"!][!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmImmediateNmCycleTime)", "p_period_us" = "$p_us"!][!VAR "v_icyc" = "$udpnm_ticks"!][!ELSE!][!VAR "v_icyc" = "num:i(100000 div $p_us)"!][!ENDIF!][!//
[!VAR "v_itx" = "num:i(0)"!][!IF "node:exists(UdpNmImmediateNmTransmissions)"!][!VAR "v_itx" = "num:i(UdpNmImmediateNmTransmissions)"!][!ENDIF!][!//
[!VAR "v_nid_en" = "'FALSE'"!][!IF "node:exists(UdpNmNodeIdEnabled) and UdpNmNodeIdEnabled = 'true'"!][!VAR "v_nid_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_nd_en" = "'FALSE'"!][!IF "node:exists(UdpNmNodeDetectionEnabled) and UdpNmNodeDetectionEnabled = 'true'"!][!VAR "v_nd_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_aw_en" = "'FALSE'"!][!IF "node:exists(UdpNmActiveWakeupBitEnabled) and UdpNmActiveWakeupBitEnabled = 'true'"!][!VAR "v_aw_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_am_en" = "'FALSE'"!][!IF "node:exists(UdpNmAllNmMessagesKeepAwake) and UdpNmAllNmMessagesKeepAwake = 'true'"!][!VAR "v_am_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_cw_en" = "'FALSE'"!][!IF "node:exists(UdpNmCarWakeUpRxEnabled) and UdpNmCarWakeUpRxEnabled = 'true'"!][!VAR "v_cw_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_cwf_en" = "'FALSE'"!][!IF "node:exists(UdpNmCarWakeUpFilterEnabled) and UdpNmCarWakeUpFilterEnabled = 'true'"!][!VAR "v_cwf_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_cw_byte" = "num:i(255)"!][!IF "node:exists(UdpNmCarWakeUpBytePosition)"!][!VAR "v_cw_byte" = "num:i(UdpNmCarWakeUpBytePosition)"!][!ENDIF!][!//
[!VAR "v_cw_mask" = "num:i(255)"!][!IF "node:exists(UdpNmCarWakeUpBitPosition)"!][!CALL "UdpNm_Pow2", "p_bit" = "num:i(UdpNmCarWakeUpBitPosition)"!][!VAR "v_cw_mask" = "$udpnm_p2"!][!ENDIF!][!//
[!CALL "UdpNm_Hex2", "p_val" = "$v_cw_mask"!][!VAR "v_cw_mask_hex" = "$udpnm_h2"!][!//
[!VAR "v_cw_nid" = "num:i(255)"!][!IF "node:exists(UdpNmCarWakeUpFilterNodeId)"!][!VAR "v_cw_nid" = "num:i(UdpNmCarWakeUpFilterNodeId)"!][!ENDIF!][!//
[!VAR "v_cc_en" = "'FALSE'"!][!IF "node:exists(UdpNmComControlEnabled) and UdpNmComControlEnabled = 'true'"!][!VAR "v_cc_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_cri_en" = "'FALSE'"!][!IF "node:exists(UdpNmCriBitAlwaysEnabled) and UdpNmCriBitAlwaysEnabled = 'true'"!][!VAR "v_cri_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_ir_en" = "'FALSE'"!][!IF "node:exists(UdpNmImmediateRestartEnabled) and UdpNmImmediateRestartEnabled = 'true'"!][!VAR "v_ir_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_rm_ind" = "'FALSE'"!][!IF "node:exists(UdpNmRepeatMsgIndEnabled) and UdpNmRepeatMsgIndEnabled = 'true'"!][!VAR "v_rm_ind" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_rf_en" = "'FALSE'"!][!IF "node:exists(UdpNmRetryFirstMessageRequest) and UdpNmRetryFirstMessageRequest = 'true'"!][!VAR "v_rf_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_pm_en" = "'FALSE'"!][!IF "node:exists(UdpNmPnHandleMultipleNetworkRequests) and UdpNmPnHandleMultipleNetworkRequests = 'true'"!][!VAR "v_pm_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_era_en" = "'FALSE'"!][!IF "node:exists(UdpNmPnEraCalcEnabled) and UdpNmPnEraCalcEnabled = 'true'"!][!VAR "v_era_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_era_sym" = "'UDPNM_NO_PNERARXPDUIDOFCHANNELCONFIG'"!][!//
[!IF "$v_era_en = 'TRUE' and node:exists(UdpNmPnEraRxNSduRef)"!][!//
[!CALL "UdpNm_ResolvePduRSrcSym", "p_ref" = "string(UdpNmPnEraRxNSduRef)", "p_invalid" = "'UDPNM_NO_PNERARXPDUIDOFCHANNELCONFIG'"!][!//
[!VAR "v_era_sym" = "$udpnm_pdur_src_sym"!][!//
[!ENDIF!][!//
[!VAR "v_sync_en" = "'FALSE'"!][!IF "$u_pn_feature = 'STD_ON' and node:exists(UdpNmSynchronizedPncShutdownEnabled) and UdpNmSynchronizedPncShutdownEnabled = 'true'"!][!VAR "v_sync_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_act_c" = "'FALSE'"!][!IF "$cur_gw = 'COMM_GATEWAY_TYPE_ACTIVE'"!][!VAR "v_act_c" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_pnsr_to" = "num:i(0)"!][!IF "$u_pnsr_to_exists = 'true'"!][!CALL "UdpNm_SecToTicksFloor", "p_sec" = "$u_pnsr_to_sec", "p_period_us" = "$p_us"!][!VAR "v_pnsr_to" = "$udpnm_ticks"!][!ENDIF!][!//
[!VAR "v_pnsr_rt" = "num:i(0)"!][!IF "$u_pnsr_retrans_exists = 'true'"!][!CALL "UdpNm_SecToTicksFloor", "p_sec" = "$u_pnsr_retrans_sec", "p_period_us" = "$p_us"!][!VAR "v_pnsr_rt" = "$udpnm_ticks"!][!ENDIF!][!//
  { [!IF "$sw_ActivePncCoord = 'STD_ON'"!][!"$v_act_c"!], [!ENDIF!][!IF "$sw_ActiveWupBit = 'STD_ON'"!][!"$v_aw_en"!], [!ENDIF!][!IF "$sw_AllMsgKeepAwake = 'STD_ON'"!][!"$v_am_en"!], [!ENDIF!][!IF "$sw_CarWupFilterEn = 'STD_ON'"!][!"$v_cwf_en"!], [!ENDIF!][!IF "$sw_CarWupRxEn = 'STD_ON'"!][!"$v_cw_en"!], [!ENDIF!][!IF "$sw_ComControlEn = 'STD_ON'"!][!"$v_cc_en"!], [!ENDIF!][!IF "$sw_CriBitAlwaysEn = 'STD_ON'"!][!"$v_cri_en"!], [!ENDIF!][!IF "$sw_ImmRestartEn = 'STD_ON'"!][!"$v_ir_en"!], [!ENDIF!][!IF "$sw_NodeDetectionEn = 'STD_ON'"!][!"$v_nd_en"!], [!ENDIF!][!IF "$sw_NodeIdEn = 'STD_ON'"!][!"$v_nid_en"!], [!ENDIF!][!IF "$sw_PnEraCalcEn = 'STD_ON'"!][!"$v_era_en"!], [!ENDIF!][!IF "$sw_PnHandleMultiReq = 'STD_ON'"!][!"$v_pm_en"!], [!ENDIF!][!IF "$sw_RepeatMsgIndEn = 'STD_ON'"!][!"$v_rm_ind"!], [!ENDIF!][!IF "$sw_RetryFirstMsgReq = 'STD_ON'"!][!"$v_rf_en"!], [!ENDIF!][!IF "$sw_SyncPncShutdownEn = 'STD_ON'"!][!"$v_sync_en"!], [!ENDIF!][!IF "$sw_CarWupBitMask = 'STD_ON'"!][!"$v_cw_mask_hex"!], [!"num:i($v_cw_byte)"!]u, [!ENDIF!][!IF "$sw_CarWupFilterEn = 'STD_ON'"!][!"num:i($v_cw_nid)"!]u, [!ENDIF!][!"$cur_nm_sym"!], [!IF "$sw_ImmNmCycleTime = 'STD_ON'"!][!"num:i($v_icyc)"!]u, [!"num:i($v_itx)"!]u, [!ENDIF!][!"num:i($v_mcyc)"!]u, [!"num:i($v_mto)"!]u, [!IF "$sw_PduCbvPos = 'STD_ON'"!][!"string(UdpNmPduCbvPosition)"!], [!ENDIF!][!IF "$sw_PduNidPos = 'STD_ON'"!][!"string(UdpNmPduNidPosition)"!], [!ENDIF!][!IF "$sw_PnEraRxPduId = 'STD_ON'"!][!"$v_era_sym"!], [!ENDIF!][!IF "$sw_PnSyncMsgTo = 'STD_ON'"!][!"num:i($v_pnsr_to)"!]u, [!ENDIF!][!IF "$sw_PnSyncRetrans = 'STD_ON'"!][!"num:i($v_pnsr_rt)"!]u, [!ENDIF!][!IF "$sw_RemoteSleepIndTime = 'STD_ON'"!][!"num:i($v_rsi)"!]u, [!ENDIF!][!"num:i($v_rmt)"!]u, [!"num:i($v_to)"!]u, [!"num:i($v_wbs)"!]u }[!IF "num:i($c_idx + 1) < $u_ch_cnt"!],[!ENDIF!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "c_idx" = "num:i($c_idx + 1)"!][!//
[!ENDLOOP!][!//
};

#define UDPNM_STOP_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(UdpNm_PbChannelConfigType, UDPNM_CONST) UdpNm_PbChannelConfig[[!"num:i($u_ch_cnt)"!]] = {
[!VAR "pb_i" = "num:i(0)"!][!//
[!VAR "tx_off" = "num:i(0)"!][!//
[!VAR "rx_off" = "num:i(0)"!][!//
[!VAR "ext_off" = "num:i(0)"!][!//
[!LOOP "text:split($u_ordered_ch_names, ',')"!][!//
[!VAR "cur_ch" = "."!][!//
[!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
[!IF "node:name(.) = $cur_ch"!][!//
[!VAR "p_us" = "num:i(number(UdpNmMainFunctionPeriod) * 1000000.0 + 0.5)"!][!//
[!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmMsgCycleOffset)", "p_period_us" = "$p_us"!][!VAR "v_moff" = "$udpnm_ticks"!][!//
[!VAR "v_nid" = "num:i(0)"!][!IF "node:exists(UdpNmNodeId)"!][!VAR "v_nid" = "num:i(UdpNmNodeId)"!][!ENDIF!][!//
[!VAR "v_pn_en" = "'FALSE'"!][!IF "node:exists(UdpNmPnEnabled) and UdpNmPnEnabled = 'true'"!][!VAR "v_pn_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_at_en" = "'FALSE'"!][!IF "node:exists(UdpNmUserDataTxPdu/UdpNmAllowTriggeredMsgTransmission) and UdpNmUserDataTxPdu/UdpNmAllowTriggeredMsgTransmission = 'true'"!][!VAR "v_at_en" = "'TRUE'"!][!ENDIF!][!//
[!VAR "v_pn_rst" = "num:i(0)"!][!IF "$u_pn_feature = 'STD_ON' and $u_pn_reset_exists = 'true'"!][!CALL "UdpNm_SecToTicksFloor", "p_sec" = "$u_pn_reset_sec", "p_period_us" = "$p_us"!][!VAR "v_pn_rst" = "$udpnm_ticks"!][!ENDIF!][!//
[!VAR "v_tx_sym" = "'UDPNM_NO_TXPDUIDOFPBCHANNELCONFIG'"!][!//
[!VAR "c_tx_len" = "num:i(0)"!][!//
[!IF "node:exists(UdpNmTxPdu/UdpNmTxPduRef)"!][!//
[!CALL "UdpNm_ResolveSoAdTxSym", "p_ref" = "string(UdpNmTxPdu/UdpNmTxPduRef)"!][!VAR "v_tx_sym" = "$udpnm_soad_sym"!][!//
[!CALL "UdpNm_ResolveEcuCPduLen", "p_ref" = "string(UdpNmTxPdu/UdpNmTxPduRef)"!][!VAR "c_tx_len" = "$udpnm_ecuc_len"!][!//
[!ENDIF!][!//
[!VAR "v_ud_sym" = "'UDPNM_NO_TXUSERDATAPDUIDOFPBCHANNELCONFIG'"!][!//
[!IF "node:exists(UdpNmUserDataTxPdu/UdpNmTxUserDataPduRef)"!][!//
[!CALL "UdpNm_ResolvePduRDestSym", "p_ref" = "string(UdpNmUserDataTxPdu/UdpNmTxUserDataPduRef)"!][!VAR "v_ud_sym" = "$udpnm_pdur_dest_sym"!][!//
[!ENDIF!][!//
[!VAR "c_rx_len" = "num:i(0)"!][!//
[!IF "node:exists(UdpNmRxPdu)"!][!//
[!LOOP "UdpNmRxPdu/*"!][!//
[!IF "node:exists(UdpNmRxPduRef)"!][!//
[!CALL "UdpNm_ResolveEcuCPduLen", "p_ref" = "string(UdpNmRxPduRef)"!][!//
[!IF "$udpnm_ecuc_len > $c_rx_len"!][!VAR "c_rx_len" = "$udpnm_ecuc_len"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "cw_bp" = "num:i(-1)"!][!IF "$u_car_wup_rx_feat = 'STD_ON' and node:exists(UdpNmCarWakeUpBytePosition)"!][!VAR "cw_bp" = "num:i(UdpNmCarWakeUpBytePosition)"!][!ENDIF!][!//
[!CALL "UdpNm_ComputeByteSlice", "p_ch_len" = "$c_rx_len", "p_cbv_pos" = "string(UdpNmPduCbvPosition)", "p_nid_pos" = "string(UdpNmPduNidPosition)", "p_carwup_byte" = "$cw_bp", "p_pn_off" = "$u_pn_info_off", "p_pn_len" = "$u_pn_info_len", "p_is_tx" = "'false'"!][!//
[!VAR "r_cbv" = "'UDPNM_NO_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG'"!][!IF "$bs_cbv_rel >= 0"!][!VAR "r_cbv" = "concat(num:i($rx_off + $bs_cbv_rel), 'u')"!][!ENDIF!][!//
[!VAR "r_nid" = "'UDPNM_NO_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG'"!][!IF "$bs_nid_rel >= 0"!][!VAR "r_nid" = "concat(num:i($rx_off + $bs_nid_rel), 'u')"!][!ENDIF!][!//
[!VAR "r_cw" = "'UDPNM_NO_RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG'"!][!IF "$bs_cw_rel >= 0"!][!VAR "r_cw" = "concat(num:i($rx_off + $bs_cw_rel), 'u')"!][!ENDIF!][!//
[!VAR "r_uds" = "'UDPNM_NO_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG'"!][!VAR "r_ude" = "'UDPNM_NO_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG'"!][!VAR "r_udl" = "$bs_ud_len"!][!//
[!IF "$bs_ud_start >= 0"!][!VAR "r_uds" = "concat(num:i($rx_off + $bs_ud_start), 'u')"!][!VAR "r_ude" = "concat(num:i($rx_off + $bs_ud_end), 'u')"!][!ENDIF!][!//
[!VAR "r_s" = "'UDPNM_NO_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG'"!][!VAR "r_e" = "'UDPNM_NO_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG'"!][!//
[!IF "$c_rx_len > 0"!][!VAR "r_s" = "concat(num:i($rx_off), 'u')"!][!VAR "r_e" = "concat(num:i($rx_off + $c_rx_len), 'u')"!][!ENDIF!][!//
[!CALL "UdpNm_ComputeByteSlice", "p_ch_len" = "$c_tx_len", "p_cbv_pos" = "string(UdpNmPduCbvPosition)", "p_nid_pos" = "string(UdpNmPduNidPosition)", "p_carwup_byte" = "num:i(-1)", "p_pn_off" = "$u_pn_info_off", "p_pn_len" = "$u_pn_info_len", "p_is_tx" = "'true'"!][!//
[!VAR "t_cbv" = "'UDPNM_NO_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG'"!][!IF "$bs_cbv_rel >= 0"!][!VAR "t_cbv" = "concat(num:i($tx_off + $bs_cbv_rel), 'u')"!][!ENDIF!][!//
[!VAR "t_nid" = "'UDPNM_NO_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG'"!][!IF "$bs_nid_rel >= 0"!][!VAR "t_nid" = "concat(num:i($tx_off + $bs_nid_rel), 'u')"!][!ENDIF!][!//
[!VAR "t_pms" = "'UDPNM_NO_TXMESSAGEDATA_PNFILTERMASKSTARTIDXOFPBCHANNELCONFIG'"!][!VAR "t_pme" = "'UDPNM_NO_TXMESSAGEDATA_PNFILTERMASKENDIDXOFPBCHANNELCONFIG'"!][!//
[!IF "$bs_pm_start >= 0"!][!VAR "t_pms" = "concat(num:i($tx_off + $bs_pm_start), 'u')"!][!VAR "t_pme" = "concat(num:i($tx_off + $bs_pm_end), 'u')"!][!ENDIF!][!//
[!VAR "t_uds" = "'UDPNM_NO_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG'"!][!VAR "t_ude" = "'UDPNM_NO_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG'"!][!VAR "t_udl" = "$bs_ud_len"!][!//
[!IF "$bs_ud_start >= 0"!][!VAR "t_uds" = "concat(num:i($tx_off + $bs_ud_start), 'u')"!][!VAR "t_ude" = "concat(num:i($tx_off + $bs_ud_end), 'u')"!][!ENDIF!][!//
[!VAR "t_s" = "'UDPNM_NO_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG'"!][!VAR "t_e" = "'UDPNM_NO_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG'"!][!//
[!IF "$c_tx_len > 0"!][!VAR "t_s" = "concat(num:i($tx_off), 'u')"!][!VAR "t_e" = "concat(num:i($tx_off + $c_tx_len), 'u')"!][!ENDIF!][!//
  { [!IF "$sw_AllowTriggeredMsgTx = 'STD_ON'"!][!"$v_at_en"!], [!ENDIF!][!IF "$sw_PnEnabled = 'STD_ON'"!][!"$v_pn_en"!], [!ENDIF!][!"num:i($v_moff)"!]u[!IF "$sw_NodeId = 'STD_ON'"!], [!"num:i($v_nid)"!]u[!ENDIF!][!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!], [!"num:i($ext_off + $u_pn_info_len)"!]u, [!"num:i($ext_off)"!]u[!ENDIF!][!IF "$sw_PnResetTime = 'STD_ON'"!], [!"num:i($v_pn_rst)"!]u[!ENDIF!][!IF "$sw_RxMessageData = 'STD_ON'"!], [!"$r_e"!], [!"num:i($c_rx_len)"!]u, [!"$r_s"!][!IF "$sw_RxMsg_CBV = 'STD_ON'"!], [!"$r_cbv"!][!ENDIF!][!IF "$sw_RxMsg_CarWupByte = 'STD_ON'"!], [!"$r_cw"!][!ENDIF!][!IF "$sw_RxMsg_NID = 'STD_ON'"!], [!"$r_nid"!][!ENDIF!], [!"$r_ude"!], [!"num:i($r_udl)"!]u, [!"$r_uds"!][!ENDIF!][!IF "$sw_TxMessageData = 'STD_ON'"!], [!"$t_e"!], [!"num:i($c_tx_len)"!]u, [!"$t_s"!][!IF "$sw_TxMsg_CBV = 'STD_ON'"!], [!"$t_cbv"!][!ENDIF!][!IF "$sw_TxMsg_NID = 'STD_ON'"!], [!"$t_nid"!][!ENDIF!][!IF "$sw_TxMsg_PnMask = 'STD_ON'"!], [!"$t_pme"!], [!"$t_pms"!][!ENDIF!], [!"$t_ude"!], [!"num:i($t_udl)"!]u, [!"$t_uds"!][!ENDIF!][!IF "$sw_TxPduId = 'STD_ON'"!], [!"$v_tx_sym"!][!ENDIF!][!IF "$sw_TxUserDataPduId = 'STD_ON'"!], [!"$v_ud_sym"!][!ENDIF!] }[!IF "num:i($pb_i + 1) < $u_ch_cnt"!],[!ENDIF!]
[!VAR "tx_off" = "num:i($tx_off + $c_tx_len)"!][!//
[!VAR "rx_off" = "num:i($rx_off + $c_rx_len)"!][!//
[!VAR "ext_off" = "num:i($ext_off + $u_pn_info_len)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "pb_i" = "num:i($pb_i + 1)"!][!//
[!ENDLOOP!][!//
};

[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!][!//
CONST(UdpNm_PbPncClusterConfigExtType, UDPNM_CONST) UdpNm_PbPncClusterConfigExt[[!"num:i($u_pb_pnc_ext_cnt)"!]] = {
[!FOR "ei" = "0" TO "num:i($u_pb_pnc_ext_cnt - 1)"!][!//
  { [!"num:i(($ei + 1) * 8)"!]u, [!"num:i($ei * 8)"!]u }[!IF "num:i($ei + 1) < $u_pb_pnc_ext_cnt"!],[!ENDIF!]
[!ENDFOR!][!//
};
[!ENDIF!][!//

[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!][!//
CONST(UdpNm_PnInfoByteConfigType, UDPNM_CONST) UdpNm_PnInfoByteConfig[[!"num:i($u_pn_info_cnt)"!]] = {
[!FOR "pi" = "0" TO "num:i($u_pn_info_cnt - 1)"!][!//
[!VAR "pm_val" = "num:i(255)"!][!//
[!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnInfo/UdpNmPnFilterMaskByte)"!][!//
[!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnInfo/UdpNmPnFilterMaskByte/*"!][!//
[!IF "node:exists(UdpNmPnFilterMaskByteIndex) and num:i(UdpNmPnFilterMaskByteIndex) = $pi"!][!//
[!VAR "pm_val" = "num:i(UdpNmPnFilterMaskByteValue)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!CALL "UdpNm_Hex2", "p_val" = "$pm_val"!][!//
  { [!IF "$sw_PnClusterResetTimer = 'STD_ON'"!][!"num:i(($pi + 1) * 8)"!]u, [!"num:i($pi * 8)"!]u, [!ENDIF!][!"$udpnm_h2"!] }[!IF "num:i($pi + 1) < $u_pn_info_cnt"!],[!ENDIF!]
[!ENDFOR!][!//
};
[!ENDIF!][!//
#define UDPNM_STOP_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_CONST_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(UdpNm_SysToNmChIndType, UDPNM_CONST) UdpNm_SysToNmChInd[[!"num:i($u_sys_ch_cnt)"!]] = {
[!FOR "si" = "0" TO "num:i($u_sys_ch_cnt - 1)"!][!//
[!CALL "UdpNm_MapGet", "p_map" = "$u_sys_to_nm_map", "p_key" = "$si"!][!//
[!IF "$udpnm_map_val = 'UDPNM_NO_SYSTONMCHIND'"!][!//
  UDPNM_NO_SYSTONMCHIND[!IF "num:i($si + 1) < $u_sys_ch_cnt"!],[!ENDIF!]
[!ELSE!][!//
  [!"num:i($udpnm_map_val)"!]u[!IF "num:i($si + 1) < $u_sys_ch_cnt"!],[!ENDIF!]
[!ENDIF!][!//
[!ENDFOR!][!//
};
#define UDPNM_STOP_SEC_CONST_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_CommState = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_CommStateUType, UDPNM_VAR_NO_INIT) UdpNm_CommState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_CoordReadyToSleepStateUType, UDPNM_VAR_NO_INIT) UdpNm_CoordReadyToSleepState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_ImmediateNmMsgCountUType, UDPNM_VAR_NO_INIT) UdpNm_ImmediateNmMsgCount;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_ImmRestartFailedFlag = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_ImmediateRestartFailedFlagUType, UDPNM_VAR_NO_INIT) UdpNm_ImmediateRestartFailedFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_ModuleInitialized = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_CLEARED_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_ModuleInitializedType, UDPNM_VAR_CLEARED) UdpNm_ModuleInitialized = FALSE;
#define UDPNM_STOP_SEC_VAR_CLEARED_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_MsgConfirmationFlagUType, UDPNM_VAR_NO_INIT) UdpNm_MsgConfirmationFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_MsgIndicationFlagUType, UDPNM_VAR_NO_INIT) UdpNm_MsgIndicationFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_MsgRequest = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_MsgRequestUType, UDPNM_VAR_NO_INIT) UdpNm_MsgRequest;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_MsgTimeoutTimerUType, UDPNM_VAR_NO_INIT) UdpNm_MsgTimeoutTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_MsgTimer = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_MsgTimerUType, UDPNM_VAR_NO_INIT) UdpNm_MsgTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_NetworkRestartFlagUType, UDPNM_VAR_NO_INIT) UdpNm_NetworkRestartFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_NmStateUType, UDPNM_VAR_NO_INIT) UdpNm_NmState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_PnClusterReq = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_PnClusterReqType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterReq[[!"num:i($u_pn_info_cnt)"!]];
VAR(UdpNm_PnClusterReqNewType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterReqNew[[!"num:i($u_pn_info_cnt)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnClusterReqExt = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_PnClusterReqExtType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterReqExt[[!"num:i($u_pb_pnc_ext_cnt)"!]];
VAR(UdpNm_PnClusterReqExtNewType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterReqExtNew[[!"num:i($u_pb_pnc_ext_cnt)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnClusterResetTimer = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_PnClusterResetTimerType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterResetTimer[[!"num:i($u_pn_rst_tot)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnClusterResetTimerExt = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_PnClusterResetTimerExtType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterResetTimerExt[[!"num:i($u_pn_rst_ext_tot)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnsrMsgTxOngoing = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_PnsrMessageTransmissionOngoingUType, UDPNM_VAR_NO_INIT) UdpNm_PnsrMessageTransmissionOngoing;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_RemoteSleepIndState = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_RemoteSleepIndStateUType, UDPNM_VAR_NO_INIT) UdpNm_RemoteSleepIndState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_RemoteSleepTimerUType, UDPNM_VAR_NO_INIT) UdpNm_RemoteSleepTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_RepeatMsgBitIndFlag = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_RepeatMsgBitIndFlagUType, UDPNM_VAR_NO_INIT) UdpNm_RepeatMsgBitIndFlag;
VAR(UdpNm_RepeatMsgReqFlagUType, UDPNM_VAR_NO_INIT) UdpNm_RepeatMsgReqFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_RepeatMsgTimerUType, UDPNM_VAR_NO_INIT) UdpNm_RepeatMsgTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_RetryFirstMsgReqFlag = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_RetryFirstMessageRequestFlagUType, UDPNM_VAR_NO_INIT) UdpNm_RetryFirstMessageRequestFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_RxMessageDataType, UDPNM_VAR_NO_INIT) UdpNm_RxMessageData[[!"num:i($u_tot_rx_bytes)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_SyncPncShutdownReqType, UDPNM_VAR_NO_INIT) UdpNm_SyncPncShutdownReq[[!"num:i($u_pb_pnc_ext_cnt)"!]];
VAR(UdpNm_SyncPncShutdownReqExtType, UDPNM_VAR_NO_INIT) UdpNm_SyncPncShutdownReqExt[[!"num:i($u_pb_pnc_ext_cnt)"!]];
VAR(UdpNm_SyncPncShutdownReqNewType, UDPNM_VAR_NO_INIT) UdpNm_SyncPncShutdownReqNew[[!"num:i($u_pb_pnc_ext_cnt)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_TimeoutTimerUType, UDPNM_VAR_NO_INIT) UdpNm_TimeoutTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_TxControlStateUType, UDPNM_VAR_NO_INIT) UdpNm_TxControlState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_TxControlStateRequestUType, UDPNM_VAR_NO_INIT) UdpNm_TxControlStateRequest;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_TxMessageDataType, UDPNM_VAR_NO_INIT) UdpNm_TxMessageData[[!"num:i($u_tot_tx_bytes)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_32
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(UdpNm_WaitBusSleepTimerUType, UDPNM_VAR_NO_INIT) UdpNm_WaitBusSleepTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_32
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  FUNCTIONS
 *********************************************************************************************************************/
#define UDPNM_START_SEC_CODE
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  MAIN FUNCTIONS
 *********************************************************************************************************************/
[!VAR "mf_idx" = "num:i(0)"!][!//
[!LOOP "text:split($u_ordered_ch_names, ',')"!][!//
[!CALL "UdpNm_MapGet", "p_map" = "$u_ch_name_to_comm_id", "p_key" = "."!][!//
[!VAR "mf_cid" = "num:i($udpnm_map_val)"!][!//
FUNC(void, UDPNM_CODE) UdpNm_MainFunction_[!"num:i($mf_idx)"!](void)
{
[!IF "$u_rtm = 'STD_ON'"!][!//
  Rtm_Start(RtmConf_RtmMeasurementPoint_UDPNM_SID_MAINFUNCTION); /* PRQA S 3109 */ /* MD_MSR_14.3 */
[!ENDIF!][!//
  UdpNm_LocalMainFunctionChannelSelector( [!"num:i($mf_cid)"!]u );
[!IF "$u_rtm = 'STD_ON'"!][!//
  Rtm_Stop(RtmConf_RtmMeasurementPoint_UDPNM_SID_MAINFUNCTION); /* PRQA S 3109 */ /* MD_MSR_14.3 */
[!ENDIF!][!//
}
[!VAR "mf_idx" = "num:i($mf_idx + 1)"!][!//
[!ENDLOOP!][!//

#define UDPNM_STOP_SEC_CODE
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
  END OF FILE: UdpNm_Cfg.c
**********************************************************************************************************************/
