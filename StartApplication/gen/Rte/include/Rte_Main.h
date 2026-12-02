/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_Main.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Lifecycle Header File
 *********************************************************************************************************************/

/* double include prevention */
#ifndef RTE_MAIN_H
# define RTE_MAIN_H

# include "Rte.h"

# ifdef __cplusplus
extern "C" {
# endif /* __cplusplus */

# define RTE_START_SEC_CODE
# include "Rte_MemMap.h"

/* BSW Scheduler Life-Cycle API */
FUNC(void, RTE_CODE) SchM_Init(void);
FUNC(void, RTE_CODE) SchM_Start(void);
FUNC(void, RTE_CODE) SchM_StartTiming(void);
FUNC(void, RTE_CODE) SchM_StartTimingCore0(void);
FUNC(void, RTE_CODE) SchM_StartTimingCore1(void);
FUNC(void, RTE_CODE) SchM_Deinit(void);

/* RTE Life-Cycle API */
FUNC(Std_ReturnType, RTE_CODE) Rte_Start(void);
FUNC(Std_ReturnType, RTE_CODE) Rte_Stop(void);

/* Extended Life-Cycle API */
FUNC(void, RTE_CODE) Rte_InitMemory(void);
FUNC(void, RTE_CODE) Rte_InitMemory_SystemApplication_OsCore0(void);
FUNC(void, RTE_CODE) Rte_InitMemory_SystemApplication_OsCore1(void);

# define RTE_STOP_SEC_CODE
# include "Rte_MemMap.h"

# ifdef __cplusplus
} /* extern "C" */
# endif /* __cplusplus */

#endif /* RTE_MAIN_H */
