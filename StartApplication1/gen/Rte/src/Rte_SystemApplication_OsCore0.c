/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_SystemApplication_OsCore0.c
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  RTE OS-Application partition implementation for 'SystemApplication_OsCore0'
 *********************************************************************************************************************/

#define RTE_CORE

#include "Rte.h"
#include "Rte_Main.h"
#include "Rte_Cfg.h"
#include "Rte_Type.h"
#include "Os.h"
#include "Com.h"
#include "SchM_BswM.h"
#include "SchM_Can.h"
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
#include "Rte_BswM.h"
#include "Rte_ComM.h"
#include "Rte_Dcm.h"
#include "Rte_Det.h"
#include "Rte_EcuM.h"
#include "Rte_McuComplexDrvComponent.h"
#include "Rte_McuFaultDetectionComponent.h"
#include "Rte_McuFsmComponent.h"
#include "Rte_McuIocCore0Component.h"
#include "Rte_McuIocCore1Component.h"
#include "Rte_McuOptCapabilityComponent.h"
#include "Rte_McuSafetyCheckComponent.h"
#include "Rte_McuSampleProcessingComponent.h"
#include "Rte_Os_OsCore0_swc.h"
#include "Rte_Os_OsCore1_swc.h"

#if defined(osDisableGlobalKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_DisableAllInterrupts() osDisableGlobalKM()
#else
# define Rte_DisableAllInterrupts() DisableAllInterrupts()
#endif

#if defined(osEnableGlobalKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_EnableAllInterrupts() osEnableGlobalKM()
#else
# define Rte_EnableAllInterrupts() EnableAllInterrupts()
#endif

#if defined(osDisableLevelKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_DisableOSInterrupts() osDisableLevelKM()
#else
# define Rte_DisableOSInterrupts() SuspendOSInterrupts()
#endif

#if defined(osEnableLevelKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_EnableOSInterrupts() osEnableLevelKM()
#else
# define Rte_EnableOSInterrupts() ResumeOSInterrupts()
#endif

#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

FUNC(uint8, RTE_CODE) Rte_GetInternalModeIndex_BswM_ESH_Mode(BswM_ESH_Mode mode);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Timer handling
 *********************************************************************************************************************/

#if defined OS_US2TICKS_SystemTimer_core0
# define RTE_USEC_SystemTimer_core0 OS_US2TICKS_SystemTimer_core0
#else
# define RTE_USEC_SystemTimer_core0(val) ((TickType)RTE_CONST_USEC_SystemTimer_core0_##val)
#endif

#if defined OS_MS2TICKS_SystemTimer_core0
# define RTE_MSEC_SystemTimer_core0 OS_MS2TICKS_SystemTimer_core0
#else
# define RTE_MSEC_SystemTimer_core0(val) ((TickType)RTE_CONST_MSEC_SystemTimer_core0_##val)
#endif

#if defined OS_SEC2TICKS_SystemTimer_core0
# define RTE_SEC_SystemTimer_core0 OS_SEC2TICKS_SystemTimer_core0
#else
# define RTE_SEC_SystemTimer_core0(val) ((TickType)RTE_CONST_SEC_SystemTimer_core0_##val)
#endif

#define RTE_CONST_MSEC_SystemTimer_core0_0U (0UL)
#define RTE_CONST_MSEC_SystemTimer_core0_5U (5UL)
#define RTE_CONST_MSEC_SystemTimer_core0_100U (100UL)

#define RTE_CONST_SEC_SystemTimer_core0_0U (0UL)
#define RTE_CONST_SEC_SystemTimer_core0_1U (1000UL)

#define RTE_START_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#include "Rte_MemMap.h"

