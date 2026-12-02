/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: PduR_Cfg.h
 *            Module: PduR
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#if !defined (PDUR_CFG_H)
# define PDUR_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"
# include "PduR_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define PDUR_CFG_MAJOR_VERSION                    (23u)
# define PDUR_CFG_MINOR_VERSION                    (2u)

# define PDUR_ERROR_NOTIFICATION                          STD_OFF
# define PDUR_DEV_ERROR_DETECT                            STD_ON
# define PDUR_DEV_ERROR_REPORT                            STD_ON
# define PDUR_EXTENDED_ERROR_CHECKS                       STD_OFF
# define PDUR_VERSION_INFO_API                            STD_OFF
# define PDUR_ZERO_COST_OPERATION                         STD_OFF
# define PDUR_META_DATA_SUPPORT                           STD_OFF
# define PDUR_PDU_CALLBACK                                STD_OFF
# define PDUR_QUEUE_OVERFLOW_NOTIFICATION                 STD_OFF
# define PDUR_SAFE_BSW_CHECKS                             STD_ON
# define PDUR_MAIN_FUNCTION_PERIOD                        (0.01)
# define PDUR_ENABLE_DEFERRED_TRANSMISSION                STD_OFF
# define PDUR_ENABLE_DEFERRED_RECEPTION                   STD_OFF
# define PDUR_SUPPORT_MULTICORE                           STD_OFF
# define PDUR_DEFERRED_EVENT_CACHE_SIZE                   (0u)
# define PDUR_ROUTING_TYPE_GATEWAY                        STD_OFF
# define PDUR_SPINLOCK_RETRY_COUNTER                      ((4294967295u))
# define PDUR_OUT_OF_BOUNDS_WRITE_PROTECTION_STRATEGY     NONE
# define PDUR_OUT_OF_BOUNDS_WRITE_SANITIZER               STD_OFF
# define PDUR_OUT_OF_BOUNDS_READ_SANITIZER                STD_OFF
# define PDUR_NUMERICAL_DATA_TYPE_MINIMIZATION_STRATEGY   WITH_CAST
# define PDUR_REDUCE_CONSTANT_DATA2_DEFINE                STD_ON
# define PDUR_BOOL_DATA_IN_ARRAY_OF_STRUCT_STRATEGY       BITFIELD
# define PDUR_DEDUPLICATE_INDIRECTED_DATA                 STD_ON
# define PDUR_DATA_DEDUPLICATION_STRATEGY                 WITH_CAST
# define PDUR_REDUCE_BOOL_DATA_BY_NEGATION_THRESHOLD      ((2u))
# define PDUR_REDUCE_BOOL_DATA_BY_NUMERICAL_COMPARISON_THRESHOLD ((2u))
# define PDUR_REDUCE_BOOL_DATA_BY_NUMERICAL_RELATION_THRESHOLD ((2u))
# define PDUR_REDUCE_BOOL_DATA_BY_NUMERICAL_OPERAND_STRATEGY WITH_ANY_VALUE
# define PDUR_REDUCE_NUMERICAL_DATA_BY_OFFSET_THRESHOLD   ((2u))
# define PDUR_REDUCE_NUMERICAL_DATA_BY_ARRAY_SUBTRACTION_THRESHOLD ((2u))
# define PDUR_REDUCE_DATA_BY_STREAMING                    STD_OFF
# define PDUR_SHORT_SYMBOLS                               STD_OFF
# define PDUR_INTERFACES_FOR_DEACTIVATED_DATA             STD_OFF
# define PDUR_REFERRING_KEYS_IN_COMMENTS                  STD_OFF
# define PDUR_ENABLE_ADDITIONAL_RAM_DEBUG_DATA            STD_OFF
# define PDUR_CONFIGURATION_ID                            ((0u))
# define PDUR_IS_MINIMUM_ROUTING                          STD_OFF
# define PDUR_MAX_TP_BUFFER_NUMBER                        (0u)
# define PDUR_TP_BUFFER_LENGTH                            (0u)
# define PDUR_MAX_TX_BUFFER_NUMBER                        (0u)
# define PDUR_NUM_OF_BSW_MODULES                          (4u)
# define PDUR_NUM_OF_ROUTING_PATH_GROUP                   (0u)
# define PDUR_NUM_OF_ROUTING_PATH                         (13u)
# define PDUR_NUM_OF_TX_BUFFER                            (0u)
# define PDUR_NUM_OF_LOCK                                 (1u)
# define PDUR_NUM_OF_QUEUE                                (0u)

/* Symbolic Name Values */

#endif /* PDUR_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: PduR_Cfg.h
 *********************************************************************************************************************/
