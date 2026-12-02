/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte.c
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  RTE core lifecycle, SchM timing control, and shared SchM functions
 *********************************************************************************************************************/

#define RTE_CORE

#include "Rte.h"
#include "Rte_Main.h"
#include "Rte_Cfg.h"
#include "Rte_Cbk.h"
#include "Rte_Type.h"
#include "Os.h"
#include "SchM_BswM.h"
#include "SchM_CanIf.h"
#include "SchM_CanSM.h"
#include "SchM_CanTp.h"
#include "SchM_CanTrcv_30_Tle9255.h"
#include "SchM_Com.h"
#include "SchM_ComM.h"
#include "SchM_Dcm.h"
#include "SchM_Det.h"
#include "SchM_EcuM.h"
#include "SchM_PduR.h"
#include "Components/Rte_BswM.h"
#include "Components/Rte_ComM.h"
#include "Components/Rte_Dcm.h"
#include "Components/Rte_Det.h"
#include "Components/Rte_EcuM.h"
#include "Components/Rte_McuComplexDrvComponent.h"
#include "Components/Rte_McuFaultDetectionComponent.h"
#include "Components/Rte_McuFsmComponent.h"
#include "Components/Rte_McuIocCore0Component.h"
#include "Components/Rte_McuIocCore1Component.h"
#include "Components/Rte_McuOptCapabilityComponent.h"
#include "Components/Rte_McuSafetyCheckComponent.h"
#include "Components/Rte_McuSampleProcessingComponent.h"
#include "Components/Rte_Os_OsCore0_swc.h"
#include "Components/Rte_Os_OsCore1_swc.h"

#define RTE_STATE_UNINIT      (0U)
#define RTE_STATE_SCHM_START  (1U)
#define RTE_STATE_SCHM_INIT   (2U)
#define RTE_STATE_INIT        (3U)

VAR(uint8, RTE_VAR_INIT) Rte_StartTiming_InitState = RTE_STATE_UNINIT;
VAR(uint8, RTE_VAR_INIT) Rte_InitState_Core0 = RTE_STATE_UNINIT;
VAR(uint8, RTE_VAR_INIT) Rte_InitState_Core1 = RTE_STATE_UNINIT;

FUNC(void, RTE_CODE) SchM_Start(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == (uint32)0U)
  {
    Rte_InitState_Core0 = RTE_STATE_SCHM_START;
  }
  if (id == (uint32)1U)
  {
    Rte_InitState_Core1 = RTE_STATE_SCHM_START;
  }
}

FUNC(void, RTE_CODE) SchM_Init(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == (uint32)0U)
  {
    Rte_InitState_Core0 = RTE_STATE_SCHM_INIT;
  }
  if (id == (uint32)1U)
  {
    Rte_InitState_Core1 = RTE_STATE_SCHM_INIT;
  }
}

FUNC(void, RTE_CODE) SchM_StartTimingCore0(void)
{
  (void)SetRelAlarm(Rte_Al_TE_CanTp_CanTp_MainFunction, (TickType)1U, (TickType)1U);
}

FUNC(void, RTE_CODE) SchM_StartTimingCore1(void)
{
}

FUNC(void, RTE_CODE) SchM_StartTiming(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == (uint32)0U)
  {
    SchM_StartTimingCore0();
  }
  if (id == (uint32)1U)
  {
    SchM_StartTimingCore1();
  }
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Start(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == (uint32)0U)
  {
    (void)ActivateTask(Default_Init_Task);
    (void)ActivateTask(Default_Init_Task_Trusted);
    (void)ActivateTask(OsTask_ApplicationInit_Core0);
    (void)SetRelAlarm(Rte_Al_TE_ASW_FSM_C0_FlipLedChannel, (TickType)1U, (TickType)1U);
    (void)SetRelAlarm(Rte_Al_TE_OsTask_100ms_Core0_0_100ms, (TickType)1U, (TickType)1U);
    Rte_StartTiming_InitState = RTE_STATE_INIT;
    Rte_InitState_Core0 = RTE_STATE_INIT;
  }
  if (id == (uint32)1U)
  {
    (void)ActivateTask(Default_Init_Task_Core1);
    (void)ActivateTask(Default_Init_Task_Core1_Trusted);
    (void)ActivateTask(OsTask_ApplicationInit_Core1);
    Rte_InitState_Core1 = RTE_STATE_INIT;
  }
  return RTE_E_OK;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Stop(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == (uint32)0U)
  {
    Rte_StartTiming_InitState = RTE_STATE_UNINIT;
    (void)CancelAlarm(Rte_Al_TE_ASW_FSM_C0_FlipLedChannel);
    (void)CancelAlarm(Rte_Al_TE_OsTask_100ms_Core0_0_100ms);
    Rte_InitState_Core0 = RTE_STATE_SCHM_INIT;
  }
  if (id == (uint32)1U)
  {
    Rte_InitState_Core1 = RTE_STATE_SCHM_INIT;
  }
  return RTE_E_OK;
}

FUNC(void, RTE_CODE) SchM_Deinit(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == (uint32)0U)
  {
    Rte_InitState_Core0 = RTE_STATE_UNINIT;
  }
  if (id == (uint32)1U)
  {
    Rte_InitState_Core1 = RTE_STATE_UNINIT;
  }
}

FUNC(void, RTE_CODE) Rte_InitMemory_SystemApplication_OsCore0(void)
{
  Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus = RELEASED;
  Rte_ASW_FSM_C0_PP_ASW_FSM_C0_FsmErrCode_FsmErr = 0U;
  Rte_ASW_FSM_C0_PP_SysFsmState_C0_VarData_SysFsmState_C0 = 0U;
  Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HandleId_HandleId = 0U;
  Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel = 0U;
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Core1ErrorCode_ErrorCode = 0U;
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_FsmStateCore1_SysStateC1 = 0U;
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode = 0U;
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_MotorData_MotorData = 0U;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OccErrCode_OccErr = 0U;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_AimSpeedOut_AimSpeedOut = 0U;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TSpeedMaxOut_SpeedMaxOut = 0U;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TTorqueOut_TorqueOut = 0U;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd = 0U;
  Rte_ASW_SafetyCheck_C0_PP_ASW_SafetyCheck_C0_SafetyFaultData_SafetyFaultData = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_CoilTemp_VerifiedCoilTemp = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_GeneralErrSets_GeneralErrSets = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_IgbtTemp_VerifiedIgbtTemp = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_MotorTemp_VerifiedMotorTemp = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_TempErrSets_TempErrSets = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_TorqueErrSets_TorqueErrSets = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifySpeed_VerifiedSpeed = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifyUdc_VerifiedUdc = 0U;
}

FUNC(void, RTE_CODE) Rte_InitMemory_SystemApplication_OsCore1(void)
{
}

FUNC(void, RTE_CODE) Rte_InitMemory(void)
{
  Rte_InitMemory_SystemApplication_OsCore0();
  Rte_InitMemory_SystemApplication_OsCore1();
}
