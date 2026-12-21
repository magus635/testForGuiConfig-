[!INCLUDE "Dlt_Model.m"!][!//
[!INCLUDE "Dlt_Layout.m"!][!//
[!INCLUDE "Dlt_Tables.m"!][!//
[!IF "$multi='true'"!][!//
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
[!CALL "PartInfo"!][!//
[!CALL "InternalCore","ext"="$coreId"!][!//
@@FILE Dlt_Lcfg_[!"$app"!].c
#define DLT_LCFG_[!"text:toupper($app)"!]_SOURCE
# include "Rte_Dlt_[!"$app"!].h"
# include "Dlt_Lcfg_[!"$app"!].h"
# include "Dlt.h"
#define DLT_START_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_LogChanInfoRomType, DLT_CONST) Dlt_LogChanInfoRom[!"$suffix"!][[!"num:i($localChannels)"!]] = {
[!CALL "LogInfoRows"!][!//
};
#define DLT_STOP_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!IF "$localRx>0"!][!//
#define DLT_START_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_RxPduType, DLT_CONST) Dlt_RxPdu[1] = {
[!LOOP "$rxPdus"!][!//
  { [!CALL "Hex","v"="$coreId","w"="2"!], [!CALL "Hex","v"="$internal","w"="2"!], [!CALL "SizedHex","v"="$rxLength","max"="$rxLength"!], [!"num:i($partIndex)"!]u, DltConf_DltRxPdu_[!"as:name(.)"!] }
[!ENDLOOP!][!//
};
#define DLT_STOP_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
#define DLT_START_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_SessionType, DLT_CONST) Dlt_Session[!"$suffix"!][[!"num:i($localSwcs)"!]] = {
[!CALL "SwcRows","which"="'session'"!][!//
};
#define DLT_STOP_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_SwcCallbackType, DLT_CONST) Dlt_SwcCallback[!"$suffix"!][[!"num:i($localSwcs)"!]] = {
[!CALL "SwcRows","which"="'callback'"!][!//
};
#define DLT_STOP_SEC_[!"$app"!]_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
VAR(Dlt_ContextRamUType, DLT_VAR_NO_INIT) Dlt_ContextRam[!"$suffix"!];
#define DLT_STOP_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_VAR_NO_INIT_8
#include "Dlt_MemMap.h"
VAR(Dlt_InitializedUType, DLT_VAR_NO_INIT) Dlt_Initialized[!"$suffix"!];
#define DLT_STOP_SEC_[!"$app"!]_VAR_NO_INIT_8
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
VAR(Dlt_LogChanInfoRamUType, DLT_VAR_NO_INIT) Dlt_LogChanInfoRam[!"$suffix"!];
#define DLT_STOP_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_[!"$app"!]_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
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
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) Data)
{
  Dlt_InjectCall(
  (uint16)[!"$app"!],
  (Dlt_SessionIDType)[!"num:i(DltSwcSessionId)"!]u,
  AppId,
  ContextId,
  ServiceId,
  DataLength,
  Data);
}
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetLogInfo(
  uint8 Options,
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  uint8 Status,
  P2VAR(Dlt_LogInfoType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) LogInfo)
{
  return Dlt_GetLogInfo(
  (uint16)[!"$app"!] ,
  Options,
  AppId,
  ContextId,
  Status,
  LogInfo);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetLogLevel(
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  Dlt_MessageLogLevelType NewLogLevel)
{
  return Dlt_SetLogLevel(
  (uint16)[!"$app"!] ,
  AppId,
  ContextId,
  NewLogLevel);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetTraceStatus(
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  P2VAR(boolean, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) TraceStatus)
{
  return Dlt_GetTraceStatus(
  (uint16)[!"$app"!] ,
  AppId,
  ContextId,
  TraceStatus);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetTraceStatus(
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  boolean NewTraceStatus)
{
  return Dlt_SetTraceStatus(
  (uint16)[!"$app"!] ,
  AppId,
  ContextId,
  NewTraceStatus);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetDefaultLogLevel(
  Dlt_MessageLogLevelType NewLogLevel)
{
  return Dlt_SetDefaultLogLevel(
  (uint16)[!"$app"!] ,
  NewLogLevel);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetDefaultLogLevel(
  P2VAR(Dlt_MessageLogLevelType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) DefaultLogLevel)
{
  return Dlt_GetDefaultLogLevel(
  (uint16)[!"$app"!] ,
  DefaultLogLevel);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetDefaultTraceStatus(
  boolean NewTraceStatus
[!IF "as:modconf('Dlt')/DltGeneral/DltSupportDefaultAPI='false'"!][!//
  , P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName
[!ENDIF!][!//
  )
{
  return Dlt_SetDefaultTraceStatus(
  (uint16)[!"$app"!] ,
  NewTraceStatus
[!IF "as:modconf('Dlt')/DltGeneral/DltSupportDefaultAPI='false'"!][!//
  , LogChannelName
[!ENDIF!][!//
  );
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetDefaultTraceStatus(
[!IF "as:modconf('Dlt')/DltGeneral/DltSupportDefaultAPI='false'"!][!//
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
[!ENDIF!][!//
  P2VAR(boolean, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) TraceStatus)
{
  return Dlt_GetDefaultTraceStatus(
  (uint16)[!"$app"!] ,
[!IF "as:modconf('Dlt')/DltGeneral/DltSupportDefaultAPI='false'"!][!//
  LogChannelName,
[!ENDIF!][!//
  TraceStatus);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_ResetToFactoryDefault(void)
{
  return Dlt_ResetToFactoryDefault(
  (uint16)[!"$app"!]
  );
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetMessageFiltering(
  boolean Status)
{
  return Dlt_SetMessageFiltering(
  (uint16)[!"$app"!] ,
  Status);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetLogChannelNames(
  P2VAR(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) NumberOfLogChannels,
  P2VAR(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) LogChannelNames)
{
  return Dlt_GetLogChannelNames(
  (uint16)[!"$app"!] ,
  NumberOfLogChannels,
  LogChannelNames);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetLogChannelAssignment(
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  Dlt_AssignmentOperation AddRemoveOp)
{
  return Dlt_SetLogChannelAssignment(
  (uint16)[!"$app"!] ,
  AppId,
  ContextId,
  LogChannelName,
  AddRemoveOp);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetLogChannelThreshold(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  Dlt_MessageLogLevelType NewThreshold,
  boolean NewTraceStatus)
{
  return Dlt_SetLogChannelThreshold(
  (uint16)[!"$app"!] ,
  LogChannelName,
  NewThreshold,
  NewTraceStatus);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetLogChannelThreshold(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  P2VAR(Dlt_MessageLogLevelType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) Threshold,
  P2VAR(boolean, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) TraceStatus)
{
  return Dlt_GetLogChannelThreshold(
  (uint16)[!"$app"!] ,
  LogChannelName,
  Threshold,
  TraceStatus);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_StoreConfiguration(void)
{
  return Dlt_StoreConfiguration((uint16)[!"$app"!] );
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetLogChannelDebugMode(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  Dlt_DebugModeType NewDebugMode)
{
  return Dlt_SetLogChannelDebugMode((uint16)[!"$app"!] , LogChannelName, NewDebugMode);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetLogChannelDebugMode(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName,
  P2VAR(Dlt_DebugModeType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) DebugModePtr)
{
  return Dlt_GetLogChannelDebugMode((uint16)[!"$app"!] , LogChannelName, DebugModePtr);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_TriggerLogChannelDebugEvent(
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogChannelName)
{
  return Dlt_TriggerLogChannelDebugEvent((uint16)[!"$app"!], LogChannelName);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SetState(
  Dlt_GlobalStateType NewState)
{
  return Dlt_SetState((uint16)[!"$app"!] , NewState);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_GetState(
  P2VAR(Dlt_GlobalStateType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_VAR) CurrentStatePtr)
{
  return Dlt_GetState((uint16)[!"$app"!] , CurrentStatePtr);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SendLogMessage(
  Dlt_SessionIDType SessionId,
  P2CONST(Dlt_MessageLogInfoType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogInfo,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) LogData,
  uint16 LogDataLength)
{
  return Dlt_SendLogMessage((uint16)[!"$app"!] , SessionId, LogInfo, LogData, LogDataLength);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_SendTraceMessage(
  Dlt_SessionIDType SessionId,
  P2CONST(Dlt_MessageTraceInfoType, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) TraceInfo,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) TraceData,
  uint16 TraceDataLength)
{
  return Dlt_SendTraceMessage((uint16)[!"$app"!] , SessionId, TraceInfo, TraceData, TraceDataLength);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_RegisterContext(
  Dlt_SessionIDType SessionId,
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) AppDescription,
  uint8 LenAppDescription,
  P2CONST(uint8, AUTOMATIC, RTE_DLT_[!"text:toupper($app)"!]_APPL_DATA) ContextDescription,
  uint8 LenContextDescription)
{
  return Dlt_RegisterContext(
  (uint16)[!"$app"!] ,
  SessionId,
  AppId,
  ContextId,
  AppDescription,
  LenAppDescription,
  ContextDescription,
  LenContextDescription);
}

FUNC(Std_ReturnType, Dlt_[!"$app"!]_CODE) Dlt_[!"$app"!]_UnregisterContext(
  Dlt_SessionIDType SessionId,
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId)
{
  return Dlt_UnregisterContext(
  (uint16)[!"$app"!] ,
  SessionId,
  AppId,
  ContextId);
}

FUNC(void, Dlt_[!"$app"!]_CODE) Dlt_MainFunction_[!"$app"!](void)
{
  Dlt_MainFunction((uint16)[!"$app"!] );
}
#define DLT_STOP_SEC_CODE
#include "Dlt_MemMap.h"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
