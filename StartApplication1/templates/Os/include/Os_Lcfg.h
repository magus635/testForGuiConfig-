[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_Entries.m"!][!//
#ifndef OS_LCFG_H
# define OS_LCFG_H
# include "Std_Types.h"
# include "Os_Cfg.h"
# include "Os_Types.h"
# include "Os_Types_Lcfg.h"
# include "Os_Hal_Lcfg.h"
[!LOOP "text:order(text:split($taskEntries,' '))"!][!//
# define OS_START_SEC_[!"."!]_CODE
# include "Os_MemMap.h"
extern FUNC(void, OS_[!"text:toupper(.)"!]_CODE) Os_Task_[!"."!](void);
# define OS_STOP_SEC_[!"."!]_CODE
# include "Os_MemMap.h"
[!ENDLOOP!][!//
[!LOOP "text:order(text:split($isrEntries,' '))"!][!//
# define OS_START_SEC_[!"."!]_CODE
# include "Os_MemMap.h"
extern FUNC(void, OS_[!"text:toupper(.)"!]_CODE) Os_Isr_[!"."!](void);
# define OS_STOP_SEC_[!"."!]_CODE
# include "Os_MemMap.h"
[!ENDLOOP!][!//
[!LOOP "text:order(text:split($callbacks,' '))"!][!//
# define OS_START_SEC_[!"."!]_CODE
# include "Os_MemMap.h"
extern FUNC(void, OS_[!"text:toupper(.)"!]_CODE) [!"."!](void);
# define OS_STOP_SEC_[!"."!]_CODE
# include "Os_MemMap.h"
[!ENDLOOP!][!//
#endif /* OS_LCFG_H */
