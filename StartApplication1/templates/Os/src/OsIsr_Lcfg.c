[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Threads.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_IsrLevels.m"!][!//
#define OS_ISR_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Isr_Lcfg.h"
#include "Os_Isr.h"
#include "Os_AccessCheck_Lcfg.h"
#include "Os_Application_Lcfg.h"
#include "Os_Common.h"
#include "Os_Core_Lcfg.h"
#include "Os_Counter_Lcfg.h"
#include "Os_MemoryProtection_Lcfg.h"
#include "Os_Stack_Lcfg.h"
#include "Os_Thread.h"
#include "Os_Timer.h"
#include "Os_TimingProtection_Lcfg.h"
#include "Os_Trace_Lcfg.h"
#include "Os_XSignal_Lcfg.h"
#include "Os_XSignal.h"
#include "Os_Hal_Context_Lcfg.h"
#include "Os_Hal_Interrupt_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
OS_LOCAL VAR(Os_IsrType, OS_VAR_NOINIT) OsCfg_Isr_[!"as:name(.)"!]_Dyn;
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Interrupt"!][!//
[!CALL "ThreadStack"!][!//
[!VAR "index" = "substring-before(substring-after($levelIndex,concat('|',$core,'/',$level,':')),'|')"!][!//
CONST(Os_IsrHwConfigType, OS_CONST) OsCfg_Isr_[!"$name"!]_HwConfig =
{
  &OsCfg_Hal_IntIsr_[!"$name"!],
  &OsCfg_Hal_IntIsrMap_[!"$name"!],
  [!"text:toupper(OsIsrEnableNesting)"!],
  FALSE
};
CONST(Os_[!IF "$timer='true'"!]Timer[!ELSEIF "$xsig='true'"!]XSig[!ENDIF!]IsrConfigType, OS_CONST) OsCfg_Isr_[!"$name"!] =
{
[!IF "$timer='true' or $xsig='true'"!][!//
  {
[!ENDIF!][!//
    {
      &OsCfg_Hal_Context_[!"$name"!],
      &OsCfg_Hal_Context_[!"$core"!]_Isr_Level[!"$index"!]_Dyn,
      &OsCfg_Stack_[!"$stack"!],
      OS_ISR_CASTDYN_ISR_2_THREAD(OsCfg_Isr_[!"$name"!]_Dyn),
      &OsCfg_App_[!"$owner"!],
      &OsCfg_Core_[!"$core"!],
      &OsCfg_Core_[!"$core"!]_Dyn.IntApiState,
      NULL_PTR,
      NULL_PTR,
      &OsCfg_AccessCheck_NoAccess,
      NULL_PTR,
      NULL_PTR,
      OS_CALLCONTEXT_ISR2,
      NULL_PTR,
      FALSE,
      [!"text:toupper(OsIsrUsesFpu)"!]
    },
    &OsCfg_Isr_[!"$name"!]_HwConfig,
    [!"$name"!],
    [!"text:toupper(OsIsrInitialEnableInterruptSource)"!]
[!IF "$timer='true'"!][!//
  },
[!LOOP "as:modconf('Os')/OsCounter/*"!][!//
[!IF "as:name(node:ref(OsDriver/OsDriverIsrRef))=$name"!][!//
  OS_COUNTER_CASTCONFIG_TIMERPFRT_2_COUNTER(OsCfg_Counter_[!"as:name(.)"!])
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSEIF "$xsig='true'"!][!//
  },
  &OsCfg_Isr_[!"$name"!]_FuncTable,
  OsCfg_Isr_[!"$name"!]_PortRefs,
  (Os_ObjIdxType)OS_CFG_NUM_ISR_[!"text:toupper($name)"!]_PORTS,
  &OsCfg_Hal_XSig_[!"$name"!]
[!ENDIF!][!//
};

[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_IsrConfigType, OS_CONST, OS_CONST) OsCfg_IsrRefs[OS_ISRID_COUNT + 1] =
{
[!LOOP "node:order(OsIsr/*)"!][!//
[!CALL "IsrRef"!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
