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
# define COMM_VERSION_INFO_API                            STD_OFF
# define COMM_PNC_SUPPORT                                 STD_OFF
# define COMM_PNC_EXTENDED_FUNCTIONALITY_ENABLED          STD_OFF
# define COMM_SYNCHRONIZED_PNC_SHUTDOWN_ENABLED           STD_OFF
# define COMM_PNC_TO_CHANNEL_ROUTING_LIMITATION_ENABLED   STD_OFF
# define COMM_SYNCHRONOUS_WAKE_UP                         STD_OFF
# define COMM_EXTENDED_RAM_CHECK                          STD_OFF
# define COMM_SINGLEPARTITION                             0u
# define COMM_NO_SYMBOLICNAMEVALUE                        65535u
# define COMM_PNC_ENABLED                                 STD_OFF
# define COMM_DEV_ERROR_DETECT                            STD_ON
# define COMM_DIRECT_USER_MAPPING                         STD_OFF
# define COMM_ECU_GROUP_CLASSIFICATION                    ((3u))
# define COMM_MODE_LIMITATION_ENABLED                     STD_ON
# define COMM_PNC_GATEWAY_ENABLED                         STD_OFF
# define COMM_PNC_PREPARE_SLEEP_TIMER                     (5.0)
# define COMM_T_MIN_FULL_COM_MODE_DURATION                ((5))
# define COMM_WAKEUP_INHIBITION_ENABLED                   STD_OFF
# define COMM_NM_PASSIVE_MODE_ENABLE                      STD_OFF
# define COMM_OPERATION_GET_INHIBITION_STATUS_ENABLED     STD_ON
# define COMM_PNC_ID_COUNTING                             COMM_PNC_ID_COUNT_FROM_NM_MESSAGE
# define COMM_RESET_AFTER_FORCING_NO_COMM                 STD_OFF
# define COMM_SAFE_BSW_CHECKS                             STD_ON
# define COMM_0_PNC_VECTOR_AVOIDANCE                      STD_ON
# define COMM_OUT_OF_BOUNDS_WRITE_SANITIZER               STD_OFF
# define COMM_OUT_OF_BOUNDS_READ_SANITIZER                STD_OFF
# define COMM_NUM_OF_CHANNEL                              (1u)
# define COMM_NUM_OF_PNC                                  (0u)
# define COMM_NUM_OF_USER                                 (1u)

/* Symbolic Name Values */
# define ComMConf_ComMChannel_CN_MotorDomain_7dbd6036 (0u)
# define ComMConf_ComMUser_CN_MotorDomain_f23c6c80 (0u)

#endif /* COMM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: ComM_Cfg.h
 *********************************************************************************************************************/
