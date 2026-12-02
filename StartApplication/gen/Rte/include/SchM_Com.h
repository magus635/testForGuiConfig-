/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  SchM_Com.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Header of BSW Scheduler for BSW Module <Com>
 *********************************************************************************************************************/

#ifndef SCHM_COM_H
# define SCHM_COM_H

# ifdef __cplusplus
extern "C" {
# endif /* __cplusplus */

# include "SchM_Com_Type.h"

# include "Os.h"

# define COM_START_SEC_CODE
# include "Com_MemMap.h"

FUNC(void, COM_CODE) Com_MainFunctionRx_ComMainFunctionRx(void);
FUNC(void, COM_CODE) Com_MainFunctionTx_ComMainFunctionTx(void);

# define COM_STOP_SEC_CODE
# include "Com_MemMap.h"

# define SchM_Enter_Com_COM_EXCLUSIVE_AREA_BOTH() SuspendAllInterrupts()

# define SchM_Exit_Com_COM_EXCLUSIVE_AREA_BOTH() ResumeAllInterrupts()

# define SchM_Enter_Com_COM_EXCLUSIVE_AREA_RX() SuspendAllInterrupts()

# define SchM_Exit_Com_COM_EXCLUSIVE_AREA_RX() ResumeAllInterrupts()

# define SchM_Enter_Com_COM_EXCLUSIVE_AREA_TX() SuspendAllInterrupts()

# define SchM_Exit_Com_COM_EXCLUSIVE_AREA_TX() ResumeAllInterrupts()

# ifdef __cplusplus
} /* extern "C" */
# endif /* __cplusplus */

#endif /* SCHM_COM_H */
