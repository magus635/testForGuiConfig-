[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_AlarmAction.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_Schedule.m"!][!//
#define OS_APPLICATION_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Application_Cfg.h"
#include "Os_Application_Lcfg.h"
#include "Os_Application.h"
#include "Os_Alarm_Lcfg.h"
#include "Os_Alarm.h"
#include "Os_Common.h"
#include "Os_Core_Lcfg.h"
#include "Os_Counter_Lcfg.h"
#include "Os_Counter.h"
#include "Os_Hook_Lcfg.h"
#include "Os_Isr_Lcfg.h"
#include "Os_ScheduleTable_Lcfg.h"
#include "Os_ScheduleTable.h"
#include "Os_ServiceFunction_Lcfg.h"
#include "Os_Task_Lcfg.h"
#include "Os_Timer.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsApplication/*[OsApplicationCoreRef=$coreRef])"!][!//
OS_LOCAL VAR(Os_AppType, OS_VAR_NOINIT) OsCfg_App_[!"as:name(.)"!]_Dyn;
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsApplication/*[OsApplicationCoreRef=$coreRef])"!][!//
[!VAR "app" = "as:name(.)"!][!//
[!VAR "upperApp" = "text:toupper($app)"!][!//
OS_LOCAL CONST(Os_AlarmConfigRefType, OS_CONST) OsCfg_App_[!"$app"!]_AlarmRefs[OS_CFG_NUM_APP_[!"$upperApp"!]_ALARMS + 1u] =
{
[!LOOP "node:order(node:refs(OsAppAlarmRef/*))"!][!//
[!CALL "AlarmAction"!][!//
  OS_ALARM_CASTCONFIG_ALARM[!"text:toupper($kind)"!]_2_ALARM(OsCfg_Alarm_[!"as:name(.)"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_CounterConfigRefType, OS_CONST) OsCfg_App_[!"$app"!]_CounterRefs[OS_CFG_NUM_APP_[!"$upperApp"!]_COUNTERS + 1u] =
{
[!LOOP "node:order(node:refs(OsAppCounterRef/*))"!][!//
  OS_COUNTER_CASTCONFIG_TIMERPFRT_2_COUNTER(OsCfg_Counter_[!"as:name(.)"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_HookConfigRefType, OS_CONST) OsCfg_App_[!"$app"!]_HookRefs[OS_CFG_NUM_APP_[!"$upperApp"!]_HOOKS + 1u] =
{
  NULL_PTR
};
OS_LOCAL CONST(Os_IsrConfigRefType, OS_CONST) OsCfg_App_[!"$app"!]_IsrRefs[OS_CFG_NUM_APP_[!"$upperApp"!]_ISRS + 1u] =
{
[!LOOP "node:order(node:refs(OsAppIsrRef/*))"!][!//
[!IF "OsIsrCategory='CATEGORY_2'"!][!//
[!CALL "IsrRef"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_IsrCat1ConfigRefType, OS_CONST) OsCfg_App_[!"$app"!]_Cat1IsrRefs[OS_CFG_NUM_APP_[!"$upperApp"!]_CAT1ISRS + 1u] =
{
[!LOOP "node:order(node:refs(OsAppIsrRef/*))"!][!//
[!IF "OsIsrCategory='CATEGORY_1'"!][!//
  (Os_IsrCat1ConfigRefType) &OsCfg_Isr_[!"as:name(.)"!],
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_SchTConfigRefType, OS_CONST) OsCfg_App_[!"$app"!]_SchTRefs[OS_CFG_NUM_APP_[!"$upperApp"!]_SCHTS + 1u] =
{
[!LOOP "node:order(node:refs(OsAppScheduleTableRef/*))"!][!//
[!CALL "ScheduleKind"!][!//
  OS_SCHT_CASTCONFIG_[!"$tableCast"!]_2_SCHT(OsCfg_SchT_[!"$tableName"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_TaskConfigRefType, OS_CONST) OsCfg_App_[!"$app"!]_TaskRefs[OS_CFG_NUM_APP_[!"$upperApp"!]_TASKS + 1u] =
{
[!LOOP "node:order(node:refs(OsAppTaskRef/*))"!][!//
  OS_TASK_CASTCONFIG_TASK_2_TASK(OsCfg_Task_[!"as:name(.)"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_ServiceConfigRefType, OS_CONST) OsCfg_App_[!"$app"!]_ServiceRefs[OS_CFG_NUM_APP_[!"$upperApp"!]_SERVICES + 1u] =
{
  NULL_PTR
};
CONST(Os_AppConfigType, OS_CONST) OsCfg_App_[!"$app"!] =
{
  &OsCfg_App_[!"$app"!]_Dyn,
  &OsCfg_Core_[!"$core"!],
  OS_APPID2MASK([!"$app"!]),
[!LOOP "text:split('Task Isr Cat1Isr Counter Alarm SchT Service',' ')"!][!//
  OsCfg_App_[!"$app"!]_[!"."!]Refs,
  (Os_ObjIdxType)OS_CFG_NUM_APP_[!"$upperApp"!]_[!"text:toupper(.)"!]S,
[!ENDLOOP!][!//
  NULL_PTR,
  NULL_PTR,
  NULL_PTR,
  OsCfg_App_[!"$app"!]_HookRefs,
  (Os_ObjIdxType)OS_CFG_NUM_APP_[!"$upperApp"!]_HOOKS,
  NULL_PTR,
[!IF "node:exists(OsRestartTask)"!][!//
  &OsCfg_Task_[!"as:name(node:ref(OsRestartTask))"!],
[!ELSE!][!//
  NULL_PTR,
[!ENDIF!][!//
  [!"text:toupper(OsTrusted)"!],
  [!"text:toupper(OsApplicationIsPrivileged)"!],
  [!"text:toupper(OsTrustedApplicationDelayTimingViolationCall)"!],
  [!"$app"!]
};

[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_AppConfigType, OS_CONST, OS_CONST) OsCfg_AppRefs[OS_APPID_COUNT + 1] =
{
[!LOOP "node:order(OsApplication/*)"!][!//
  &OsCfg_App_[!"as:name(.)"!],
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
