/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_SystemApplication_OsCore1.c
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  RTE OS-Application partition implementation for 'SystemApplication_OsCore1'
 *********************************************************************************************************************/

#define RTE_CORE

#include "Rte.h"
#include "Rte_Main.h"
#include "Rte_Cfg.h"
#include "Rte_Type.h"
#include "Os.h"
#include "SchM_BswM.h"
#include "SchM_Can.h"
#include "SchM_CanIf.h"
#include "SchM_CanSM.h"
#include "SchM_CanTp.h"
#include "SchM_CanTrcv_30_Tle9255.h"
#include "SchM_Com.h"
#include "SchM_ComM.h"
#include "SchM_Dcm.h"
#include "SchM_Det.h"
#include "SchM_EcuM.h"
#include "SchM_PduR.h"
#include "Rte_BswM.h"
#include "Rte_ComM.h"
#include "Rte_Dcm.h"
#include "Rte_Det.h"
#include "Rte_EcuM.h"
#include "Rte_McuComplexDrvComponent.h"
#include "Rte_McuFaultDetectionComponent.h"
#include "Rte_McuFsmComponent.h"
#include "Rte_McuIocCore0Component.h"
#include "Rte_McuIocCore1Component.h"
#include "Rte_McuOptCapabilityComponent.h"
#include "Rte_McuSafetyCheckComponent.h"
#include "Rte_McuSampleProcessingComponent.h"
#include "Rte_Os_OsCore0_swc.h"
#include "Rte_Os_OsCore1_swc.h"

#if defined(osDisableGlobalKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_DisableAllInterrupts() osDisableGlobalKM()
#else
# define Rte_DisableAllInterrupts() DisableAllInterrupts()
#endif

#if defined(osEnableGlobalKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_EnableAllInterrupts() osEnableGlobalKM()
#else
# define Rte_EnableAllInterrupts() EnableAllInterrupts()
#endif

#if defined(osDisableLevelKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_DisableOSInterrupts() osDisableLevelKM()
#else
# define Rte_DisableOSInterrupts() SuspendOSInterrupts()
#endif

#if defined(osEnableLevelKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_EnableOSInterrupts() osEnableLevelKM()
#else
# define Rte_EnableOSInterrupts() ResumeOSInterrupts()
#endif

#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

FUNC(uint8, RTE_CODE) Rte_GetInternalModeIndex_BswM_ESH_Mode(BswM_ESH_Mode mode);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Timer handling
 *********************************************************************************************************************/

#if defined OS_US2TICKS_SystemTimer_core0
# define RTE_USEC_SystemTimer_core0 OS_US2TICKS_SystemTimer_core0
#else
# define RTE_USEC_SystemTimer_core0(val) ((TickType)RTE_CONST_USEC_SystemTimer_core0_##val)
#endif

#if defined OS_MS2TICKS_SystemTimer_core0
# define RTE_MSEC_SystemTimer_core0 OS_MS2TICKS_SystemTimer_core0
#else
# define RTE_MSEC_SystemTimer_core0(val) ((TickType)RTE_CONST_MSEC_SystemTimer_core0_##val)
#endif

#if defined OS_SEC2TICKS_SystemTimer_core0
# define RTE_SEC_SystemTimer_core0 OS_SEC2TICKS_SystemTimer_core0
#else
# define RTE_SEC_SystemTimer_core0(val) ((TickType)RTE_CONST_SEC_SystemTimer_core0_##val)
#endif

#define RTE_CONST_MSEC_SystemTimer_core0_0U (0UL)
#define RTE_CONST_MSEC_SystemTimer_core0_5U (5UL)
#define RTE_CONST_MSEC_SystemTimer_core0_100U (100UL)

#define RTE_CONST_SEC_SystemTimer_core0_0U (0UL)
#define RTE_CONST_SEC_SystemTimer_core0_1U (1000UL)

#define RTE_START_SEC_SYSTEMAPPLICATION_OSCORE1_CODE
#include "Rte_MemMap.h"

FUNC(void, RTE_CODE) Rte_InitMemory_SystemApplication_OsCore1(void)
{
}

#define RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE1_CODE
#include "Rte_MemMap.h"

#define RTE_START_SEC_OSTASK_10MS_CORE1_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Task:     OsTask_10ms_Core1
 * Priority: 40
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(OsTask_10ms_Core1)
{
  EcuM_MainFunction();
  if (Rte_InitState == RTE_STATE_INIT)
  {
    AswIocMainfunction_Core1();
  }
  (void)TerminateTask();
}
#define RTE_STOP_SEC_OSTASK_10MS_CORE1_CODE
#include "Rte_MemMap.h"

#define RTE_START_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE
#include "Rte_MemMap.h"

/**********************************************************************************************************************
 * Task:     OsTask_ApplicationInit_Core1
 * Priority: 50
 * Type:     AUTO
 *********************************************************************************************************************/
TASK(OsTask_ApplicationInit_Core1)
{
  AswIocInit_Core1();
  (void)TerminateTask();
}
#define RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE
#include "Rte_MemMap.h"
