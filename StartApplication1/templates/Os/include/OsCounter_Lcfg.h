[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
#ifndef OS_COUNTER_LCFG_H
# define OS_COUNTER_LCFG_H
# include "Std_Types.h"
# include "Os_Counter_Types.h"
# include "Os_Timer_Types.h"
# include "Os_PriorityQueue_Types.h"
# include "Os_ArrayList_Types.h"
# include "Os_Lcfg.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsCounter/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
extern CONST(Os_PriorityQueueConfigType, OS_CONST) OsCfg_Counter_[!"as:name(.)"!]_PriorityQueue;
extern CONST(Os_TimerPfrtConfigType, OS_CONST) OsCfg_Counter_[!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_CounterConfigType, OS_CONST, OS_CONST) OsCfg_CounterRefs[OS_COUNTERID_COUNT + 1];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_COUNTER_LCFG_H */
