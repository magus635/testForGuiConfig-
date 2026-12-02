/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_McuFaultDetectionComponent.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application header file for SW-C 'McuFaultDetectionComponent'
 *********************************************************************************************************************/

#ifndef RTE_MCUFAULTDETECTIONCOMPONENT_H
# define RTE_MCUFAULTDETECTIONCOMPONENT_H

# ifndef RTE_CORE
#  ifdef RTE_APPLICATION_HEADER_FILE
#   error Multiple application header files included.
#  endif
#  define RTE_APPLICATION_HEADER_FILE
#  ifndef RTE_PTR2ARRAYBASETYPE_PASSING
#   define RTE_PTR2ARRAYBASETYPE_PASSING
#  endif
# endif

# ifdef __cplusplus
extern "C" {
# endif

# include "Rte_McuFaultDetectionComponent_Type.h"
# include "Rte_DataHandleType.h"

# define RTE_START_SEC_VAR_INIT_UNSPECIFIED
# include "Rte_MemMap.h"

extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_FSM_C0_PP_ASW_FSM_C0_FsmErrCode_FsmErr;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HandleId_HandleId;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Core1ErrorCode_ErrorCode;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OccErrCode_OccErr;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_SafetyCheck_C0_PP_ASW_SafetyCheck_C0_SafetyFaultData_SafetyFaultData;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_GeneralErrSets_GeneralErrSets;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_TempErrSets_TempErrSets;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_TorqueErrSets_TorqueErrSets;

# define RTE_STOP_SEC_VAR_INIT_UNSPECIFIED
# include "Rte_MemMap.h"

# ifndef RTE_CORE
#  define Rte_InitValue_PP_ASW_FaultAnalysis_C0_HandleId_HandleId (0U)
#  define Rte_InitValue_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_DriveSystem_Err_Sig_VarDataProto_MCU_DriveSystem_Err (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_ErrGrade_STS_Sig_VarDataProto_MCU_ErrGrade_STS (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_ErrNum_EST_Sig_VarDataProto_MCU_ErrNum_EST (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_FailCode1_Sig_VarDataProto_MCU_FailCode1 (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_FailCode2_Sig_VarDataProto_MCU_FailCode2 (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_FailCode3_Sig_VarDataProto_MCU_FailCode3 (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_FailCode4_Sig_VarDataProto_MCU_FailCode4 (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_FailCode5_Sig_VarDataProto_MCU_FailCode5 (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_FailCode6_Sig_VarDataProto_MCU_FailCode6 (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_FailCode7_Sig_VarDataProto_MCU_FailCode7 (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_FailCode8_Sig_VarDataProto_MCU_FailCode8 (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_OverTem_Sig_VarDataProto_MCU_OverTem (0U)
#  define Rte_InitValue_SigPP_Proto_MCU_Overspeed_Sig_VarDataProto_MCU_Overspeed (0U)
#  define Rte_InitValue_RP_ASW_E2ECheckStatus_E2ECheckStatus (0U)
#  define Rte_InitValue_RP_ASW_FSM_C0_FsmErr_FsmErr (0U)
#  define Rte_InitValue_RP_ASW_IOC_C0_Core1ErrorCode_ErrorCode (0U)
#  define Rte_InitValue_RP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode (0U)
#  define Rte_InitValue_RP_ASW_OptCapabilityCal_OccErrCode_OccErr (0U)
#  define Rte_InitValue_RP_ASW_SafetyCheck_C0_SafetyFaultData_SafetyFaultData (0U)
#  define Rte_InitValue_RP_ASW_SampleProcessing_GeneralErrSets_GeneralErrSets (0U)
#  define Rte_InitValue_RP_ASW_SampleProcessing_TempErrSets_TempErrSets (0U)
#  define Rte_InitValue_RP_ASW_SampleProcessing_TorqueErrSets_TorqueErrSets (0U)
# endif

# define RTE_START_SEC_CODE
# include "Rte_MemMap.h"

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_DriveSystem_Err_Sig_VarDataProto_MCU_DriveSystem_Err(Sig_ImpDataType_MCU_DriveSystem_Err data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_ErrGrade_STS_Sig_VarDataProto_MCU_ErrGrade_STS(Sig_ImpDataType_MCU_ErrGrade_STS data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_ErrNum_EST_Sig_VarDataProto_MCU_ErrNum_EST(Sig_ImpDataType_MCU_ErrNum_EST data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode1_Sig_VarDataProto_MCU_FailCode1(Sig_ImpDataType_MCU_FailCode1 data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode2_Sig_VarDataProto_MCU_FailCode2(Sig_ImpDataType_MCU_FailCode2 data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode3_Sig_VarDataProto_MCU_FailCode3(Sig_ImpDataType_MCU_FailCode3 data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode4_Sig_VarDataProto_MCU_FailCode4(Sig_ImpDataType_MCU_FailCode4 data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode5_Sig_VarDataProto_MCU_FailCode5(Sig_ImpDataType_MCU_FailCode5 data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode6_Sig_VarDataProto_MCU_FailCode6(Sig_ImpDataType_MCU_FailCode6 data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode7_Sig_VarDataProto_MCU_FailCode7(Sig_ImpDataType_MCU_FailCode7 data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode8_Sig_VarDataProto_MCU_FailCode8(Sig_ImpDataType_MCU_FailCode8 data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_OverTem_Sig_VarDataProto_MCU_OverTem(Sig_ImpDataType_MCU_OverTem data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_Overspeed_Sig_VarDataProto_MCU_Overspeed(Sig_ImpDataType_MCU_Overspeed data);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetDTCOfEvent(Dem_DTCFormatType DTCFormat, P2VAR(uint32, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) DTCOfEvent);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventExtendedDataRecordEx(uint8 RecordNumber, P2VAR(Dem_MaxDataValueType, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) DestBuffer, P2VAR(uint16, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) BufSize);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventFailed(P2VAR(boolean, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) EventFailed);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventFreezeFrameDataEx(uint8 RecordNumber, uint16 DataId, P2VAR(Dem_MaxDataValueType, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) DestBuffer, P2VAR(uint16, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) BufSize);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventStatus(P2VAR(Dem_UdsStatusByteType, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) UDSStatusByte);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventTested(P2VAR(boolean, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) EventTested);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetEventUdsStatus(P2VAR(Dem_UdsStatusByteType, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) UDSStatusByte);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_GetFaultDetectionCounter(P2VAR(sint8, AUTOMATIC, RTE_MCUFAULTDETECTIONCOMPONENT_APPL_VAR) FaultDetectionCounter);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_ResetEventDebounceStatus(Dem_DebounceResetStatusType DebounceResetStatus);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_ResetEventStatus(void);
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_McuFaultDetectionComponent_DemService_SetEventStatus(Dem_EventStatusType EventStatus);

# define RTE_STOP_SEC_CODE
# include "Rte_MemMap.h"

# ifndef RTE_CORE
/* Rte_Read_<p>_<d> */
#  define Rte_Read_RP_ASW_E2ECheckStatus_E2ECheckStatus Rte_Read_McuFaultDetectionComponent_RP_ASW_E2ECheckStatus_E2ECheckStatus
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_E2ECheckStatus_E2ECheckStatus(data) (*(data) = Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_RP_ASW_FSM_C0_FsmErr_FsmErr Rte_Read_McuFaultDetectionComponent_RP_ASW_FSM_C0_FsmErr_FsmErr
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_FSM_C0_FsmErr_FsmErr(data) (*(data) = Rte_ASW_FSM_C0_PP_ASW_FSM_C0_FsmErrCode_FsmErr, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_RP_ASW_IOC_C0_Core1ErrorCode_ErrorCode Rte_Read_McuFaultDetectionComponent_RP_ASW_IOC_C0_Core1ErrorCode_ErrorCode
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_IOC_C0_Core1ErrorCode_ErrorCode(data) (*(data) = Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Core1ErrorCode_ErrorCode, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_RP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode Rte_Read_McuFaultDetectionComponent_RP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode(data) (*(data) = Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_RP_ASW_OptCapabilityCal_OccErrCode_OccErr Rte_Read_McuFaultDetectionComponent_RP_ASW_OptCapabilityCal_OccErrCode_OccErr
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_OptCapabilityCal_OccErrCode_OccErr(data) (*(data) = Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OccErrCode_OccErr, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_RP_ASW_SafetyCheck_C0_SafetyFaultData_SafetyFaultData Rte_Read_McuFaultDetectionComponent_RP_ASW_SafetyCheck_C0_SafetyFaultData_SafetyFaultData
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_SafetyCheck_C0_SafetyFaultData_SafetyFaultData(data) (*(data) = Rte_ASW_SafetyCheck_C0_PP_ASW_SafetyCheck_C0_SafetyFaultData_SafetyFaultData, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_RP_ASW_SampleProcessing_GeneralErrSets_GeneralErrSets Rte_Read_McuFaultDetectionComponent_RP_ASW_SampleProcessing_GeneralErrSets_GeneralErrSets
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_SampleProcessing_GeneralErrSets_GeneralErrSets(data) (*(data) = Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_GeneralErrSets_GeneralErrSets, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_RP_ASW_SampleProcessing_TempErrSets_TempErrSets Rte_Read_McuFaultDetectionComponent_RP_ASW_SampleProcessing_TempErrSets_TempErrSets
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_SampleProcessing_TempErrSets_TempErrSets(data) (*(data) = Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_TempErrSets_TempErrSets, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_RP_ASW_SampleProcessing_TorqueErrSets_TorqueErrSets Rte_Read_McuFaultDetectionComponent_RP_ASW_SampleProcessing_TorqueErrSets_TorqueErrSets
#  define Rte_Read_McuFaultDetectionComponent_RP_ASW_SampleProcessing_TorqueErrSets_TorqueErrSets(data) (*(data) = Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_TorqueErrSets_TorqueErrSets, ((Std_ReturnType)RTE_E_OK))

/* Rte_Write_<p>_<d> */
#  define Rte_Write_PP_ASW_FaultAnalysis_C0_HandleId_HandleId Rte_Write_McuFaultDetectionComponent_PP_ASW_FaultAnalysis_C0_HandleId_HandleId
#  define Rte_Write_McuFaultDetectionComponent_PP_ASW_FaultAnalysis_C0_HandleId_HandleId(data) (Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HandleId_HandleId = (data), ((Std_ReturnType)RTE_E_OK))
#  define Rte_Write_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel Rte_Write_McuFaultDetectionComponent_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel
#  define Rte_Write_McuFaultDetectionComponent_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel(data) (Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel = (data), ((Std_ReturnType)RTE_E_OK))
#  define Rte_Write_SigPP_Proto_MCU_DriveSystem_Err_Sig_VarDataProto_MCU_DriveSystem_Err Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_DriveSystem_Err_Sig_VarDataProto_MCU_DriveSystem_Err
#  define Rte_Write_SigPP_Proto_MCU_ErrGrade_STS_Sig_VarDataProto_MCU_ErrGrade_STS Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_ErrGrade_STS_Sig_VarDataProto_MCU_ErrGrade_STS
#  define Rte_Write_SigPP_Proto_MCU_ErrNum_EST_Sig_VarDataProto_MCU_ErrNum_EST Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_ErrNum_EST_Sig_VarDataProto_MCU_ErrNum_EST
#  define Rte_Write_SigPP_Proto_MCU_FailCode1_Sig_VarDataProto_MCU_FailCode1 Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode1_Sig_VarDataProto_MCU_FailCode1
#  define Rte_Write_SigPP_Proto_MCU_FailCode2_Sig_VarDataProto_MCU_FailCode2 Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode2_Sig_VarDataProto_MCU_FailCode2
#  define Rte_Write_SigPP_Proto_MCU_FailCode3_Sig_VarDataProto_MCU_FailCode3 Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode3_Sig_VarDataProto_MCU_FailCode3
#  define Rte_Write_SigPP_Proto_MCU_FailCode4_Sig_VarDataProto_MCU_FailCode4 Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode4_Sig_VarDataProto_MCU_FailCode4
#  define Rte_Write_SigPP_Proto_MCU_FailCode5_Sig_VarDataProto_MCU_FailCode5 Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode5_Sig_VarDataProto_MCU_FailCode5
#  define Rte_Write_SigPP_Proto_MCU_FailCode6_Sig_VarDataProto_MCU_FailCode6 Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode6_Sig_VarDataProto_MCU_FailCode6
#  define Rte_Write_SigPP_Proto_MCU_FailCode7_Sig_VarDataProto_MCU_FailCode7 Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode7_Sig_VarDataProto_MCU_FailCode7
#  define Rte_Write_SigPP_Proto_MCU_FailCode8_Sig_VarDataProto_MCU_FailCode8 Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_FailCode8_Sig_VarDataProto_MCU_FailCode8
#  define Rte_Write_SigPP_Proto_MCU_OverTem_Sig_VarDataProto_MCU_OverTem Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_OverTem_Sig_VarDataProto_MCU_OverTem
#  define Rte_Write_SigPP_Proto_MCU_Overspeed_Sig_VarDataProto_MCU_Overspeed Rte_Write_McuFaultDetectionComponent_SigPP_Proto_MCU_Overspeed_Sig_VarDataProto_MCU_Overspeed

/* Rte_Call_<p>_<o> */
#  define Rte_Call_DemService_GetDTCOfEvent Rte_Call_McuFaultDetectionComponent_DemService_GetDTCOfEvent
#  define Rte_Call_DemService_GetEventExtendedDataRecordEx Rte_Call_McuFaultDetectionComponent_DemService_GetEventExtendedDataRecordEx
#  define Rte_Call_DemService_GetEventFailed Rte_Call_McuFaultDetectionComponent_DemService_GetEventFailed
#  define Rte_Call_DemService_GetEventFreezeFrameDataEx Rte_Call_McuFaultDetectionComponent_DemService_GetEventFreezeFrameDataEx
#  define Rte_Call_DemService_GetEventStatus Rte_Call_McuFaultDetectionComponent_DemService_GetEventStatus
#  define Rte_Call_DemService_GetEventTested Rte_Call_McuFaultDetectionComponent_DemService_GetEventTested
#  define Rte_Call_DemService_GetEventUdsStatus Rte_Call_McuFaultDetectionComponent_DemService_GetEventUdsStatus
#  define Rte_Call_DemService_GetFaultDetectionCounter Rte_Call_McuFaultDetectionComponent_DemService_GetFaultDetectionCounter
#  define Rte_Call_DemService_ResetEventDebounceStatus Rte_Call_McuFaultDetectionComponent_DemService_ResetEventDebounceStatus
#  define Rte_Call_DemService_ResetEventStatus Rte_Call_McuFaultDetectionComponent_DemService_ResetEventStatus
#  define Rte_Call_DemService_SetEventStatus Rte_Call_McuFaultDetectionComponent_DemService_SetEventStatus
# endif /* !defined(RTE_CORE) */

# define McuFaultDetectionComponent_START_SEC_CODE
# include "McuFaultDetectionComponent_MemMap.h"

# ifndef RTE_CORE
#  define RTE_RUNNABLE_AswFaultAnalysisMainFunction AswFaultAnalysisMainFunction
#  define RTE_RUNNABLE_ComCbkTout_MinIndicatedTorqWhl_0x107_VCU ComCbkTout_MinIndicatedTorqWhl_0x107_VCU
#  define RTE_RUNNABLE_ComCbkTout_MinIndicatedTorqWhl_0x131_VCU ComCbkTout_MinIndicatedTorqWhl_0x131_VCU
#  define RTE_RUNNABLE_ComCbkTout_MinIndicatedTorqWhl_0x185_VCU ComCbkTout_MinIndicatedTorqWhl_0x185_VCU
#  define RTE_RUNNABLE_ComCbkTout_MinIndicatedTorqWhl_0x123_VCU ComCbkTout_MinIndicatedTorqWhl_0x123_VCU
# endif

FUNC(void, McuFaultDetectionComponent_CODE) AswFaultAnalysisMainFunction(void);
FUNC(void, McuFaultDetectionComponent_CODE) ComCbkTout_MinIndicatedTorqWhl_0x107_VCU(void);
FUNC(void, McuFaultDetectionComponent_CODE) ComCbkTout_MinIndicatedTorqWhl_0x131_VCU(void);
FUNC(void, McuFaultDetectionComponent_CODE) ComCbkTout_MinIndicatedTorqWhl_0x185_VCU(void);
FUNC(void, McuFaultDetectionComponent_CODE) ComCbkTout_MinIndicatedTorqWhl_0x123_VCU(void);

# define McuFaultDetectionComponent_STOP_SEC_CODE
# include "McuFaultDetectionComponent_MemMap.h"

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_MCUFAULTDETECTIONCOMPONENT_H */
