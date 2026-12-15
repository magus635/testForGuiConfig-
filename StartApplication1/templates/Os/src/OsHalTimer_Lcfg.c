[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
#define OS_HAL_TIMER_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Hal_Timer_Lcfg.h"
#include "Os_Hal_Timer.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsCounter/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!VAR "timerChannel" = "as:name(node:ref(OsDriver/OsDriverHardwareTimerChannelRef))"!][!//
[!IF "string-length($timerChannel)=0"!][!ERROR!]Unresolved timer channel for [!"as:name(.)"!].[!ENDERROR!][!ENDIF!][!//
[!VAR "timerKind" = "'Virtual'"!][!//
[!IF "contains($timerChannel,'EL1_PhysicalTimer')"!][!VAR "timerKind" = "'Physical'"!][!ENDIF!][!//
CONST(Os_Hal_TimerFrtConfigType, OS_CONST) OsCfg_Hal_TimerFrt_[!"as:name(.)"!] =
{
  &Os_Hal_TimerFrtInit_[!"$timerKind"!],
  &Os_Hal_TimerFrtGetCounterValue_[!"$timerKind"!],
  &Os_Hal_TimerFrtSetCompareValue_[!"$timerKind"!],
  &Os_Hal_TimerFrtGetCompareValue_[!"$timerKind"!],
  [!"num:i(node:ref(OsDriver/OsDriverHardwareTimerChannelRef)/OsHardwareTimerChannelIntSource)"!]u,
  [!"num:i(node:ref(OsDriver/OsDriverIsrRef)/OsIsrInterruptPriority)"!]u
};
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
