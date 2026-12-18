[!INCLUDE "Os_Common.m"!][!//
#define OS_HAL_KERNEL_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Hal_Kernel_Lcfg.h"
#include "Os_Common.h"
#include "Os_Core.h"
#include "Os_Spinlock_Lcfg.h"
#include "Os_Hal_Context_Lcfg.h"
#include "Os_Hal_Core_Lcfg.h"

[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_CoreConfigType, OS_CONST, OS_CONST) OsCfg_CoreRefs[OS_COREID_COUNT + 1u] =
{
[!LOOP "$cores"!][!//
  OS_CORE_CASTCONFIG_COREASR_2_CORE(OsCfg_Core_[!"as:name(.)"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
CONSTP2CONST(Os_CoreConfigType, OS_CONST, OS_CONST) OsCfg_CorePhysicalRefs[OS_CFG_COREPHYSICALID_COUNT + 1u] =
{
[!LOOP "$cores"!][!//
  OS_CORE_CASTCONFIG_COREASR_2_CORE(OsCfg_Core_[!"as:name(.)"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
CONSTP2CONST(Os_Hal_ContextStackConfigType, OS_CONST, OS_CONST) OsCfg_Stack_KernelStacks[OS_CFG_COREPHYSICALID_COUNT + 1u] =
{
[!LOOP "$cores"!][!//
  &OsCfg_Hal_Stack_[!"as:name(.)"!]_Kernel,
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
