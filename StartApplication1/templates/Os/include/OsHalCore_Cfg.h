[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
#ifndef OS_HAL_CORE_CFG_H
# define OS_HAL_CORE_CFG_H
#define OS_CFG_NUM_SYSTEM_INTERRUPTSOURCEREFS ([!"num:i(count(OsIsr/*[OsIsrInterruptSource>=32]))"!]u)
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!VAR "count" = "0"!][!//
[!LOOP "as:modconf('Os')/OsIsr/*[OsIsrInterruptSource<32]"!][!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!VAR "count" = "$count+1"!][!ENDIF!][!ENDLOOP!][!//
#define OS_CFG_NUM_CORE_[!"$coreUpper"!]_INTERRUPTSOURCEREFS ([!"num:i($count)"!]u)
[!ENDLOOP!][!//
#endif /* OS_HAL_CORE_CFG_H */
