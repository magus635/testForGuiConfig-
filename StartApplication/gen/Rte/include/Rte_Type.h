/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_Type.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Header file containing user defined AUTOSAR types and RTE structures
 *********************************************************************************************************************/

#ifndef RTE_TYPE_H
# define RTE_TYPE_H

# include "Rte.h"
# include "Rte_Cfg.h"

# ifdef RTE_CORE
typedef uint8 Rte_EventMaskType;
# endif

# ifndef Rte_TypeDef_AswIoc0_TorqueErr_Bits
#  define Rte_TypeDef_AswIoc0_TorqueErr_Bits
typedef struct
{
  uint32 DataLossErr;
  uint32 Reserved1;
} AswIoc0_TorqueErr_Bits;
# endif

# ifndef Rte_TypeDef_AswIoc_CmdGroupType
#  define Rte_TypeDef_AswIoc_CmdGroupType
typedef struct
{
  uint32 CmdSeq;
  uint64 StmTick;
  uint8 FsmC0;
  uint16 FinalTorqueCmd;
  uint16 TorqueLimit;
  uint16 FinalSpeedCmd;
  uint32 CalibProfileId;
  uint32 Reserved0;
  uint32 Reserved1;
  uint32 Reserved2;
  uint32 Reserved3;
  uint32 Reserved4;
  uint32 Reserved5;
  uint32 Reserved6;
  uint8 Crc;
} AswIoc_CmdGroupType;
# endif

# ifndef Rte_TypeDef_AswIoc_MotorStatusType
#  define Rte_TypeDef_AswIoc_MotorStatusType
typedef struct
{
  uint16 SpeedMeas;
  uint16 AngleMeas;
  uint16 Ia;
  uint16 Ib;
  uint16 Ic;
  uint16 SvpwmDutyU;
  uint16 SvpwmDutyV;
  uint16 SvpwmDutyW;
  uint16 Core1Udc;
} AswIoc_MotorStatusType;
# endif

# ifndef Rte_TypeDef_AswIoc_StatusGroupType
#  define Rte_TypeDef_AswIoc_StatusGroupType
typedef struct
{
  uint32 StatusSeq;
  uint64 StmTick;
  uint8 FsmC1;
  uint16 SpeedMeas;
  uint16 AngleMeas;
  uint16 Ia;
  uint16 Ic;
  uint16 Ib;
  uint16 SvpwmDutyU;
  uint16 SvpwmDutyV;
  uint16 SvpwmDutyW;
  uint16 Core1Udc;
  uint32 Core1_Ft_Torque;
  uint32 Reserved0;
  uint32 Reserved1;
  uint32 Reserved2;
  uint32 Reserved3;
  uint32 Reserved4;
  uint32 Reserved5;
  uint32 Reserved6;
  uint8 Crc;
} AswIoc_StatusGroupType;
# endif

# ifndef Rte_TypeDef_AswOptCapability_OptCmdType
#  define Rte_TypeDef_AswOptCapability_OptCmdType
typedef struct
{
  uint16 TorqueCmdInTorqMode;
  uint16 MaxTorqCmdInSpeedMode;
  uint16 SpeedCmdValided;
} AswOptCapability_OptCmdType;
# endif

# ifndef Rte_TypeDef_BswM_ESH_Mode
#  define Rte_TypeDef_BswM_ESH_Mode
typedef uint8 BswM_ESH_Mode;
# endif

# ifndef Rte_TypeDef_BswM_ESH_RunRequest
#  define Rte_TypeDef_BswM_ESH_RunRequest
typedef uint8 BswM_ESH_RunRequest;
# endif

# ifndef Rte_TypeDef_ComMMode_ReferenceType
#  define Rte_TypeDef_ComMMode_ReferenceType
typedef uint8 ComMMode_ReferenceType;
# endif

# ifndef Rte_TypeDef_ComM_InhibitionStatusType
#  define Rte_TypeDef_ComM_InhibitionStatusType
typedef uint8 ComM_InhibitionStatusType;
# endif

# ifndef Rte_TypeDef_ComM_ModeType
#  define Rte_TypeDef_ComM_ModeType
typedef uint8 ComM_ModeType;
# endif

