[!NOCODE!]
[!INCLUDE "EcuM_Model.m"!]
[!VAR "wakeFields" = "'|'"!]
[!IF "$hasPolling = 'true'"!][!VAR "wakeFields" = "concat($wakeFields, 'Polling|')"!][!ENDIF!]
[!IF "$hasCheckWakeup = 'true'"!][!VAR "wakeFields" = "concat($wakeFields, 'CheckWakeupTime|')"!][!ENDIF!]
[!IF "$comMRefCount > 0"!][!VAR "wakeFields" = "concat($wakeFields, 'ComMChannelRefsEndIdx|ComMChannelRefsStartIdx|')"!][!ENDIF!]
[!IF "$comMPncCount > 0"!][!VAR "wakeFields" = "concat($wakeFields, 'ComMPNCRefsEndIdx|ComMPNCRefsStartIdx|')"!][!ENDIF!]
[!IF "$hasResetReason = 'true'"!][!VAR "wakeFields" = "concat($wakeFields, 'Reason|')"!][!ENDIF!]
[!IF "$hasWakeHoles = 'true'"!][!VAR "wakeFields" = "concat($wakeFields, 'Valid|')"!][!ENDIF!]
[!IF "$hasValidation = 'true'"!][!VAR "wakeFields" = "concat($wakeFields, 'ValidationTime|')"!][!ENDIF!]
[!VAR "wakeColumns" = "'Polling|CheckWakeupTime|ComMChannelRefsEndIdx|ComMChannelRefsStartIdx|ComMPNCRefsEndIdx|ComMPNCRefsStartIdx|Reason|Valid|ValidationTime'"!]
[!VAR "sleepFields" = "'|WakeupSource|McuMode|'"!]
[!IF "$hasSleepPolling = 'true'"!][!VAR "sleepFields" = "concat($sleepFields, 'Polling|')"!][!ENDIF!]
[!IF "$hasSleepHoles = 'true'"!][!VAR "sleepFields" = "concat($sleepFields, 'Valid|')"!][!ENDIF!]
[!VAR "sleepColumns" = "'Polling|Valid|WakeupSource|McuMode'"!]

