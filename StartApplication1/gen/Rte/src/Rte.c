/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte.c
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  RTE core lifecycle, SchM timing control, and shared SchM functions
 *********************************************************************************************************************/

#define RTE_CORE

#include "Os.h"
#if !defined(OS_CORE_ID_0)
# define OS_CORE_ID_0 ((uint32)0U)
#endif
#if !defined(OS_CORE_ID_1)
# define OS_CORE_ID_1 ((uint32)1U)
#endif
#include "Rte.h"
#include "Rte_Main.h"
#include "Rte_Cfg.h"
#include "Rte_Cbk.h"
#include "Rte_Type.h"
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

#define RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT
#include "Rte_MemMap.h"
volatile VAR(uint8, RTE_VAR_ZERO_INIT_NOCACHE) Rte_InitState = RTE_STATE_UNINIT;
volatile VAR(uint8, RTE_VAR_ZERO_INIT_NOCACHE) Rte_StartTiming_InitState = RTE_STATE_UNINIT;
#define RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT
#include "Rte_MemMap.h"

#define RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT
#include "Rte_MemMap.h"
volatile VAR(uint8, RTE_VAR_ZERO_INIT_NOCACHE) Rte_InitState_1 = RTE_STATE_UNINIT;
#define RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT
#include "Rte_MemMap.h"

#define RTE_START_SEC_CONST_UNSPECIFIED
#include "Rte_MemMap.h"

CONST(AswIoc_MotorStatusType, RTE_CONST) Rte_C_AswIoc_MotorStatusType_Default = {
  0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U
};
CONST(AswOptCapability_OptCmdType, RTE_CONST) Rte_C_AswOptCapability_OptCmdType_Default = {
  0U, 0U, 0U
};

#define RTE_STOP_SEC_CONST_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

FUNC(uint8, RTE_CODE) Rte_GetInternalModeIndex_BswM_ESH_Mode(BswM_ESH_Mode mode);

FUNC(uint8, RTE_CODE) Rte_GetInternalModeIndex_BswM_ESH_Mode(BswM_ESH_Mode mode)
{
  uint8 ret;
  if (mode == 0U)
  {
    ret = 3U;
  }
  else if (mode == 1U)
  {
    ret = 1U;
  }
  else if (mode == 2U)
  {
    ret = 0U;
  }
  else if (mode == 3U)
  {
    ret = 4U;
  }
  else if (mode == 4U)
  {
    ret = 2U;
  }
  else
  {
    ret = 5U;
  }
  return ret;
}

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

#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

FUNC(void, RTE_CODE) SchM_Start(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == OS_CORE_ID_0)
  {
    Rte_InitState = RTE_STATE_SCHM_START;
  }
  if (id == OS_CORE_ID_1)
  {
    Rte_InitState_1 = RTE_STATE_SCHM_START;
  }
}

FUNC(void, RTE_CODE) SchM_Init(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == OS_CORE_ID_0)
  {
    Rte_InitState = RTE_STATE_SCHM_INIT;
  }
  if (id == OS_CORE_ID_1)
  {
    Rte_InitState_1 = RTE_STATE_SCHM_INIT;
  }
}

FUNC(void, RTE_CODE) SchM_StartTimingCore0(void)
{
  (void)StartScheduleTableRel(MainScheduleTable_OsTask_10ms_Core0, (TickType)1U);
  (void)SetRelAlarm(Rte_Al_TE_CanTp_CanTp_MainFunction, RTE_MSEC_SystemTimer_core0(0U) + (TickType)1U, RTE_MSEC_SystemTimer_core0(5U));
}

FUNC(void, RTE_CODE) SchM_StartTimingCore1(void)
{
  (void)StartScheduleTableRel(MainScheduleTable_OsTask_10ms_Core1, (TickType)1U);
}

FUNC(void, RTE_CODE) SchM_StartTiming(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == OS_CORE_ID_0)
  {
    SchM_StartTimingCore0();
  }
  if (id == OS_CORE_ID_1)
  {
    SchM_StartTimingCore1();
  }
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Start(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == OS_CORE_ID_0)
  {
    (void)ActivateTask(OsTask_ApplicationInit_Core0);
    (void)SetRelAlarm(Rte_Al_TE_ASW_FSM_C0_FlipLedChannel, RTE_SEC_SystemTimer_core0(0U) + (TickType)1U, RTE_SEC_SystemTimer_core0(1U));
    (void)SetRelAlarm(Rte_Al_TE_OsTask_100ms_Core0_0_100ms, RTE_MSEC_SystemTimer_core0(0U) + (TickType)1U, RTE_MSEC_SystemTimer_core0(100U));
    Rte_StartTiming_InitState = RTE_STATE_INIT;
    Rte_InitState = RTE_STATE_INIT;
  }
  if (id == OS_CORE_ID_1)
  {
    (void)ActivateTask(OsTask_ApplicationInit_Core1);
    Rte_InitState_1 = RTE_STATE_INIT;
  }
  return RTE_E_OK;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Stop(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == OS_CORE_ID_0)
  {
    Rte_StartTiming_InitState = RTE_STATE_UNINIT;
    (void)CancelAlarm(Rte_Al_TE_ASW_FSM_C0_FlipLedChannel);
    (void)CancelAlarm(Rte_Al_TE_OsTask_100ms_Core0_0_100ms);
    Rte_InitState = RTE_STATE_SCHM_INIT;
  }
  if (id == OS_CORE_ID_1)
  {
    Rte_InitState_1 = RTE_STATE_SCHM_INIT;
  }
  return RTE_E_OK;
}

FUNC(void, RTE_CODE) SchM_Deinit(void)
{
  uint32 id = (uint32)GetCoreID();
  if (id == OS_CORE_ID_0)
  {
    (void)StopScheduleTable(MainScheduleTable_OsTask_10ms_Core0);
    (void)CancelAlarm(Rte_Al_TE_CanTp_CanTp_MainFunction);
    Rte_InitState = RTE_STATE_UNINIT;
  }
  if (id == OS_CORE_ID_1)
  {
    (void)StopScheduleTable(MainScheduleTable_OsTask_10ms_Core1);
    Rte_InitState_1 = RTE_STATE_UNINIT;
  }
}

FUNC(void, RTE_CODE) Rte_InitMemory(void)
{
  uint32 id;
  id = (uint32)GetCoreID();
  if (id == OS_CORE_ID_0)
  {
    Rte_InitState = RTE_STATE_UNINIT;
    Rte_StartTiming_InitState = RTE_STATE_UNINIT;
    Rte_InitMemory_SystemApplication_OsCore0();
  }
  if (id == OS_CORE_ID_1)
  {
    Rte_InitState_1 = RTE_STATE_UNINIT;
    Rte_InitMemory_SystemApplication_OsCore1();
  }
}

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"