# ifndef Rte_TypeDef_ComM_UserHandleType
#  define Rte_TypeDef_ComM_UserHandleType
typedef uint16 ComM_UserHandleType;
# endif

# ifndef Rte_TypeDef_CounterType
#  define Rte_TypeDef_CounterType
typedef uint8 CounterType;
# endif

# ifndef Rte_TypeDef_DataArrayType_uint8_2
#  define Rte_TypeDef_DataArrayType_uint8_2
typedef uint8 DataArrayType_uint8_2[2];
# endif

# ifndef Rte_TypeDef_DataArrayType_uint8_6
#  define Rte_TypeDef_DataArrayType_uint8_6
typedef uint8 DataArrayType_uint8_6[6];
# endif

# ifndef Rte_TypeDef_DataArray_Type_2
#  define Rte_TypeDef_DataArray_Type_2
typedef uint8 DataArray_Type_2[2];
# endif

# ifndef Rte_TypeDef_DataPrimitiveType_uint16
#  define Rte_TypeDef_DataPrimitiveType_uint16
typedef uint16 DataPrimitiveType_uint16;
# endif

# ifndef Rte_TypeDef_Dcm_CommunicationModeType
#  define Rte_TypeDef_Dcm_CommunicationModeType
typedef uint8 Dcm_CommunicationModeType;
# endif

# ifndef Rte_TypeDef_Dcm_ConfirmationStatusType
#  define Rte_TypeDef_Dcm_ConfirmationStatusType
typedef uint8 Dcm_ConfirmationStatusType;
# endif

# ifndef Rte_TypeDef_Dcm_Data2ByteType
#  define Rte_TypeDef_Dcm_Data2ByteType
typedef uint8 Dcm_Data2ByteType[2];
# endif

# ifndef Rte_TypeDef_Dcm_DiagnosticSessionControlType
#  define Rte_TypeDef_Dcm_DiagnosticSessionControlType
typedef uint8 Dcm_DiagnosticSessionControlType;
# endif

# ifndef Rte_TypeDef_Dcm_NegativeResponseCodeType
#  define Rte_TypeDef_Dcm_NegativeResponseCodeType
typedef uint8 Dcm_NegativeResponseCodeType;
# endif

# ifndef Rte_TypeDef_Dcm_OpStatusType
#  define Rte_TypeDef_Dcm_OpStatusType
typedef uint8 Dcm_OpStatusType;
# endif

# ifndef Rte_TypeDef_Dcm_ProtocolType
#  define Rte_TypeDef_Dcm_ProtocolType
typedef uint8 Dcm_ProtocolType;
# endif

# ifndef Rte_TypeDef_Dcm_RequestKindType
#  define Rte_TypeDef_Dcm_RequestKindType
typedef uint8 Dcm_RequestKindType;
# endif

# ifndef Rte_TypeDef_Dcm_SesCtrlType
#  define Rte_TypeDef_Dcm_SesCtrlType
typedef uint8 Dcm_SesCtrlType;
# endif

# ifndef Rte_TypeDef_Dem_BufferLengthType
#  define Rte_TypeDef_Dem_BufferLengthType
typedef uint16 Dem_BufferLengthType;
# endif

# ifndef Rte_TypeDef_Dem_DTCFormatType
#  define Rte_TypeDef_Dem_DTCFormatType
typedef uint8 Dem_DTCFormatType;
# endif

# ifndef Rte_TypeDef_Dem_DTCGroupType
#  define Rte_TypeDef_Dem_DTCGroupType
typedef uint32 Dem_DTCGroupType;
# endif

# ifndef Rte_TypeDef_Dem_DTCKindType
#  define Rte_TypeDef_Dem_DTCKindType
typedef uint8 Dem_DTCKindType;
# endif

# ifndef Rte_TypeDef_Dem_DTCOriginType
#  define Rte_TypeDef_Dem_DTCOriginType
typedef uint16 Dem_DTCOriginType;
# endif

# ifndef Rte_TypeDef_Dem_DTCSeverityType
#  define Rte_TypeDef_Dem_DTCSeverityType
typedef uint8 Dem_DTCSeverityType;
# endif

# ifndef Rte_TypeDef_Dem_DTCStatusMaskType
#  define Rte_TypeDef_Dem_DTCStatusMaskType
typedef uint8 Dem_DTCStatusMaskType;
# endif

