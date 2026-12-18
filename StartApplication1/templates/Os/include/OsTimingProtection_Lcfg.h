[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_TIMINGPROTECTION_LCFG_H
# define OS_TIMINGPROTECTION_LCFG_H
# include "Std_Types.h"
# include "Os_TimingProtection_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
#endif /* OS_TIMINGPROTECTION_LCFG_H */
