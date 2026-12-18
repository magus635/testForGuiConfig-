[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
#define OS_HAL_CORE_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Hal_Core_Lcfg.h"
#include "Os_Hal_Core.h"
#include "Os_Hal_Context_Lcfg.h"
#include "Os_Hal_Entry_Lcfg.h"
#include "Os_Hal_Interrupt_Lcfg.h"
#include "Os_Hal_Kernel_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_FAST_NOINIT_UNSPECIFIED')"!][!//
OS_LOCAL VAR(Os_Hal_ExcEntryRegSaveType, OS_VAR_NOINIT_FAST) OsCfg_Hal_ExcEntryRegSaveVar_[!"$core"!]_Dyn;
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_FAST_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_FAST_NOINIT_UNSPECIFIED')"!][!//
OS_LOCAL VAR(Os_Hal_Core2ThreadType, OS_VAR_NOINIT_FAST) OsCfg_Hal_Core2Thread_[!"$core"!]_Dyn;
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_FAST_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
CONSTP2CONST(Os_IsrHwConfigType, OS_CONST, OS_CONST)
  OsCfg_Hal_Core_[!"$core"!]_InterruptSourceRefs[OS_CFG_NUM_CORE_[!"$coreUpper"!]_INTERRUPTSOURCEREFS + 1u] =
{
[!LOOP "node:order(as:modconf('Os')/OsIsr/*[OsIsrInterruptSource<32])"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
  &OsCfg_Isr_[!"as:name(.)"!]_HwConfig,
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
CONST(Os_Hal_CoreConfigType, OS_CONST) OsCfg_Hal_Core_[!"$core"!] =
{
  [!"$physical"!],
  (uint32)(&[!"OsCoreEntrySymbol"!])
};
CONST(Os_Hal_CoreAsrConfigType, OS_CONST) OsCfg_Hal_CoreAsr_[!"$core"!] =
{
  &OsCfg_Hal_ExcEntryRegSaveVar_[!"$core"!]_Dyn,
  (Os_Hal_ExceptionTableType)OsCfg_Hal_Core_[!"$core"!]_ExceptionTable,
  {NULL_PTR},
  NULL_PTR,
  (Os_AddressOfConstType)(NULL_PTR),
  (Os_AddressOfConstType)(NULL_PTR)
};
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONST(Os_Hal_Core2ThreadConfigType, OS_CONST) OsCfg_Hal_Core2Thread =
{
  {
[!LOOP "$cores"!][!//
    &OsCfg_Hal_Core2Thread_[!"as:name(.)"!]_Dyn,
[!ENDLOOP!][!//
  }
};
CONST(Os_Hal_SystemConfigType, OS_CONST) OsCfg_Hal_System =
{
  0,
};
CONSTP2CONST(Os_IsrHwConfigType, OS_CONST, OS_CONST)
  OsCfg_Hal_System_InterruptSourceRefs[OS_CFG_NUM_SYSTEM_INTERRUPTSOURCEREFS + 1u] =
{
[!LOOP "node:order(OsIsr/*[OsIsrInterruptSource>=32])"!][!//
  &OsCfg_Isr_[!"as:name(.)"!]_HwConfig,
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
