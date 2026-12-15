[!INCLUDE "Os_Common.m"!][!//
#define OS_ACCESSCHECK_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_AccessCheck_Cfg.h"
#include "Os_AccessCheck_Lcfg.h"
#include "Os_AccessCheck.h"
#include "Os_Common.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONST(Os_AccessCheckConfigType, OS_CONST) OsCfg_AccessCheck_NoAccess =
{
  NULL_PTR,
  OS_CFG_NUM_ACCESSCHECK_NOACCESS_REGIONS
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
