[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_COUNTER_CFG_H
# define OS_COUNTER_CFG_H
# include "Std_Types.h"
[!CALL "Flag", "name"="'COUNTER_SW_USED'", "on"="count(OsCounter/*[OsCounterType='SOFTWARE'])>0"!][!//
# define OS_CFG_COUNTER_PIT_USED (STD_OFF)
[!CALL "Flag", "name"="'COUNTER_HRT_USED'", "on"="count(OsCounter/*/OsDriver/*[OsDriverHighResolution='true'])>0"!][!//
[!CALL "Flag", "name"="'COUNTER_PFRT_USED'", "on"="count(OsCounter/*/OsDriver/*[OsDriverHighResolution='false'])>0"!][!//
[!CALL "Flag", "name"="'COUNTER_QUEUE_USED'", "on"="count(OsCounter/*[OsCounterAlgorithm='HEAP'])>0"!][!//
[!CALL "Flag", "name"="'COUNTER_LIST_USED'", "on"="count(OsCounter/*[OsCounterAlgorithm='LIST'])>0"!][!//
[!LOOP "node:order(OsCounter/*)"!][!//
[!VAR "counter" = "as:name(.)"!][!//
[!VAR "jobs" = "0"!][!//
[!LOOP "as:modconf('Os')/OsAlarm/*/OsAlarmCounterRef | as:modconf('Os')/OsScheduleTable/*/OsScheduleTableCounterRef"!][!//
[!IF "as:name(node:ref(.))=$counter"!][!VAR "jobs" = "$jobs+1"!][!ENDIF!][!//
[!ENDLOOP!][!//
# define OS_CFG_NUM_COUNTER_[!"text:toupper($counter)"!]_JOBS ([!"num:i($jobs)"!]u)
[!ENDLOOP!][!//
#endif /* OS_COUNTER_CFG_H */
