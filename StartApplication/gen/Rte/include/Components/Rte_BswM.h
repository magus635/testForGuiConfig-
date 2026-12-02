/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_BswM.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application header file for SW-C 'BswM'
 *********************************************************************************************************************/

#ifndef RTE_BSWM_H
# define RTE_BSWM_H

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

# include "Rte_BswM_Type.h"
# include "Rte_DataHandleType.h"

# define RTE_START_SEC_VAR_INIT_UNSPECIFIED
# include "Rte_MemMap.h"

extern VAR(BswM_ESH_RunRequest, RTE_VAR_INIT) Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus;

# define RTE_STOP_SEC_VAR_INIT_UNSPECIFIED
# include "Rte_MemMap.h"

# ifndef RTE_CORE
#  define Rte_InitValue_Request_ESH_PostRunRequest_0_requestedMode (RELEASED)
#  define Rte_InitValue_Request_ESH_PostRunRequest_1_requestedMode (RELEASED)
#  define Rte_InitValue_Request_ESH_RunRequest_0_requestedMode (RELEASED)
#  define Rte_InitValue_Request_ESH_RunRequest_1_requestedMode (RELEASED)
# endif

# ifndef RTE_CORE
/* Rte_Read_<p>_<d> */
#  define Rte_Read_Request_ESH_PostRunRequest_0_requestedMode Rte_Read_BswM_Request_ESH_PostRunRequest_0_requestedMode
#  define Rte_Read_BswM_Request_ESH_PostRunRequest_0_requestedMode(data) (*(data) = Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_Request_ESH_PostRunRequest_1_requestedMode Rte_Read_BswM_Request_ESH_PostRunRequest_1_requestedMode
#  define Rte_Read_BswM_Request_ESH_PostRunRequest_1_requestedMode(data) (*(data) = Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_Request_ESH_RunRequest_0_requestedMode Rte_Read_BswM_Request_ESH_RunRequest_0_requestedMode
#  define Rte_Read_BswM_Request_ESH_RunRequest_0_requestedMode(data) (*(data) = Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus, ((Std_ReturnType)RTE_E_OK))
#  define Rte_Read_Request_ESH_RunRequest_1_requestedMode Rte_Read_BswM_Request_ESH_RunRequest_1_requestedMode
#  define Rte_Read_BswM_Request_ESH_RunRequest_1_requestedMode(data) (*(data) = Rte_ASW_ComplexDrv_PP_ASW_E2ECheckStatus_E2ECheckStatus, ((Std_ReturnType)RTE_E_OK))

/* Rte_Write_<p>_<d> */

/* Rte_Mode / Rte_Switch */
#  define Rte_Mode_Notification_ESH_ModeNotification_ESH_Mode() (RTE_MODE_ESH_Mode_STARTUP)
#  define Rte_Switch_Switch_ESH_ModeSwitch_ESH_Mode(mode) ((void)(mode), (Std_ReturnType)RTE_E_OK)
# endif /* !defined(RTE_CORE) */

# define BswM_START_SEC_CODE
# include "BswM_MemMap.h"

# ifndef RTE_CORE
#  define RTE_RUNNABLE_BswM_MainFunction BswM_MainFunction
# endif

FUNC(void, BswM_CODE) BswM_MainFunction(void);

# define BswM_STOP_SEC_CODE
# include "BswM_MemMap.h"

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_BSWM_H */
