[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_HAL_MEMORYPROTECTION_LCFG_H
# define OS_HAL_MEMORYPROTECTION_LCFG_H
# include "Std_Types.h"
# include "Os_Hal_MemoryProtection_Cfg.h"
# include "Os_Hal_MemoryProtection_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//

[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_HAL_MEMORYPROTECTION_LCFG_H */
