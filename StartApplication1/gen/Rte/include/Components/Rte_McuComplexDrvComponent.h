/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_McuComplexDrvComponent.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application header file for SW-C 'McuComplexDrvComponent'
 *********************************************************************************************************************/

#ifndef RTE_MCUCOMPLEXDRVCOMPONENT_H
# define RTE_MCUCOMPLEXDRVCOMPONENT_H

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

# include "Rte_McuComplexDrvComponent_Type.h"
# include "Rte_DataHandleType.h"
# include "Rte_Hook.h"

# ifndef RTE_CORE
#  define RTE_START_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"

extern VAR(uint8, RTE_VAR_INIT) Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus;

#  define RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"
# endif /* !defined(RTE_CORE) */

# ifndef RTE_CORE
#  define Rte_InitValue_PP_ASW_E2ECheckStatus_E2ECheckStatus (0U)
# endif

# ifndef RTE_CORE
/* Rte_Read_<p>_<d> */

/* Rte_Write_<p>_<d> */
#  define Rte_Write_PP_ASW_E2ECheckStatus_E2ECheckStatus Rte_Write_McuComplexDrvComponent_PP_ASW_E2ECheckStatus_E2ECheckStatus
#  define Rte_Write_McuComplexDrvComponent_PP_ASW_E2ECheckStatus_E2ECheckStatus(data) (Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus = (data), ((Std_ReturnType)RTE_E_OK))
# endif /* !defined(RTE_CORE) */

# define McuComplexDrvComponent_START_SEC_CODE
# include "McuComplexDrvComponent_MemMap.h"

# ifndef RTE_CORE
#  define RTE_RUNNABLE_AswComplexDrvMainFunction AswComplexDrvMainFunction
#  define RTE_RUNNABLE_AswComplexDrvInit AswComplexDrvInit
# endif

FUNC(void, McuComplexDrvComponent_CODE) AswComplexDrvMainFunction(void);
FUNC(void, McuComplexDrvComponent_CODE) AswComplexDrvInit(void);

# define McuComplexDrvComponent_STOP_SEC_CODE
# include "McuComplexDrvComponent_MemMap.h"

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_MCUCOMPLEXDRVCOMPONENT_H */
