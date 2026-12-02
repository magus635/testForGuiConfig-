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
#include "Components/Rte_BswM.h"
#include "Components/Rte_ComM.h"
#include "Components/Rte_Dcm.h"
#include "Components/Rte_Det.h"
#include "Components/Rte_EcuM.h"
#include "Components/Rte_McuComplexDrvComponent.h"
#include "Components/Rte_McuFaultDetectionComponent.h"
#include "Components/Rte_McuFsmComponent.h"
#include "Components/Rte_McuIocCore0Component.h"
#include "Components/Rte_McuIocCore1Component.h"
#include "Components/Rte_McuOptCapabilityComponent.h"
#include "Components/Rte_McuSafetyCheckComponent.h"
#include "Components/Rte_McuSampleProcessingComponent.h"
#include "Components/Rte_Os_OsCore0_swc.h"
#include "Components/Rte_Os_OsCore1_swc.h"

/**********************************************************************************************************************
 * Task:     Default_Init_Task_Core1
 * Priority: 50
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(Default_Init_Task_Core1)
{
  (void)TerminateTask();
}

/**********************************************************************************************************************
 * Task:     Default_Init_Task_Core1_Trusted
 * Priority: 49
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(Default_Init_Task_Core1_Trusted)
{
  (void)TerminateTask();
}

/**********************************************************************************************************************
 * Task:     OsTask_10ms_Core1
 * Priority: 40
 * Type:     BASIC
 *********************************************************************************************************************/
TASK(OsTask_10ms_Core1)
{
  GetCounterValue();
  EcuM_MainFunction();
  AswIocMainfunction_Core1();
  (void)TerminateTask();
}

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
