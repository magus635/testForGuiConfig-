[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Vectors.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
#define OS_HAL_ENTRY_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Hal_Entry_Cfg.h"
#include "Os_Hal_Entry_Lcfg.h"
#include "Os_Hal_Entry.h"
#include "Os_Isr_Lcfg.h"
#include "Os.h"
#include "Os_Hal_Cfg.h"
#include "Os_Hal_Core_Lcfg.h"
#include "Os_Hal_Interrupt_Cfg.h"
#include "Os_Hal_Trap.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!VAR "vector" = "'|'"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Interrupt"!][!//
[!IF "$source<0 or $source>=$irqCount"!][!ERROR!]IRQ source [!"$source"!] on [!"$core"!] is outside the GIC vector table.[!ENDERROR!][!ENDIF!]
[!IF "contains($vector,concat('|',$source,':'))"!][!ERROR!]Duplicate IRQ [!"$source"!] on [!"$core"!].[!ENDERROR!][!ENDIF!]
[!VAR "vector" = "concat($vector,$source,':',$name,'|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="concat('INTVEC_',$tag,'_CODE')"!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat('INTVEC_',$tag,'_CODE')"!][!//
[!CALL "Section", "action"="'START'", "part"="concat('INTVEC_',$tag,'_CONST_UNSPECIFIED')"!][!//
static CONST(Os_Hal_IntcIrqSourceConfigType, OS_CONST) OsCfg_Hal_Core_[!"$core"!]_InterruptVectorTable[[!"$irqCount"!]] =
{
[!FOR "irq"="0" TO "$irqLast"!][!//
[!VAR "key" = "concat('|',$irq,':')"!][!//
[!IF "contains($vector,$key)"!][!//
  { OS_HAL_ISR_CAT2, { (P2VAR(void, OS_CONST, AUTOMATIC))&OsCfg_Isr_[!"substring-before(substring-after($vector,$key),'|')"!], NULL_PTR } },
[!ELSE!][!//
  { OS_HAL_ISR_UNHANDLED, { NULL_PTR } },
[!ENDIF!][!//
[!ENDFOR!][!//
};
[!CALL "Section", "action"="'STOP'", "part"="concat('INTVEC_',$tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'INTVEC_CONST_UNSPECIFIED'"!][!//
CONST(Os_Hal_Core2InterruptVectorTableType, OS_CONST) OsCfg_Hal_Core2InterruptVectorTable[[!"num:i($coreCount+1)"!]] =
{
[!LOOP "$cores"!][!//
  OsCfg_Hal_Core_[!"as:name(.)"!]_InterruptVectorTable,
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'INTVEC_CONST_UNSPECIFIED'"!][!//
