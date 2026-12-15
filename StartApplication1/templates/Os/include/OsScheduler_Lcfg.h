[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_SCHEDULER_LCFG_H
# define OS_SCHEDULER_LCFG_H
# include "Std_Types.h"
# include "Os_Scheduler_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
extern CONST(Os_SchedulerConfigType, OS_CONST) OsCfg_Scheduler_[!"$core"!];
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
#endif /* OS_SCHEDULER_LCFG_H */
