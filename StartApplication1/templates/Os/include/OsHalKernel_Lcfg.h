[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_HAL_KERNEL_LCFG_H
# define OS_HAL_KERNEL_LCFG_H
# include "Std_Types.h"
# include "Os_Core_Cfg.h"
# include "Os_Core_Types.h"
# include "Os_Hal_Context_Types.h"
# include "Os_Hal_Lcfg.h"
typedef enum
{
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
  OS_COREASRCOREIDX_[!"$cid"!] = [!"$cid"!],
[!ENDLOOP!][!//
  OS_COREASRCOREIDX_COUNT = [!"$coreCount"!]
} Os_CoreAsrCoreIdx;
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_CoreConfigType, OS_CONST, OS_CONST) OsCfg_CoreRefs[OS_COREID_COUNT + 1];
extern CONSTP2CONST(Os_CoreConfigType, OS_CONST, OS_CONST) OsCfg_CorePhysicalRefs[OS_CFG_COREPHYSICALID_COUNT + 1u];
extern CONSTP2CONST(Os_Hal_ContextStackConfigType, OS_CONST, OS_CONST) OsCfg_Stack_KernelStacks[OS_CFG_COREPHYSICALID_COUNT + 1u];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_HAL_KERNEL_LCFG_H */
