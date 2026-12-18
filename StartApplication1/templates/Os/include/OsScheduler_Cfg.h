[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Priorities.m"!][!//
#ifndef OS_SCHEDULER_CFG_H
# define OS_SCHEDULER_CFG_H
# include "Std_Types.h"
# define OS_CFG_SCHEDULE_ROUND_ROB_ENABLED (STD_OFF)
# define OS_CFG_NUM_TASKQUEUES ([!"$queues"!]u)
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!FOR "q"="0" TO "$queues - 1"!][!//
[!CALL "QueueSlots", "rank"="$q"!][!//
# define OS_CFG_NUM_TASKQUEUE[!"$q"!]_[!"$coreUpper"!]_SLOTS ([!"$slots"!]u)
[!ENDFOR!][!//
[!ENDLOOP!][!//
#endif /* OS_SCHEDULER_CFG_H */