# ifndef Rte_TypeDef_Dem_DTRControlType
#  define Rte_TypeDef_Dem_DTRControlType
typedef uint8 Dem_DTRControlType;
# endif

# ifndef Rte_TypeDef_Dem_DebounceResetStatusType
#  define Rte_TypeDef_Dem_DebounceResetStatusType
typedef uint8 Dem_DebounceResetStatusType;
# endif

# ifndef Rte_TypeDef_Dem_DebouncingStateType
#  define Rte_TypeDef_Dem_DebouncingStateType
typedef uint8 Dem_DebouncingStateType;
# endif

# ifndef Rte_TypeDef_Dem_EventIdType
#  define Rte_TypeDef_Dem_EventIdType
typedef uint16 Dem_EventIdType;
# endif

# ifndef Rte_TypeDef_Dem_EventStatusType
#  define Rte_TypeDef_Dem_EventStatusType
typedef uint8 Dem_EventStatusType;
# endif

# ifndef Rte_TypeDef_Dem_IndicatorStatusType
#  define Rte_TypeDef_Dem_IndicatorStatusType
typedef uint8 Dem_IndicatorStatusType;
# endif

# ifndef Rte_TypeDef_Dem_InitMonitorReasonType
#  define Rte_TypeDef_Dem_InitMonitorReasonType
typedef uint8 Dem_InitMonitorReasonType;
# endif

# ifndef Rte_TypeDef_Dem_IumprDenomCondIdType
#  define Rte_TypeDef_Dem_IumprDenomCondIdType
typedef uint8 Dem_IumprDenomCondIdType;
# endif

# ifndef Rte_TypeDef_Dem_IumprDenomCondStatusType
#  define Rte_TypeDef_Dem_IumprDenomCondStatusType
typedef uint8 Dem_IumprDenomCondStatusType;
# endif

# ifndef Rte_TypeDef_Dem_IumprReadinessGroupType
#  define Rte_TypeDef_Dem_IumprReadinessGroupType
typedef uint8 Dem_IumprReadinessGroupType;
# endif

# ifndef Rte_TypeDef_Dem_MaxDataValueType
#  define Rte_TypeDef_Dem_MaxDataValueType
typedef uint8 Dem_MaxDataValueType[6];
# endif

# ifndef Rte_TypeDef_Dem_MonitorStatusType
#  define Rte_TypeDef_Dem_MonitorStatusType
typedef uint8 Dem_MonitorStatusType;
# endif

# ifndef Rte_TypeDef_Dem_OperationCycleIdType
#  define Rte_TypeDef_Dem_OperationCycleIdType
typedef uint8 Dem_OperationCycleIdType;
# endif

# ifndef Rte_TypeDef_Dem_OperationCycleStateType
#  define Rte_TypeDef_Dem_OperationCycleStateType
typedef uint8 Dem_OperationCycleStateType;
# endif

# ifndef Rte_TypeDef_Dem_RatioIdType
#  define Rte_TypeDef_Dem_RatioIdType
typedef uint16 Dem_RatioIdType;
# endif

# ifndef Rte_TypeDef_Dem_UdsStatusByteType
#  define Rte_TypeDef_Dem_UdsStatusByteType
typedef uint8 Dem_UdsStatusByteType;
# endif

# ifndef Rte_TypeDef_IdtUint8Array_508
#  define Rte_TypeDef_IdtUint8Array_508
typedef uint8 IdtUint8Array_508[508];
# endif

# ifndef Rte_TypeDef_DtEthernetCommunicationDataElementType
#  define Rte_TypeDef_DtEthernetCommunicationDataElementType
typedef struct
{
  IdtUint8Array_508 Value;
  uint16 Length;
} DtEthernetCommunicationDataElementType;
# endif

# ifndef Rte_TypeDef_EcuM_BootTargetType
#  define Rte_TypeDef_EcuM_BootTargetType
typedef uint8 EcuM_BootTargetType;
# endif

# ifndef Rte_TypeDef_EcuM_ModeType
#  define Rte_TypeDef_EcuM_ModeType
typedef uint8 EcuM_ModeType;
# endif

# ifndef Rte_TypeDef_EcuM_ShutdownCauseType
#  define Rte_TypeDef_EcuM_ShutdownCauseType
typedef uint8 EcuM_ShutdownCauseType;
# endif

