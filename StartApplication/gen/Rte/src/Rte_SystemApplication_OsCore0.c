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

#define RTE_START_SEC_VAR_INIT_UNSPECIFIED
#include "Rte_MemMap.h"

VAR(BswM_ESH_RunRequest, RTE_VAR_INIT) Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus = RELEASED;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_FSM_C0_PP_ASW_FSM_C0_FsmErrCode_FsmErr = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_FSM_C0_PP_SysFsmState_C0_VarData_SysFsmState_C0 = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HandleId_HandleId = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Core1ErrorCode_ErrorCode = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_FsmStateCore1_SysStateC1 = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode = 0U;
VAR(AswIoc_MotorStatusType, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_MotorData_MotorData = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OccErrCode_OccErr = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_AimSpeedOut_AimSpeedOut = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TSpeedMaxOut_SpeedMaxOut = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TTorqueOut_TorqueOut = 0U;
VAR(AswOptCapability_OptCmdType, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_SafetyCheck_C0_PP_ASW_SafetyCheck_C0_SafetyFaultData_SafetyFaultData = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_CoilTemp_VerifiedCoilTemp = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_GeneralErrSets_GeneralErrSets = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_IgbtTemp_VerifiedIgbtTemp = 0U;
VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_MotorTemp_VerifiedMotorTemp = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_TempErrSets_TempErrSets = 0U;
VAR(uint32, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_TorqueErrSets_TorqueErrSets = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifySpeed_VerifiedSpeed = 0U;
VAR(uint16, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifyUdc_VerifiedUdc = 0U;

#define RTE_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Rte_MemMap.h"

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

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode1_Sig_VarDataProto_MCU_FailCode1(Sig_ImpDataType_MCU_FailCode1 data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_FailCode1_oMCU_Fault_0x698_oMotorDomain_c74c6c9e_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode2_Sig_VarDataProto_MCU_FailCode2(Sig_ImpDataType_MCU_FailCode2 data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_FailCode2_oMCU_Fault_0x698_oMotorDomain_d46455ed_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode3_Sig_VarDataProto_MCU_FailCode3(Sig_ImpDataType_MCU_FailCode3 data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_FailCode3_oMCU_Fault_0x698_oMotorDomain_da83bd3c_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode4_Sig_VarDataProto_MCU_FailCode4(Sig_ImpDataType_MCU_FailCode4 data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_FailCode4_oMCU_Fault_0x698_oMotorDomain_f234270b_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode5_Sig_VarDataProto_MCU_FailCode5(Sig_ImpDataType_MCU_FailCode5 data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_FailCode5_oMCU_Fault_0x698_oMotorDomain_fcd3cfda_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode6_Sig_VarDataProto_MCU_FailCode6(Sig_ImpDataType_MCU_FailCode6 data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_FailCode6_oMCU_Fault_0x698_oMotorDomain_effbf6a9_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode7_Sig_VarDataProto_MCU_FailCode7(Sig_ImpDataType_MCU_FailCode7 data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_FailCode7_oMCU_Fault_0x698_oMotorDomain_e11c1e78_Tx, (const void *)(&data));
  return ret;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode8_Sig_VarDataProto_MCU_FailCode8(Sig_ImpDataType_MCU_FailCode8 data)
{
  Std_ReturnType ret = Com_SendSignal(ComConf_ComSignal_MCU_FailCode8_oMCU_Fault_0x698_oMotorDomain_be94c2c7_Tx, (const void *)(&data));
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

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetDTCOfEvent(Dem_DTCFormatType DTCFormat, P2VAR(uint32, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) DTCOfEvent)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(DTCFormat, DTCOfEvent);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventExtendedDataRecordEx(uint8 RecordNumber, P2VAR(Dem_MaxDataValueType, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) DestBuffer, P2VAR(uint16, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) BufSize)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(RecordNumber, DestBuffer, BufSize);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventFailed(P2VAR(boolean, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) EventFailed)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(EventFailed);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventFreezeFrameDataEx(uint8 RecordNumber, uint16 DataId, P2VAR(Dem_MaxDataValueType, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) DestBuffer, P2VAR(uint16, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) BufSize)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(RecordNumber, DataId, DestBuffer, BufSize);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventStatus(P2VAR(Dem_UdsStatusByteType, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) UDSStatusByte)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(UDSStatusByte);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventTested(P2VAR(boolean, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) EventTested)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(EventTested);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventUdsStatus(P2VAR(Dem_UdsStatusByteType, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) UDSStatusByte)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(UDSStatusByte);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetFaultDetectionCounter(P2VAR(sint8, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) FaultDetectionCounter)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(FaultDetectionCounter);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_ResetEventDebounceStatus(Dem_DebounceResetStatusType DebounceResetStatus)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(DebounceResetStatus);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_ResetEventStatus(void)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU();
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_SetEventStatus(Dem_EventStatusType EventStatus)
{
  return ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(EventStatus);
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

/**********************************************************************************************************************
 * Task:     Default_Init_Task
 * Priority: 50
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(Default_Init_Task)
{
  (void)TerminateTask();
}

/**********************************************************************************************************************
 * Task:     Default_Init_Task_Trusted
 * Priority: 49
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(Default_Init_Task_Trusted)
{
  (void)TerminateTask();
}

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

/**********************************************************************************************************************
 * Task:     OsTask_100ms_Core0
 * Priority: 39
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(OsTask_100ms_Core0)
{
  RunnableUserTest();
  GetElapsedValue();
  AswSafetyCheckMainFunction_Core0();
  AswSamp_TempandVoltVerifyMainFunction();
  (void)TerminateTask();
}

/**********************************************************************************************************************
 * Task:     OsTask_10ms_Core0
 * Priority: 40
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(OsTask_10ms_Core0)
{
  BswM_MainFunction();
  BswM_MainFunction();
  EcuM_MainFunction();
  EcuM_MainFunction();
  ComM_MainFunction_0();
  ComM_MainFunction_0();
  Det_ReportError();
  CanSM_MainFunction();
  Com_MainFunctionRx_ComMainFunctionRx();
  Com_MainFunctionTx_ComMainFunctionTx();
  Dcm_MainFunction();
  Dcm_MainFunction();
  CanTrcv_30_Tle9255_MainFunction();
  AswFsmMainFunction();
  AswOptCapabilityMainFunction();
  AswIocMainfunction_Core0();
  AswComplexDrvMainFunction();
  AswFaultAnalysisMainFunction();
  AswSamp_TorqueRelateVerifyMainFunction();
  (void)TerminateTask();
}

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
