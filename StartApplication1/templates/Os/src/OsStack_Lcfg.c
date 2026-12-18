[!INCLUDE "Os_Common.m"!][!//
#define OS_STACK_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Stack_Cfg.h"
#include "Os_Stack_Lcfg.h"
#include "Os_Stack.h"

[!LOOP "node:order(OsOS/OsStackSummary/OsStack/*)"!][!//
[!VAR "upper" = "text:toupper(as:name(.))"!][!//
#define OS_START_SEC_STACK_[!"$upper"!]_VAR_NOINIT_UNSPECIFIED
#include "Os_MemMap_Stacks.h"
OS_STACK_DECLARE(OsCfg_Stack_[!"as:name(.)"!]_Dyn, OS_CFG_SIZE_[!"$upper"!]_STACK);
#define OS_STOP_SEC_STACK_[!"$upper"!]_VAR_NOINIT_UNSPECIFIED
#include "Os_MemMap_Stacks.h"
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsOS/OsStackSummary/OsStack/*)"!][!//
[!IF "as:name(node:ref(OsStackCore))=$core"!][!//
[!VAR "stack" = "as:name(.)"!][!//
CONST(Os_StackConfigType, OS_CONST) OsCfg_Stack_[!"$stack"!] =
{
  OS_STACK_GETLOWADDRESS(OsCfg_Stack_[!"$stack"!]_Dyn),
  OS_STACK_GETHIGHADDRESS(OsCfg_Stack_[!"$stack"!]_Dyn)
};
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
