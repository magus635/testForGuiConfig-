[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Autostart.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Schedule.m"!][!//
[!INCLUDE "Os_Expiry.m"!][!//
#define OS_SCHEDULETABLE_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_ScheduleTable_Cfg.h"
#include "Os_ScheduleTable_Lcfg.h"
#include "Os_ScheduleTable.h"
#include "Os_Application_Lcfg.h"
#include "Os_Cfg.h"
#include "Os_Common.h"
#include "Os_Task_Lcfg.h"
#include "Os_Hal_Cfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsScheduleTable/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "ScheduleKind"!][!//
OS_LOCAL VAR(Os_[!"$tableType"!]Type, OS_VAR_NOINIT) OsCfg_SchT_[!"$tableName"!]_Dyn;
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsScheduleTable/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "EachPoint", "purpose"="'declare'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsScheduleTable/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Object"!][!//
[!CALL "EachPoint", "purpose"="'config'"!][!//
[!CALL "Access", "refs"="text:join(OsSchTblAccessingApplication/*,'|')", "home"="$owner"!][!//
[!VAR "startTime" = "0"!][!//
[!VAR "startMode" = "'NON'"!][!//
[!CALL "AppModes", "appRefs"="text:join(OsScheduleTableAutostart/OsScheduleTableAppModeRef/*,'|')"!][!//
[!IF "node:exists(OsScheduleTableAutostart/OsScheduleTableAutostartType)"!][!//
[!VAR "startMode" = "OsScheduleTableAutostart/OsScheduleTableAutostartType"!][!//
[!IF "node:exists(OsScheduleTableAutostart/OsScheduleTableStartValue)"!][!//
[!CALL "StartTick", "value"="OsScheduleTableAutostart/OsScheduleTableStartValue", "maxValue"="node:ref(OsScheduleTableCounterRef)/OsCounterMaxAllowedValue", "mode"="$startMode"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
CONST(Os_[!"$tableType"!]ConfigType, OS_CONST) OsCfg_SchT_[!"$tableName"!] =
[!IF "$tableKind='EXPLICIT'"!][!//
{
[!ENDIF!][!//
{
  {
    OS_SCHT_CASTDYN_[!"$tableCast"!]_2_JOB(OsCfg_SchT_[!"$tableName"!]_Dyn),
    OS_COUNTER_CASTCONFIG_TIMERPFRT_2_COUNTER(OsCfg_Counter_[!"as:name(node:ref(OsScheduleTableCounterRef))"!]),
    &Os_SchTWorkScheduleTable
  },
  {
    [!"num:i($startTime)"!]u,
    OS_SCHT_AUTOSTART_[!"$startMode"!],
    [!"$modes"!]
  },
  OS_SCHT_SYNC_KIND_[!"$tableKind"!],
  [!"$mask"!],
  &OsCfg_App_[!"$owner"!],
  OS_SCHT_CASTCONFIG_[!"$firstCast"!]_2_SCHTEXPO(OsCfg_ExPo_[!"$tableName"!]_[!"$first"!]),
[!IF "$repeat='true'"!][!//
  OS_SCHT_CASTCONFIG_[!"$tableCast"!]_2_SCHT(OsCfg_SchT_[!"$tableName"!])
[!ELSE!][!//
  NULL_PTR
[!ENDIF!][!//
[!IF "$tableKind='EXPLICIT'"!][!//
},
  ((Os_TickType)[!IF "node:exists(OsScheduleTableSync/OsScheduleTblExplicitPrecision)"!][!"num:i(OsScheduleTableSync/OsScheduleTblExplicitPrecision)"!][!ELSE!]0[!ENDIF!]),
  ((Os_TickType)[!"$duration"!]),
  ((Os_TickType)([!"$duration"!] / 2))
[!ENDIF!][!//
};
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_SchTConfigType, OS_CONST, OS_CONST) OsCfg_SchTRefs[OS_SCHTID_COUNT + 1] =
{
[!LOOP "node:order(as:modconf('Os')/OsScheduleTable/*)"!][!//
[!CALL "ScheduleKind"!][!//
  OS_SCHT_CASTCONFIG_[!"$tableCast"!]_2_SCHT(OsCfg_SchT_[!"$tableName"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
