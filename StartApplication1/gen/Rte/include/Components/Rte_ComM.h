/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_ComM.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application header file for SW-C 'ComM'
 *********************************************************************************************************************/

#ifndef RTE_COMM_H
# define RTE_COMM_H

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

# include "Rte_ComM_Type.h"
# include "Rte_DataHandleType.h"
# include "Rte_Hook.h"

# ifndef RTE_CORE
/* Rte_Read_<p>_<d> */

/* Rte_Write_<p>_<d> */
# endif /* !defined(RTE_CORE) */

# define ComM_START_SEC_CODE
# include "ComM_MemMap.h"

# ifndef RTE_CORE
#  define RTE_RUNNABLE_ComM_MainFunction_0 ComM_MainFunction_0
#  define RTE_RUNNABLE_GetInhibitionStatus ComM_GetInhibitionStatus
#  define RTE_RUNNABLE_LimitECUToNoComMode ComM_LimitECUToNoComMode
#  define RTE_RUNNABLE_ReadInhibitCounter ComM_ReadInhibitCounter
#  define RTE_RUNNABLE_ResetInhibitCounter ComM_ResetInhibitCounter
#  define RTE_RUNNABLE_SetECUGroupClassification ComM_SetECUGroupClassification
#  define RTE_RUNNABLE_LimitChannelToNoComMode ComM_LimitChannelToNoComMode
#  define RTE_RUNNABLE_PreventWakeUp ComM_PreventWakeUp
#  define RTE_RUNNABLE_RequestComMode ComM_RequestComMode
#  define RTE_RUNNABLE_GetRequestedComMode ComM_GetRequestedComMode
#  define RTE_RUNNABLE_GetCurrentComMode ComM_GetCurrentComMode
#  define RTE_RUNNABLE_GetMaxComMode ComM_GetMaxComMode
# endif

FUNC(void, ComM_CODE) ComM_MainFunction_0(void);
FUNC(Std_ReturnType, ComM_CODE) ComM_GetInhibitionStatus(NetworkHandleType parg0, P2VAR(ComM_InhibitionStatusType, AUTOMATIC, RTE_COMM_APPL_VAR) Status);
FUNC(Std_ReturnType, ComM_CODE) ComM_LimitECUToNoComMode(boolean Status);
FUNC(Std_ReturnType, ComM_CODE) ComM_ReadInhibitCounter(P2VAR(uint16, AUTOMATIC, RTE_COMM_APPL_VAR) CounterValue);
FUNC(Std_ReturnType, ComM_CODE) ComM_ResetInhibitCounter(void);
FUNC(Std_ReturnType, ComM_CODE) ComM_SetECUGroupClassification(ComM_InhibitionStatusType Status);
FUNC(Std_ReturnType, ComM_CODE) ComM_LimitChannelToNoComMode(NetworkHandleType parg0, boolean Status);
FUNC(Std_ReturnType, ComM_CODE) ComM_PreventWakeUp(NetworkHandleType parg0, boolean Status);
FUNC(Std_ReturnType, ComM_CODE) ComM_RequestComMode(ComM_UserHandleType parg0, ComM_ModeType ComMode);
FUNC(Std_ReturnType, ComM_CODE) ComM_GetRequestedComMode(ComM_UserHandleType parg0, P2VAR(ComM_ModeType, AUTOMATIC, RTE_COMM_APPL_VAR) ComMode);
FUNC(Std_ReturnType, ComM_CODE) ComM_GetCurrentComMode(ComM_UserHandleType parg0, P2VAR(ComM_ModeType, AUTOMATIC, RTE_COMM_APPL_VAR) ComMode);
FUNC(Std_ReturnType, ComM_CODE) ComM_GetMaxComMode(ComM_UserHandleType parg0, P2VAR(ComM_ModeType, AUTOMATIC, RTE_COMM_APPL_VAR) ComMode);

# define ComM_STOP_SEC_CODE
# include "ComM_MemMap.h"

# ifndef RTE_CORE
/* Application errors */
#  ifndef RTE_E_ComM_ChannelLimitation_E_NOT_OK
#   define RTE_E_ComM_ChannelLimitation_E_NOT_OK (1U)
#  endif
#  ifndef RTE_E_ComM_ChannelWakeUp_E_NOT_OK
#   define RTE_E_ComM_ChannelWakeUp_E_NOT_OK (1U)
#  endif
#  ifndef RTE_E_ComM_ECUModeLimitation_E_NOT_OK
#   define RTE_E_ComM_ECUModeLimitation_E_NOT_OK (1U)
#  endif
#  ifndef RTE_E_ComM_UserRequest_E_MODE_LIMITATION
#   define RTE_E_ComM_UserRequest_E_MODE_LIMITATION (2U)
#  endif
#  ifndef RTE_E_ComM_UserRequest_E_MULTIPLE_PNC_ASSIGNED
#   define RTE_E_ComM_UserRequest_E_MULTIPLE_PNC_ASSIGNED (3U)
#  endif
#  ifndef RTE_E_ComM_UserRequest_E_NOT_OK
#   define RTE_E_ComM_UserRequest_E_NOT_OK (1U)
#  endif
#  ifndef RTE_E_ComM_UserRequest_E_NO_PNC_ASSIGNED
#   define RTE_E_ComM_UserRequest_E_NO_PNC_ASSIGNED (4U)
#  endif
# endif /* !defined(RTE_CORE) */

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_COMM_H */
