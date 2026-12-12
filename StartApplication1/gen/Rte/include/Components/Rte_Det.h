/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_Det.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application header file for SW-C 'Det'
 *********************************************************************************************************************/

#ifndef RTE_DET_H
# define RTE_DET_H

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

# include "Rte_Det_Type.h"
# include "Rte_DataHandleType.h"
# include "Rte_Hook.h"

# ifndef RTE_CORE
/* Rte_Read_<p>_<d> */

/* Rte_Write_<p>_<d> */
# endif /* !defined(RTE_CORE) */

# define Det_START_SEC_CODE
# include "Det_MemMap.h"

# ifndef RTE_CORE
#  define RTE_RUNNABLE_ReportError Det_ReportError
# endif

FUNC(Std_ReturnType, Det_CODE) Det_ReportError(uint16 parg0, uint8 InstanceId, uint8 ApiId, uint8 ErrorId);

# define Det_STOP_SEC_CODE
# include "Det_MemMap.h"

# ifndef RTE_CORE
/* Application errors */
#  ifndef RTE_E_DETServiceLegacy_E_OK
#   define RTE_E_DETServiceLegacy_E_OK (0U)
#  endif
# endif /* !defined(RTE_CORE) */

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_DET_H */
