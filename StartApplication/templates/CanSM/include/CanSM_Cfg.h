[!SELECT "as:modconf('CanSM')[1]"!][!//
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

# define CANSM_DEV_ERROR_DETECT                        [!IF "(not(node:exists(CanSMGeneral/CanSMDevErrorDetect)) or (CanSMGeneral/CanSMDevErrorDetect = 'true')) or (not(node:exists(CanSMGeneral/CanSMSafeBswChecks)) or (CanSMGeneral/CanSMSafeBswChecks = 'true'))"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_DEV_ERROR_REPORT                        [!IF "not(node:exists(CanSMGeneral/CanSMDevErrorDetect)) or (CanSMGeneral/CanSMDevErrorDetect = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_SAFE_BSW_CHECKS                         [!IF "not(node:exists(CanSMGeneral/CanSMSafeBswChecks)) or (CanSMGeneral/CanSMSafeBswChecks = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_VERSION_INFO_API                        [!IF "node:exists(CanSMGeneral/CanSMVersionInfoApi) and (CanSMGeneral/CanSMVersionInfoApi = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_CHANGE_BAUDRATE_API                     [!IF "node:exists(CanSMGeneral/CanSmChangeBaudrateApi) and (CanSMGeneral/CanSmChangeBaudrateApi = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_SET_BAUDRATE_API                        [!IF "node:exists(CanSMGeneral/CanSMSetBaudrateApi) and (CanSMGeneral/CanSMSetBaudrateApi = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_BOR_CHECK_LEVEL                         [!IF "node:exists(CanSMGeneral/CanSMBorCheckLevel) and (CanSMGeneral/CanSMBorCheckLevel = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_ECU_PASSIVE_MODE                        [!IF "node:exists(CanSMGeneral/CanSMEcuPassiveMode) and (CanSMGeneral/CanSMEcuPassiveMode = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_PREVENT_BUSSLEEP_AT_STARTUP             [!IF "node:exists(CanSMGeneral/CanSMPreventBusSleepAtStartUp) and (CanSMGeneral/CanSMPreventBusSleepAtStartUp = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_SWIFT_TX_TIMEOUT_RECOVERY               [!IF "not(node:exists(CanSMGeneral/CanSMSwiftTxTimeoutRecovery)) or (CanSMGeneral/CanSMSwiftTxTimeoutRecovery = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define CANSM_EXTENDED_RAM_CHECK                      [!IF "node:exists(CanSMGeneral/CanSMExtendedRamCheck) and (CanSMGeneral/CanSMExtendedRamCheck = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

# define CANSM_BUSOFF_DELAY_FUNCTION                   STD_OFF
# define CANSM_BUSOFF_END_INDICATION                   STD_OFF
# define CANSM_EXPANDED_TX_TIMEOUT_RECOVERY            STD_OFF

# define CANSM_MODE_REQUEST_REPETITION_MAX             [!IF "node:exists(CanSMConfiguration/CanSMModeRequestRepetitionMax)"!](([!"CanSMConfiguration/CanSMModeRequestRepetitionMax"!]u))[!ELSE!](10u)[!ENDIF!]
# define CANSM_NUM_OF_NETWORKS                         ([!"num:i(count(CanSMConfiguration/CanSMManagerNetwork/*))"!]u)

#endif /* CANSM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: CanSM_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
