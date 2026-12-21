[!INCLUDE "../EthIf_Common.m"!][!//
[!CALL "EthIf_CollectModel"!][!//
[!// Build lookup helpers for EthIf_EthCtrl, EthIf_EthDrvApi, EthIf_EthTrcv, EthIf_EthTrcvDrvApi, RxInd, TxConf
[!NOCODE!][!//
  [!// Sorted unique RxIndications & TxConfirmations by function name
  [!VAR "ethif_rx_fn_keys" = "'|'"!][!//
  [!VAR "ethif_rx_fn_cnt" = "0"!][!//
  [!LOOP "node:order(as:modconf('EthIf')/EthIfConfigSet/EthIfRxIndicationConfig/*, 'EthIfRxIndicationFunction')"!][!//
    [!VAR "fn" = "string(EthIfRxIndicationFunction)"!][!//
    [!IF "$fn != '' and not(contains($ethif_rx_fn_keys, concat('|', $fn, '|')))"!][!//
      [!VAR "ethif_rx_fn_keys" = "concat($ethif_rx_fn_keys, $fn, '|')"!][!//
      [!VAR "ethif_rx_fn_cnt" = "num:i($ethif_rx_fn_cnt + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "ethif_tx_fn_keys" = "'|'"!][!//
  [!VAR "ethif_tx_fn_cnt" = "0"!][!//
  [!LOOP "node:order(as:modconf('EthIf')/EthIfConfigSet/EthIfTxConfirmationConfig/*, 'EthIfTxConfirmationFunction')"!][!//
    [!VAR "fn" = "string(EthIfTxConfirmationFunction)"!][!//
    [!IF "$fn != '' and not(contains($ethif_tx_fn_keys, concat('|', $fn, '|')))"!][!//
      [!VAR "ethif_tx_fn_keys" = "concat($ethif_tx_fn_keys, $fn, '|')"!][!//
      [!VAR "ethif_tx_fn_cnt" = "num:i($ethif_tx_fn_cnt + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!// Helper macro to get 0-based index of a key in a '|a|b|c|' string
  [!MACRO "EthIf_IndexInPipe", "p_list", "p_key"!][!//
    [!VAR "ethif_pipe_idx" = "0"!][!//
    [!VAR "ethif_found_idx" = "num:i(-1)"!][!//
    [!LOOP "text:split($p_list, '|')"!][!//
      [!IF ". != ''"!][!//
        [!IF ". = $p_key and $ethif_found_idx = -1"!][!//
          [!VAR "ethif_found_idx" = "num:i($ethif_pipe_idx)"!][!//
        [!ENDIF!][!//
        [!VAR "ethif_pipe_idx" = "num:i($ethif_pipe_idx + 1)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDMACRO!][!//
[!ENDNOCODE!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: EthIf_Lcfg.c
 *            Module: EthIf
 *         Generator: Pure EB Template (If_AsrIfEth 18.07.03)
 *********************************************************************************************************************/

#define ETHIF_LCFG_SOURCE

/* PRQA S 0857 EOF */ /* MD_MSR_1.1_857 */
/* PRQA S 0777 EOF */ /* MD_MSR_5.1_777 */
/* PRQA S 0779 EOF */ /* MD_MSR_5.1_779 */

/**********************************************************************************************************************
 *  INCLUDE
 *********************************************************************************************************************/
#include "EthIf_Lcfg.h"

/*********************************************************************************************************
 * Dynamic includes depending on configuration
 *********************************************************************************************************/
[!LOOP "text:split($ethif_user_bsw_keys, '|')"!][!//
[!IF ". != ''"!]
#include "[!"."!].h"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($ethif_eth_drv_keys, '|')"!][!//
[!IF ". != ''"!]
#include "[!"."!].h"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($ethif_trcv_drv_keys, '|')"!][!//
[!IF ". != ''"!]
#include "[!"."!].h"
[!ENDIF!][!//
[!ENDLOOP!][!//

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!IF "$ethif_eth_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_EthCtrlType, ETHIF_CONST) EthIf_EthCtrl[[!"$ethif_eth_ctrl_cnt"!]] = {
[!VAR "tx_ctx_off" = "0"!][!//
[!VAR "c_idx" = "0"!][!//
[!LOOP "text:split($ethif_eth_ctrl_keys, '|')"!][!//
[!IF ". != ''"!][!//
  [!CALL "EthIf_LookupEthCtrlMeta", "p_ref" = "."!][!//
  [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_eth_drv_keys", "p_key" = "$ethif_eth_drv_prefix"!][!//
  [!VAR "drv_idx" = "$ethif_found_idx"!][!//
  [!VAR "tx_ctx_end" = "num:i($tx_ctx_off + $ethif_eth_tx_buf_total)"!][!//
  { [!"$ethif_eth_snv"!], [!"num:i($drv_idx)"!]u, [!"num:i($tx_ctx_end)"!]u, [!"num:i($tx_ctx_off)"!]u }[!IF "num:i($c_idx + 1) < $ethif_eth_ctrl_cnt"!],[!ENDIF!]
  [!VAR "tx_ctx_off" = "$tx_ctx_end"!][!//
  [!VAR "c_idx" = "num:i($c_idx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_eth_drv_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_EthDrvApiType, ETHIF_CONST) EthIf_EthDrvApi[[!"$ethif_eth_drv_cnt"!]] = {
[!VAR "d_idx" = "0"!][!//
[!LOOP "text:split($ethif_eth_drv_keys, '|')"!][!//
[!IF ". != ''"!][!//
  [!VAR "pfx" = "."!][!//
  [!VAR "use_mib" = "'false'"!][!//
  [!VAR "use_spi" = "'false'"!][!//
  [!VAR "use_ts" = "'false'"!][!//
  [!VAR "use_hdr" = "'false'"!][!//
  [!VAR "use_zc" = "'false'"!][!//
  [!VAR "use_filter" = "'false'"!][!//
  [!IF "$ethif_upd_phys_filter = 'STD_ON'"!][!VAR "use_filter" = "'true'"!][!ENDIF!][!//
  [!IF "$ethif_hdr_access = 'STD_ON'"!][!VAR "use_hdr" = "'true'"!][!ENDIF!][!//
  [!IF "$ethif_global_time = 'STD_ON'"!][!VAR "use_ts" = "'true'"!][!ENDIF!][!//
  [!IF "$ethif_zc_ext = 'STD_ON'"!][!VAR "use_zc" = "'true'"!][!ENDIF!][!//
  [!IF "node:exists(as:modconf('Eth_Wrapper')) and $pfx = 'Eth_30_Wrapper'"!][!//
    [!IF "node:exists(as:modconf('Eth_Wrapper')/EthGeneral/EthEnableMibCounter) and as:modconf('Eth_Wrapper')/EthGeneral/EthEnableMibCounter = 'true'"!][!VAR "use_mib" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth_Wrapper')/EthGeneral/EthEnableHeaderAccessApi) and as:modconf('Eth_Wrapper')/EthGeneral/EthEnableHeaderAccessApi = 'false'"!][!VAR "use_hdr" = "'false'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth_Wrapper')/EthGeneral/EthUpdatePhysAddrFilter) and as:modconf('Eth_Wrapper')/EthGeneral/EthUpdatePhysAddrFilter = 'false'"!][!VAR "use_filter" = "'false'"!][!ENDIF!][!//
  [!ELSEIF "node:exists(as:modconf('Eth')) and $pfx = 'Eth'"!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthEnableMibCounter) and as:modconf('Eth')/EthGeneral/EthEnableMibCounter = 'true'"!][!VAR "use_mib" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthEnableSpiStatusApi) and as:modconf('Eth')/EthGeneral/EthEnableSpiStatusApi = 'true'"!][!VAR "use_spi" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthEnableHeaderAccessApi) and as:modconf('Eth')/EthGeneral/EthEnableHeaderAccessApi = 'false'"!][!VAR "use_hdr" = "'false'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthUpdatePhysAddrFilter) and as:modconf('Eth')/EthGeneral/EthUpdatePhysAddrFilter = 'false'"!][!VAR "use_filter" = "'false'"!][!ENDIF!][!//
  [!ENDIF!][!//
  { [!"$pfx"!]_ControllerInit, [!IF "$use_ts = 'true'"!][!"$pfx"!]_EnableEgressTimestamp[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_dts = 'STD_ON'"!][!"$pfx"!]_GetBandwidthLimit[!ELSE!]NULL_PTR[!ENDIF!], [!"$pfx"!]_GetControllerMode, [!IF "$use_ts = 'true'"!][!IF "$pfx = 'Eth_30_Wrapper'"!][!"$pfx"!]_GetGlobalTime[!ELSE!][!"$pfx"!]_GetCurrentTime[!ENDIF!][!ELSE!]NULL_PTR[!ENDIF!], [!IF "$use_ts = 'true'"!][!"$pfx"!]_GetEgressTimestamp[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$use_ts = 'true'"!][!"$pfx"!]_GetIngressTimestamp[!ELSE!]NULL_PTR[!ENDIF!], [!"$pfx"!]_GetPhysAddr, [!IF "$use_hdr = 'true'"!][!"$pfx"!]_GetRxHeaderPtr[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$use_mib = 'true'"!][!"$pfx"!]_GetRxStats[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$use_spi = 'true'"!][!"$pfx"!]_GetSpiStatus[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$use_hdr = 'true'"!][!"$pfx"!]_GetTxHeaderPtr[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$use_mib = 'true'"!][!"$pfx"!]_GetTxStats[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$use_zc = 'true'"!][!"$pfx"!]_ProvideExtTxBuffer[!ELSE!]NULL_PTR[!ENDIF!], [!"$pfx"!]_ProvideTxBuffer, [!"$pfx"!]_Receive, [!IF "$use_zc = 'true'"!][!"$pfx"!]_ReleaseRxBuffer[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_dts = 'STD_ON'"!][!"$pfx"!]_SetBandwidthLimit[!ELSE!]NULL_PTR[!ENDIF!], [!"$pfx"!]_SetControllerMode, [!"$pfx"!]_SetPhysAddr, [!"$pfx"!]_Transmit, [!"$pfx"!]_TxConfirmation, [!IF "$use_filter = 'true'"!][!"$pfx"!]_UpdatePhysAddrFilter[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$use_hdr = 'true'"!][!"$pfx"!]_VTransmit[!ELSE!]NULL_PTR[!ENDIF!] }[!IF "num:i($d_idx + 1) < $ethif_eth_drv_cnt"!],[!ENDIF!]
  [!VAR "d_idx" = "num:i($d_idx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_EthIfCtrlType, ETHIF_CONST) EthIf_EthIfCtrl[[!"$ethif_ctrl_cnt"!]] = {
[!VAR "ic_idx" = "0"!][!//
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
  [!VAR "ic_name" = "node:name(.)"!][!//
  [!VAR "ic_mtu" = "num:i(EthIfCtrlMtu)"!][!//
  [!VAR "ic_vlan_en" = "'false'"!][!//
  [!IF "node:exists(EthIfEnableVLAN) and EthIfEnableVLAN = 'true'"!][!VAR "ic_vlan_en" = "'true'"!][!ENDIF!][!//
  [!VAR "ic_vlan_id" = "'ETHIF_INV_VLAN_ID'"!][!//
  [!VAR "ic_type" = "'ETHIF_ETHIFCTRL_TYPE_PHYSICAL_TYPEOFETHIFCTRL'"!][!//
  [!IF "$ic_vlan_en = 'true'"!][!//
    [!VAR "ic_vlan_id" = "concat(num:i(EthIfVlanId), 'u')"!][!//
    [!VAR "ic_type" = "'ETHIF_ETHIFCTRL_TYPE_Q_TAGGED_VLAN_TYPEOFETHIFCTRL'"!][!//
  [!ENDIF!][!//
  [!// Resolve PhysCtrlCfgIdx & EthCtrlIdx
  [!VAR "ic_phys_ref" = "''"!][!//
  [!IF "node:exists(EthIfPhysCtrlRef)"!][!VAR "ic_phys_ref" = "string(EthIfPhysCtrlRef)"!][!ENDIF!][!//
  [!CALL "EthIf_LastSegment", "p_path" = "$ic_phys_ref"!][!//
  [!VAR "ic_phys_name" = "$ethif_last_seg"!][!//
  [!VAR "ic_phys_idx" = "0"!][!//
  [!VAR "ic_eth_idx" = "0"!][!//
  [!VAR "p_scan" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfPhysController/*"!][!//
    [!IF "node:name(.) = $ic_phys_name or ($ic_phys_name = '' and $p_scan = 0)"!][!//
      [!VAR "ic_phys_idx" = "$p_scan"!][!//
      [!CALL "EthIf_ResolveEthCtrlTarget", "p_phys_ctrl_node" = "."!][!//
      [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_eth_ctrl_keys", "p_key" = "$ethif_target_ref"!][!//
      [!IF "$ethif_found_idx >= 0"!][!VAR "ic_eth_idx" = "$ethif_found_idx"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!VAR "p_scan" = "num:i($p_scan + 1)"!][!//
  [!ENDLOOP!][!//
  { EthIfConf_EthIfController_[!"$ic_name"!], [!"num:i($ic_mtu)"!]u, [!"$ic_vlan_id"!], [!"num:i($ic_eth_idx)"!]u, [!"num:i($ic_phys_idx)"!]u, ETHIF_NO_ETHSWTDRVAPIIDXOFETHIFCTRL, ETHIF_NO_GATEWAYDESTETHIFCTRLIDXOFETHIFCTRL, ETHIF_NO_GATEWAYDESTETHIFCTRLIDXIDXOFETHIFCTRL, 1u, ETHIF_NO_MACSEC_MACSECTYPEOFETHIFCTRL, ETHIF_NO_MIRRORRXDESTIDXOFETHIFCTRL, ETHIF_NO_MIRRORRXDESTIDXIDXOFETHIFCTRL, ETHIF_NO_MIRRORTXDESTIDXOFETHIFCTRL, ETHIF_NO_MIRRORTXDESTIDXIDXOFETHIFCTRL, [!"num:i($ic_idx)"!]u, [!"num:i($ic_idx)"!]u, [!"$ic_type"!] }[!IF "num:i($ic_idx + 1) < $ethif_ctrl_cnt"!],[!ENDIF!]
  [!VAR "ic_idx" = "num:i($ic_idx + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_ctrl_of_trcv_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_EthIfCtrlOfEthTrcvIndType, ETHIF_CONST) EthIf_EthIfCtrlOfEthTrcvInd[[!"$ethif_ctrl_of_trcv_cnt"!]] = {
[!VAR "ind_emitted" = "0"!][!//
[!LOOP "text:split($ethif_trcv_keys, '|')"!][!//
[!IF ". != ''"!][!//
  [!VAR "cur_trcv_ref" = "."!][!//
  [!VAR "ic_scan" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
    [!IF "node:exists(EthIfTransceiverRef) and string(EthIfTransceiverRef) = $cur_trcv_ref"!][!//
  [!"num:i($ic_scan)"!]u[!IF "num:i($ind_emitted + 1) < $ethif_ctrl_of_trcv_cnt"!],[!ENDIF!]
      [!VAR "ind_emitted" = "num:i($ind_emitted + 1)"!][!//
    [!ENDIF!][!//
    [!VAR "ic_scan" = "num:i($ic_scan + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_phys_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_EthIfPhysCtrlCfgType, ETHIF_CONST) EthIf_EthIfPhysCtrlCfg[[!"$ethif_phys_cnt"!]] = {
[!VAR "p_idx" = "0"!][!//
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfPhysController/*"!][!//
  [!CALL "EthIf_ResolveEthCtrlTarget", "p_phys_ctrl_node" = "."!][!//
  [!CALL "EthIf_LookupEthCtrlMeta", "p_ref" = "$ethif_target_ref"!][!//
  [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_eth_drv_keys", "p_key" = "$ethif_eth_drv_prefix"!][!//
  [!VAR "drv_idx" = "$ethif_found_idx"!][!//
  { [!"$ethif_eth_snv"!], EthIfConf_EthIfPhysController_[!"node:name(.)"!], FALSE, [!"num:i($drv_idx)"!]u, ETHIF_NO_ETHIFCLKUNITENDIDXOFETHIFPHYSCTRLCFG, ETHIF_NO_ETHIFCLKUNITSTARTIDXOFETHIFPHYSCTRLCFG }[!IF "num:i($p_idx + 1) < $ethif_phys_cnt"!],[!ENDIF!]
  [!VAR "p_idx" = "num:i($p_idx + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_trcv_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_EthTrcvType, ETHIF_CONST) EthIf_EthTrcv[[!"$ethif_trcv_cnt"!]] = {
[!VAR "t_idx" = "0"!][!//
[!VAR "ind_off" = "0"!][!//
[!LOOP "text:split($ethif_trcv_keys, '|')"!][!//
[!IF ". != ''"!][!//
  [!VAR "cur_trcv_ref" = "."!][!//
  [!CALL "EthIf_LookupTrcvMeta", "p_ref" = "$cur_trcv_ref"!][!//
  [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_trcv_drv_keys", "p_key" = "$ethif_trcv_drv_prefix"!][!//
  [!VAR "tdrv_idx" = "$ethif_found_idx"!][!//
  [!VAR "t_cnt" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
    [!IF "node:exists(EthIfTransceiverRef) and string(EthIfTransceiverRef) = $cur_trcv_ref"!][!//
      [!VAR "t_cnt" = "num:i($t_cnt + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "ind_end" = "num:i($ind_off + $t_cnt)"!][!//
  { [!"$ethif_trcv_snv"!], FALSE, [!"num:i($ind_end)"!]u, [!"num:i($ind_off)"!]u, [!"num:i($tdrv_idx)"!]u, 0u }[!IF "num:i($t_idx + 1) < $ethif_trcv_cnt"!],[!ENDIF!]
  [!VAR "ind_off" = "$ind_end"!][!//
  [!VAR "t_idx" = "num:i($t_idx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_EthTrcvDrvApiType, ETHIF_CONST) EthIf_EthTrcvDrvApi[[!"$ethif_trcv_drv_cnt"!]] = {
[!VAR "td_idx" = "0"!][!//
[!LOOP "text:split($ethif_trcv_drv_keys, '|')"!][!//
[!IF ". != ''"!][!//
  [!VAR "tpfx" = "."!][!//
  [!CALL "EthIf_LookupTrcvMeta", "p_ref" = "''"!][!//
  [!VAR "t_wk" = "'false'"!][!//
  [!IF "$ethif_wakeup = 'STD_ON' and $ethif_trcv_wakeup_support = 'true'"!][!VAR "t_wk" = "'true'"!][!ENDIF!][!//
  { [!IF "$t_wk = 'true'"!][!"$tpfx"!]_CheckWakeup[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_baud_api = 'true'"!][!"$tpfx"!]_GetBaudRate[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_cablediag_api = 'true'"!][!"$tpfx"!]_GetCableDiagnosticsResult[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_duplex_api = 'true'"!][!"$tpfx"!]_GetDuplexMode[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_link_api = 'true'"!][!"$tpfx"!]_GetLinkState[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_sigq_api = 'true'"!][!"$tpfx"!]_GetPhySignalQuality[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_get_mode_api = 'true'"!][!"$tpfx"!]_GetTransceiverMode[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$t_wk = 'true'"!][!"$tpfx"!]_GetTransceiverWakeupMode[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_runcablediag_api = 'true'"!][!"$tpfx"!]_RunCableDiagnostic[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_loopback_api = 'true'"!][!"$tpfx"!]_SetPhyLoopbackMode[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_testmode_api = 'true'"!][!"$tpfx"!]_SetPhyTestMode[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_txmode_api = 'true'"!][!"$tpfx"!]_SetPhyTxMode[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_set_mode_api = 'true'"!][!"$tpfx"!]_SetTransceiverMode[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$t_wk = 'true'"!][!"$tpfx"!]_SetTransceiverWakeupMode[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$ethif_trcv_autoneg_api = 'true'"!][!"$tpfx"!]_StartAutoNegotiation[!ELSE!]NULL_PTR[!ENDIF!], [!"$tpfx"!]_TransceiverInit }[!IF "num:i($td_idx + 1) < $ethif_trcv_drv_cnt"!],[!ENDIF!]
  [!VAR "td_idx" = "num:i($td_idx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_link_chg_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_LinkStateChgIndFctPtrType, ETHIF_CONST) EthIf_LinkStateChgIndications[[!"$ethif_link_chg_cnt"!]] = {
[!VAR "lc_idx" = "0"!][!//
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfTrcvLinkStateChgConfig/*"!][!//
  [!IF "node:exists(EthIfTrcvLinkStateChgFunction) and string(EthIfTrcvLinkStateChgFunction) != 'EthSM_TrcvLinkStateChg'"!][!//
  [!"string(EthIfTrcvLinkStateChgFunction)"!][!IF "num:i($lc_idx + 1) < $ethif_link_chg_cnt"!],[!ENDIF!]
    [!VAR "lc_idx" = "num:i($lc_idx + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_PhysLayerInitElemsType, ETHIF_CONST) EthIf_PhysLayerInitElems[[!"$ethif_ctrl_cnt"!]] = {
[!VAR "ic_idx" = "0"!][!//
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
  [!VAR "trcv_idx_str" = "'ETHIF_NO_ETHTRCVIDXOFPHYSLAYERINITELEMS'"!][!//
  [!IF "node:exists(EthIfTransceiverRef) and string(EthIfTransceiverRef) != ''"!][!//
    [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_trcv_keys", "p_key" = "string(EthIfTransceiverRef)"!][!//
    [!IF "$ethif_found_idx >= 0"!][!VAR "trcv_idx_str" = "concat(num:i($ethif_found_idx), 'u')"!][!ENDIF!][!//
  [!ENDIF!][!//
  { ETHIF_NO_ETHSWTINDENDIDXOFPHYSLAYERINITELEMS, ETHIF_NO_ETHSWTINDSTARTIDXOFPHYSLAYERINITELEMS, [!"$trcv_idx_str"!] }[!IF "num:i($ic_idx + 1) < $ethif_ctrl_cnt"!],[!ENDIF!]
  [!VAR "ic_idx" = "num:i($ic_idx + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_PhysLayerModeElemsType, ETHIF_CONST) EthIf_PhysLayerModeElems[[!"$ethif_ctrl_cnt"!]] = {
[!VAR "ic_idx" = "0"!][!//
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
  [!VAR "trcv_idx_str" = "'ETHIF_NO_ETHTRCVIDXOFPHYSLAYERMODEELEMS'"!][!//
  [!IF "node:exists(EthIfTransceiverRef) and string(EthIfTransceiverRef) != ''"!][!//
    [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_trcv_keys", "p_key" = "string(EthIfTransceiverRef)"!][!//
    [!IF "$ethif_found_idx >= 0"!][!VAR "trcv_idx_str" = "concat(num:i($ethif_found_idx), 'u')"!][!ENDIF!][!//
  [!ENDIF!][!//
  { [!"$trcv_idx_str"!], ETHIF_NO_PORTGROUPIDXOFPHYSLAYERMODEELEMS }[!IF "num:i($ic_idx + 1) < $ethif_ctrl_cnt"!],[!ENDIF!]
  [!VAR "ic_idx" = "num:i($ic_idx + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_rx_fn_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_RxIndFctPtrType, ETHIF_CONST) EthIf_RxIndications[[!"$ethif_rx_fn_cnt"!]] = {
[!VAR "r_idx" = "0"!][!//
[!LOOP "text:split($ethif_rx_fn_keys, '|')"!][!//
[!IF ". != ''"!][!//
  [!"."!][!IF "num:i($r_idx + 1) < $ethif_rx_fn_cnt"!],[!ENDIF!]
  [!VAR "r_idx" = "num:i($r_idx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_rx_ind_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_RxIndicationsIndType, ETHIF_CONST) EthIf_RxIndicationsInd[[!"$ethif_rx_ind_cnt"!]] = {
[!VAR "ri_emitted" = "0"!][!//
[!LOOP "node:order(as:modconf('EthIf')/EthIfConfigSet/EthIfFrameOwnerConfig/*, 'EthIfOwner')"!][!//
  [!VAR "u_name" = "node:name(.)"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfRxIndicationConfig/*"!][!//
    [!CALL "EthIf_LastSegment", "p_path" = "string(EthIfFrameOwnerConfigRef)"!][!//
    [!IF "$ethif_last_seg = $u_name"!][!//
      [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_rx_fn_keys", "p_key" = "string(EthIfRxIndicationFunction)"!][!//
  [!"num:i($ethif_found_idx)"!]u[!IF "num:i($ri_emitted + 1) < $ethif_rx_ind_cnt"!],[!ENDIF!]
      [!VAR "ri_emitted" = "num:i($ri_emitted + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_tx_fn_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_TxConfFctPtrType, ETHIF_CONST) EthIf_TxConfirmations[[!"$ethif_tx_fn_cnt"!]] = {
[!VAR "t_idx" = "0"!][!//
[!LOOP "text:split($ethif_tx_fn_keys, '|')"!][!//
[!IF ". != ''"!][!//
  [!"."!][!IF "num:i($t_idx + 1) < $ethif_tx_fn_cnt"!],[!ENDIF!]
  [!VAR "t_idx" = "num:i($t_idx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_tx_conf_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_TxConfirmationsIndType, ETHIF_CONST) EthIf_TxConfirmationsInd[[!"$ethif_tx_conf_cnt"!]] = {
[!VAR "ti_emitted" = "0"!][!//
[!LOOP "node:order(as:modconf('EthIf')/EthIfConfigSet/EthIfFrameOwnerConfig/*, 'EthIfOwner')"!][!//
  [!VAR "u_name" = "node:name(.)"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfTxConfirmationConfig/*"!][!//
    [!CALL "EthIf_LastSegment", "p_path" = "string(EthIfFrameOwnerConfigRef)"!][!//
    [!IF "$ethif_last_seg = $u_name"!][!//
      [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_tx_fn_keys", "p_key" = "string(EthIfTxConfirmationFunction)"!][!//
  [!"num:i($ethif_found_idx)"!]u[!IF "num:i($ti_emitted + 1) < $ethif_tx_conf_cnt"!],[!ENDIF!]
      [!VAR "ti_emitted" = "num:i($ti_emitted + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_user_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_UserType, ETHIF_CONST) EthIf_User[[!"$ethif_user_cnt"!]] = {
[!VAR "u_idx" = "0"!][!//
[!VAR "ri_off" = "0"!][!//
[!VAR "ti_off" = "0"!][!//
[!LOOP "node:order(as:modconf('EthIf')/EthIfConfigSet/EthIfFrameOwnerConfig/*, 'EthIfOwner')"!][!//
  [!VAR "u_name" = "node:name(.)"!][!//
  [!CALL "EthIf_NormalizeHex4", "p_val" = "EthIfFrameType"!][!//
  [!VAR "u_ri_cnt" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfRxIndicationConfig/*"!][!//
    [!CALL "EthIf_LastSegment", "p_path" = "string(EthIfFrameOwnerConfigRef)"!][!//
    [!IF "$ethif_last_seg = $u_name"!][!VAR "u_ri_cnt" = "num:i($u_ri_cnt + 1)"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "u_ti_cnt" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfTxConfirmationConfig/*"!][!//
    [!CALL "EthIf_LastSegment", "p_path" = "string(EthIfFrameOwnerConfigRef)"!][!//
    [!IF "$ethif_last_seg = $u_name"!][!VAR "u_ti_cnt" = "num:i($u_ti_cnt + 1)"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!IF "$u_ri_cnt > 0"!][!//
    [!VAR "ri_s" = "concat(num:i($ri_off), 'u')"!][!//
    [!VAR "ri_e" = "concat(num:i($ri_off + $u_ri_cnt), 'u')"!][!//
    [!VAR "ri_off" = "num:i($ri_off + $u_ri_cnt)"!][!//
  [!ELSE!][!//
    [!VAR "ri_s" = "'ETHIF_NO_RXINDICATIONSINDSTARTIDXOFUSER'"!][!//
    [!VAR "ri_e" = "'ETHIF_NO_RXINDICATIONSINDENDIDXOFUSER'"!][!//
  [!ENDIF!][!//
  [!IF "$u_ti_cnt > 0"!][!//
    [!VAR "ti_s" = "concat(num:i($ti_off), 'u')"!][!//
    [!VAR "ti_e" = "concat(num:i($ti_off + $u_ti_cnt), 'u')"!][!//
    [!VAR "ti_off" = "num:i($ti_off + $u_ti_cnt)"!][!//
  [!ELSE!][!//
    [!VAR "ti_s" = "'ETHIF_NO_TXCONFIRMATIONSINDSTARTIDXOFUSER'"!][!//
    [!VAR "ti_e" = "'ETHIF_NO_TXCONFIRMATIONSINDENDIDXOFUSER'"!][!//
  [!ENDIF!][!//
  { [!"$ethif_hex4"!], [!"$ri_e"!], [!"$ri_s"!], [!"$ti_e"!], [!"$ti_s"!] }[!IF "num:i($u_idx + 1) < $ethif_user_cnt"!],[!ENDIF!]
  [!VAR "u_idx" = "num:i($u_idx + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_wakeup_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_WakeupMapType, ETHIF_CONST) EthIf_WakeupMap[[!"$ethif_wakeup_cnt"!]] = {
[!VAR "w_idx" = "0"!][!//
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfWakeupMap/*"!][!//
  [!VAR "w_trcv_idx" = "0"!][!//
  [!IF "node:exists(EthIfTransceiverRef)"!][!//
    [!CALL "EthIf_IndexInPipe", "p_list" = "$ethif_trcv_keys", "p_key" = "string(EthIfTransceiverRef)"!][!//
    [!IF "$ethif_found_idx >= 0"!][!VAR "w_trcv_idx" = "$ethif_found_idx"!][!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "w_src" = "'0u'"!][!//
  [!IF "node:exists(EthIfEcuMWakeupSourceRef) and string(EthIfEcuMWakeupSourceRef) != ''"!][!//
    [!CALL "EthIf_LastSegment", "p_path" = "string(EthIfEcuMWakeupSourceRef)"!][!//
    [!VAR "w_src" = "concat('EcuMConf_EcuMWakeupSource_', $ethif_last_seg)"!][!//
  [!ENDIF!][!//
  { [!"num:i($w_trcv_idx)"!]u, [!"$w_src"!] }[!IF "num:i($w_idx + 1) < $ethif_wakeup_cnt"!],[!ENDIF!]
  [!VAR "w_idx" = "num:i($w_idx + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_eth_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthCtrlInitCntType, ETHIF_VAR_NO_INIT) EthIf_EthCtrlInitCnt[[!"$ethif_eth_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthCtrlModeCntType, ETHIF_VAR_NO_INIT) EthIf_EthCtrlModeCnt[[!"$ethif_eth_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_rx_frame_cnt_size > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthCtrlRxFrameCntType, ETHIF_VAR_NO_INIT) EthIf_EthCtrlRxFrameCnt[[!"$ethif_rx_frame_cnt_size"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(Eth_ModeType, ETHIF_VAR_NO_INIT) EthIf_EthCtrlState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthIfCtrlInitStateType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlInitState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthIfCtrlLinkCountType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlLinkCount[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthIfCtrlLinkStateType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlLinkState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(Eth_ModeType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlMode[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthIfCtrlRxStatsType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlRxStats[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthIfCtrlTxStatsType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlTxStats[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthIfMeasurementDataType, ETHIF_VAR_NO_INIT) EthIf_EthIfMeasurementData[1];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(Eth_ModeType, ETHIF_VAR_NO_INIT) EthIf_EthIfSwtPortGroupState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_trcv_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthTrcvInitCntType, ETHIF_VAR_NO_INIT) EthIf_EthTrcvInitCnt[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_PhyElemLinkStateType, ETHIF_VAR_NO_INIT) EthIf_EthTrcvLinkState[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_EthTrcvModeCntType, ETHIF_VAR_NO_INIT) EthIf_EthTrcvModeCnt[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(Eth_ModeType, ETHIF_VAR_NO_INIT) EthIf_EthTrcvState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_InitLockedType, ETHIF_VAR_NO_INIT) EthIf_InitLocked;
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_MainFuncStateDecoupleFreqCntType, ETHIF_VAR_NO_INIT) EthIf_MainFuncStateDecoupleFreqCnt;
#define ETHIF_STOP_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_ModeChangeLockedType, ETHIF_VAR_NO_INIT) EthIf_ModeChangeLocked;
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_PortStartupActiveTimeCounterType, ETHIF_VAR_NO_INIT) EthIf_PortStartupActiveTimeCounter;
#define ETHIF_STOP_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_PortStartupActiveTimerActiveType, ETHIF_VAR_NO_INIT) EthIf_PortStartupActiveTimerActive;
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHIF_START_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_SignalQualityDecoupleFreqCntType, ETHIF_VAR_NO_INIT) EthIf_SignalQualityDecoupleFreqCnt;
#define ETHIF_STOP_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$ethif_trcv_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_SignalQualityResultType, ETHIF_VAR_NO_INIT) EthIf_SignalQualityResult[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_eth_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_SrcMacAddrBufferType, ETHIF_VAR_NO_INIT) EthIf_SrcMacAddrBuffer[[!"$ethif_eth_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$ethif_tx_ctx_total > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthIf_TxContextUType, ETHIF_VAR_NO_INIT) EthIf_TxContext;
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthIf_PCConfigsType, ETHIF_CONST) EthIf_PCConfig = {
  { /* Index: 0 Keys: [Config] */
      [!IF "$ethif_eth_ctrl_cnt > 0"!]EthIf_EthCtrl[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_eth_ctrl_cnt > 0"!]EthIf_EthCtrlInitCnt[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_eth_ctrl_cnt > 0"!]EthIf_EthCtrlModeCnt[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_rx_frame_cnt_size > 0"!]EthIf_EthCtrlRxFrameCnt[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthCtrlState[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_eth_drv_cnt > 0"!]EthIf_EthDrvApi[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthIfCtrl[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthIfCtrlInitState[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthIfCtrlLinkCount[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthIfCtrlLinkState[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthIfCtrlMode[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_of_trcv_cnt > 0"!]EthIf_EthIfCtrlOfEthTrcvInd[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthIfCtrlRxStats[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthIfCtrlTxStats[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , EthIf_EthIfMeasurementData
    , [!IF "$ethif_phys_cnt > 0"!]EthIf_EthIfPhysCtrlCfg[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthIfSwtPortGroupState[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , [!IF "$ethif_trcv_cnt > 0"!]EthIf_EthTrcv[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_trcv_drv_cnt > 0"!]EthIf_EthTrcvDrvApi[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_trcv_cnt > 0"!]EthIf_EthTrcvInitCnt[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_trcv_cnt > 0"!]EthIf_EthTrcvLinkState[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_trcv_cnt > 0"!]EthIf_EthTrcvModeCnt[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_EthTrcvState[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , NULL_PTR
    , (&(EthIf_InitLocked))
    , [!IF "$ethif_link_chg_cnt > 0"!]EthIf_LinkStateChgIndications[!ELSE!]NULL_PTR[!ENDIF!]
    , (&(EthIf_MainFuncStateDecoupleFreqCnt))
    , NULL_PTR
    , NULL_PTR
    , (&(EthIf_ModeChangeLocked))
    , NULL_PTR
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_PhysLayerInitElems[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_ctrl_cnt > 0"!]EthIf_PhysLayerModeElems[!ELSE!]NULL_PTR[!ENDIF!]
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , NULL_PTR
    , (&(EthIf_PortStartupActiveTimeCounter))
    , (&(EthIf_PortStartupActiveTimerActive))
    , [!IF "$ethif_rx_fn_cnt > 0"!]EthIf_RxIndications[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_rx_ind_cnt > 0"!]EthIf_RxIndicationsInd[!ELSE!]NULL_PTR[!ENDIF!]
    , (&(EthIf_SignalQualityDecoupleFreqCnt))
    , [!IF "$ethif_trcv_cnt > 0"!]EthIf_SignalQualityResult[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_eth_ctrl_cnt > 0"!]EthIf_SrcMacAddrBuffer[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_tx_fn_cnt > 0"!]EthIf_TxConfirmations[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_tx_conf_cnt > 0"!]EthIf_TxConfirmationsInd[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_tx_ctx_total > 0"!]EthIf_TxContext.raw[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_user_cnt > 0"!]EthIf_User[!ELSE!]NULL_PTR[!ENDIF!]
    , [!IF "$ethif_wakeup_cnt > 0"!]EthIf_WakeupMap[!ELSE!]NULL_PTR[!ENDIF!]
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!][!//
    , [!"num:i($ethif_set_ctrl_timeout)"!]u
[!ENDIF!][!//
    , [!"num:i($ethif_link_reload)"!]u
    , [!"num:i($ethif_max_frame_rx)"!]u
    , [!"num:i($ethif_max_tx_buf)"!]u
    , [!"num:i($ethif_port_startup_freq)"!]u
    , [!"num:i($ethif_sigq_reload)"!]u
    , [!"num:i($ethif_eth_ctrl_cnt)"!]u
    , [!"num:i($ethif_rx_frame_cnt_size)"!]u
    , [!"num:i($ethif_eth_drv_cnt)"!]u
    , 0u
    , [!"num:i($ethif_ctrl_cnt)"!]u
    , [!"num:i($ethif_ctrl_of_trcv_cnt)"!]u
    , 0u
    , 0u
    , 0u
    , 0u
    , 0u
    , 0u
    , 0u
    , 1u
    , [!"num:i($ethif_phys_cnt)"!]u
    , 0u
    , 0u
    , 0u
    , 0u
    , 0u
    , 0u
    , 0u
    , [!"num:i($ethif_trcv_cnt)"!]u
    , [!"num:i($ethif_trcv_drv_cnt)"!]u
    , 0u
    , 0u
    , [!"num:i($ethif_link_chg_cnt)"!]u
    , 0u
    , 0u
    , 0u
    , [!"num:i($ethif_ctrl_cnt)"!]u
    , [!"num:i($ethif_ctrl_cnt)"!]u
    , 0u
    , 0u
    , [!"num:i($ethif_rx_fn_cnt)"!]u
    , [!"num:i($ethif_rx_ind_cnt)"!]u
    , [!"num:i($ethif_tx_fn_cnt)"!]u
    , [!"num:i($ethif_tx_conf_cnt)"!]u
    , [!"num:i($ethif_tx_ctx_total)"!]u
    , [!"num:i($ethif_user_cnt)"!]u
    , [!"num:i($ethif_wakeup_cnt)"!]u
  }
};
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA (NOT COMSTACKLIB GENERATED)
**********************************************************************************************************************/
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
P2CONST(EthIf_ConfigType, ETHIF_VAR_NO_INIT, ETHIF_INIT_DATA) EthIf_ConfigDataPtr;
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  END OF FILE: EthIf_Lcfg.c
 *********************************************************************************************************************/
