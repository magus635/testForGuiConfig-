[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
#ifndef OS_HOOK_LCFG_H
# define OS_HOOK_LCFG_H
# include "Std_Types.h"
# include "Os_Hook_Cfg.h"
# include "Os_Hook_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "text:split($systemHooks,' ')"!][!//
[!CALL "HookType"!][!//
extern CONST(Os_Hook[!"$kind"!]ConfigType, OS_CONST) OsCfg_Hook_[!"$fullHook"!];
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_HookConfigType, OS_CONST, OS_CONST) OsCfg_HookRefs[OS_CFG_NUM_HOOKS + 1u];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_HOOK_LCFG_H */
