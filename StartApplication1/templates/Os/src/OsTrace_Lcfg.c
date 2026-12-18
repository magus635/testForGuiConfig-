[!INCLUDE "Os_Common.m"!][!//
#define OS_TRACE_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Trace_Lcfg.h"
#include "Os_Trace.h"
#include "Os_Common_Types.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat('PUBLIC_',$tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat('PUBLIC_',$tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//

[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
