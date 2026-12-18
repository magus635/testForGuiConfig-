[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Schedule.m"!][!//
#ifndef OS_SCHEDULETABLE_LCFG_H
# define OS_SCHEDULETABLE_LCFG_H
# include "Std_Types.h"
# include "Os_ScheduleTable_Types.h"
# include "Os_Lcfg.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsScheduleTable/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "ScheduleKind"!][!//
extern CONST(Os_[!"$tableType"!]ConfigType, OS_CONST) OsCfg_SchT_[!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_SchTConfigType, OS_CONST, OS_CONST) OsCfg_SchTRefs[OS_SCHTID_COUNT + 1];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_SCHEDULETABLE_LCFG_H */
