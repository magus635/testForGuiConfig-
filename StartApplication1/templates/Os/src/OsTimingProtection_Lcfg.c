[!INCLUDE "Os_Common.m"!][!//
#define OS_TIMINGPROTECTION_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_TimingProtection_Lcfg.h"
#include "Os_TimingProtection.h"
#include "Os_Cfg.h"
#include "Os_Common.h"
#include "Os_Counter_Lcfg.h"
#include "Os_Lcfg.h"
#include "Os_Hal_Cfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
