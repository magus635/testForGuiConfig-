/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: EcuM_Cfg.h
 *            Module: EcuM
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#if !defined (ECUM_CFG_H)
# define ECUM_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define ECUM_CFG_MAJOR_VERSION                    (15u)
# define ECUM_CFG_MINOR_VERSION                    (0u)

# define ECUM_SLAVE_CORE_HANDLING                         STD_ON
# define ECUM_RESETMODECOUNT                              0
# define ECUM_SCHM_START_INITIALIZATION                   STD_ON
# define ECUM_DEFERRED_BSWM_NOTIFICATION                  STD_OFF
# define ECUM_VERSION_INFO_API                            STD_OFF
# define ECUM_RESET_LOOP_DETECTION                        STD_OFF
# define ECUM_ALARM_CLOCK_PRESENT                         STD_OFF
# define ECUM_MODE_HANDLING                               STD_OFF
# define ECUM_INCLUDE_NVRAM_MGR                           STD_ON
# define ECUM_SHUTDOWNCAUSECOUNT                          0
# define ECUM_CONFIG_CONSISTENCY_HASH                     (0u)
# define ECUM_DEFAULT_STATE                               EcuMStateOff
# define ECUM_NVRAM_READALL_TIMEOUT                       (60.0)
# define ECUM_NVRAM_WRITEALL_TIMEOUT                      (60.0)
# define ECUM_RUN_MINIMUM_DURATION                        (5.0)
# define ECUM_NVM_CANCEL_WRITE_ALL_TIMEOUT                (60.0)
# define ECUM_INCLUDE_COM_M                               STD_ON
# define ECUM_INCLUDE_NV_M                                STD_OFF
# define ECUM_TTII_ENABLED                                STD_OFF
# define ECUM_INCLUDE_RTE                                 STD_ON
# define ECUM_GEN_MODE_SWITCH_PORT                        STD_ON
# define ECUM_MODE_SWITCH_RTE_ACK                         STD_ON
# define ECUM_INCLUDE_DEM                                 STD_ON
# define ECUM_ENABLE_DEF_BEHAVIOUR                        STD_OFF
# define ECUM_DEV_ERROR_DETECT                            STD_ON
# define ECUM_INCLUDE_DET                                 STD_OFF
# define ECUM_MAIN_FUNCTION_PERIOD                        ((0.01))
# define ECUM_ENABLE_FIX_BEHAVIOR                         STD_OFF
# define ECUM_BSW_CORE_ID                                 (0u)
# define ECUM_NON_CHANNEL_WAKEUP_IN_RUN                   STD_OFF
# define ECUM_SAFE_BSW_CHECKS                             STD_OFF
# define ECUM_OUT_OF_BOUNDS_WRITE_SANITIZER               STD_OFF
# define ECUM_OUT_OF_BOUNDS_READ_SANITIZER                STD_OFF
# define ECUM_INTERFACES_FOR_DEACTIVATED_DATA             STD_OFF
# define ECUM_NUM_OF_DRIVER_INIT_ITEM                     (13u)
# define ECUM_NUM_OF_SLEEP_MODE                           (0u)
# define ECUM_NUM_OF_WAKEUP_SOURCE                        (6u)
# define ECUM_NUM_OF_FIXED_USER_CONFIG                    (0u)
# define ECUM_NUM_OF_TTII                                 (0u)
# define ECUM_NUM_OF_ALARM_CLOCK                          (0u)
# define ECUM_NUM_OF_FLEX_USER_CONFIG                     (0u)
# define ECUM_NUM_OF_RESET_MODE                           (4u)
# define ECUM_NUM_OF_SHUTDOWN_CAUSE                       (4u)
# define ECUM_NUM_OF_SHUTDOWN_TARGET                      (0u)
# define ECUM_NUM_OF_DRIVER_INIT_LIST_BSW_M               (0u)

/* Symbolic Name Values */
# define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_POWER (0u)
# define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_WDG (3u)
# define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_RESET (2u)
# define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_RESET (1u)
# define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_EXTERNAL_WDG (4u)
# define EcuMConf_EcuMWakeupSource_CN_MotorDomain_7dbd6036 (5u)
# define EcuMConf_EcuMResetMode_ECUM_RESET_IO (2u)
# define EcuMConf_EcuMResetMode_ECUM_RESET_MCU (0u)
# define EcuMConf_EcuMResetMode_ECUM_RESET_WAKEUP (3u)
# define EcuMConf_EcuMResetMode_ECUM_RESET_WDG (1u)
# define EcuMConf_EcuMShutdownCause_ECUM_CAUSE_UNKNOWN (0u)
# define EcuMConf_EcuMShutdownCause_ECUM_CAUSE_DCM (3u)
# define EcuMConf_EcuMShutdownCause_ECUM_CAUSE_ECU_STATE (1u)
# define EcuMConf_EcuMShutdownCause_ECUM_CAUSE_WDGM (2u)

#endif /* ECUM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: EcuM_Cfg.h
 *********************************************************************************************************************/
