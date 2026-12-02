[!SELECT "as:modconf('PduR')[1]"!][!//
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
# define PDUR_DEV_ERROR_DETECT                            [!IF "node:exists(PduRGeneral/PduRDevErrorDetect)"!][!IF "PduRGeneral/PduRDevErrorDetect = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define PDUR_DEV_ERROR_REPORT                            [!IF "node:exists(PduRGeneral/PduRDevErrorDetect)"!][!IF "PduRGeneral/PduRDevErrorDetect = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define PDUR_EXTENDED_ERROR_CHECKS                       [!IF "node:exists(PduRGeneral/PduRExtendedErrorChecks)"!][!IF "PduRGeneral/PduRExtendedErrorChecks = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_VERSION_INFO_API                            [!IF "node:exists(PduRGeneral/PduRVersionInfoApi)"!][!IF "PduRGeneral/PduRVersionInfoApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_ZERO_COST_OPERATION                         [!IF "node:exists(PduRGeneral/PduRZeroCostOperation)"!][!IF "PduRGeneral/PduRZeroCostOperation = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_META_DATA_SUPPORT                           [!IF "node:exists(PduRGeneral/PduRMetaDataSupport)"!][!IF "PduRGeneral/PduRMetaDataSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_PDU_CALLBACK                                [!IF "node:exists(PduRGeneral/PduRPduCallback)"!][!IF "PduRGeneral/PduRPduCallback = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_QUEUE_OVERFLOW_NOTIFICATION                 [!IF "node:exists(PduRGeneral/PduR_QueueOverflowNotification)"!][!IF "PduRGeneral/PduR_QueueOverflowNotification = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_SAFE_BSW_CHECKS                             [!IF "node:exists(PduRGeneral/PduRSafeBswChecks)"!][!IF "PduRGeneral/PduRSafeBswChecks = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define PDUR_MAIN_FUNCTION_PERIOD                        [!IF "node:exists(PduRGeneral/PduRMainFunctionPeriod)"!](([!"PduRGeneral/PduRMainFunctionPeriod"!]))[!ELSE!](0.01)[!ENDIF!]
# define PDUR_ENABLE_DEFERRED_TRANSMISSION                [!IF "node:exists(PduRGeneral/PduREnableDeferredTransmission)"!][!IF "PduRGeneral/PduREnableDeferredTransmission = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_ENABLE_DEFERRED_RECEPTION                   [!IF "node:exists(PduRGeneral/PduREnableDeferredReception)"!][!IF "PduRGeneral/PduREnableDeferredReception = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_SUPPORT_MULTICORE                           [!IF "node:exists(PduRGeneral/PduRSupportMulticore)"!][!IF "PduRGeneral/PduRSupportMulticore = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_DEFERRED_EVENT_CACHE_SIZE                   [!IF "node:exists(PduRGeneral/PduRDeferredEventCacheSize)"!](([!"PduRGeneral/PduRDeferredEventCacheSize"!]u))[!ELSE!](0u)[!ENDIF!]
# define PDUR_ROUTING_TYPE_GATEWAY                        [!IF "node:exists(PduRGeneral/PduRRoutingTypeGateway)"!][!IF "PduRGeneral/PduRRoutingTypeGateway = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_SPINLOCK_RETRY_COUNTER                      [!IF "node:exists(PduRGeneral/PduRSpinlockRetryCounter)"!](([!"PduRGeneral/PduRSpinlockRetryCounter"!]u))[!ELSE!](4294967295u)[!ENDIF!]
# define PDUR_OUT_OF_BOUNDS_WRITE_PROTECTION_STRATEGY     [!IF "node:exists(PduRGeneral/PduRGeneration/PduROutOfBoundsWriteProtectionStrategy)"!][!"PduRGeneral/PduRGeneration/PduROutOfBoundsWriteProtectionStrategy"!][!ELSE!]NONE[!ENDIF!]
# define PDUR_OUT_OF_BOUNDS_WRITE_SANITIZER               [!IF "node:exists(PduRGeneral/PduRGeneration/PduROutOfBoundsWriteSanitizer)"!][!IF "PduRGeneral/PduRGeneration/PduROutOfBoundsWriteSanitizer = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_OUT_OF_BOUNDS_READ_SANITIZER                [!IF "node:exists(PduRGeneral/PduRGeneration/PduROutOfBoundsReadSanitizer)"!][!IF "PduRGeneral/PduRGeneration/PduROutOfBoundsReadSanitizer = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_NUMERICAL_DATA_TYPE_MINIMIZATION_STRATEGY   [!IF "node:exists(PduRGeneral/PduRGeneration/PduRNumericalDataTypeMinimizationStrategy)"!][!"PduRGeneral/PduRGeneration/PduRNumericalDataTypeMinimizationStrategy"!][!ELSE!]WITH_CAST[!ENDIF!]
# define PDUR_REDUCE_CONSTANT_DATA2_DEFINE                [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReduceConstantData2Define)"!][!IF "PduRGeneral/PduRGeneration/PduRReduceConstantData2Define = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define PDUR_BOOL_DATA_IN_ARRAY_OF_STRUCT_STRATEGY       [!IF "node:exists(PduRGeneral/PduRGeneration/PduRBoolDataInArrayOfStructStrategy)"!][!"PduRGeneral/PduRGeneration/PduRBoolDataInArrayOfStructStrategy"!][!ELSE!]BITFIELD[!ENDIF!]
# define PDUR_DEDUPLICATE_INDIRECTED_DATA                 [!IF "node:exists(PduRGeneral/PduRGeneration/PduRDeduplicateIndirectedData)"!][!IF "PduRGeneral/PduRGeneration/PduRDeduplicateIndirectedData = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define PDUR_DATA_DEDUPLICATION_STRATEGY                 [!IF "node:exists(PduRGeneral/PduRGeneration/PduRDataDeduplicationStrategy)"!][!"PduRGeneral/PduRGeneration/PduRDataDeduplicationStrategy"!][!ELSE!]WITH_CAST[!ENDIF!]
# define PDUR_REDUCE_BOOL_DATA_BY_NEGATION_THRESHOLD      [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReduceBoolDataByNegationThreshold)"!](([!"PduRGeneral/PduRGeneration/PduRReduceBoolDataByNegationThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define PDUR_REDUCE_BOOL_DATA_BY_NUMERICAL_COMPARISON_THRESHOLD [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReduceBoolDataByNumericalComparisonThreshold)"!](([!"PduRGeneral/PduRGeneration/PduRReduceBoolDataByNumericalComparisonThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define PDUR_REDUCE_BOOL_DATA_BY_NUMERICAL_RELATION_THRESHOLD [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReduceBoolDataByNumericalRelationThreshold)"!](([!"PduRGeneral/PduRGeneration/PduRReduceBoolDataByNumericalRelationThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define PDUR_REDUCE_BOOL_DATA_BY_NUMERICAL_OPERAND_STRATEGY [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReduceBoolDataByNumericalOperandStrategy)"!][!"PduRGeneral/PduRGeneration/PduRReduceBoolDataByNumericalOperandStrategy"!][!ELSE!]WITH_ANY_VALUE[!ENDIF!]
# define PDUR_REDUCE_NUMERICAL_DATA_BY_OFFSET_THRESHOLD   [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReduceNumericalDataByOffsetThreshold)"!](([!"PduRGeneral/PduRGeneration/PduRReduceNumericalDataByOffsetThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define PDUR_REDUCE_NUMERICAL_DATA_BY_ARRAY_SUBTRACTION_THRESHOLD [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReduceNumericalDataByArraySubtractionThreshold)"!](([!"PduRGeneral/PduRGeneration/PduRReduceNumericalDataByArraySubtractionThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define PDUR_REDUCE_DATA_BY_STREAMING                    [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReduceDataByStreaming)"!][!IF "PduRGeneral/PduRGeneration/PduRReduceDataByStreaming = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_SHORT_SYMBOLS                               [!IF "node:exists(PduRGeneral/PduRGeneration/PduRShortSymbols)"!][!IF "PduRGeneral/PduRGeneration/PduRShortSymbols = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_INTERFACES_FOR_DEACTIVATED_DATA             [!IF "node:exists(PduRGeneral/PduRGeneration/PduRInterfacesForDeactivatedData)"!][!IF "PduRGeneral/PduRGeneration/PduRInterfacesForDeactivatedData = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_REFERRING_KEYS_IN_COMMENTS                  [!IF "node:exists(PduRGeneral/PduRGeneration/PduRReferringKeysInComments)"!][!IF "PduRGeneral/PduRGeneration/PduRReferringKeysInComments = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_ENABLE_ADDITIONAL_RAM_DEBUG_DATA            [!IF "node:exists(PduRGeneral/PduRGeneration/PduREnableAdditionalRAMDebugData)"!][!IF "PduRGeneral/PduRGeneration/PduREnableAdditionalRAMDebugData = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_CONFIGURATION_ID                            [!IF "node:exists(PduRRoutingTables/PduRConfigurationId)"!](([!"PduRRoutingTables/PduRConfigurationId"!]u))[!ELSE!](0u)[!ENDIF!]
# define PDUR_IS_MINIMUM_ROUTING                          [!IF "node:exists(PduRRoutingTables/PduRRoutingTable/PduRIsMinimumRouting)"!][!IF "PduRRoutingTables/PduRRoutingTable/PduRIsMinimumRouting = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define PDUR_MAX_TP_BUFFER_NUMBER                        [!IF "node:exists(PduRRoutingTables/PduRTpBufferTable/PduRMaxTpBufferNumber)"!](([!"PduRRoutingTables/PduRTpBufferTable/PduRMaxTpBufferNumber"!]u))[!ELSE!](0u)[!ENDIF!]
# define PDUR_TP_BUFFER_LENGTH                            [!IF "node:exists(PduRRoutingTables/PduRTpBufferTable/PduRTpBuffer/PduRTpBufferLength)"!](([!"PduRRoutingTables/PduRTpBufferTable/PduRTpBuffer/PduRTpBufferLength"!]u))[!ELSE!](0u)[!ENDIF!]
# define PDUR_MAX_TX_BUFFER_NUMBER                        [!IF "node:exists(PduRRoutingTables/PduRTxBufferTable/PduRMaxTxBufferNumber)"!](([!"PduRRoutingTables/PduRTxBufferTable/PduRMaxTxBufferNumber"!]u))[!ELSE!](0u)[!ENDIF!]
# define PDUR_NUM_OF_BSW_MODULES                          ([!"num:i(count(PduRBswModules/*))"!]u)
# define PDUR_NUM_OF_ROUTING_PATH_GROUP                   ([!"num:i(count(PduRRoutingTables/PduRRoutingPathGroup/*))"!]u)
# define PDUR_NUM_OF_ROUTING_PATH                         ([!"num:i(count(PduRRoutingTables/PduRRoutingTable/PduRRoutingPath/*))"!]u)
# define PDUR_NUM_OF_TX_BUFFER                            ([!"num:i(count(PduRRoutingTables/PduRTxBufferTable/PduRTxBuffer/*))"!]u)
# define PDUR_NUM_OF_LOCK                                 ([!"num:i(count(PduRRoutingTables/PduRLock/*))"!]u)
# define PDUR_NUM_OF_QUEUE                                ([!"num:i(count(PduRRoutingTables/PduRQueue/*))"!]u)

/* Symbolic Name Values */
[!IF "node:exists(PduRRoutingTables/PduRRoutingPathGroup)"!][!//
[!LOOP "PduRRoutingTables/PduRRoutingPathGroup/*"!][!//
[!IF "node:exists(PduRRoutingPathGroupId)"!][!//
# define PduRConf_PduRRoutingPathGroup_[!"@name"!] ([!"PduRRoutingPathGroupId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

#endif /* PDUR_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: PduR_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
