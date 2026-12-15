[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Ioc.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_XSignal.m"!][!//
#define OS_CORE_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Core_Cfg.h"
#include "Os_Core_Lcfg.h"
#include "Os_Core.h"
#include "Os_Application_Lcfg.h"
#include "Os_Barrier_Lcfg.h"
#include "Os_Common.h"
#include "Os_Hook.h"
#include "Os_Ioc_Lcfg.h"
#include "Os_Isr_Lcfg.h"
#include "Os_MemoryProtection_Lcfg.h"
#include "Os_Resource_Lcfg.h"
#include "Os_Scheduler_Lcfg.h"
#include "Os_Spinlock_Lcfg.h"
#include "Os_Stack_Lcfg.h"
#include "Os_Task_Lcfg.h"
#include "Os_TimingProtection_Lcfg.h"
#include "Os_Trace_Lcfg.h"
#include "Os.h"
#include "Os_Hal_Core_Cfg.h"
#include "Os_Hal_Core_Lcfg.h"
#include "Os_Hal_Kernel_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!VAR "state" = "concat('CORESTATUS_',$tag,'_VAR_NOCACHE_NOINIT_UNSPECIFIED')"!][!//
[!CALL "Section", "action"="'START'", "part"="$state"!][!//
OS_LOCAL VAR(Os_CoreAsrStatusType, OS_VAR_NOINIT) OsCfg_Core_[!"$core"!]_Status_Dyn;
[!CALL "Section", "action"="'STOP'", "part"="$state"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
OS_LOCAL VAR(Os_ThreadClassType, OS_VAR_NOINIT) OsCfg_Core_[!"$core"!]_ThreadClass;
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'VAR_NOCACHE_NOINIT_UNSPECIFIED'"!][!//
[!LOOP "$cores"!][!//
OS_LOCAL VAR(Os_CoreBootBarrierType, OS_VAR_NOINIT) OsCfg_Core_[!"as:name(.)"!]_BootBarrier_Dyn;
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="'VAR_NOCACHE_NOINIT_UNSPECIFIED'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
VAR(Os_CoreAsrType, OS_VAR_NOINIT) OsCfg_Core_[!"$core"!]_Dyn;
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
OS_LOCAL CONST(Os_HookConfigRefType, OS_CONST) OsCfg_Core_[!"$core"!]_HookRefs[OS_CFG_NUM_CORE_[!"$coreUpper"!]_HOOKS + 1u] =
{
[!CALL "CoreHookRefs"!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_AppConfigRefType, OS_CONST) OsCfg_Core_[!"$core"!]_AppRefs[OS_CFG_NUM_CORE_[!"$coreUpper"!]_APPS + 1u] =
{
[!LOOP "node:order(as:modconf('Os')/OsApplication/*[OsApplicationCoreRef=$coreRef])"!][!//
[!IF "as:name(.)!=$systemApp"!][!//
  (Os_AppConfigRefType) &OsCfg_App_[!"as:name(.)"!],
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_IocConfigRefType, OS_CONST) OsCfg_Core_[!"$core"!]_IocRefs[OS_CFG_NUM_CORE_[!"$coreUpper"!]_IOCS + 1u] =
{
[!LOOP "node:order(as:modconf('Os')/OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
[!IF "$recvCore=$core"!][!//
  OS_IOC_CASTCONFIG_IOCREAD_2_IOC(OsCfg_IocRecv_[!"$channel"!]),
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
[!IF "$sendCore=$core"!][!//
  OS_IOC_CASTCONFIG_IOCWRITE_2_IOC(OsCfg_IocSend_[!"$channel"!]),
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_BarrierBaseConfigRefType, OS_CONST) OsCfg_Core_[!"$core"!]_BarrierRefs[OS_CFG_NUM_BARRIERS + 1u] =
{
  NULL_PTR
};
OS_LOCAL CONST(Os_ResourceConfigRefType, OS_CONST) OsCfg_Core_[!"$core"!]_ResourceRefs[OS_CFG_NUM_CORE_[!"$coreUpper"!]_RESOURCES + 1u] =
{
[!LOOP "node:order(as:modconf('Os')/OsResource/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
  OS_RESOURCE_CASTCONFIG_RESOURCE_2_RESOURCE(OsCfg_Resource_[!"as:name(.)"!]),
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_StackConfigRefType, OS_CONST) OsCfg_Core_[!"$core"!]_StackRefs[OS_CFG_NUM_CORE_[!"$coreUpper"!]_STACKS + 1u] =
{
[!LOOP "node:order(as:modconf('Os')/OsOS/OsStackSummary/OsStack/*)"!][!//
[!IF "as:name(node:ref(OsStackCore))=$core"!][!//
  (Os_StackConfigRefType) &OsCfg_Stack_[!"as:name(.)"!],
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
OS_LOCAL CONST(Os_IsrConfigRefType, OS_CONST) OsCfg_Core_[!"$core"!]_IsrRefs[OS_CFG_NUM_CORE_[!"$coreUpper"!]_ISRS + 1u] =
{
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!IF "OsIsrCategory='CATEGORY_2'"!][!//
[!CALL "IsrRef"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
CONST(Os_CoreAsrConfigType, OS_CONST) OsCfg_Core_[!"$core"!] =
{
  {
    OS_CORE_CASTSTATUS_COREASRSTATUS_2_CORESTATUS(OsCfg_Core_[!"$core"!]_Status_Dyn),
    &OsCfg_Hal_Core_[!"$core"!],
    OsCfg_Hal_Core_[!"$core"!]_InterruptSourceRefs,
    (Os_ObjIdxType)OS_CFG_NUM_CORE_[!"$coreUpper"!]_INTERRUPTSOURCEREFS,
    OS_CORE_ID_[!"$cid"!],
    NULL_PTR,
    [!"text:toupper(OsCoreIsAutosar)"!],
    [!"text:toupper(OsCoreIsAutostart)"!],
    [!"text:toupper(node:ref(OsCorePhysicalCoreRef)/OsPhysicalCoreMasterStartAllowed)"!],
    [!IF "as:name(node:ref(as:modconf('Os')/OsOS/OsMasterCore))=$core"!]TRUE[!ELSE!]FALSE[!ENDIF!]
  },
  &OsCfg_Core_[!"$core"!]_Dyn,
  &OsCfg_Scheduler_[!"$core"!],
  &OsCfg_Task_[!"$idle"!],
  &OsCfg_App_[!"$systemApp"!],
  &OsCfg_Stack_[!"$core"!]_Kernel,
  NULL_PTR,
  NULL_PTR,
  [!IF "$startup='true'"!]&OsCfg_Hook_StartupHook_[!"$core"!][!ELSE!]NULL_PTR[!ENDIF!],
  [!IF "$shutdown='true'"!]&OsCfg_Hook_ShutdownHook_[!"$core"!][!ELSE!]NULL_PTR[!ENDIF!],
  [!IF "$withErrorHook='true'"!]&OsCfg_Hook_ErrorHook_[!"$core"!][!ELSE!]NULL_PTR[!ENDIF!],
  [!IF "$protection='true'"!]&OsCfg_Hook_ProtectionHook_[!"$core"!][!ELSE!]NULL_PTR[!ENDIF!],
  &OsCfg_Hook_Os_CoreInitHook_[!"$core"!],
[!LOOP "text:split('Hook App Resource',' ')"!][!//
  OsCfg_Core_[!"$core"!]_[!"."!]Refs,
  (Os_ObjIdxType)OS_CFG_NUM_CORE_[!"$coreUpper"!]_[!"text:toupper(.)"!]S,
[!ENDLOOP!][!//
  &OsCfg_Hal_CoreAsr_[!"$core"!],
  NULL_PTR,
  NULL_PTR,
  OsCfg_Core_[!"$core"!]_StackRefs,
  (Os_ObjIdxType)OS_CFG_NUM_CORE_[!"$coreUpper"!]_STACKS,
  OS_COREASRCOREIDX_[!"$cid"!],
  [!IF "$hasXSig='true'"!]&OsCfg_XSig_[!"$core"!][!ELSE!]NULL_PTR[!ENDIF!],
  OsCfg_Core_[!"$core"!]_IocRefs,
  (Os_ObjIdxType)OS_CFG_NUM_CORE_[!"$coreUpper"!]_IOCS,
  &OsCfg_Barrier_[!"$core"!],
  OsCfg_Core_[!"$core"!]_BarrierRefs,
  (Os_ObjIdxType)OS_CFG_NUM_BARRIERS,
  &OsCfg_Core_[!"$core"!]_ThreadClass,
  OsCfg_Core_[!"$core"!]_IsrRefs,
  (Os_ObjIdxType)OS_CFG_NUM_CORE_[!"$coreUpper"!]_ISRS
};
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
OS_LOCAL CONST(Os_SpinlockConfigRefType, OS_CONST) OsCfg_SystemSpinlockRefs[OS_CFG_NUM_SYSTEM_SPINLOCKS + 1u] =
{
[!LOOP "node:order(OsSpinlock/*)"!][!//
  &OsCfg_Spinlock_[!"as:name(.)"!],
[!ENDLOOP!][!//
  NULL_PTR
};
CONSTP2VAR(Os_CoreBootBarrierType, AUTOMATIC, OS_CONST) OsCfg_CoreBootBarrierRefs[OS_COREID_COUNT + 1u] =
{
[!LOOP "node:order(OsCore/*,'num:i(node:ref(OsCoreEcucCoreRef)/EcucCoreId)')"!][!//
  &OsCfg_Core_[!"as:name(.)"!]_BootBarrier_Dyn,
[!ENDLOOP!][!//
  NULL_PTR
};
CONST(Os_SystemConfigType, OS_CONST) OsCfg_System =
{
  {
    OS_VENDOR_ID,
    OS_MODULE_ID,
    OS_SW_MAJOR_VERSION,
    OS_SW_MINOR_VERSION,
    OS_SW_PATCH_VERSION
  },
  OS_COREASRCOREIDX_COUNT,
  OsCfg_SystemSpinlockRefs,
  (Os_ObjIdxType)OS_CFG_NUM_SYSTEM_SPINLOCKS,
  &OsCfg_Hal_System,
  NULL_PTR,
  OsCfg_Hal_System_InterruptSourceRefs,
  (Os_ObjIdxType)OS_CFG_NUM_SYSTEM_INTERRUPTSOURCEREFS,
  &OsCfg_Hal_Core2Thread
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
