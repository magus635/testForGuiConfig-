[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
#define OS_HOOK_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Hook_Lcfg.h"
#include "Os_Hook.h"
#include "Os_AccessCheck_Lcfg.h"
#include "Os_Application_Lcfg.h"
#include "Os_Common.h"
#include "Os_Core_Lcfg.h"
#include "Os_Core.h"
#include "Os_Lcfg.h"
#include "Os_MemoryProtection_Lcfg.h"
#include "Os_Stack_Lcfg.h"
#include "Os_Thread.h"
#include "Os_TimingProtection_Lcfg.h"
#include "Os_Trace_Lcfg.h"
#include "OsInt.h"
#include "Os_Hal_Context_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!LOOP "text:split($systemHooks,' ')"!][!//
OS_LOCAL VAR(Os_HookType, OS_VAR_NOINIT) OsCfg_Hook_[!"."!]_[!"$core"!]_Dyn;
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!VAR "hookId" = "0"!][!//
[!MACRO "HookConfig"!][!//
[!CALL "HookType"!][!//
CONST(Os_Hook[!"$kind"!]ConfigType, OS_CONST) OsCfg_Hook_[!"$fullHook"!] =
{
  {
    {
      &OsCfg_Hal_Context_[!"$fullHook"!],
      &OsCfg_Hal_Context_[!"$fullHook"!]_Dyn,
      &OsCfg_Stack_[!"$core"!]_[!"$stackRole"!],
      OS_HOOK_CASTDYN_HOOK_2_THREAD(OsCfg_Hook_[!"$fullHook"!]_Dyn),
      &OsCfg_App_[!"$systemApp"!],
      &OsCfg_Core_[!"$core"!],
      &OsCfg_Core_[!"$core"!]_Dyn.IntApiState,
      NULL_PTR,
      NULL_PTR,
      &OsCfg_AccessCheck_NoAccess,
      NULL_PTR,
      NULL_PTR,
      OS_CALLCONTEXT_[!"$role"!],
      NULL_PTR,
      [!"$initial"!],
      FALSE
    },
    OS_HOOKFLAG_[!"$role"!],
    OS_HOOKNESTINGMASK_[!"$role"!],
    (Os_HookIdType)[!"num:i($hookId)"!],
    Os_HookTaskReturn_[!"$ret"!]
  },
  &[!"$hook"!]
};
[!VAR "hookId" = "$hookId+1"!][!//
[!ENDMACRO!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "text:split($systemHooks,' ')"!][!//
[!CALL "HookConfig"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_HookConfigType, OS_CONST, OS_CONST) OsCfg_HookRefs[OS_CFG_NUM_HOOKS + 1u] =
{
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "CoreHookRefs"!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
