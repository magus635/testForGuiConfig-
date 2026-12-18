[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Spinlocks.m"!][!//
#define OS_SPINLOCK_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Spinlock_Lcfg.h"
#include "Os_Spinlock.h"
#include "Os_Application_Lcfg.h"
#include "Os_Scheduler_Types.h"
#include "Os_Trace_Lcfg.h"

[!LOOP "text:split('CORESHARED APPSHARED',' ')"!][!//
[!VAR "scope" = "."!][!//
[!LOOP "node:order(as:modconf('Os')/OsSpinlock/*)"!][!//
[!CALL "SpinSection"!][!//
[!IF "$scope=$linkage"!][!//
[!CALL "Section", "action"="'START'", "part"="$spinSection"!][!//
OS_LOCAL VAR(Os_SpinlockType, OS_VAR_NOINIT) OsCfg_Spinlock_[!"as:name(.)"!]_Dyn;
[!CALL "Section", "action"="'STOP'", "part"="$spinSection"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
[!LOOP "node:order(OsSpinlock/*)"!][!//
[!CALL "SpinSection"!][!//
[!CALL "SpinOrder"!][!//
[!CALL "Access", "refs"="text:join(OsSpinlockAccessingApplication/*,'|')", "home"="''"!][!//
[!VAR "method" = "'NOTHING'"!][!//
[!IF "OsSpinlockLockMethod='LOCK_ALL_INTERRUPTS'"!][!VAR "method" = "'ALL_INT'"!][!//
[!ELSEIF "OsSpinlockLockMethod='LOCK_CAT2_INTERRUPTS'"!][!VAR "method" = "'CAT2'"!][!//
[!ELSEIF "OsSpinlockLockMethod='LOCK_WITH_RES_SCHEDULER'"!][!VAR "method" = "'SCHEDULER'"!][!ENDIF!][!//
CONST(Os_SpinlockConfigType, OS_CONST) OsCfg_Spinlock_[!"as:name(.)"!] =
{
  {
    OS_SPINLOCK_CASTDYN_SPINLOCK_2_LOCK(OsCfg_Spinlock_[!"as:name(.)"!]_Dyn),
    [!"$mask"!],
    OS_LOCKTYPE_SPINLOCK
  },
  OS_SPINLOCKMETHOD_[!"$method"!],
  (Os_TaskPrioType)0u,
  OS_SPINLOCKMODE_[!"$lockMode"!],
  OS_SPINLOCKTYPE_[!"$lockType"!],
  (Os_SpinlockOrderType)[!"num:i($lockOrder)"!]u,
  NULL_PTR
};
[!ENDLOOP!][!//
CONSTP2CONST(Os_SpinlockConfigType, OS_CONST, OS_CONST) OsCfg_SpinlockRefs[OS_SPINLOCKID_COUNT + 1] =
{
[!LOOP "node:order(OsSpinlock/*)"!][!//
[!IF "not(contains($systemLocks,concat('|',as:name(.),'|')))"!][!//
  &OsCfg_Spinlock_[!"as:name(.)"!],
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
