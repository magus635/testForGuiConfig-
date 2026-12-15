[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Threads.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_IsrLevels.m"!][!//
[!INCLUDE "Os_Context.m"!][!//
[!INCLUDE "Os_HalThread.m"!][!//
#define OS_HAL_CONTEXT_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Hal_Context_Lcfg.h"
#include "Os_Hal_Context.h"
#include "OsInt.h"
#include "Os_Core.h"
#include "Os_Hook_Lcfg.h"
#include "Os_Hook.h"
#include "Os_Ioc_Lcfg.h"
#include "Os_Isr_Lcfg.h"
#include "Os_Lcfg.h"
#include "Os_Stack_Lcfg.h"
#include "Os_Task_Lcfg.h"
#include "Os_Task.h"
#include "Os_Hal_Core.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!CALL "ContextRam", "external"="''"!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "text:split($systemHooks,' ')"!][!//
[!CALL "HookType"!][!//
[!CALL "HalThread", "thread"="$fullHook", "stackName"="concat($core,'_',$stackRole)", "initial"="concat($disableLevel,'u')", "function"="concat('Os_HookWrapper',$wrapper)", "trap"="$trapFunc"!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Interrupt"!][!//
[!CALL "ThreadStack"!][!//
[!VAR "lock" = "$disableLevel"!][!//
[!IF "OsIsrEnableNesting='true'"!][!VAR "lock" = "$level"!][!ENDIF!][!//
[!CALL "HalThread", "thread"="$name", "stackName"="$stack", "initial"="concat($lock,'u')", "function"="concat('Os_Isr_',$entry)", "trap"="'Os_TrapIsrEpilogue'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsTask/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Object"!][!//
[!CALL "ThreadStack"!][!//
[!VAR "func" = "concat('Os_Task_',$name)"!][!//
[!IF "$name=$idle"!][!VAR "func" = "'Os_Task_Os_IdleTask'"!][!ENDIF!][!//
[!CALL "HalThread", "thread"="$name", "stackName"="$stack", "initial"="'OS_HAL_TASK_LEVEL'", "function"="$func", "trap"="'Os_TrapTaskMissingTerminateTask'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
CONST(Os_Hal_ContextStackConfigType, OS_CONST) OsCfg_Hal_Stack_[!"$core"!]_Kernel =
{
  (uint32)(OS_STACK_GETLIMIT(OsCfg_Stack_[!"$core"!]_Kernel_Dyn)),
  (uint32)0uL,
  0uL,
};
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2VAR(Os_ExceptionContextType, AUTOMATIC, OS_CONST) OsCfg_Hal_Context_ExceptionContextRef[OS_CFG_COREPHYSICALID_COUNT + 1u] =
{
[!LOOP "$cores"!][!//
  &OsCfg_Hal_Context_[!"as:name(.)"!]_ExceptionContext,
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
