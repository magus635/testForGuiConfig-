[!NOCODE!]
[!/* FlexUserCreator and AlarmClockCreator associate alarm IDs and permissions with user handles. */!]
[!VAR "modeHandling" = "EcuMFlexGeneral/EcuMModeHandling = 'true'"!]
[!VAR "defensive" = "EcuMFlexGeneral/EcuMEnableDefBehaviour = 'true'"!]
[!VAR "alarmEnabled" = "EcuMFlexGeneral/EcuMAlarmClockPresent = 'true'"!]
[!VAR "userList" = "node:order($flex/EcuMFlexUserConfig/*, 'num:i(EcuMFlexUser)')"!]
[!VAR "userCount" = "num:i(count($userList))"!]
[!VAR "alarmClocks" = "node:order($flex/EcuMAlarmClock/*, 'num:i(EcuMAlarmClockId)')"!]
[!VAR "alarmCount" = "num:i(0)"!]
[!VAR "alarmByUser" = "''"!]
[!VAR "goDownUsers" = "'|'"!]
[!VAR "setClockUsers" = "'|'"!]
[!VAR "hasGoDown" = "'false'"!]
[!VAR "hasSetClock" = "'false'"!]
[!VAR "hasModuleId" = "'false'"!]
[!VAR "userRows" = "''"!]
[!IF "$alarmEnabled = 'true'"!]
  [!IF "node:refvalid(EcuMFlexGeneral/EcuMAlarmWakeupSource) != 'true'"!]
    [!ERROR "EcuM alarm clocks require EcuMAlarmWakeupSource"!]
  [!ENDIF!]
  [!VAR "alarmSource" = "node:name(node:ref(EcuMFlexGeneral/EcuMAlarmWakeupSource))"!]
  [!IF "not(starts-with($alarmSource, 'ECUM_WKSOURCE_'))"!]
    [!VAR "alarmSource" = "concat('ECUM_WKSOURCE_', $alarmSource)"!]
  [!ENDIF!]
  [!VAR "gpt" = "node:ref($flex/EcuMGptChannelRef)"!]
  [!IF "not(node:exists($gpt/GptChannelTickFrequency))"!]
    [!ERROR "EcuMGptChannelRef must resolve to a GPT channel with GptChannelTickFrequency"!]
  [!ENDIF!]
  [!VAR "gptChannel" = "concat('GptConf_GptChannelConfiguration_', node:name($gpt))"!]
  [!VAR "gptValue" = "num:i(node:value($gpt/GptChannelTickFrequency))"!]
  [!IF "$gptValue < 1"!][!ERROR "The EcuM GPT timer requires a positive channel tick frequency"!][!ENDIF!]
  [!LOOP "$alarmClocks"!]
    [!IF "num:i(EcuMAlarmClockId) != $alarmCount or $alarmCount >= 255"!]
      [!ERROR!]Expected the next EcuMAlarmClockId to be [!"$alarmCount"!] on [!"node:name(.)"!]. The value 255 is reserved.[!ENDERROR!]
    [!ENDIF!]
    [!IF "node:refvalid(EcuMAlarmClockUser) != 'true'"!][!ERROR "Unresolved EcuMAlarmClockUser"!][!ENDIF!]
    [!VAR "userPath" = "node:path(node:ref(EcuMAlarmClockUser))"!]
    [!IF "contains($alarmByUser, concat('|', $userPath, '='))"!]
      [!ERROR!]More than one alarm clock references [!"$userPath"!].[!ENDERROR!]
    [!ENDIF!]
    [!VAR "alarmByUser" = "concat($alarmByUser, '|', $userPath, '=', $alarmCount, 'u~')"!]
    [!VAR "alarmCount" = "num:i($alarmCount + 1)"!]
  [!ENDLOOP!]
  [!IF "$alarmCount = 0"!][!ERROR "Alarm clock support requires at least one EcuMAlarmClock"!][!ENDIF!]
  [!LOOP "$flex/EcuMSetClockAllowedUsers/EcuMSetClockAllowedUserRef/*"!]
    [!IF "node:refvalid(.) != 'true'"!][!ERROR "Unresolved EcuMSetClockAllowedUserRef"!][!ENDIF!]
    [!VAR "setClockUsers" = "concat($setClockUsers, node:path(node:ref(.)), '|')"!]
  [!ENDLOOP!]
[!ENDIF!]
[!IF "$defensive = 'true'"!]
  [!LOOP "$flex/EcuMGoDownAllowedUsers/EcuMGoDownAllowedUserRef/*"!]
    [!IF "node:refvalid(.) != 'true'"!][!ERROR "Unresolved EcuMGoDownAllowedUserRef"!][!ENDIF!]
    [!VAR "goDownUsers" = "concat($goDownUsers, node:path(node:ref(.)), '|')"!]
  [!ENDLOOP!]
[!ENDIF!]

