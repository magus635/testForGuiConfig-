[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_STACK_CFG_H
# define OS_STACK_CFG_H
# include "Std_Types.h"
[!CALL "Flag", "name"="'STACKMONITORING'", "on"="OsOS/OsStackMonitoring='true'"!][!//
[!CALL "Flag", "name"="'STACKMEASUREMENT'", "on"="OsOS/OsStackUsageMeasurement='true'"!][!//
[!LOOP "node:order(OsOS/OsStackSummary/OsStack/*)"!][!//
# define OS_CFG_SIZE_[!"text:toupper(as:name(.))"!]_STACK ([!"num:i(OsStackSize)"!]u)
[!ENDLOOP!][!//
#endif /* OS_STACK_CFG_H */
