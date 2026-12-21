[!INCLUDE "../EthIf_Common.m"!][!//
[!CALL "EthIf_CollectModel"!][!//
[!INCLUDE "../EthIf_Csl.m"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: EthIf_GenTypes.h
 *            Module: EthIf
 *         Generator: Pure EB Template (If_AsrIfEth 18.07.03)
 *********************************************************************************************************************/

#if !defined (ETHIF_GENTYPES_H)
# define ETHIF_GENTYPES_H

/* PRQA S 0857 EOF */ /* MD_MSR_1.1_857 */
/* PRQA S 0777 EOF */ /* MD_MSR_5.1_777 */
/* PRQA S 0779 EOF */ /* MD_MSR_5.1_779 */

/**********************************************************************************************************************
 *  INCLUDE
 *********************************************************************************************************************/
/* \trace SPEC-2393859 */
# include "EthIf_Cfg.h"
# include "EthIf_HwTypes.h"

/*********************************************************************************************************
 * Dynamic includes depending on configuration
 *********************************************************************************************************/
[!IF "node:exists(as:modconf('EcuM'))"!][!//
# include "EcuM_Generated_Types.h"
[!ENDIF!][!//

[!CALL "EthIf_EmitGenTypesBody"!][!//

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
[!IF "$ethif_eth_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_EthCtrlType, ETHIF_CONST) EthIf_EthCtrl[[!"$ethif_eth_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_eth_drv_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_EthDrvApiType, ETHIF_CONST) EthIf_EthDrvApi[[!"$ethif_eth_drv_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_EthIfCtrlType, ETHIF_CONST) EthIf_EthIfCtrl[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_ctrl_of_trcv_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_EthIfCtrlOfEthTrcvIndType, ETHIF_CONST) EthIf_EthIfCtrlOfEthTrcvInd[[!"$ethif_ctrl_of_trcv_cnt"!]];
#define ETHIF_STOP_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_phys_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_EthIfPhysCtrlCfgType, ETHIF_CONST) EthIf_EthIfPhysCtrlCfg[[!"$ethif_phys_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_trcv_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_EthTrcvType, ETHIF_CONST) EthIf_EthTrcv[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_trcv_drv_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_EthTrcvDrvApiType, ETHIF_CONST) EthIf_EthTrcvDrvApi[[!"$ethif_trcv_drv_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_link_chg_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_LinkStateChgIndFctPtrType, ETHIF_CONST) EthIf_LinkStateChgIndications[[!"$ethif_link_chg_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_PhysLayerInitElemsType, ETHIF_CONST) EthIf_PhysLayerInitElems[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_PhysLayerModeElemsType, ETHIF_CONST) EthIf_PhysLayerModeElems[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_rx_ind_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_RxIndFctPtrType, ETHIF_CONST) EthIf_RxIndications[[!"$ethif_rx_ind_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_RxIndicationsIndType, ETHIF_CONST) EthIf_RxIndicationsInd[[!"$ethif_rx_ind_cnt"!]];
#define ETHIF_STOP_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_tx_conf_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_TxConfFctPtrType, ETHIF_CONST) EthIf_TxConfirmations[[!"$ethif_tx_conf_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_TxConfirmationsIndType, ETHIF_CONST) EthIf_TxConfirmationsInd[[!"$ethif_tx_conf_cnt"!]];
#define ETHIF_STOP_SEC_CONST_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_user_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_UserType, ETHIF_CONST) EthIf_User[[!"$ethif_user_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_wakeup_cnt > 0"!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_WakeupMapType, ETHIF_CONST) EthIf_WakeupMap[[!"$ethif_wakeup_cnt"!]];
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_eth_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthCtrlInitCntType, ETHIF_VAR_NO_INIT) EthIf_EthCtrlInitCnt[[!"$ethif_eth_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthCtrlModeCntType, ETHIF_VAR_NO_INIT) EthIf_EthCtrlModeCnt[[!"$ethif_eth_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_rx_frame_cnt_size > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthCtrlRxFrameCntType, ETHIF_VAR_NO_INIT) EthIf_EthCtrlRxFrameCnt[[!"$ethif_rx_frame_cnt_size"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(Eth_ModeType, ETHIF_VAR_NO_INIT) EthIf_EthCtrlState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthIfCtrlInitStateType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlInitState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthIfCtrlLinkCountType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlLinkCount[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthIfCtrlLinkStateType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlLinkState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(Eth_ModeType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlMode[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthIfCtrlRxStatsType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlRxStats[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthIfCtrlTxStatsType, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlTxStats[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthIfMeasurementDataType, ETHIF_VAR_NO_INIT) EthIf_EthIfMeasurementData[1];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(Eth_ModeType, ETHIF_VAR_NO_INIT) EthIf_EthIfSwtPortGroupState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_trcv_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthTrcvInitCntType, ETHIF_VAR_NO_INIT) EthIf_EthTrcvInitCnt[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_PhyElemLinkStateType, ETHIF_VAR_NO_INIT) EthIf_EthTrcvLinkState[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_EthTrcvModeCntType, ETHIF_VAR_NO_INIT) EthIf_EthTrcvModeCnt[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(Eth_ModeType, ETHIF_VAR_NO_INIT) EthIf_EthTrcvState[[!"$ethif_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_InitLockedType, ETHIF_VAR_NO_INIT) EthIf_InitLocked;
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_MainFuncStateDecoupleFreqCntType, ETHIF_VAR_NO_INIT) EthIf_MainFuncStateDecoupleFreqCnt;
#define ETHIF_STOP_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_ModeChangeLockedType, ETHIF_VAR_NO_INIT) EthIf_ModeChangeLocked;
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_PortStartupActiveTimeCounterType, ETHIF_VAR_NO_INIT) EthIf_PortStartupActiveTimeCounter;
#define ETHIF_STOP_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_PortStartupActiveTimerActiveType, ETHIF_VAR_NO_INIT) EthIf_PortStartupActiveTimerActive;
#define ETHIF_STOP_SEC_VAR_NO_INIT_8
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
#define ETHIF_START_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_SignalQualityDecoupleFreqCntType, ETHIF_VAR_NO_INIT) EthIf_SignalQualityDecoupleFreqCnt;
#define ETHIF_STOP_SEC_VAR_NO_INIT_16
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!IF "$ethif_trcv_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_SignalQualityResultType, ETHIF_VAR_NO_INIT) EthIf_SignalQualityResult[[!"$ethif_trcv_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_eth_ctrl_cnt > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_SrcMacAddrBufferType, ETHIF_VAR_NO_INIT) EthIf_SrcMacAddrBuffer[[!"$ethif_eth_ctrl_cnt"!]];
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$ethif_tx_ctx_total > 0"!][!//
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthIf_TxContextUType, ETHIF_VAR_NO_INIT) EthIf_TxContext;
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//
#define ETHIF_START_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthIf_PCConfigsType, ETHIF_CONST) EthIf_PCConfig;
#define ETHIF_STOP_SEC_CONST_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#endif /* ETHIF_GENTYPES_H */

/**********************************************************************************************************************
 *  END OF FILE: EthIf_GenTypes.h
 *********************************************************************************************************************/
