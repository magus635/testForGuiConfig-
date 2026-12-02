/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: CanSM_Cfg.h
 *            Module: CanSM
 *         Generator: AUTOSAR BSW Configurator (EB Template - aligned with Ccl_Asr4SmCan.jar)
 *********************************************************************************************************************/

#if !defined (CANSM_CFG_H)
# define CANSM_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"
# include "CanSM_Int.h"
# include "Dem.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define CANSM_CFG_MAJOR_VERSION                       (8u)
# define CANSM_CFG_MINOR_VERSION                       (0u)

# define CANSM_DEV_ERROR_DETECT                        STD_ON
# define CANSM_DEV_ERROR_REPORT                        STD_ON
# define CANSM_SAFE_BSW_CHECKS                         STD_ON
# define CANSM_VERSION_INFO_API                        STD_OFF
# define CANSM_CHANGE_BAUDRATE_API                     STD_OFF
# define CANSM_SET_BAUDRATE_API                        STD_OFF
# define CANSM_BOR_CHECK_LEVEL                         STD_OFF
# define CANSM_ECU_PASSIVE_MODE                        STD_OFF
# define CANSM_PREVENT_BUSSLEEP_AT_STARTUP             STD_OFF
# define CANSM_SWIFT_TX_TIMEOUT_RECOVERY               STD_ON
# define CANSM_EXTENDED_RAM_CHECK                      STD_OFF

# define CANSM_BUSOFF_DELAY_FUNCTION                   STD_OFF
# define CANSM_BUSOFF_END_INDICATION                   STD_OFF
# define CANSM_EXPANDED_TX_TIMEOUT_RECOVERY            STD_OFF

# define CANSM_MODE_REQUEST_REPETITION_MAX             ((10u))
# define CANSM_NUM_OF_NETWORKS                         (1u)

#endif /* CANSM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: CanSM_Cfg.h
 *********************************************************************************************************************/