# ifndef Rte_TypeDef_EcuM_StateType
#  define Rte_TypeDef_EcuM_StateType
typedef uint8 EcuM_StateType;
# endif

# ifndef Rte_TypeDef_EcuM_TimeType
#  define Rte_TypeDef_EcuM_TimeType
typedef uint32 EcuM_TimeType;
# endif

# ifndef Rte_TypeDef_EcuM_UserType
#  define Rte_TypeDef_EcuM_UserType
typedef uint8 EcuM_UserType;
# endif

# ifndef Rte_TypeDef_EnumActiveComponentType
#  define Rte_TypeDef_EnumActiveComponentType
typedef uint8 EnumActiveComponentType;
# endif

# ifndef Rte_TypeDef_EnumMEM_BlockStateType
#  define Rte_TypeDef_EnumMEM_BlockStateType
typedef uint8 EnumMEM_BlockStateType;
# endif

# ifndef Rte_TypeDef_IdtEthernetCommunicationInfo
#  define Rte_TypeDef_IdtEthernetCommunicationInfo
typedef struct
{
  IdtUint8Array_508 Data;
  uint16 Length;
  boolean NewDataFlag;
} IdtEthernetCommunicationInfo;
# endif

# ifndef Rte_TypeDef_NetworkHandleType
#  define Rte_TypeDef_NetworkHandleType
typedef uint8 NetworkHandleType;
# endif

# ifndef Rte_TypeDef_NvM_RequestResultType
#  define Rte_TypeDef_NvM_RequestResultType
typedef uint8 NvM_RequestResultType;
# endif

# ifndef Rte_TypeDef_NvM_ServiceIdType
#  define Rte_TypeDef_NvM_ServiceIdType
typedef uint8 NvM_ServiceIdType;
# endif