[!MACRO "EcuM_EmitMembers", "table"="", "columns"="", "fields"=""!]
[!FOR "column" = "1" TO "count(text:split($columns, '|'))"!][!//
  [!VAR "member" = "text:split($columns, '|')[num:i($column)]"!][!//
  [!IF "contains($fields, concat('|', $member, '|'))"!][!//
  EcuM_[!"$member"!]Of[!"$table"!]Type [!"$member"!]Of[!"$table"!];
  [!ENDIF!][!//
[!ENDFOR!][!//
[!ENDMACRO!]

[!MACRO "EcuM_OptionalTypes"!]
[!IF "$bswMPartIsField = 'true'"!][!//
typedef boolean EcuM_BswMPartitionOfPartitionDataType;
[!ENDIF!][!//
[!IF "$perCoreResources = 'true'"!][!//
typedef uint8 EcuM_ResourceOfPartitionDataType;
[!ENDIF!][!//
[!IF "$hasPolling = 'true'"!][!//
typedef boolean EcuM_PollingOfWakeupSourceListType;
[!ENDIF!][!//
[!IF "$hasCheckWakeup = 'true'"!][!//
typedef [!IF "$wideCheckWakeup = 'true'"!]uint16[!ELSE!]uint8[!ENDIF!] EcuM_CheckWakeupTimeOfWakeupSourceListType;
[!ENDIF!][!//
[!IF "$hasValidation = 'true'"!][!//
typedef [!IF "$wideValidation = 'true'"!]uint16[!ELSE!]uint8[!ENDIF!] EcuM_ValidationTimeOfWakeupSourceListType;
[!ENDIF!][!//
[!IF "$hasResetReason = 'true'"!][!//
typedef uint8 EcuM_ReasonOfWakeupSourceListType;
[!ENDIF!][!//
[!IF "$hasWakeHoles = 'true'"!][!//
typedef boolean EcuM_ValidOfWakeupSourceListType;
[!ENDIF!][!//
[!IF "$comMPncCount > 0"!][!//
typedef [!"$pncIdxType"!] EcuM_ComMPNCRefsEndIdxOfWakeupSourceListType;
typedef [!"$pncIdxType"!] EcuM_ComMPNCRefsStartIdxOfWakeupSourceListType;
typedef [!"$pncIdxType"!] EcuM_SizeOfComMPNCRefsType;
typedef [!"$pncIdxType"!]_least EcuM_ComMPNCRefsIterType;
typedef struct
{
  uint8 PNCOfComMPNCRefs;
} EcuM_ComMPNCRefsType;
#define ECUM_NO_COMMPNCREFSSTARTIDXOFWAKEUPSOURCELIST [!"$pncIdxLimit"!]
#define ECUM_NO_COMMPNCREFSENDIDXOFWAKEUPSOURCELIST [!"$pncIdxLimit"!]
[!ENDIF!][!//
[!IF "$sleepCount > 0"!][!//
typedef [!IF "$sleepCount > 255"!]uint16[!ELSE!]uint8[!ENDIF!] EcuM_SizeOfSleepModeListType;
typedef uint32 EcuM_WakeupSourceOfSleepModeListType;
typedef uint8 EcuM_McuModeOfSleepModeListType;
typedef boolean EcuM_PollingOfSleepModeListType;
typedef boolean EcuM_ValidOfSleepModeListType;
typedef struct
{
[!CALL "EcuM_EmitMembers", "table" = "'SleepModeList'", "columns" = "$sleepColumns", "fields" = "$sleepFields"!][!//
} EcuM_SleepModeListType;
typedef struct
{
  EcuM_DriverFuncType FunctionOfDriverRestartList;
} EcuM_DriverRestartListType;
#define ECUM_ISDEF_WAKEUPSOURCEOFSLEEPMODELIST STD_OFF
[!ENDIF!][!//
[!IF "$hasValidationTable = 'true'"!][!//
typedef uint16 EcuM_ValidationTimeoutTableType;
[!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "EcuM_OptionalAccessors"!]
[!IF "$perCoreResources = 'true'"!][!//
#define EcuM_GetResourceOfPartitionData(Index) (EcuM_GetPartitionDataOfPCConfig()[(Index)].ResourceOfPartitionData)
#define EcuM_HasResourceOfPartitionData() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$hasPolling = 'true'"!][!//
#define EcuM_IsPollingOfWakeupSourceList(Index) ((EcuM_GetWakeupSourceListOfPCConfig()[(Index)].PollingOfWakeupSourceList) != FALSE)
[!ENDIF!][!//
[!IF "$hasCheckWakeup = 'true'"!][!//
#define EcuM_GetCheckWakeupTimeOfWakeupSourceList(Index) (EcuM_GetWakeupSourceListOfPCConfig()[(Index)].CheckWakeupTimeOfWakeupSourceList)
[!ENDIF!][!//
[!IF "$hasValidation = 'true'"!][!//
#define EcuM_GetValidationTimeOfWakeupSourceList(Index) (EcuM_GetWakeupSourceListOfPCConfig()[(Index)].ValidationTimeOfWakeupSourceList)
[!ENDIF!][!//
[!IF "$hasResetReason = 'true'"!][!//
#define EcuM_GetReasonOfWakeupSourceList(Index) (EcuM_GetWakeupSourceListOfPCConfig()[(Index)].ReasonOfWakeupSourceList)
[!ENDIF!][!//
[!IF "$hasWakeHoles = 'true'"!][!//
#define EcuM_IsValidOfWakeupSourceList(Index) ((EcuM_GetWakeupSourceListOfPCConfig()[(Index)].ValidOfWakeupSourceList) != FALSE)
[!ENDIF!][!//
[!IF "$hasValidationTable = 'true'"!][!//
#define EcuM_GetValidationTimeoutTable(Index) (EcuM_ValidationTimeoutTable[(Index)])
#define EcuM_SetValidationTimeoutTable(Index, Value) (EcuM_ValidationTimeoutTable[(Index)] = (Value))
#define EcuM_DecValidationTimeoutTable(Index) EcuM_ValidationTimeoutTable[(Index)]--
[!ENDIF!][!//
[!IF "$sleepCount > 0"!][!//
#define EcuM_GetSizeOfSleepModeList() [!"num:i($sleepCount)"!]u
#define EcuM_GetMcuModeOfSleepModeList(Index) (EcuM_SleepModeList[(Index)].McuModeOfSleepModeList)
#define EcuM_GetWakeupSourceOfSleepModeList(Index) (EcuM_SleepModeList[(Index)].WakeupSourceOfSleepModeList)
#define EcuM_GetFunctionOfDriverRestartList(Index) (EcuM_DriverRestartList[(Index)].FunctionOfDriverRestartList)
[!IF "$hasSleepPolling = 'true'"!][!//
#define EcuM_IsPollingOfSleepModeList(Index) ((EcuM_SleepModeList[(Index)].PollingOfSleepModeList) != FALSE)
[!ENDIF!][!//
[!IF "$hasSleepHoles = 'true'"!][!//
#define EcuM_IsValidOfSleepModeList(Index) ((EcuM_SleepModeList[(Index)].ValidOfSleepModeList) != FALSE)
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$comMPncCount > 0"!][!//
#define EcuM_GetSizeOfComMPNCRefs() [!"num:i($comMPncCount)"!]u
#define EcuM_GetComMPNCRefsStartIdxOfWakeupSourceList(Index) (EcuM_GetWakeupSourceListOfPCConfig()[(Index)].ComMPNCRefsStartIdxOfWakeupSourceList)
#define EcuM_GetComMPNCRefsEndIdxOfWakeupSourceList(Index) (EcuM_GetWakeupSourceListOfPCConfig()[(Index)].ComMPNCRefsEndIdxOfWakeupSourceList)
#define EcuM_IsComMPNCRefsUsedOfWakeupSourceList(Index) ((EcuM_GetComMPNCRefsStartIdxOfWakeupSourceList(Index) != ECUM_NO_COMMPNCREFSSTARTIDXOFWAKEUPSOURCELIST) != FALSE)
[!IF "$comMPncCount = 1"!][!//
#define EcuM_GetPNCOfComMPNCRefs(Index) ComMConf_ComMPnc_[!"$firstComMPncName"!]
[!ELSE!][!//
#define EcuM_GetPNCOfComMPNCRefs(Index) (EcuM_ComMPNCRefs[(Index)].PNCOfComMPNCRefs)
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$bswMAppCount > 0"!][!//
[!IF "$bswMPartIsField = 'true'"!][!//
#define EcuM_IsBswMPartitionOfPartitionData(Index) ((EcuM_GetPartitionDataOfPCConfig()[(Index)].BswMPartitionOfPartitionData) != FALSE)
[!ELSE!][!//
#define EcuM_IsBswMPartitionOfPartitionData(Index) (((TRUE)) != FALSE)
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "EcuM_OptionalData", "declaration"=""!]
[!IF "$comMPncCount > 1"!][!//
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
[!IF "$declaration != ''"!]extern [!ENDIF!]CONST(EcuM_ComMPNCRefsType, ECUM_CONST) EcuM_ComMPNCRefs[[!"num:i($comMPncCount)"!]][!IF "$declaration != ''"!];[!ELSE!] = {
[!CALL "EcuM_EmitReferenceRows", "symbols" = "$pncSymbols", "count" = "$comMPncCount"!][!//
};
[!ENDIF!]
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
[!ENDIF!][!//
[!IF "$sleepCount > 0"!][!//
extern FUNC(void, ECUM_CODE) EcuM_AL_DriverRestartList(void);
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
[!IF "$declaration != ''"!]extern [!ENDIF!]CONST(EcuM_DriverRestartListType, ECUM_CONST) EcuM_DriverRestartList[1][!IF "$declaration != ''"!];[!ELSE!] = {
  { EcuM_AL_DriverRestartList }
};
[!ENDIF!]
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
[!IF "$declaration != ''"!]extern [!ENDIF!]CONST(EcuM_SleepModeListType, ECUM_CONST) EcuM_SleepModeList[[!"num:i($sleepCount)"!]][!IF "$declaration != ''"!];[!ELSE!] = {
[!CALL "EcuM_EmitRows", "columns" = "$sleepColumns", "fields" = "$sleepFields", "rowData" = "$sleepRows", "count" = "$sleepCount", "emptyRow" = "'FALSE:FALSE:0u:0u'"!][!//
};
[!ENDIF!]
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
[!ENDIF!][!//
[!IF "$hasValidationTable = 'true'"!][!//
#define ECUM_START_SEC_VAR_NO_INIT_16
#include "EcuM_MemMap.h"
[!IF "$declaration != ''"!]extern [!ENDIF!]VAR(EcuM_ValidationTimeoutTableType, ECUM_VAR_NO_INIT) EcuM_ValidationTimeoutTable[[!"num:i($wkCount)"!]];
#define ECUM_STOP_SEC_VAR_NO_INIT_16
#include "EcuM_MemMap.h"
[!ENDIF!][!//
[!ENDMACRO!]

[!/* Row IDs can be sparse. Both declaration and initializer use the same column order. */!]
[!MACRO "EcuM_EmitRows", "columns"="", "fields"="", "rowData"="", "count"="", "emptyRow"=""!]
[!FOR "row" = "0" TO "$count - 1"!][!//
  [!VAR "rowText" = "substring-before(substring-after($rowData, concat('~', num:i($row), '=')), '|')"!][!//
  [!IF "$rowText = ''"!][!VAR "rowText" = "$emptyRow"!][!ENDIF!][!//
  [!VAR "rowValues" = "''"!][!//
  [!FOR "column" = "1" TO "count(text:split($columns, '|'))"!][!//
    [!VAR "member" = "text:split($columns, '|')[num:i($column)]"!][!//
    [!IF "contains($fields, concat('|', $member, '|'))"!][!//
      [!IF "$rowValues != ''"!][!VAR "rowValues" = "concat($rowValues, ', ')"!][!ENDIF!][!//
      [!VAR "rowValues" = "concat($rowValues, text:split($rowText, ':')[num:i($column)])"!][!//
    [!ENDIF!][!//
  [!ENDFOR!][!//
  { [!"$rowValues"!] }[!IF "$row + 1 < $count"!],[!ENDIF!]
[!ENDFOR!][!//
[!ENDMACRO!]

[!MACRO "EcuM_EmitReferenceRows", "symbols"="", "count"=""!]
[!FOR "row" = "1" TO "$count"!][!//
  { [!"text:split($symbols, '|')[num:i($row)]"!] }[!IF "$row < $count"!],[!ENDIF!]
[!ENDFOR!][!//
[!ENDMACRO!]

[!MACRO "EcuM_EmitCoreStatusVars"!]
[!IF "$partCount > 1"!][!//
[!FOR "core" = "1" TO "$partCount"!][!//
  [!VAR "appName" = "text:split($coreApps, '|')[num:i($core)]"!][!//
  [!VAR "appUpper" = "text:toupper($appName)"!][!//
#define ECUM_START_SEC_VAR_PARTITION_[!"$appUpper"!]_NOCACHE_NO_INIT_32
#include "EcuM_MemMap.h"
ECUM_LOCAL VAR(EcuM_CoreStatusType, ECUM_VAR_NO_INIT) EcuM_CoreStatus_[!"$appName"!];
#define ECUM_STOP_SEC_VAR_PARTITION_[!"$appUpper"!]_NOCACHE_NO_INIT_32
#include "EcuM_MemMap.h"
[!ENDFOR!][!//
[!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "EcuM_EmitPartitionRows"!]
[!VAR "osAppIndex" = "num:i(0)"!][!//
[!LOOP "$osApplications"!][!//
  [!VAR "appName" = "node:name(.)"!][!//
  [!VAR "partitionValues" = "''"!][!//
  [!IF "$bswMPartIsField = 'true'"!][!//
    [!VAR "partitionValues" = "concat(text:toupper(string(contains($bswMAppSet, concat('|', $appName, '|')))), ', ')"!][!//
  [!ENDIF!][!//
  [!IF "$ecuMPartIsField = 'true'"!][!//
    [!VAR "partitionValues" = "concat($partitionValues, text:toupper(string(contains($ecuMAppSet, concat('|', $appName, '|')))), ', ')"!][!//
  [!ENDIF!][!//
  [!VAR "partitionValues" = "concat($partitionValues, $appName)"!][!//
  [!IF "$perCoreResources = 'true'"!][!//
    [!VAR "appResource" = "substring-before(substring-after($appResources, concat('|', $appName, '=')), '~')"!][!//
    [!IF "$appResource = ''"!][!VAR "appResource" = "'0xFF'"!][!ENDIF!][!//
    [!VAR "partitionValues" = "concat($partitionValues, ', ', $appResource)"!][!//
  [!ENDIF!][!//
  { [!"$partitionValues"!] }[!IF "$osAppIndex + 1 < $partitionDataCount"!],[!ENDIF!]
[!VAR "osAppIndex" = "num:i($osAppIndex + 1)"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!]
[!ENDNOCODE!]
