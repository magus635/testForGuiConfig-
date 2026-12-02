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

/* Rule: ESH_WaitToShutdown (Id: 9, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_WaitToShutdown(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_PostRun (Id: 4, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_PostRun(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_PostRunNested (Id: 5, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_PostRunNested(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_PostRunToPrepNested (Id: 6, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_PostRunToPrepNested(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_InitToWakeup (Id: 3, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_InitToWakeup(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_RunToPostRun (Id: 8, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_RunToPostRun(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_WakeupToRun (Id: 12, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_WakeupToRun(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_PrepToWait (Id: 7, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_PrepToWait(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_WaitToWakeup (Id: 10, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_WaitToWakeup(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: ESH_WakeupToPrep (Id: 11, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_ESH_WakeupToPrep(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: CC_CN_MotorDomain_7dbd6036_TX (Id: 2, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_CC_CN_MotorDomain_7dbd6036_TX(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: CC_CN_MotorDomain_7dbd6036_RX_DM (Id: 1, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_CC_CN_MotorDomain_7dbd6036_RX_DM(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}
/* Rule: CC_CN_MotorDomain_7dbd6036_RX (Id: 0, InitState: BSWM_FALSE) */
static FUNC(BswM_HandleType, BSWM_CODE) BswM_Rule_CC_CN_MotorDomain_7dbd6036_RX(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return BSWM_NO_ACTIONLIST(partitionIdx);
}

/* ActionList: ESH_AL_WaitForNvMToShutdown (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_WaitForNvMToShutdown(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_RunToPostRun (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_RunToPostRun(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_ExitPostRun (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_ExitPostRun(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_ESH_PostRunToPrepCheck (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_ESH_PostRunToPrepCheck(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_PostRunToPrepShutdown (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_PostRunToPrepShutdown(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_PostRunToRun (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_PostRunToRun(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_InitToWakeup (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_InitToWakeup(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_WakeupToRun (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_WakeupToRun(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_PrepShutdownToWaitForNvM (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_PrepShutdownToWaitForNvM(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_WaitForNvMWakeup (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_WaitForNvMWakeup(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: ESH_AL_WakeupToPrep (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_ESH_AL_WakeupToPrep(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: INIT_AL_Initialize (Execution: BSWM_CONDITION) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_INIT_AL_Initialize(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: CC_AL_CN_MotorDomain_7dbd6036_TX_Disable (Execution: BSWM_TRIGGER) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_CC_AL_CN_MotorDomain_7dbd6036_TX_Disable(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: CC_AL_CN_MotorDomain_7dbd6036_TX_EnableNoinit (Execution: BSWM_TRIGGER) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_CC_AL_CN_MotorDomain_7dbd6036_TX_EnableNoinit(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: CC_AL_CN_MotorDomain_7dbd6036_Disable_DM (Execution: BSWM_TRIGGER) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_CC_AL_CN_MotorDomain_7dbd6036_Disable_DM(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: CC_AL_CN_MotorDomain_7dbd6036_Enable_DM (Execution: BSWM_TRIGGER) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_CC_AL_CN_MotorDomain_7dbd6036_Enable_DM(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: CC_AL_CN_MotorDomain_7dbd6036_RX_Disable (Execution: BSWM_TRIGGER) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_CC_AL_CN_MotorDomain_7dbd6036_RX_Disable(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}
/* ActionList: CC_AL_CN_MotorDomain_7dbd6036_RX_EnableNoinit (Execution: BSWM_TRIGGER) */
static FUNC(Std_ReturnType, BSWM_CODE) BswM_ActionList_CC_AL_CN_MotorDomain_7dbd6036_RX_EnableNoinit(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx)
{
  BSWM_DUMMY_STATEMENT(partitionIdx);
  return E_OK;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  END OF FILE: BswM_Lcfg.c
 *********************************************************************************************************************/
