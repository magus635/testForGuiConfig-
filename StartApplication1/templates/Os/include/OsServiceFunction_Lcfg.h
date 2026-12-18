[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_SERVICEFUNCTION_LCFG_H
# define OS_SERVICEFUNCTION_LCFG_H
# include "Std_Types.h"
# include "Os_ServiceFunction_Types.h"
# include "Os_Lcfg.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//

[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_ServiceTfConfigType, OS_CONST, OS_CONST) OsCfg_TrustedFunctionRefs[OS_TRUSTEDFUNCTIONID_COUNT + 1];
extern CONSTP2CONST(Os_ServiceNtfConfigType, OS_CONST, OS_CONST) OsCfg_NonTrustedFunctionRefs[OS_NONTRUSTEDFUNCTIONID_COUNT + 1];
extern CONSTP2CONST(Os_ServiceFtfConfigType, OS_CONST, OS_CONST) OsCfg_FastTrustedFunctionRefs[OS_FASTTRUSTEDFUNCTIONID_COUNT + 1];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_SERVICEFUNCTION_LCFG_H */