# ifndef Rte_TypeDef_SC0_GENERERR_Bits
#  define Rte_TypeDef_SC0_GENERERR_Bits
typedef struct
{
  uint32 GtmClkErr;
  uint32 SarRunTimeDiagErr;
  uint32 SarPdownDiagErr;
  uint32 CanLbDiagErr;
  uint32 CanHwStsErr;
  uint32 CanMsgTsErr;
  uint32 SacFipSigErr;
  uint32 EspiLbDiagErr;
  uint32 GateCtrlRbChkWarn;
  uint32 GateCtrlRbChkErr;
  uint32 Reserved;
} SC0_GENERERR_Bits;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_AcCurrent_MEAS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_AcCurrent_MEAS
typedef uint16 Sig_ImpDataType_MCU_AcCurrent_MEAS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_CtrMode_STS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_CtrMode_STS
typedef uint8 Sig_ImpDataType_MCU_CtrMode_STS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_DcVoltage_MEAS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_DcVoltage_MEAS
typedef uint16 Sig_ImpDataType_MCU_DcVoltage_MEAS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_DriveSystem_Err
#  define Rte_TypeDef_Sig_ImpDataType_MCU_DriveSystem_Err
typedef boolean Sig_ImpDataType_MCU_DriveSystem_Err;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_ErrGrade_STS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_ErrGrade_STS
typedef uint8 Sig_ImpDataType_MCU_ErrGrade_STS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_ErrNum_EST
#  define Rte_TypeDef_Sig_ImpDataType_MCU_ErrNum_EST
typedef uint8 Sig_ImpDataType_MCU_ErrNum_EST;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_FailCode1
#  define Rte_TypeDef_Sig_ImpDataType_MCU_FailCode1
typedef uint8 Sig_ImpDataType_MCU_FailCode1;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_FailCode2
#  define Rte_TypeDef_Sig_ImpDataType_MCU_FailCode2
typedef uint8 Sig_ImpDataType_MCU_FailCode2;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_FailCode3
#  define Rte_TypeDef_Sig_ImpDataType_MCU_FailCode3
typedef uint8 Sig_ImpDataType_MCU_FailCode3;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_FailCode4
#  define Rte_TypeDef_Sig_ImpDataType_MCU_FailCode4
typedef uint8 Sig_ImpDataType_MCU_FailCode4;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_FailCode5
#  define Rte_TypeDef_Sig_ImpDataType_MCU_FailCode5
typedef uint8 Sig_ImpDataType_MCU_FailCode5;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_FailCode6
#  define Rte_TypeDef_Sig_ImpDataType_MCU_FailCode6
typedef uint8 Sig_ImpDataType_MCU_FailCode6;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_FailCode7
#  define Rte_TypeDef_Sig_ImpDataType_MCU_FailCode7
typedef uint8 Sig_ImpDataType_MCU_FailCode7;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_FailCode8
#  define Rte_TypeDef_Sig_ImpDataType_MCU_FailCode8
typedef uint8 Sig_ImpDataType_MCU_FailCode8;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_InvTemp_MEAS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_InvTemp_MEAS
typedef uint8 Sig_ImpDataType_MCU_InvTemp_MEAS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_MaxTrq_EST
#  define Rte_TypeDef_Sig_ImpDataType_MCU_MaxTrq_EST
typedef uint16 Sig_ImpDataType_MCU_MaxTrq_EST;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_MinTrq_EST
#  define Rte_TypeDef_Sig_ImpDataType_MCU_MinTrq_EST
typedef uint16 Sig_ImpDataType_MCU_MinTrq_EST;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_OffSetAngle
#  define Rte_TypeDef_Sig_ImpDataType_MCU_OffSetAngle
typedef uint16 Sig_ImpDataType_MCU_OffSetAngle;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_OffSetStatus
#  define Rte_TypeDef_Sig_ImpDataType_MCU_OffSetStatus
typedef uint8 Sig_ImpDataType_MCU_OffSetStatus;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_OverTem
#  define Rte_TypeDef_Sig_ImpDataType_MCU_OverTem
typedef boolean Sig_ImpDataType_MCU_OverTem;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_Overspeed
#  define Rte_TypeDef_Sig_ImpDataType_MCU_Overspeed
typedef boolean Sig_ImpDataType_MCU_Overspeed;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_PwrLimitIndicator
#  define Rte_TypeDef_Sig_ImpDataType_MCU_PwrLimitIndicator
typedef uint8 Sig_ImpDataType_MCU_PwrLimitIndicator;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_RotorTemp_MEAS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_RotorTemp_MEAS
typedef uint8 Sig_ImpDataType_MCU_RotorTemp_MEAS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_Spd_MEAS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_Spd_MEAS
typedef uint16 Sig_ImpDataType_MCU_Spd_MEAS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_StatorTemp_MEAS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_StatorTemp_MEAS
typedef uint8 Sig_ImpDataType_MCU_StatorTemp_MEAS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_Sys_STS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_Sys_STS
typedef uint8 Sig_ImpDataType_MCU_Sys_STS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_TempCurrCoolant
#  define Rte_TypeDef_Sig_ImpDataType_MCU_TempCurrCoolant
typedef uint8 Sig_ImpDataType_MCU_TempCurrCoolant;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_Trq_MEAS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_Trq_MEAS
typedef uint16 Sig_ImpDataType_MCU_Trq_MEAS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_MCU_Work_STS
#  define Rte_TypeDef_Sig_ImpDataType_MCU_Work_STS
typedef uint8 Sig_ImpDataType_MCU_Work_STS;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_VCU_GearSelectorReq
#  define Rte_TypeDef_Sig_ImpDataType_VCU_GearSelectorReq
typedef uint8 Sig_ImpDataType_VCU_GearSelectorReq;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_VCU_MaxIndicatedTorqWhl
#  define Rte_TypeDef_Sig_ImpDataType_VCU_MaxIndicatedTorqWhl
typedef uint16 Sig_ImpDataType_VCU_MaxIndicatedTorqWhl;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_VCU_MinIndicatedTorqWhl
#  define Rte_TypeDef_Sig_ImpDataType_VCU_MinIndicatedTorqWhl
typedef uint16 Sig_ImpDataType_VCU_MinIndicatedTorqWhl;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_VCU_Motor_CtrMode_REQ
#  define Rte_TypeDef_Sig_ImpDataType_VCU_Motor_CtrMode_REQ
typedef uint8 Sig_ImpDataType_VCU_Motor_CtrMode_REQ;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_VCU_Motor_Spd_REQ
#  define Rte_TypeDef_Sig_ImpDataType_VCU_Motor_Spd_REQ
typedef uint16 Sig_ImpDataType_VCU_Motor_Spd_REQ;
# endif

