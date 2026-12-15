[!INCLUDE "Os_Common.m"!][!//
#define OS_SERVICEFUNCTION_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_ServiceFunction_Cfg.h"
#include "Os_ServiceFunction_Lcfg.h"
#include "Os_ServiceFunction.h"
#include "Os_Application_Lcfg.h"
#include "Os_Common_Types.h"
#include "Os_Lcfg.h"
#include "Os_MemoryProtection_Lcfg.h"
#include "Os_Stack_Lcfg.h"
#include "Os.h"
#include "Platform_Types.h"
#include "Os_Hal_Context_Lcfg.h"
#include "Os_Hal_Context.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
#define OS_START_SEC_CODE
#include "Os_MemMap_OsCode.h"
#define OS_STOP_SEC_CODE
#include "Os_MemMap_OsCode.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_ServiceTfConfigType, OS_CONST, OS_CONST)
  OsCfg_TrustedFunctionRefs[OS_TRUSTEDFUNCTIONID_COUNT + 1] =
{
  NULL_PTR
};
CONSTP2CONST(Os_ServiceNtfConfigType, OS_CONST, OS_CONST)
  OsCfg_NonTrustedFunctionRefs[OS_NONTRUSTEDFUNCTIONID_COUNT + 1] =
{
  NULL_PTR
};
CONSTP2CONST(Os_ServiceFtfConfigType, OS_CONST, OS_CONST)
  OsCfg_FastTrustedFunctionRefs[OS_FASTTRUSTEDFUNCTIONID_COUNT + 1] =
{
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#define OS_START_SEC_CODE
#include "Os_MemMap_OsCode.h"
#define OS_STOP_SEC_CODE
#include "Os_MemMap_OsCode.h"
