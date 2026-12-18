[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_IsrLevels.m"!][!//
[!INCLUDE "Os_Context.m"!][!//
#ifndef OS_HAL_CONTEXT_LCFG_H
# define OS_HAL_CONTEXT_LCFG_H
# include "Std_Types.h"
# include "Os_Hal_Context_Types.h"
# include "Os_Core_Cfg.h"
# include "Os_Hal_Os_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!CALL "ContextRam", "external"="'extern '"!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "text:split($systemHooks,' ')"!][!//
extern CONST(Os_Hal_ContextConfigType, OS_CONST) OsCfg_Hal_Context_[!"."!]_[!"$core"!];
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
extern CONST(Os_Hal_ContextConfigType, OS_CONST) OsCfg_Hal_Context_[!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsTask/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
extern CONST(Os_Hal_ContextConfigType, OS_CONST) OsCfg_Hal_Context_[!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
extern CONST(Os_Hal_ContextStackConfigType, OS_CONST) OsCfg_Hal_Stack_[!"$core"!]_Kernel;
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2VAR(Os_ExceptionContextType, AUTOMATIC, OS_CONST)
  OsCfg_Hal_Context_ExceptionContextRef[OS_CFG_COREPHYSICALID_COUNT + 1u];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_HAL_CONTEXT_LCFG_H */
