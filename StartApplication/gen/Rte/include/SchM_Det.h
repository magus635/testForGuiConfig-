/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  SchM_Det.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Header of BSW Scheduler for BSW Module <Det>
 *********************************************************************************************************************/

#ifndef SCHM_DET_H
# define SCHM_DET_H

# ifdef __cplusplus
extern "C" {
# endif /* __cplusplus */

# include "SchM_Det_Type.h"

# include "Os.h"

# define SchM_Enter_Det_DET_EXCLUSIVE_AREA_0() SuspendAllInterrupts()

# define SchM_Exit_Det_DET_EXCLUSIVE_AREA_0() ResumeAllInterrupts()

# ifdef __cplusplus
} /* extern "C" */
# endif /* __cplusplus */

#endif /* SCHM_DET_H */