[!IF "$defensive = 'true' or $alarmEnabled = 'true' or $modeHandling = 'true'"!]
  [!VAR "nextUser" = "num:i(0)"!]
  [!LOOP "$userList"!]
    [!IF "num:i(EcuMFlexUser) != $nextUser"!]
      [!ERROR!]Expected EcuMFlexUser [!"$nextUser"!] on [!"node:name(.)"!]. User IDs must be contiguous from zero.[!ENDERROR!]
    [!ENDIF!]
    [!VAR "userPath" = "node:path(.)"!]
    [!VAR "moduleId" = "num:i(0)"!]
    [!IF "$defensive = 'true' and node:exists(EcuMGoDownRequestID)"!]
      [!VAR "moduleId" = "num:i(EcuMGoDownRequestID)"!]
      [!IF "$moduleId > 0"!][!VAR "hasModuleId" = "'true'"!][!ENDIF!]
    [!ENDIF!]
    [!VAR "allowDown" = "'FALSE'"!]
    [!IF "contains($goDownUsers, concat('|', $userPath, '|'))"!]
      [!IF "$moduleId = 0"!][!ERROR!]Missing EcuMGoDownRequestID for [!"node:name(.)"!].[!ENDERROR!][!ENDIF!]
      [!VAR "allowDown" = "'TRUE'"!]
      [!VAR "hasGoDown" = "'true'"!]
    [!ENDIF!]
    [!VAR "allowClock" = "'FALSE'"!]
    [!IF "contains($setClockUsers, concat('|', $userPath, '|'))"!]
      [!VAR "allowClock" = "'TRUE'"!]
      [!VAR "hasSetClock" = "'true'"!]
    [!ENDIF!]
    [!VAR "alarmId" = "substring-before(substring-after($alarmByUser, concat('|', $userPath, '=')), '~')"!]
    [!IF "$alarmId = ''"!][!VAR "alarmId" = "'255u'"!][!ENDIF!]
    [!VAR "userRows" = "concat($userRows, '~', $nextUser, '=', $allowDown, ':', $allowClock, ':', $moduleId, 'u:', $alarmId, '|')"!]
    [!VAR "nextUser" = "num:i($nextUser + 1)"!]
  [!ENDLOOP!]
[!ENDIF!]
[!VAR "userFields" = "'|'"!]
[!IF "$hasGoDown = 'true'"!][!VAR "userFields" = "concat($userFields, 'GoDownAllowed|')"!][!ENDIF!]
[!IF "$hasSetClock = 'true'"!][!VAR "userFields" = "concat($userFields, 'SetClockAllowed|')"!][!ENDIF!]
[!IF "$hasModuleId = 'true'"!][!VAR "userFields" = "concat($userFields, 'ModuleId|')"!][!ENDIF!]
[!IF "$alarmEnabled = 'true'"!][!VAR "userFields" = "concat($userFields, 'AlarmClockId|')"!][!ENDIF!]
[!VAR "userColumns" = "'GoDownAllowed|SetClockAllowed|ModuleId|AlarmClockId'"!]
[!VAR "hasUserConfig" = "($userCount > 0 and $userFields != '|')"!]

