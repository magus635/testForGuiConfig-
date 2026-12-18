[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_STACK_LCFG_H
# define OS_STACK_LCFG_H
# include "Std_Types.h"
# include "Os_Stack_Cfg.h"
# include "Os_Stack_Types.h"
# include "Os_Lcfg.h"
[!LOOP "node:order(OsOS/OsStackSummary/OsStack/*)"!][!//
[!VAR "upper" = "text:toupper(as:name(.))"!][!//
# define OS_START_SEC_STACK_[!"$upper"!]_VAR_NOINIT_UNSPECIFIED
# include "Os_MemMap_Stacks.h"
extern OS_STACK_DECLARE(OsCfg_Stack_[!"as:name(.)"!]_Dyn, OS_CFG_SIZE_[!"$upper"!]_STACK);
# define OS_STOP_SEC_STACK_[!"$upper"!]_VAR_NOINIT_UNSPECIFIED
# include "Os_MemMap_Stacks.h"
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsOS/OsStackSummary/OsStack/*)"!][!//
[!IF "as:name(node:ref(OsStackCore))=$core"!][!//
extern CONST(Os_StackConfigType, OS_CONST) OsCfg_Stack_[!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
#endif /* OS_STACK_LCFG_H */
