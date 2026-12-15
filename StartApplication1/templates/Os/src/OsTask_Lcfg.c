[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Autostart.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Priorities.m"!][!//
[!INCLUDE "Os_Threads.m"!][!//
#define OS_TASK_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Task_Lcfg.h"
#include "Os_Task.h"
#include "Os_AccessCheck_Lcfg.h"
#include "Os_Application_Lcfg.h"
#include "Os_Common.h"
#include "Os_Core_Lcfg.h"
#include "Os_Core.h"
#include "Os_Error.h"
#include "Os_Ioc.h"
#include "Os_Lcfg.h"
#include "Os_MemoryProtection_Lcfg.h"
#include "Os_Scheduler_Types.h"
#include "Os_Stack_Lcfg.h"
#include "Os_TaskInt.h"
#include "Os_Thread.h"
#include "Os_TimingProtection_Lcfg.h"
#include "Os_Trace_Lcfg.h"
#include "Os_Hal_Context_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsTask/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
OS_LOCAL VAR(Os_TaskType, OS_VAR_NOINIT) OsCfg_Task_[!"as:name(.)"!]_Dyn;
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsTask/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Object"!][!//
[!CALL "TaskPriority"!][!//
[!CALL "ThreadStack"!][!//
[!CALL "Access", "refs"="text:join(OsTaskAccessingApplication/*,'|')", "home"="$owner"!][!//
[!CALL "AppModes", "appRefs"="text:join(OsTaskAutostart/OsTaskAppModeRef/*,'|')"!][!//
CONST(Os_TaskConfigType, OS_CONST) OsCfg_Task_[!"$name"!] =
{
  {
    &OsCfg_Hal_Context_[!"$name"!],
    &OsCfg_Hal_Context_[!"$name"!]_Dyn,
    &OsCfg_Stack_[!"$stack"!],
    OS_TASK_CASTDYN_TASK_2_THREAD(OsCfg_Task_[!"$name"!]_Dyn),
    &OsCfg_App_[!"$owner"!],
    &OsCfg_Core_[!"$core"!],
    &OsCfg_Core_[!"$core"!]_Dyn.IntApiState,
    NULL_PTR,
    NULL_PTR,
    &OsCfg_AccessCheck_NoAccess,
    NULL_PTR,
    NULL_PTR,
    OS_CALLCONTEXT_TASK,
    &Os_TaskCallPreTaskHook,
    TRUE,
    [!"text:toupper(OsTaskUsesFpu)"!]
  },
  (Os_TaskPrioType)[!"$homePrio"!]u,
  [!"$name"!],
  (Os_TaskPrioType)[!"$runPrio"!]u,
  (Os_ActivationCntType)[!"num:i(OsTaskActivation)"!]u,
  [!"$modes"!],
  [!"$mask"!],
  0u,
  FALSE,
  (boolean)[!IF "OsTaskType='EXTENDED' or count(OsTaskEventRef/*)>0"!]TRUE[!ELSE!]FALSE[!ENDIF!],
  OS_TASKSCHEDULE_[!IF "OsTaskStackSharing='true'"!]PROHIBITED[!ELSE!]ALLOWED[!ENDIF!]
};

[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_TaskConfigType, OS_CONST, OS_CONST) OsCfg_TaskRefs[OS_TASKID_COUNT + 1] =
{
[!LOOP "node:order(OsTask/*)"!][!//
  OS_TASK_CASTCONFIG_TASK_2_TASK(OsCfg_Task_[!"as:name(.)"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
