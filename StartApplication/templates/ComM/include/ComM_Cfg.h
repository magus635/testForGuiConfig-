[!SELECT "as:modconf('ComM')[1]"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: ComM_Cfg.h
 *            Module: ComM
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#if !defined (COMM_CFG_H)
# define COMM_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"
# include "ComM_Types.h"
# include "Com_Types.h"
# include "Os.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define COMM_CFG_MAJOR_VERSION                    (18u)
# define COMM_CFG_MINOR_VERSION                    (1u)

# define COMM_MASTER_PARTITION_IDX                        0u
# define COMM_VERSION_INFO_API                            [!IF "node:exists(ComMGeneral/ComMVersionInfoApi)"!][!IF "ComMGeneral/ComMVersionInfoApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_PNC_SUPPORT                                 [!IF "node:exists(ComMGeneral/ComMPncSupport)"!][!IF "ComMGeneral/ComMPncSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_PNC_EXTENDED_FUNCTIONALITY_ENABLED          [!IF "node:exists(ComMGeneral/ComMPncExtendedFunctionalityEnabled)"!][!IF "ComMGeneral/ComMPncExtendedFunctionalityEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_SYNCHRONIZED_PNC_SHUTDOWN_ENABLED           [!IF "node:exists(ComMGeneral/ComMSynchronizedPncShutdownEnabled)"!][!IF "ComMGeneral/ComMSynchronizedPncShutdownEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_PNC_TO_CHANNEL_ROUTING_LIMITATION_ENABLED   [!IF "node:exists(ComMGeneral/ComMPncToChannelRoutingLimitationEnabled)"!][!IF "ComMGeneral/ComMPncToChannelRoutingLimitationEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_SYNCHRONOUS_WAKE_UP                         [!IF "node:exists(ComMGeneral/ComMSynchronousWakeUp)"!][!IF "ComMGeneral/ComMSynchronousWakeUp = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COMM_EXTENDED_RAM_CHECK                          [!IF "node:exists(ComMGeneral/ComMExtendedRamCheck)"!][!IF "ComMGeneral/ComMExtendedRamCheck = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_SINGLEPARTITION                             0u
# define COMM_NO_SYMBOLICNAMEVALUE                        65535u
# define COMM_PNC_ENABLED                                 [!IF "node:exists(ComMConfigSet/ComMPncEnabled)"!][!IF "ComMConfigSet/ComMPncEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_DEV_ERROR_DETECT                            [!IF "node:exists(ComMGeneral/ComMDevErrorDetect)"!][!IF "ComMGeneral/ComMDevErrorDetect = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COMM_DIRECT_USER_MAPPING                         [!IF "node:exists(ComMGeneral/ComMDirectUserMapping)"!][!IF "ComMGeneral/ComMDirectUserMapping = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_ECU_GROUP_CLASSIFICATION                    [!IF "node:exists(ComMGeneral/ComMEcuGroupClassification)"!](([!"ComMGeneral/ComMEcuGroupClassification"!]u))[!ELSE!](3u)[!ENDIF!]
# define COMM_MODE_LIMITATION_ENABLED                     [!IF "node:exists(ComMGeneral/ComMModeLimitationEnabled)"!][!IF "ComMGeneral/ComMModeLimitationEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_PNC_GATEWAY_ENABLED                         [!IF "node:exists(ComMGeneral/ComMPncGatewayEnabled)"!][!IF "ComMGeneral/ComMPncGatewayEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_PNC_PREPARE_SLEEP_TIMER                     [!IF "node:exists(ComMGeneral/ComMPncPrepareSleepTimer)"!](([!"ComMGeneral/ComMPncPrepareSleepTimer"!]))[!ELSE!](5.0)[!ENDIF!]
# define COMM_T_MIN_FULL_COM_MODE_DURATION                [!IF "node:exists(ComMGeneral/ComMTMinFullComModeDuration)"!](([!"ComMGeneral/ComMTMinFullComModeDuration"!]))[!ELSE!](5.0)[!ENDIF!]
# define COMM_WAKEUP_INHIBITION_ENABLED                   [!IF "node:exists(ComMGeneral/ComMWakeupInhibitionEnabled)"!][!IF "ComMGeneral/ComMWakeupInhibitionEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_NM_PASSIVE_MODE_ENABLE                      [!IF "node:exists(ComMGeneral/ComMNmPassiveModeEnable)"!][!IF "ComMGeneral/ComMNmPassiveModeEnable = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_OPERATION_GET_INHIBITION_STATUS_ENABLED     [!IF "node:exists(ComMGeneral/ComMOperationGetInhibitionStatusEnabled)"!][!IF "ComMGeneral/ComMOperationGetInhibitionStatusEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COMM_PNC_ID_COUNTING                             [!IF "node:exists(ComMGeneral/ComMPncIdCounting)"!][!"ComMGeneral/ComMPncIdCounting"!][!ELSE!]COMM_PNC_ID_COUNT_FROM_PNC_VECTOR[!ENDIF!]
# define COMM_RESET_AFTER_FORCING_NO_COMM                 [!IF "node:exists(ComMGeneral/ComMResetAfterForcingNoComm)"!][!IF "ComMGeneral/ComMResetAfterForcingNoComm = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_SAFE_BSW_CHECKS                             [!IF "node:exists(ComMGeneral/ComMSafeBswChecks)"!][!IF "ComMGeneral/ComMSafeBswChecks = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COMM_0_PNC_VECTOR_AVOIDANCE                      [!IF "node:exists(ComMGeneral/ComM0PncVectorAvoidance)"!][!IF "ComMGeneral/ComM0PncVectorAvoidance = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COMM_OUT_OF_BOUNDS_WRITE_SANITIZER               [!IF "node:exists(ComMGeneral/ComMGeneration/ComMOutOfBoundsWriteSanitizer)"!][!IF "ComMGeneral/ComMGeneration/ComMOutOfBoundsWriteSanitizer = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_OUT_OF_BOUNDS_READ_SANITIZER                [!IF "node:exists(ComMGeneral/ComMGeneration/ComMOutOfBoundsReadSanitizer)"!][!IF "ComMGeneral/ComMGeneration/ComMOutOfBoundsReadSanitizer = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COMM_NUM_OF_CHANNEL                              ([!"num:i(count(ComMConfigSet/ComMChannel/*))"!]u)
# define COMM_NUM_OF_PNC                                  ([!"num:i(count(ComMConfigSet/ComMPnc/*))"!]u)
# define COMM_NUM_OF_USER                                 ([!"num:i(count(ComMConfigSet/ComMUser/*))"!]u)

/* Symbolic Name Values */
[!IF "node:exists(ComMConfigSet/ComMChannel)"!][!//
[!LOOP "ComMConfigSet/ComMChannel/*"!][!//
[!IF "node:exists(ComMChannelId)"!][!//
# define ComMConf_ComMChannel_[!"@name"!] ([!"ComMChannelId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(ComMConfigSet/ComMPnc)"!][!//
[!LOOP "ComMConfigSet/ComMPnc/*"!][!//
[!IF "node:exists(ComMPncId)"!][!//
# define ComMConf_ComMPnc_[!"@name"!] ([!"ComMPncId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(ComMConfigSet/ComMUser)"!][!//
[!LOOP "ComMConfigSet/ComMUser/*"!][!//
[!IF "node:exists(ComMUserIdentifier)"!][!//
# define ComMConf_ComMUser_[!"@name"!] ([!"ComMUserIdentifier"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

#endif /* COMM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: ComM_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
