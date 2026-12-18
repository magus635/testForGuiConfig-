[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_CORE_LCFG_H
# define OS_CORE_LCFG_H
# include "Std_Types.h"
# include "Os_Core_Types.h"
# include "Os_Lcfg.h"
# include "Os_Hal_Kernel_Lcfg.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
extern VAR(Os_CoreAsrType, OS_VAR_NOINIT) OsCfg_Core_[!"$core"!]_Dyn;
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
extern CONST(Os_CoreAsrConfigType, OS_CONST) OsCfg_Core_[!"$core"!];
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2VAR(Os_CoreBootBarrierType, AUTOMATIC, OS_CONST) OsCfg_CoreBootBarrierRefs[OS_COREID_COUNT + 1];
extern CONST(Os_SystemConfigType, OS_CONST) OsCfg_System;
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_CORE_LCFG_H */
