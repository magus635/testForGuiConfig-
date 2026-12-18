[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_SPINLOCK_LCFG_H
# define OS_SPINLOCK_LCFG_H
# include "Std_Types.h"
# include "Os_Spinlock_Types.h"
# include "Os_Lcfg.h"
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
[!LOOP "node:order(OsSpinlock/*)"!][!//
extern CONST(Os_SpinlockConfigType, OS_CONST) OsCfg_Spinlock_[!"as:name(.)"!];
[!ENDLOOP!][!//
extern CONSTP2CONST(Os_SpinlockConfigType, OS_CONST, OS_CONST) OsCfg_SpinlockRefs[OS_SPINLOCKID_COUNT + 1];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_SPINLOCK_LCFG_H */