[!MACRO "EcuM_FlexTypes"!]
[!IF "$hasUserConfig = 'true'"!][!//
typedef boolean EcuM_GoDownAllowedOfFlexUserType;
typedef boolean EcuM_SetClockAllowedOfFlexUserType;
typedef uint16 EcuM_ModuleIdOfFlexUserType;
typedef uint8 EcuM_AlarmClockIdOfFlexUserType;
typedef struct
{
[!CALL "EcuM_EmitMembers", "table" = "'FlexUser'", "columns" = "$userColumns", "fields" = "$userFields"!][!//
} EcuM_FlexUserType;
[!ENDIF!][!//
[!IF "$modeHandling = 'true'"!][!//
typedef uint8_least EcuM_UserTableIterType;
#define ECUM_USERTABLE [!IF "$userCount > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "EcuM_FlexAccessors"!]
[!IF "$hasUserConfig = 'true'"!][!//
#define EcuM_GetSizeOfFlexUser() [!"num:i($userCount)"!]u
[!IF "$hasModuleId = 'true'"!][!//
#define EcuM_GetModuleIdOfFlexUser(Index) (EcuM_FlexUser[(Index)].ModuleIdOfFlexUser)
[!ENDIF!][!//
[!IF "$hasGoDown = 'true'"!][!//
#define ECUM_ISDEF_GODOWNALLOWEDOFFLEXUSER STD_OFF
#define EcuM_IsGoDownAllowedOfFlexUser(Index) ((EcuM_FlexUser[(Index)].GoDownAllowedOfFlexUser) != FALSE)
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$alarmEnabled = 'true'"!][!//
#define EcuM_GetGptChannel() [!"$gptChannel"!]
#define EcuM_GetGptValue() [!"num:i($gptValue)"!]u
#define EcuM_GetSizeOfAlarmClockTimeOut() [!"num:i($alarmCount)"!]u
#define EcuM_GetAlarmClockIdOfFlexUser(Index) (EcuM_FlexUser[(Index)].AlarmClockIdOfFlexUser)
#define EcuM_GetAlarmClockTimeOut(Index) (EcuM_AlarmClockTimeOut[(Index)])
#define EcuM_SetAlarmClockTimeOut(Index, Value) (EcuM_AlarmClockTimeOut[(Index)] = (Value))
[!IF "$hasSetClock = 'true'"!][!//
#define EcuM_IsSetClockAllowedOfFlexUser(Index) ((EcuM_FlexUser[(Index)].SetClockAllowedOfFlexUser) != FALSE)
[!ELSE!][!//
#define EcuM_IsSetClockAllowedOfFlexUser(Index) (FALSE != FALSE)
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$modeHandling = 'true'"!][!//
#define EcuM_GetSizeOfUserTable() [!"num:i($userCount)"!]u
[!IF "$userCount > 0"!][!//
#define EcuM_GetUserTable(Index) (EcuM_UserTable[(Index)])
#define EcuM_SetUserTable(Index, Value) (EcuM_UserTable[(Index)] = (Value))
[!ENDIF!][!//
#define EcuM_GetRunRequestCounter() (EcuM_RunRequestCounter)
#define EcuM_SetRunRequestCounter(Value) (EcuM_RunRequestCounter = (Value))
#define EcuM_IncRunRequestCounter() EcuM_RunRequestCounter++
#define EcuM_DecRunRequestCounter() EcuM_RunRequestCounter--
#define EcuM_GetPostRunRequestCounter() (EcuM_PostRunRequestCounter)
#define EcuM_SetPostRunRequestCounter(Value) (EcuM_PostRunRequestCounter = (Value))
#define EcuM_IncPostRunRequestCounter() EcuM_PostRunRequestCounter++
#define EcuM_DecPostRunRequestCounter() EcuM_PostRunRequestCounter--
#define EcuM_GetBswMCurrentModuleState() (EcuM_BswMCurrentModuleState)
#define EcuM_SetBswMCurrentModuleState(Value) (EcuM_BswMCurrentModuleState = (Value))
#define EcuM_GetBswMRequestedModuleState() (EcuM_BswMRequestedModuleState)
#define EcuM_SetBswMRequestedModuleState(Value) (EcuM_BswMRequestedModuleState = (Value))
[!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "EcuM_FlexData", "declaration"=""!]
[!IF "$hasUserConfig = 'true'"!][!//
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
[!IF "$declaration != ''"!]extern [!ENDIF!]CONST(EcuM_FlexUserType, ECUM_CONST) EcuM_FlexUser[[!"num:i($userCount)"!]][!IF "$declaration != ''"!];[!ELSE!] = {
[!CALL "EcuM_EmitRows", "columns" = "$userColumns", "fields" = "$userFields", "rowData" = "$userRows", "count" = "$userCount"!][!//
};
[!ENDIF!]
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
[!ENDIF!][!//
[!IF "$alarmEnabled = 'true'"!][!//
#define ECUM_START_SEC_VAR_NO_INIT_32
#include "EcuM_MemMap.h"
[!IF "$declaration != ''"!]extern [!ENDIF!]VAR(uint32, ECUM_VAR_NO_INIT) EcuM_AlarmClockTimeOut[[!"num:i($alarmCount)"!]];
#define ECUM_STOP_SEC_VAR_NO_INIT_32
#include "EcuM_MemMap.h"
[!ENDIF!][!//
[!IF "$modeHandling = 'true'"!][!//
#define ECUM_START_SEC_VAR_NO_INIT_8
#include "EcuM_MemMap.h"
[!IF "$declaration != ''"!]extern [!ENDIF!]VAR(uint8, ECUM_VAR_NO_INIT) EcuM_RunRequestCounter;
[!IF "$declaration != ''"!]extern [!ENDIF!]VAR(uint8, ECUM_VAR_NO_INIT) EcuM_PostRunRequestCounter;
#define ECUM_STOP_SEC_VAR_NO_INIT_8
#include "EcuM_MemMap.h"
#define ECUM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EcuM_MemMap.h"
[!IF "$declaration != ''"!]extern [!ENDIF!]VAR(EcuM_StateType, ECUM_VAR_NO_INIT) EcuM_BswMCurrentModuleState;
[!IF "$declaration != ''"!]extern [!ENDIF!]VAR(EcuM_StateType, ECUM_VAR_NO_INIT) EcuM_BswMRequestedModuleState;
[!IF "$userCount > 0"!][!//
[!IF "$declaration != ''"!]extern [!ENDIF!]VAR(EcuM_UserType, ECUM_VAR_NO_INIT) EcuM_UserTable[[!"num:i($userCount)"!]];
[!ENDIF!][!//
#define ECUM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EcuM_MemMap.h"
[!ENDIF!][!//
[!ENDMACRO!]
[!ENDNOCODE!]
