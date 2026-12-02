/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  SchM_PduR.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Header of BSW Scheduler for BSW Module <PduR>
 *********************************************************************************************************************/

#ifndef SCHM_PDUR_H
# define SCHM_PDUR_H

# ifdef __cplusplus
extern "C" {
# endif /* __cplusplus */

# include "SchM_PduR_Type.h"

# include "Os.h"

# define SchM_Enter_PduR_PDUR_EXCLUSIVE_AREA_0() SuspendAllInterrupts()

# define SchM_Exit_PduR_PDUR_EXCLUSIVE_AREA_0() ResumeAllInterrupts()

# ifdef __cplusplus
} /* extern "C" */
# endif /* __cplusplus */

#endif /* SCHM_PDUR_H */
