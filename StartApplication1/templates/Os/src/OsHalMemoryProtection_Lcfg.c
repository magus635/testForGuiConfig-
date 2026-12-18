[!INCLUDE "Os_Common.m"!][!//
#define OS_HAL_MEMORYPROTECTION_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Hal_MemoryProtection.h"
#include "Os_Hal_MemoryProtection_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//

[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
