[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_TRACE_LCFG_H
# define OS_TRACE_LCFG_H
# include "Std_Types.h"
# include "Os_Trace_Types.h"
[!INCLUDE "Os_TraceServices.m"!][!//
typedef enum
{
[!VAR "left" = "count(text:split($traceServices,' '))"!][!//
[!LOOP "text:split($traceServices,' ')"!][!//
[!VAR "left" = "$left - 1"!][!//
  OsOrtiApiId[!"substring-after(.,':')"!] = 0x[!"substring-before(.,':')"!]u[!IF "$left>0"!],[!ENDIF!]
[!ENDLOOP!][!//
} OsOrtiApiIdType;
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat('PUBLIC_',$tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat('PUBLIC_',$tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//

[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_TRACE_LCFG_H */
