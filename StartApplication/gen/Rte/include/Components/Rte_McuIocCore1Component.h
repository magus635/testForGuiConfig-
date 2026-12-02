/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_McuIocCore1Component.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application header file for SW-C 'McuIocCore1Component'
 *********************************************************************************************************************/

#ifndef RTE_MCUIOCCORE1COMPONENT_H
# define RTE_MCUIOCCORE1COMPONENT_H

# ifndef RTE_CORE
#  ifdef RTE_APPLICATION_HEADER_FILE
#   error Multiple application header files included.
#  endif
#  define RTE_APPLICATION_HEADER_FILE
#  ifndef RTE_PTR2ARRAYBASETYPE_PASSING
#   define RTE_PTR2ARRAYBASETYPE_PASSING
#  endif
# endif

# ifdef __cplusplus
extern "C" {
# endif

# include "Rte_McuIocCore1Component_Type.h"
# include "Rte_DataHandleType.h"

# define RTE_START_SEC_VAR_INIT_UNSPECIFIED
# include "Rte_MemMap.h"

extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus;

# define RTE_STOP_SEC_VAR_INIT_UNSPECIFIED
# include "Rte_MemMap.h"

# ifndef RTE_CORE
#  define Rte_InitValue_SysFsmState_C1_SysFsmStateCore1 (0U)
# endif

# ifndef RTE_CORE
/* Rte_Read_<p>_<d> */
#  define Rte_Read_SysFsmState_C1_SysFsmStateCore1 Rte_Read_McuIocCore1Component_SysFsmState_C1_SysFsmStateCore1
#  define Rte_Read_McuIocCore1Component_SysFsmState_C1_SysFsmStateCore1(data) (*(data) = Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus, ((Std_ReturnType)RTE_E_OK))

/* Rte_Write_<p>_<d> */

/* Rte_Enter / Rte_Exit */
#  define Rte_Enter_MotorCtrlCmdWriteExclusiveArea() SuspendAllInterrupts()
#  define Rte_Exit_MotorCtrlCmdWriteExclusiveArea() ResumeAllInterrupts()
#  define Rte_Enter_MotorCtrlDataCopyExclusiveArea() SuspendOSInterrupts()
#  define Rte_Exit_MotorCtrlDataCopyExclusiveArea() ResumeOSInterrupts()
# endif /* !defined(RTE_CORE) */

# define McuIocCore1Component_START_SEC_CODE
# include "McuIocCore1Component_MemMap.h"

# ifndef RTE_CORE
#  define RTE_RUNNABLE_AswIocMainfunction_Core1 AswIocMainfunction_Core1
#  define RTE_RUNNABLE_AswIocInit_Core1 AswIocInit_Core1
# endif

FUNC(void, McuIocCore1Component_CODE) AswIocMainfunction_Core1(void);
FUNC(void, McuIocCore1Component_CODE) AswIocInit_Core1(void);

# define McuIocCore1Component_STOP_SEC_CODE
# include "McuIocCore1Component_MemMap.h"

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_MCUIOCCORE1COMPONENT_H */
