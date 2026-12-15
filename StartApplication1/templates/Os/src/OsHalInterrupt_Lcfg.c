[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
#define OS_HAL_INTERRUPT_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Hal_Interrupt_Lcfg.h"
#include "Os_Hal_Interrupt.h"
#include "Os_Hal_Core.h"

[!CALL "Section", "action"="'START'", "part"="'VAR_NOCACHE_NOINIT_UNSPECIFIED'"!][!//
[!LOOP "node:order(OsIsr/*)"!][!//
OS_LOCAL VAR(Os_Hal_IntIsrSenderCoreID, OS_VAR_NOINIT) OsCfg_Hal_Isr_[!"as:name(.)"!]_SenderID_Dyn;
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="'VAR_NOCACHE_NOINIT_UNSPECIFIED'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Interrupt"!][!//
CONST(Os_Hal_IntIsrConfigType, OS_CONST) OsCfg_Hal_IntIsr_[!"$name"!] =
{
  [!"$level"!]u,
  [!"$source"!]u,
  [!"$physical"!]u,
  OS_HAL_ISR_INTC_ROOT,
  OS_HAL_ISR_TYPE_IRQ,
  &OsCfg_Hal_Isr_[!"$name"!]_SenderID_Dyn,
  OS_HAL_ISR_TRIGGER_TYPE_LEVEL
};
CONST(Os_Hal_IntIsrMapConfigType, OS_CONST) OsCfg_Hal_IntIsrMap_[!"$name"!] =
{
  (uint32)0
};
[!IF "$xsig='true'"!][!//
CONST(Os_Hal_XSigInterruptConfigType, OS_CONST) OsCfg_Hal_XSig_[!"$name"!] =
{
  [!"$source"!]u, [!"$physical"!]u
};
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
