[!INCLUDE "Os_Schedule.m"!][!//
#ifndef OS_SCHEDULETABLE_CFG_H
# define OS_SCHEDULETABLE_CFG_H
# include "Std_Types.h"
[!LOOP "node:order(OsScheduleTable/*)"!][!//
[!CALL "EachPoint", "purpose"="'sizes'"!][!//
[!ENDLOOP!][!//
#endif /* OS_SCHEDULETABLE_CFG_H */
