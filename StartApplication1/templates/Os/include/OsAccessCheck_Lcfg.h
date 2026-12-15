[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_ACCESSCHECK_LCFG_H
# define OS_ACCESSCHECK_LCFG_H
# include "Std_Types.h"
# include "Os_AccessCheck_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONST(Os_AccessCheckConfigType, OS_CONST) OsCfg_AccessCheck_NoAccess;
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_ACCESSCHECK_LCFG_H */
