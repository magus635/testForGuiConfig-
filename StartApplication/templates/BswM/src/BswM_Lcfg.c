[!SELECT "as:modconf('BswM')[1]"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: BswM_Lcfg.c
 *            Module: BswM
 *         Generator: AUTOSAR BSW Configurator (EB Template - aligned with SysService_Asr4BswMCfg5.jar)
 *********************************************************************************************************************/

#define BSWM_LCFG_SOURCE

/* -----------------------------------------------------------------------------
    &&&~ INCLUDE
 ----------------------------------------------------------------------------- */
/* PRQA S 0857 EOF */ /* MD_MSR_1.1_857 */
#include "BswM.h"
#include "BswM_Private_Cfg.h"
#include "SchM_BswM.h"

/**********************************************************************************************************************
 *  GLOBAL DATA
 **********************************************************************************************************************/
#define BSWM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "BswM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

VAR(boolean, BSWM_VAR_NO_INIT) BswM_PreInitialized = FALSE;

#define BSWM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "BswM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  LOCAL FUNCTIONS
 **********************************************************************************************************************/
#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!LOOP "BswMConfig/*"!][!//
[!IF "node:exists(BswMArbitration/BswMRule)"!][!//
[!LOOP "BswMArbitration/BswMRule/*"!][!//
/* Rule: [!"@name"!] (Id: [!"BswMRuleId"!], InitState: [!"BswMRuleInitState"!]) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_[!"@name"!](BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
[!ENDLOOP!][!//
[!ENDIF!][!//

[!IF "node:exists(BswMModeControl/BswMActionList)"!][!//
[!LOOP "BswMModeControl/BswMActionList/*"!][!//
/* ActionList: [!"@name"!] (Execution: [!"BswMActionListExecution"!]) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_[!"@name"!](BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  END OF FILE: BswM_Lcfg.c
 *********************************************************************************************************************/
[!ENDSELECT!][!//
