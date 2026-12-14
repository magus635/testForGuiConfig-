[!NOCODE!][!//
[!/* Preserve RtePositionInTask. Only merge adjacent calls with the same event.
     A send earlier in this task can set a later runnable's event after GetEvent. */!]
[!MACRO "TaskEvents"!][!NOCODE!][!//
[!VAR "task" = "task_name"!][!//
[!VAR "local" = "'|'"!][!//
[!VAR "produced" = "'|'"!][!//
[!LOOP "calls/*"!][!//
[!IF "string-length(os_event)>0 and contains($produced,concat('|',os_event,'|'))"!][!//
[!VAR "local" = "concat($local,os_event,'|')"!][!//
[!ENDIF!][!//
[!IF "is_swc='true'"!][!//
[!VAR "comp" = "owner_name"!][!//
[!VAR "symbolName" = "symbol"!][!//
[!LOOP "as:modconf('RteModel')/swc_components/*[instance_name=$comp]/runnables/*[entry_name=$symbolName]/written_ports/*"!][!//
[!VAR "written" = "."!][!//
[!LOOP "as:modconf('RteModel')/swc_components/*[instance_name=$comp]/writes/*[port_name=$written]/trigger_targets/*[task_name=$task]"!][!//
[!IF "string-length(os_event)>0"!][!VAR "produced" = "concat($produced,os_event,'|')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "waitMask" = "''"!][!//
[!VAR "join" = "''"!][!//
[!LOOP "text:order(os_events/*)"!][!//
[!IF "not(contains($local,concat('|',.,'|')))"!][!//
[!VAR "waitMask" = "concat($waitMask,$join,.)"!][!//
[!VAR "join" = "' | '"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "string-length($waitMask)=0"!][!ERROR!]No external event can activate [!"$task"!].[!ENDERROR!][!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "ExtendedTask"!][!//
[!CALL "TaskEvents"!][!//
  EventMaskType ev;
[!IF "$local!='|'"!][!//
  EventMaskType evRun;
[!ENDIF!][!//
  for (;;)
  {
    (void)WaitEvent([!"$waitMask"!]);
    (void)GetEvent([!"$task"!], &ev);
    (void)ClearEvent(ev & ([!"$waitMask"!]));
[!VAR "previousEvent" = "''"!][!//
[!LOOP "calls/*"!][!//
[!IF "string-length(os_event)=0"!][!ERROR!]Missing event for [!"symbol"!] in extended task [!"$task"!].[!ENDERROR!][!ENDIF!]
[!IF "$previousEvent!=os_event"!][!//
[!IF "string-length($previousEvent)>0"!][!//
    }
[!ENDIF!][!//
[!IF "contains($local,concat('|',os_event,'|'))"!][!//
    (void)GetEvent([!"$task"!], &evRun);
    if ((evRun & [!"os_event"!]) != (EventMaskType)0)
    {
      (void)ClearEvent([!"os_event"!]);
[!ELSE!][!//
    if ((ev & [!"os_event"!]) != (EventMaskType)0)
    {
[!ENDIF!][!//
[!VAR "previousEvent" = "os_event"!][!//
[!ENDIF!][!//
      [!"symbol"!]([!"instance_handle"!]);
[!ENDLOOP!][!//
[!IF "string-length($previousEvent)>0"!][!//
    }
[!ENDIF!][!//
  }
[!ENDMACRO!][!//

[!MACRO "BasicTask"!][!//
[!VAR "mixed" = "count(calls/*[is_service='true'])"!][!//
[!VAR "guard" = "'closed'"!][!//
[!LOOP "calls/*"!][!//
[!IF "$mixed>0 and is_service='false' and $guard='closed'"!][!//
  if (Rte_InitState == RTE_STATE_INIT)
  {
[!VAR "guard" = "'open'"!][!//
[!ELSEIF "$guard='open' and is_service='true'"!][!//
  }
[!VAR "guard" = "'closed'"!][!//
[!ENDIF!][!//
  [!IF "$guard='open'"!]  [!ENDIF!][!"symbol"!]([!"instance_handle"!]);
[!ENDLOOP!][!//
[!IF "$guard='open'"!][!//
  }
[!ENDIF!][!//
[!IF "task_name=$taskWithHook and string-length($taskHook)>0"!][!//
  [!"$taskHook"!]();
[!ENDIF!][!//
  (void)TerminateTask();
[!ENDMACRO!][!//
[!ENDNOCODE!][!//

[!LOOP "task_schedules/*[os_application=$partition]"!][!//
[!VAR "taskSection" = "text:toupper(task_name)"!][!//
#define RTE_START_SEC_[!"$taskSection"!]_CODE
#include "Rte_MemMap.h"
TASK([!"task_name"!])
{
[!IF "count(os_events/*)>0"!][!//
[!CALL "ExtendedTask"!][!//
[!ELSE!][!//
[!CALL "BasicTask"!][!//
[!ENDIF!][!//
}
#define RTE_STOP_SEC_[!"$taskSection"!]_CODE
#include "Rte_MemMap.h"

[!ENDLOOP!][!//
