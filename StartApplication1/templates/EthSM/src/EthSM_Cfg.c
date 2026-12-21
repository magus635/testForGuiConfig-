[!INCLUDE "../EthSM_Common.m"!][!//
[!CALL "EthSM_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: EthSM_Cfg.c
 *            Module: EthSM
 *         Generator: Pure EB Template (Ccl_AsrSmEth 7.0.0)
 *********************************************************************************************************************/

#define ETHSM_CFG_SOURCE

/**********************************************************************************************************************
 * MISRA JUSTIFICATION
 *********************************************************************************************************************/
/* PRQA S 0779 EOF */ /* MD_MSR_Rule5.2 */

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "EthSM_Types.h"

/**********************************************************************************************************************
  LOCAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA PROTOTYPES
**********************************************************************************************************************/


/**********************************************************************************************************************
  LOCAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA
**********************************************************************************************************************/


/**********************************************************************************************************************
  GLOBAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!IF "$ethsm_ch_has_struct = 'true'"!][!//
#define ETHSM_START_SEC_CONST_UNSPECIFIED
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthSM_ChannelConfigType, ETHSM_CONST) EthSM_ChannelConfig[[!"num:i($ethsm_net_cnt)"!]] = {
[!VAR "ni" = "num:i(0)"!][!//
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMComMNetworkHandleRef)"!][!//
  [!VAR "n_comm" = "concat('ComMConf_ComMChannel_', $ethsm_last_seg)"!][!//
  [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMEthIfControllerRef)"!][!//
  [!VAR "n_ctrl" = "concat('((EthSM_EthIfControllerOfChannelConfigType)EthIfConf_EthIfController_', $ethsm_last_seg, ')')"!][!//
  [!VAR "n_to_cyc" = "num:i(num:i(number(EthSMConfirmationTimeout) * 1000.0 + 0.5) div $ethsm_period_ms)"!][!//
  [!VAR "n_ret_i" = "num:i(0)"!][!//
  [!IF "node:exists(EthSMMaxNumRetry)"!][!VAR "n_ret_i" = "num:i(EthSMMaxNumRetry)"!][!ENDIF!][!//
  [!VAR "n_stk" = "concat('ETHSM_STACK_TYPE_', translate(string(EthSMStackType), 'abcdefghijklmnopqrstuvwxyz', 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'))"!][!//
  [!VAR "n_ldem" = "'DEM_EVENT_INVALID'"!][!//
  [!IF "$ethsm_link_dem_en = 'STD_ON' and node:exists(EthSMDemEventParameterRefs/ETHSM_E_LINK_DOWN)"!][!//
    [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMDemEventParameterRefs/ETHSM_E_LINK_DOWN)"!][!//
    [!VAR "n_ldem" = "concat('((EthSM_LinkDownDemEnabledOfChannelConfigType)DemConf_DemEventParameter_', $ethsm_last_seg, ')')"!][!//
  [!ENDIF!][!//
  [!VAR "n_tdem" = "'DEM_EVENT_INVALID'"!][!//
  [!IF "$ethsm_to_dem_en = 'STD_ON' and node:exists(EthSMDemEventParameterRefs/ETHSM_E_TIMEOUT)"!][!//
    [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMDemEventParameterRefs/ETHSM_E_TIMEOUT)"!][!//
    [!VAR "n_tdem" = "concat('((EthSM_TimeoutDemEnabledOfChannelConfigType)DemConf_DemEventParameter_', $ethsm_last_seg, ')')"!][!//
  [!ENDIF!][!//
  [!VAR "row" = "''"!][!//
  [!IF "$ethsm_eq_comm = 'false'"!][!VAR "row" = "concat($row, $n_comm, ', ')"!][!ENDIF!][!//
  [!IF "$ethsm_eq_to = 'false'"!][!VAR "row" = "concat($row, num:i($n_to_cyc), 'u, ')"!][!ENDIF!][!//
  [!IF "$ethsm_eq_ctrl = 'false'"!][!VAR "row" = "concat($row, $n_ctrl, ', ')"!][!ENDIF!][!//
  [!IF "$ethsm_link_dem_en = 'STD_ON' and $ethsm_eq_ldem = 'false'"!][!VAR "row" = "concat($row, $n_ldem, ', ')"!][!ENDIF!][!//
  [!IF "$ethsm_eq_ret = 'false'"!][!VAR "row" = "concat($row, num:i($n_ret_i), 'u, ')"!][!ENDIF!][!//
  [!IF "$ethsm_eq_stk = 'false'"!][!VAR "row" = "concat($row, $n_stk, ', ')"!][!ENDIF!][!//
  [!IF "$ethsm_to_dem_en = 'STD_ON' and $ethsm_eq_tdem = 'false'"!][!VAR "row" = "concat($row, $n_tdem, ', ')"!][!ENDIF!][!//
  [!VAR "row_clean" = "substring($row, 1, string-length($row) - 2)"!][!//
  { [!"$row_clean"!] }[!IF "num:i($ni + 1) < $ethsm_net_cnt"!],[!ENDIF!]
  [!VAR "ni" = "num:i($ni + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHSM_STOP_SEC_CONST_UNSPECIFIED
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$ethsm_eq_comm_idx = 'false'"!][!//
#define ETHSM_START_SEC_CONST_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthSM_NetIdxByComMNetwHndType, ETHSM_CONST) EthSM_NetIdxByComMNetwHnd[[!"num:i($ethsm_comm_cnt)"!]] = {
[!VAR "ci" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('ComM')/ComMConfigSet/ComMChannel/*, 'ComMChannelId')"!][!//
  [!VAR "ch_name" = "node:name(.)"!][!//
  [!VAR "mapped_idx" = "'ETHSM_NO_NETIDXBYCOMMNETWHND'"!][!//
  [!VAR "scan_i" = "num:i(0)"!][!//
  [!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
    [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMComMNetworkHandleRef)"!][!//
    [!IF "$ethsm_last_seg = $ch_name"!][!VAR "mapped_idx" = "concat(num:i($scan_i), 'u')"!][!ENDIF!][!//
    [!VAR "scan_i" = "num:i($scan_i + 1)"!][!//
  [!ENDLOOP!][!//
  [!"$mapped_idx"!][!IF "num:i($ci + 1) < $ethsm_comm_cnt"!],[!ENDIF!]
  [!VAR "ci" = "num:i($ci + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHSM_STOP_SEC_CONST_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$ethsm_eq_ethif_idx = 'false'"!][!//
#define ETHSM_START_SEC_CONST_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
CONST(EthSM_NetIdxByEthIfCtrlIdxType, ETHSM_CONST) EthSM_NetIdxByEthIfCtrlIdx[[!"num:i($ethsm_ethif_cnt)"!]] = {
[!VAR "ei" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('EthIf')/EthIfConfigSet/EthIfController/*, 'EthIfCtrlIdx')"!][!//
  [!VAR "ec_name" = "node:name(.)"!][!//
  [!VAR "mapped_idx" = "'ETHSM_NO_NETIDXBYETHIFCTRLIDX'"!][!//
  [!VAR "scan_i" = "num:i(0)"!][!//
  [!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
    [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMEthIfControllerRef)"!][!//
    [!IF "$ethsm_last_seg = $ec_name"!][!VAR "mapped_idx" = "concat(num:i($scan_i), 'u')"!][!ENDIF!][!//
    [!VAR "scan_i" = "num:i($scan_i + 1)"!][!//
  [!ENDLOOP!][!//
  [!"$mapped_idx"!][!IF "num:i($ei + 1) < $ethsm_ethif_cnt"!],[!ENDIF!]
  [!VAR "ei" = "num:i($ei + 1)"!][!//
[!ENDLOOP!][!//
};
#define ETHSM_STOP_SEC_CONST_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
#define ETHSM_START_SEC_VAR_CLEARED_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_InitializedType, ETHSM_VAR_CLEARED) EthSM_Initialized;
#define ETHSM_STOP_SEC_VAR_CLEARED_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_LastReportedStateUType, ETHSM_VAR_NO_INIT) EthSM_LastReportedState;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_ModeUType, ETHSM_VAR_NO_INIT) EthSM_Mode;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_RequestedModeUType, ETHSM_VAR_NO_INIT) EthSM_RequestedMode;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_RetriesLeftUType, ETHSM_VAR_NO_INIT) EthSM_RetriesLeft;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_16
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_RetryTimerUType, ETHSM_VAR_NO_INIT) EthSM_RetryTimer;
#define ETHSM_STOP_SEC_VAR_NO_INIT_16
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_StateUType, ETHSM_VAR_NO_INIT) EthSM_State;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_TcpIpStateUType, ETHSM_VAR_NO_INIT) EthSM_TcpIpState;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_TimeoutOccuredUType, ETHSM_VAR_NO_INIT) EthSM_TimeoutOccured;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
VAR(EthSM_TrcvLinkStateUType, ETHSM_VAR_NO_INIT) EthSM_TrcvLinkState;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */



/**********************************************************************************************************************
  GLOBAL FUNCTIONS
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTIONS
**********************************************************************************************************************/


/**********************************************************************************************************************
 *  END OF FILE: EthSM_Cfg.c
 *********************************************************************************************************************/
