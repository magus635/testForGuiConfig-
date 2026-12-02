/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: Os_Cfg.h
 *            Module: Os
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#if !defined (OS_CFG_H)
# define OS_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"
# include "Os_Hal_Cfg.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define OS_CFG_MAJOR_VERSION                    (2u)
# define OS_CFG_MINOR_VERSION                    (98u)

# define OS_NUMBER_OF_CORES                               ((2u))
# define OS_SCALABILITY_CLASS                             SC1
# define OS_STACK_MONITORING                              STD_ON
# define OS_STATUS                                        EXTENDED
# define OS_USE_ARTI                                      STD_OFF
# define OS_USE_GET_SERVICE_ID                            STD_OFF
# define OS_USE_PARAMETER_ACCESS                          STD_OFF
# define OS_USE_RES_SCHEDULER                             STD_OFF
# define OS_FORCIBLE_TERMINATION                          STD_OFF
# define OS_GENERATE_CALLOUT_STUBS                        STD_ON
# define OS_GENERATE_MEM_MAP                              COMPLETE
# define OS_GENERATE_MEM_MAP_FOR_NEAR_ADDRESSING          STD_OFF
# define OS_GENERATE_MEM_MAP_FOR_THREADS                  STD_OFF
# define OS_SERVICE_PROTECTION                            STD_OFF
# define OS_STACK_USAGE_MEASUREMENT                       STD_OFF
# define OS_USE_X_SIGNAL_ASYNC_API_CALLS                  STD_OFF
# define OS_FPU_USAGE                                     NONE
# define OS_USE_CASE                                      STANDARD
# define OS_ASSERTIONS                                    STD_OFF
# define OS_ORTI_DEBUG_SUPPORT                            ORTI_22_ADDITIONAL
# define OS_ARTI_HOOKS                                    TASK
# define OS_ERROR_HOOK                                    STD_ON
# define OS_POST_TASK_HOOK                                STD_OFF
# define OS_PRE_TASK_HOOK                                 STD_OFF
# define OS_PROTECTION_HOOK                               STD_OFF
# define OS_SHUTDOWN_HOOK                                 STD_OFF
# define OS_STARTUP_HOOK                                  STD_OFF
# define OS_PANIC_HOOK                                    STD_OFF
# define OS_KERNEL_VERSION                                ((7u))
# define OS_VIRTUAL_MACHINE_ID                            (0u)
# define OS_NUM_OF_ALARM                                  (3u)
# define OS_NUM_OF_APP_MODE                               (2u)
# define OS_NUM_OF_APPLICATION                            (2u)
# define OS_NUM_OF_BARRIER                                (0u)
# define OS_NUM_OF_CORE                                   (2u)
# define OS_NUM_OF_COUNTER                                (2u)
# define OS_NUM_OF_EVENT                                  (0u)
# define OS_NUM_OF_IOC_COMMUNICATION                      (2u)
# define OS_NUM_OF_ISR                                    (25u)
# define OS_NUM_OF_MEMORY_REGION                          (0u)
# define OS_NUM_OF_ACCESS_CHECK_REGION                    (0u)
# define OS_NUM_OF_PERIPHERAL_REGION                      (0u)
# define OS_NUM_OF_STACK                                  (19u)
# define OS_NUM_OF_MMU_TRANSLATION_STAGE                  (0u)
# define OS_NUM_OF_DERIVATIVE_INFORMATION                 (1u)
# define OS_NUM_OF_RESOURCE                               (1u)
# define OS_NUM_OF_SCHEDULE_TABLE                         (2u)
# define OS_NUM_OF_SPINLOCK                               (2u)
# define OS_NUM_OF_TASK                                   (13u)

/* Symbolic Name Values */

#endif /* OS_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: Os_Cfg.h
 *********************************************************************************************************************/