VAR(uint8, RTE_VAR_INIT) Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_FSM_C0_PP_SysFsmState_C0_VarData_SysFsmState_C0 = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HandleId_HandleId = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Core1ErrorCode_ErrorCode = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_FsmStateCore1_SysStateC1 = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode = 0U;
VAR(AswIoc_MotorStatusType, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_MotorData_MotorData = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };
VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_AimSpeedOut_AimSpeedOut = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TSpeedMaxOut_SpeedMaxOut = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TTorqueOut_TorqueOut = 0U;
VAR(AswOptCapability_OptCmdType, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd = { 0U, 0U, 0U };
VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_CoilTemp_VerifiedCoilTemp = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_IgbtTemp_VerifiedIgbtTemp = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_MotorTemp_VerifiedMotorTemp = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifySpeed_VerifiedSpeed = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifyUdc_VerifiedUdc = 0U;

#define RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_START_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#include "Rte_MemMap.h"

VAR(BswM_ESH_Mode, RTE_VAR_INIT) Rte_ModeMachine_BswM_Switch_ESH_ModeSwitch_BswM_MDGP_ESH_Mode = RTE_MODE_BswM_ESH_Mode_STARTUP;

#define RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_START_SEC_SYSTEMAPPLICATION_OSCORE0_CODE
#include "Rte_MemMap.h"

FUNC(void, RTE_CODE) Rte_InitMemory_SystemApplication_OsCore0(void)
{
  Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus = 0U;
  Rte_ASW_FSM_C0_PP_SysFsmState_C0_VarData_SysFsmState_C0 = 0U;
  Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HandleId_HandleId = 0U;
  Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel = 0U;
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Core1ErrorCode_ErrorCode = 0U;
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_FsmStateCore1_SysStateC1 = 0U;
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode = 0U;
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_MotorData_MotorData = Rte_C_AswIoc_MotorStatusType_Default;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_AimSpeedOut_AimSpeedOut = 0U;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TSpeedMaxOut_SpeedMaxOut = 0U;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TTorqueOut_TorqueOut = 0U;
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd = Rte_C_AswOptCapability_OptCmdType_Default;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_CoilTemp_VerifiedCoilTemp = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_IgbtTemp_VerifiedIgbtTemp = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_MotorTemp_VerifiedMotorTemp = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifySpeed_VerifiedSpeed = 0U;
  Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifyUdc_VerifiedUdc = 0U;
  Rte_ModeMachine_BswM_Switch_ESH_ModeSwitch_BswM_MDGP_ESH_Mode = RTE_MODE_BswM_ESH_Mode_STARTUP;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_BswM_Request_ESH_PostRunRequest_0_requestedMode(P2VAR(BswM_ESH_RunRequest, AUTOMATIC, RTE_BSWM_APPL_VAR) data)
{
  *(data) = 0U;
  return RTE_E_UNCONNECTED;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_BswM_Request_ESH_PostRunRequest_1_requestedMode(P2VAR(BswM_ESH_RunRequest, AUTOMATIC, RTE_BSWM_APPL_VAR) data)
{
  *(data) = 0U;
  return RTE_E_UNCONNECTED;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_BswM_Request_ESH_RunRequest_0_requestedMode(P2VAR(BswM_ESH_RunRequest, AUTOMATIC, RTE_BSWM_APPL_VAR) data)
{
  *(data) = 0U;
  return RTE_E_UNCONNECTED;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_BswM_Request_ESH_RunRequest_1_requestedMode(P2VAR(BswM_ESH_RunRequest, AUTOMATIC, RTE_BSWM_APPL_VAR) data)
{
  *(data) = 0U;
  return RTE_E_UNCONNECTED;
}

FUNC(BswM_ESH_Mode, RTE_CODE) Rte_Mode_BswM_Notification_ESH_ModeNotification_BswM_MDGP_ESH_Mode(void)
{
  BswM_ESH_Mode curMode;
  curMode = Rte_ModeMachine_BswM_Switch_ESH_ModeSwitch_BswM_MDGP_ESH_Mode;
  return curMode;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Switch_ESH_ModeSwitch_BswM_MDGP_ESH_Mode(BswM_ESH_Mode nextMode)
{
  Std_ReturnType ret = RTE_E_OK;
  uint8 internalIndexNextMode = Rte_GetInternalModeIndex_BswM_ESH_Mode(nextMode);
  uint8 internalIndexCurrentMode;
  BswM_ESH_Mode currentMode;
  SuspendOSInterrupts();
  currentMode = Rte_ModeMachine_BswM_Switch_ESH_ModeSwitch_BswM_MDGP_ESH_Mode;
  internalIndexCurrentMode = Rte_GetInternalModeIndex_BswM_ESH_Mode(currentMode);
  if (internalIndexNextMode >= 5U)
  {
    ResumeOSInterrupts();
    ret = RTE_E_LIMIT;
  }
  else if (internalIndexCurrentMode >= 5U)
  {
    ResumeOSInterrupts();
    ret = RTE_E_LIMIT;
  }
  else
  {
    Rte_ModeMachine_BswM_Switch_ESH_ModeSwitch_BswM_MDGP_ESH_Mode = nextMode;
    ResumeOSInterrupts();
  }
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_Dcm_DcmDiagnosticSessionControl_DcmDiagnosticSessionControl(Dcm_DiagnosticSessionControlType nextMode)
{
  Std_ReturnType ret = RTE_E_OK;
  (void)nextMode;
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_DriveSystem_Err_Sig_VarDataProto_MCU_DriveSystem_Err(Sig_ImpDataType_MCU_DriveSystem_Err data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_DriveSystem_Err_oMCU_Power_0x226_oMotorDomain_3d3d00df_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_ErrGrade_STS_Sig_VarDataProto_MCU_ErrGrade_STS(Sig_ImpDataType_MCU_ErrGrade_STS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_ErrGrade_STS_oMCU_Power_0x226_oMotorDomain_051bd97a_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_ErrNum_EST_Sig_VarDataProto_MCU_ErrNum_EST(Sig_ImpDataType_MCU_ErrNum_EST data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_ErrNum_EST_oMCU_Power_0x226_oMotorDomain_2bda806a_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_OverTem_Sig_VarDataProto_MCU_OverTem(Sig_ImpDataType_MCU_OverTem data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_OverTem_oMCU_Power_0x226_oMotorDomain_ffefffcd_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_Overspeed_Sig_VarDataProto_MCU_Overspeed(Sig_ImpDataType_MCU_Overspeed data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_Overspeed_oMCU_Power_0x226_oMotorDomain_3db81f7e_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_CtrMode_STS_Sig_VarDataProto_MCU_CtrMode_STS(Sig_ImpDataType_MCU_CtrMode_STS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_CtrMode_STS_oMCU_Output_0x225_oMotorDomain_c0ce26fc_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_InvTemp_MEAS_Sig_VarDataProto_MCU_InvTemp_MEAS(Sig_ImpDataType_MCU_InvTemp_MEAS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_InvTemp_MEAS_oMCU_Temp_0x227_oMotorDomain_f113f682_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_MaxTrq_EST_Sig_VarDataProto_MCU_MaxTrq_EST(Sig_ImpDataType_MCU_MaxTrq_EST data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_MaxTrq_EST_oMCU_Sts_0x224_oMotorDomain_ea818f2a_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_MinTrq_EST_Sig_VarDataProto_MCU_MinTrq_EST(Sig_ImpDataType_MCU_MinTrq_EST data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_MinTrq_EST_oMCU_Sts_0x224_oMotorDomain_1ea6b7f4_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_OffSetAngle_Sig_VarDataProto_MCU_OffSetAngle(Sig_ImpDataType_MCU_OffSetAngle data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_OffSetAngle_oMCU_Test_0x697_oMotorDomain_d984a04b_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_OffSetStatus_Sig_VarDataProto_MCU_OffSetStatus(Sig_ImpDataType_MCU_OffSetStatus data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_OffSetStatus_oMCU_Test_0x697_oMotorDomain_9c1c922b_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_Sys_STS_Sig_VarDataProto_MCU_Sys_STS(Sig_ImpDataType_MCU_Sys_STS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_Sys_STS_oMCU_Power_0x226_oMotorDomain_6ceebcc0_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_Trq_MEAS_Sig_VarDataProto_MCU_Trq_MEAS(Sig_ImpDataType_MCU_Trq_MEAS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_Trq_MEAS_oMCU_Output_0x225_oMotorDomain_cd760538_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFsmComponent_SigPP_Proto_MCU_Work_STS_Sig_VarDataProto_MCU_Work_STS(Sig_ImpDataType_MCU_Work_STS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_Work_STS_oMCU_Sts_0x224_oMotorDomain_5e0ab687_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_McuFsmComponent_SigRP_Proto_VCU_GearSelectorReq_Sig_VarDataProto_VCU_GearSelectorReq(P2VAR(Sig_ImpDataType_VCU_GearSelectorReq, AUTOMATIC, RTE_MCUFSMCOMPONENT_APPL_VAR) data)
{
  Sig_ImpDataType_VCU_GearSelectorReq local_val = 0U;
  Std_ReturnType ret = Com_ReceiveSignal(ComConf_ComSignal_VCU_GearSelectorReq_oVCU_Sts_0x123_oMotorDomain_582bd49e_Rx, (void *)(&local_val));
  *(data) = local_val;
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_McuFsmComponent_SigRP_Proto_VCU_Motor_CtrMode_REQ_Sig_VarDataProto_VCU_Motor_CtrMode_REQ(P2VAR(Sig_ImpDataType_VCU_Motor_CtrMode_REQ, AUTOMATIC, RTE_MCUFSMCOMPONENT_APPL_VAR) data)
{
  Sig_ImpDataType_VCU_Motor_CtrMode_REQ local_val = 0U;
  Std_ReturnType ret = Com_ReceiveSignal(ComConf_ComSignal_VCU_Motor_CtrMode_REQ_oVCU_Control_0x185_oMotorDomain_f246e0d3_Rx, (void *)(&local_val));
  *(data) = local_val;
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuIocCore0Component_PP_ASW_IOC_C0_MotorData_MotorData(P2CONST(AswIoc_MotorStatusType, AUTOMATIC, RTE_MCUIOCCORE0COMPONENT_APPL_DATA) data)
{
  Std_ReturnType ret = RTE_E_OK;
  Rte_DisableOSInterrupts();
  Rte_ASW_IOC_C0_PP_ASW_IOC_C0_MotorData_MotorData = *(data);
  Rte_EnableOSInterrupts();
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_McuIocCore0Component_RP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd(P2VAR(AswOptCapability_OptCmdType, AUTOMATIC, RTE_MCUIOCCORE0COMPONENT_APPL_VAR) data)
{
  Rte_DisableOSInterrupts();
  *(data) = Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd;
  Rte_EnableOSInterrupts();
  return RTE_E_OK;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuOptCapabilityComponent_PP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd(P2CONST(AswOptCapability_OptCmdType, AUTOMATIC, RTE_MCUOPTCAPABILITYCOMPONENT_APPL_DATA) data)
{
  Std_ReturnType ret = RTE_E_OK;
  Rte_DisableOSInterrupts();
  Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd = *(data);
  Rte_EnableOSInterrupts();
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuOptCapabilityComponent_SigPP_Proto_MCU_PwrLimitIndicator_Sig_VarDataProto_MCU_PwrLimitIndicator(Sig_ImpDataType_MCU_PwrLimitIndicator data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_PwrLimitIndicator_oMCU_Sts_0x224_oMotorDomain_88cbc08d_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_McuOptCapabilityComponent_SigRP_Proto_VCU_Motor_Spd_REQ_Sig_VarDataProto_VCU_Motor_Spd_REQ(P2VAR(Sig_ImpDataType_VCU_Motor_Spd_REQ, AUTOMATIC, RTE_MCUOPTCAPABILITYCOMPONENT_APPL_VAR) data)
{
  Sig_ImpDataType_VCU_Motor_Spd_REQ local_val = 0U;
  Std_ReturnType ret = Com_ReceiveSignal(ComConf_ComSignal_VCU_Motor_Spd_REQ_oVCU_Control2_0x131_oMotorDomain_a53439af_Rx, (void *)(&local_val));
  *(data) = local_val;
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_McuOptCapabilityComponent_SigRP_Proto_VCU_Motor_Trq_REQ_Sig_VarDataProto_VCU_Motor_Trq_REQ(P2VAR(Sig_ImpDataType_VCU_Motor_Trq_REQ, AUTOMATIC, RTE_MCUOPTCAPABILITYCOMPONENT_APPL_VAR) data)
{
  Sig_ImpDataType_VCU_Motor_Trq_REQ local_val = 0U;
  Std_ReturnType ret = Com_ReceiveSignal(ComConf_ComSignal_VCU_Motor_Trq_REQ_oVCU_Control2_0x131_oMotorDomain_a1912e6e_Rx, (void *)(&local_val));
  *(data) = local_val;
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuSampleProcessingComponent_SigPP_Proto_MCU_AcCurrent_MEAS_Sig_VarDataProto_MCU_AcCurrent_MEAS(Sig_ImpDataType_MCU_AcCurrent_MEAS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_AcCurrent_MEAS_oMCU_Output_0x225_oMotorDomain_3ddccbc5_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuSampleProcessingComponent_SigPP_Proto_MCU_DcVoltage_MEAS_Sig_VarDataProto_MCU_DcVoltage_MEAS(Sig_ImpDataType_MCU_DcVoltage_MEAS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_DcVoltage_MEAS_oMCU_Power_0x226_oMotorDomain_dc48c21d_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuSampleProcessingComponent_SigPP_Proto_MCU_RotorTemp_MEAS_Sig_VarDataProto_MCU_RotorTemp_MEAS(Sig_ImpDataType_MCU_RotorTemp_MEAS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_RotorTemp_MEAS_oMCU_Temp_0x227_oMotorDomain_8e608be5_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuSampleProcessingComponent_SigPP_Proto_MCU_Spd_MEAS_Sig_VarDataProto_MCU_Spd_MEAS(Sig_ImpDataType_MCU_Spd_MEAS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_Spd_MEAS_oMCU_Output_0x225_oMotorDomain_b347d1be_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuSampleProcessingComponent_SigPP_Proto_MCU_StatorTemp_MEAS_Sig_VarDataProto_MCU_StatorTemp_MEAS(Sig_ImpDataType_MCU_StatorTemp_MEAS data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_StatorTemp_MEAS_oMCU_Temp_0x227_oMotorDomain_72fe580d_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuSampleProcessingComponent_SigPP_Proto_MCU_TempCurrCoolant_Sig_VarDataProto_MCU_TempCurrCoolant(Sig_ImpDataType_MCU_TempCurrCoolant data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_TempCurrCoolant_oMCU_Temp_0x227_oMotorDomain_395b5d67_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Read_McuSampleProcessingComponent_RP_ASW_IOC_C0_MotorData_MotorData(P2VAR(AswIoc_MotorStatusType, AUTOMATIC, RTE_MCUSAMPLEPROCESSINGCOMPONENT_APPL_VAR) data)
{
  Rte_DisableOSInterrupts();
  *(data) = Rte_ASW_IOC_C0_PP_ASW_IOC_C0_MotorData_MotorData;
  Rte_EnableOSInterrupts();
  return RTE_E_OK;
}

#define RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE0_CODE
#include "Rte_MemMap.h"

#define RTE_START_SEC_OSTASK_1000MS_CORE0_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Task:     OsTask_1000ms_Core0
 * Priority: 41
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(OsTask_1000ms_Core0)
{
  FlipLedChannel();
  (void)TerminateTask();
}
#define RTE_STOP_SEC_OSTASK_1000MS_CORE0_CODE
#include "Rte_MemMap.h"

#define RTE_START_SEC_OSTASK_100MS_CORE0_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Task:     OsTask_100ms_Core0
 * Priority: 39
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(OsTask_100ms_Core0)
{
  RunnableUserTest();
  AswSafetyCheckMainFunction_Core0();
  AswSamp_TempandVoltVerifyMainFunction();
  (void)TerminateTask();
}
#define RTE_STOP_SEC_OSTASK_100MS_CORE0_CODE
#include "Rte_MemMap.h"

#define RTE_START_SEC_OSTASK_10MS_CORE0_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Task:     OsTask_10ms_Core0
 * Priority: 40
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(OsTask_10ms_Core0)
{
  BswM_MainFunction();
  EcuM_MainFunction();
  ComM_MainFunction_0();
  CanSM_MainFunction();
  Com_MainFunctionRx_ComMainFunctionRx();
  Com_MainFunctionTx_ComMainFunctionTx();
  Dcm_MainFunction();
  CanTrcv_30_Tle9255_MainFunction();
  if (Rte_InitState == RTE_STATE_INIT)
  {
    AswFsmMainFunction();
    AswOptCapabilityMainFunction();
    AswIocMainfunction_Core0();
    AswComplexDrvMainFunction();
    AswFaultAnalysisMainFunction();
    AswSamp_TorqueRelateVerifyMainFunction();
  }
  (void)TerminateTask();
}
#define RTE_STOP_SEC_OSTASK_10MS_CORE0_CODE
#include "Rte_MemMap.h"

#define RTE_START_SEC_OSTASK_5MS_CORE0_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Task:     OsTask_5ms_Core0
 * Priority: 45
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(OsTask_5ms_Core0)
{
  CanTp_MainFunction();
  (void)TerminateTask();
}
#define RTE_STOP_SEC_OSTASK_5MS_CORE0_CODE
#include "Rte_MemMap.h"

#define RTE_START_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Task:     OsTask_ApplicationInit_Core0
 * Priority: 50
 * Type:     AUTO
 *********************************************************************************************************************/
TASK(OsTask_ApplicationInit_Core0)
{
  AswFsmInit();
  AswIocInit_Core0();
  AswOptCapabilityInit();
  AswSamp_Init();
  AswComplexDrvInit();
  (void)TerminateTask();
}
#define RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE
#include "Rte_MemMap.h"
