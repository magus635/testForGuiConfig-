[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Autostart.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_AlarmAction.m"!][!//
#define OS_ALARM_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Alarm_Lcfg.h"
#include "Os_Alarm.h"
#include "Os_Application_Lcfg.h"
#include "Os_Cfg.h"
#include "Os_Common.h"
#include "Os_Counter_Lcfg.h"
#include "Os_Counter.h"
#include "Os_Task_Lcfg.h"
#include "Os_Timer.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsAlarm/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
OS_LOCAL VAR(Os_AlarmType, OS_VAR_NOINIT) OsCfg_Alarm_[!"as:name(.)"!]_Dyn;
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsAlarm/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Object"!][!//
[!CALL "AlarmAction"!][!//
[!CALL "Access", "refs"="text:join(OsAlarmAccessingApplication/*,'|')", "home"="$owner"!][!//
[!VAR "counter" = "as:name(node:ref(OsAlarmCounterRef))"!][!//
CONST(Os_Alarm[!"$kind"!]ConfigType, OS_CONST) OsCfg_Alarm_[!"$name"!] =
{
  {
    {
      OS_ALARM_CASTDYN_ALARM_2_JOB(OsCfg_Alarm_[!"$name"!]_Dyn),
      OS_COUNTER_CASTCONFIG_TIMERPFRT_2_COUNTER(OsCfg_Counter_[!"$counter"!]),
      Os_AlarmAction[!"$kind"!]
    },
    {
[!IF "count(OsAlarmAutostart/*)>0"!][!//
[!CALL "AppModes", "appRefs"="text:join(OsAlarmAutostart/OsAlarmAppModeRef/*,'|')"!][!//
[!CALL "StartTick", "value"="OsAlarmAutostart/OsAlarmAlarmTime", "maxValue"="node:ref(OsAlarmCounterRef)/OsCounterMaxAllowedValue", "mode"="OsAlarmAutostart/OsAlarmAutostartType"!][!//
      [!"$startTime"!]u,
      [!"num:i(OsAlarmAutostart/OsAlarmCycleTime)"!]u,
      [!"$modes"!],
      OS_ALARMMODE_[!"OsAlarmAutostart/OsAlarmAutostartType"!]
[!ELSE!][!//
      0u, 0u, OS_APPMODE_NONE, OS_ALARMMODE_ABSOLUTE
[!ENDIF!][!//
    },
    [!"$mask"!],
    &OsCfg_App_[!"$owner"!]
  },
[!IF "$kind='SetEvent'"!][!//
  &OsCfg_Task_[!"as:name(node:ref(OsAlarmAction/OsAlarmSetEvent/OsAlarmSetEventTaskRef))"!],
  [!"as:name(node:ref(OsAlarmAction/OsAlarmSetEvent/OsAlarmSetEventRef))"!]
[!ELSEIF "$kind='IncrementCounter'"!][!//
  OS_COUNTER_CASTCONFIG_TIMERPFRT_2_COUNTER(OsCfg_Counter_[!"as:name(node:ref(OsAlarmAction/OsAlarmIncrementCounter/OsAlarmIncrementCounterRef))"!])
[!ELSEIF "$kind='Callback'"!][!//
  [!"OsAlarmAction/OsAlarmCallback/OsAlarmCallbackName"!]
[!ELSE!][!//
  &OsCfg_Task_[!"as:name(node:ref(OsAlarmAction/OsAlarmActivateTask/OsAlarmActivateTaskRef))"!]
[!ENDIF!][!//
};

[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_AlarmConfigType, OS_CONST, OS_CONST) OsCfg_AlarmRefs[OS_ALARMID_COUNT + 1] =
{
[!LOOP "node:order(OsAlarm/*)"!][!//
[!CALL "AlarmAction"!][!//
  OS_ALARM_CASTCONFIG_ALARM[!"text:toupper($kind)"!]_2_ALARM(OsCfg_Alarm_[!"as:name(.)"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
