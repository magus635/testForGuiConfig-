[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_HAL_CORE_LCFG_H
# define OS_HAL_CORE_LCFG_H
# include "Std_Types.h"
# include "Os_Hal_Core_Cfg.h"
# include "Os_Hal_Core_Types.h"
# include "Os_Isr_Types.h"
# include "Os_Hal_Interrupt_Types.h"
[!VAR "symbols" = "'|'"!][!//
[!LOOP "$cores"!][!//
[!IF "not(contains($symbols,concat('|',OsCoreEntrySymbol,'|')))"!][!//
extern uint8 [!"OsCoreEntrySymbol"!][];
[!VAR "symbols" = "concat($symbols,OsCoreEntrySymbol,'|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
extern CONSTP2CONST(Os_IsrHwConfigType, OS_CONST, OS_CONST)
  OsCfg_Hal_Core_[!"$core"!]_InterruptSourceRefs[OS_CFG_NUM_CORE_[!"$coreUpper"!]_INTERRUPTSOURCEREFS + 1u];
extern CONST(Os_Hal_CoreConfigType, OS_CONST) OsCfg_Hal_Core_[!"$core"!];
extern CONST(Os_Hal_CoreAsrConfigType, OS_CONST) OsCfg_Hal_CoreAsr_[!"$core"!];
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONST(Os_Hal_Core2ThreadConfigType, OS_CONST) OsCfg_Hal_Core2Thread;
extern CONST(Os_Hal_SystemConfigType, OS_CONST) OsCfg_Hal_System;
extern CONSTP2CONST(Os_IsrHwConfigType, OS_CONST, OS_CONST)
  OsCfg_Hal_System_InterruptSourceRefs[OS_CFG_NUM_SYSTEM_INTERRUPTSOURCEREFS + 1u];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_HAL_CORE_LCFG_H */
