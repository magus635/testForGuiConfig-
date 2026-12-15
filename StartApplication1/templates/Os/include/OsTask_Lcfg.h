[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
#ifndef OS_TASK_LCFG_H
# define OS_TASK_LCFG_H
# include "Std_Types.h"
# include "Os_Task_Types.h"
# include "Os_Ioc_Types.h"
# include "Os_Lcfg.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsTask/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
extern CONST(Os_TaskConfigType, OS_CONST) OsCfg_Task_[!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_TaskConfigType, OS_CONST, OS_CONST) OsCfg_TaskRefs[OS_TASKID_COUNT + 1];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_TASK_LCFG_H */
