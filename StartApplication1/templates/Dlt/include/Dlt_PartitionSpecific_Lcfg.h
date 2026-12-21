[!INCLUDE "Dlt_Model.m"!][!//
[!INCLUDE "Dlt_Layout.m"!][!//
[!INCLUDE "Dlt_Tables.m"!][!//
[!IF "$multi='true'"!][!//
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
[!CALL "PartInfo"!][!//
[!CALL "InternalCore","ext"="$coreId"!][!//
@@FILE Dlt_Lcfg_[!"$app"!].h
#if !defined(DLT_LCFG_[!"text:toupper($app)"!]_H)
#define DLT_LCFG_[!"text:toupper($app)"!]_H
#include "Dlt_Lcfg.h"
#include "Rte_Dlt_[!"$app"!]_Type.h"
#include "Rte_DataHandleType.h"
#define DLT_START_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_STOP_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
extern CONST(Dlt_LogChanInfoRomType, DLT_CONST) Dlt_LogChanInfoRom[!"$suffix"!][[!"num:i($localChannels)"!]];
#define DLT_STOP_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!IF "$localRx>0"!][!//
#define DLT_START_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
extern CONST(Dlt_RxPduType, DLT_CONST) Dlt_RxPdu[1];
#define DLT_STOP_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
#define DLT_START_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
extern CONST(Dlt_SessionType, DLT_CONST) Dlt_Session[!"$suffix"!][[!"num:i($localSwcs)"!]];
#define DLT_STOP_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
extern CONST(Dlt_SwcCallbackType, DLT_CONST) Dlt_SwcCallback[!"$suffix"!][[!"num:i($localSwcs)"!]];
#define DLT_STOP_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
extern VAR(Dlt_ContextRamUType, DLT_VAR_NO_INIT) Dlt_ContextRam[!"$suffix"!];
#define DLT_STOP_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_VAR_NO_INIT_8
#include "Dlt_MemMap.h"
extern VAR(Dlt_InitializedUType, DLT_VAR_NO_INIT) Dlt_Initialized[!"$suffix"!];
#define DLT_STOP_SEC_[!"$app"!]_VAR_NO_INIT_8
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
extern VAR(Dlt_LogChanInfoRamUType, DLT_VAR_NO_INIT) Dlt_LogChanInfoRam[!"$suffix"!];
#define DLT_STOP_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_CODE
#include "Dlt_MemMap.h"
[!IF "$injection='true'"!][!//
[!LOOP "$swcs"!][!//
[!IF "string(DltEcucPartitionRef)=$partRef"!][!//

FUNC(void, DLT_CODE) Dlt_[!"$app"!]_InjectCall_[!"num:i(DltSwcSessionId)"!](
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  uint32 ServiceId,
  uint32 DataLength,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) Data);
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetLogInfo(
  uint8 Options,
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  uint8 Status,
  P2VAR(Dlt_LogInfoType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) LogInfo);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetLogLevel(
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  Dlt_MessageLogLevelType NewLogLevel);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetTraceStatus(
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  P2VAR(boolean, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) TraceStatus);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetTraceStatus(
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  boolean NewTraceStatus);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetDefaultLogLevel(
  Dlt_MessageLogLevelType NewLogLevel);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetDefaultLogLevel(
  P2VAR(Dlt_MessageLogLevelType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) DefaultLogLevel);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetDefaultTraceStatus(
  boolean NewTraceStatus
[!IF "as:modconf('Dlt')/DltGeneral/DltSupportDefaultAPI='false'"!][!//
  , P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName
[!ENDIF!][!//
  );

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetDefaultTraceStatus(
[!IF "as:modconf('Dlt')/DltGeneral/DltSupportDefaultAPI='false'"!][!//
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
[!ENDIF!][!//
  P2VAR(boolean, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) TraceStatus);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_ResetToFactoryDefault(void);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetMessageFiltering(
  boolean Status);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetLogChannelNames(
  P2VAR(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) NumberOfLogChannels,
  P2VAR(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) LogChannelNames);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetLogChannelAssignment(
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  Dlt_AssignmentOperation AddRemoveOp);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetLogChannelThreshold(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  Dlt_MessageLogLevelType NewThreshold,
  boolean NewTraceStatus);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetLogChannelThreshold(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  P2VAR(Dlt_MessageLogLevelType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) Threshold,
  P2VAR(boolean, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) TraceStatus);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_StoreConfiguration(void);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetState(
  Dlt_GlobalStateType NewState);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetState(
  P2VAR(Dlt_GlobalStateType, AUTOMATIC, DLT_APPL_VAR) CurrentStatePtr);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SendLogMessage(
  Dlt_SessionIDType SessionId,
  P2CONST(Dlt_MessageLogInfoType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogInfo,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogData,
  uint16 LogDataLength);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SendTraceMessage(
  Dlt_SessionIDType SessionId,
  P2CONST(Dlt_MessageTraceInfoType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) TraceInfo,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) TraceData,
  uint16 TraceDataLength);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_RegisterContext(
  Dlt_SessionIDType SessionId,
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) AppDescription,
  uint8 LenAppDescription,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) ContextDescription,
  uint8 LenContextDescription);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_UnregisterContext(
  Dlt_SessionIDType SessionId,
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetLogChannelDebugMode(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  Dlt_DebugModeType NewDebugMode);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetLogChannelDebugMode(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  P2VAR(Dlt_DebugModeType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) DebugModePtr);

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_TriggerLogChannelDebugEvent(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName);
#define DLT_STOP_SEC_CODE
#include "Dlt_MemMap.h"
#endif
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
