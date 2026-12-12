/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_Os_OsCore0_swc.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application header file for SW-C 'Os_OsCore0_swc'
 *********************************************************************************************************************/

#ifndef RTE_OS_OSCORE0_SWC_H
# define RTE_OS_OSCORE0_SWC_H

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

# include "Rte_Os_OsCore0_swc_Type.h"
# include "Rte_DataHandleType.h"
# include "Rte_Hook.h"

# ifndef RTE_CORE
/* Rte_Read_<p>_<d> */

/* Rte_Write_<p>_<d> */
# endif /* !defined(RTE_CORE) */

# define Os_OsCore0_swc_START_SEC_CODE
# include "Os_OsCore0_swc_MemMap.h"

# ifndef RTE_CORE
#  define RTE_RUNNABLE_GetCounterValue GetCounterValue
#  define RTE_RUNNABLE_GetElapsedValue GetElapsedValue
# endif

FUNC(Std_ReturnType, Os_OsCore0_swc_CODE) GetCounterValue(CounterType parg0, P2VAR(TimeInMicrosecondsType, AUTOMATIC, RTE_OS_OSCORE0_SWC_APPL_VAR) Value);
FUNC(Std_ReturnType, Os_OsCore0_swc_CODE) GetElapsedValue(CounterType parg0, P2VAR(TimeInMicrosecondsType, AUTOMATIC, RTE_OS_OSCORE0_SWC_APPL_VAR) Value, P2VAR(TimeInMicrosecondsType, AUTOMATIC, RTE_OS_OSCORE0_SWC_APPL_VAR) ElapsedValue);

# define Os_OsCore0_swc_STOP_SEC_CODE
# include "Os_OsCore0_swc_MemMap.h"

# ifndef RTE_CORE
/* Application errors */
#  ifndef RTE_E_Os_Service_E_OK
#   define RTE_E_Os_Service_E_OK (0U)
#  endif
#  ifndef RTE_E_Os_Service_E_OS_ACCESS
#   define RTE_E_Os_Service_E_OS_ACCESS (1U)
#  endif
#  ifndef RTE_E_Os_Service_E_OS_ID
#   define RTE_E_Os_Service_E_OS_ID (3U)
#  endif
#  ifndef RTE_E_Os_Service_E_OS_STATE
#   define RTE_E_Os_Service_E_OS_STATE (7U)
#  endif
#  ifndef RTE_E_Os_Service_E_OS_VALUE
#   define RTE_E_Os_Service_E_OS_VALUE (8U)
#  endif
# endif /* !defined(RTE_CORE) */

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_OS_OSCORE0_SWC_H */