# ifndef Rte_TypeDef_Sig_ImpDataType_VCU_Motor_Trq_REQ
#  define Rte_TypeDef_Sig_ImpDataType_VCU_Motor_Trq_REQ
typedef uint16 Sig_ImpDataType_VCU_Motor_Trq_REQ;
# endif

# ifndef Rte_TypeDef_TimeInMicrosecondsType
#  define Rte_TypeDef_TimeInMicrosecondsType
typedef uint32 TimeInMicrosecondsType;
# endif

# ifndef Rte_TypeDef_dtRef_VOID
#  define Rte_TypeDef_dtRef_VOID
typedef void * dtRef_VOID;
# endif

# ifndef Rte_TypeDef_dtRef_const_VOID
#  define Rte_TypeDef_dtRef_const_VOID
typedef const void * dtRef_const_VOID;
# endif

# define RTE_START_SEC_CONST_UNSPECIFIED
# include "Rte_MemMap.h"

extern CONST(AswIoc_MotorStatusType, RTE_CONST) Rte_C_AswIoc_MotorStatusType_Default;
extern CONST(AswOptCapability_OptCmdType, RTE_CONST) Rte_C_AswOptCapability_OptCmdType_Default;

# define RTE_STOP_SEC_CONST_UNSPECIFIED
# include "Rte_MemMap.h"

# include "Rte_DataHandleType.h"

typedef unsigned int Rte_BitType;

# define RTE_STATE_UNINIT     (0U)
# define RTE_STATE_SCHM_START (1U)
# define RTE_STATE_SCHM_INIT  (2U)
# define RTE_STATE_INIT       (3U)

# define RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT
# include "Rte_MemMap.h"
extern volatile VAR(uint8, RTE_VAR_ZERO_INIT_NOCACHE) Rte_InitState;
extern volatile VAR(uint8, RTE_VAR_ZERO_INIT_NOCACHE) Rte_StartTiming_InitState;
# define RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT
# include "Rte_MemMap.h"

# define RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT
# include "Rte_MemMap.h"
extern volatile VAR(uint8, RTE_VAR_ZERO_INIT_NOCACHE) Rte_InitState_1;
# define RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT
# include "Rte_MemMap.h"

# ifdef RTE_CORE
/* Buffers for unqueued S/R */
#  define RTE_START_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_FSM_C0_PP_SysFsmState_C0_VarData_SysFsmState_C0;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HandleId_HandleId;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_FaultAnalysis_C0_PP_ASW_FaultAnalysis_C0_HighestFaultLevel_FaultLevel;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Core1ErrorCode_ErrorCode;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_FsmStateCore1_SysStateC1;
extern VAR(uint32, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_Ioc0ErrorCode_ErrorCode;
extern VAR(AswIoc_MotorStatusType, RTE_VAR_INIT) Rte_ASW_IOC_C0_PP_ASW_IOC_C0_MotorData_MotorData;
extern VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_AimSpeedOut_AimSpeedOut;
extern VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TSpeedMaxOut_SpeedMaxOut;
extern VAR(uint16, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_Occ_TTorqueOut_TorqueOut;
extern VAR(AswOptCapability_OptCmdType, RTE_VAR_INIT) Rte_ASW_OutputCapabilityCalculation_PP_ASW_OptCapabilityCal_OptCmdInfo_McuOptCmd;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_CoilTemp_VerifiedCoilTemp;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_IgbtTemp_VerifiedIgbtTemp;
extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_MotorTemp_VerifiedMotorTemp;
extern VAR(uint16, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifySpeed_VerifiedSpeed;
extern VAR(uint16, RTE_VAR_INIT) Rte_ASW_SampleProcessing_PP_ASW_SampleProcessing_VerifyUdc_VerifiedUdc;
#  define RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"

/* Data structures for mode management */
#  define RTE_START_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"
extern VAR(BswM_ESH_Mode, RTE_VAR_INIT) Rte_ModeMachine_BswM_Switch_ESH_ModeSwitch_BswM_MDGP_ESH_Mode;
#  define RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"

# endif /* RTE_CORE */

#endif /* RTE_TYPE_H */
