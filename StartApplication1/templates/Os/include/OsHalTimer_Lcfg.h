[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
#ifndef OS_HAL_TIMER_LCFG_H
# define OS_HAL_TIMER_LCFG_H
# include "Std_Types.h"
# include "Os_Hal_Timer_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsCounter/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
extern CONST(Os_Hal_TimerFrtConfigType, OS_CONST) OsCfg_Hal_TimerFrt_[!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
#endif /* OS_HAL_TIMER_LCFG_H */
