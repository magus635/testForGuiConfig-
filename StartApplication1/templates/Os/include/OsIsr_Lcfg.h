[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
#ifndef OS_ISR_LCFG_H
# define OS_ISR_LCFG_H
# include "Std_Types.h"
# include "Os_Isr_Types.h"
# include "Os_Lcfg.h"
# include "Os_Timer_Types.h"
# include "Os_XSignal_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Interrupt"!][!//
extern CONST(Os_IsrHwConfigType, OS_CONST) OsCfg_Isr_[!"$name"!]_HwConfig;
extern CONST(Os_[!IF "$timer='true'"!]Timer[!ELSEIF "$xsig='true'"!]XSig[!ENDIF!]IsrConfigType, OS_CONST) OsCfg_Isr_[!"$name"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_IsrConfigType, OS_CONST, OS_CONST) OsCfg_IsrRefs[OS_ISRID_COUNT + 1];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_ISR_LCFG_H */
