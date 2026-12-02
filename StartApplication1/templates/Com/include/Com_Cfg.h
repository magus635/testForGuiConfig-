[!SELECT "as:modconf('Com')[1]"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: Com_Cfg.h
 *            Module: Com
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#if !defined (COM_CFG_H)
# define COM_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"
# include "Com_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define COM_CFG_MAJOR_VERSION                    (26u)
# define COM_CFG_MINOR_VERSION                    (2u)

# define COM_RETRY_FAILED_TRANSMIT_REQUESTS               [!IF "node:exists(ComGeneral/ComRetryFailedTransmitRequests)"!][!IF "ComGeneral/ComRetryFailedTransmitRequests = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_ENABLE_SIGNAL_GROUP_ARRAY_API                [!IF "node:exists(ComGeneral/ComEnableSignalGroupArrayApi)"!][!IF "ComGeneral/ComEnableSignalGroupArrayApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_VERSION_INFO_API                             [!IF "node:exists(ComGeneral/ComVersionInfoApi)"!][!IF "ComGeneral/ComVersionInfoApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_STRICT_REPETITION_PERIOD                     [!IF "node:exists(ComGeneral/ComStrictRepetitionPeriod)"!][!IF "ComGeneral/ComStrictRepetitionPeriod = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_MIXEDMODEPERIODICSUPPRESSION                 [!IF "node:exists(ComGeneral/ComMixedModePeriodicSuppression)"!][!IF "ComGeneral/ComMixedModePeriodicSuppression = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_FLT_EPSILON                                  1
# define COM_DBL_EPSILON                                  1
# define COM_CONFIGURATION_ID                             [!IF "node:exists(ComConfig/ComConfigurationId)"!](([!"ComConfig/ComConfigurationId"!]u))[!ELSE!](0u)[!ENDIF!]
# define COM_DATA_MEM_SIZE                                [!IF "node:exists(ComConfig/ComDataMemSize)"!](([!"ComConfig/ComDataMemSize"!]u))[!ELSE!](0u)[!ENDIF!]
# define COM_MAX_I_PDU_CNT                                [!IF "node:exists(ComConfig/ComMaxIPduCnt)"!](([!"ComConfig/ComMaxIPduCnt"!]u))[!ELSE!](0u)[!ENDIF!]
# define COM_RX_DEFERRED_EVENT_CACHE_SIZE                 [!IF "node:exists(ComConfig/ComRxDeferredEventCacheSize)"!](([!"ComConfig/ComRxDeferredEventCacheSize"!]u))[!ELSE!](0u)[!ENDIF!]
# define COM_RX_DEFERRED_NOTIFICATION_CACHE_SIZE          [!IF "node:exists(ComConfig/ComRxDeferredNotificationCacheSize)"!](([!"ComConfig/ComRxDeferredNotificationCacheSize"!]u))[!ELSE!](1u)[!ENDIF!]
# define COM_RX_IMMEDIATE_NOTIFICATION_CACHE_SIZE         [!IF "node:exists(ComConfig/ComRxImmediateNotificationCacheSize)"!](([!"ComConfig/ComRxImmediateNotificationCacheSize"!]u))[!ELSE!](1u)[!ENDIF!]
# define COM_CONFIGURATION_USE_DET                        [!IF "node:exists(ComGeneral/ComConfigurationUseDet)"!][!IF "ComGeneral/ComConfigurationUseDet = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COM_SAFE_BSW_CHECKS                              [!IF "node:exists(ComGeneral/ComSafeBswChecks)"!][!IF "ComGeneral/ComSafeBswChecks = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COM_ENABLE_MDT_FOR_CYCLIC_TRANSMISSION           [!IF "node:exists(ComGeneral/ComEnableMDTForCyclicTransmission)"!][!IF "ComGeneral/ComEnableMDTForCyclicTransmission = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COM_SUPPORTED_I_PDU_GROUPS                       [!IF "node:exists(ComGeneral/ComSupportedIPduGroups)"!](([!"ComGeneral/ComSupportedIPduGroups"!]u))[!ELSE!](0u)[!ENDIF!]
# define COM_META_DATA_SUPPORT                            [!IF "node:exists(ComGeneral/ComMetaDataSupport)"!][!IF "ComGeneral/ComMetaDataSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_DESCRIPTION_GATEWAY                          [!IF "node:exists(ComGeneral/ComDescriptionGateway)"!][!IF "ComGeneral/ComDescriptionGateway = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_SIGNAL_GATEWAY                               [!IF "node:exists(ComGeneral/ComSignalGateway)"!][!"ComGeneral/ComSignalGateway"!][!ELSE!]NONE[!ENDIF!]
# define COM_MULTI_PARTITION                              [!IF "node:exists(ComGeneral/ComMultiPartition)"!][!IF "ComGeneral/ComMultiPartition = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_OUT_OF_BOUNDS_WRITE_PROTECTION_STRATEGY      [!IF "node:exists(ComGeneration/ComOutOfBoundsWriteProtectionStrategy)"!][!"ComGeneration/ComOutOfBoundsWriteProtectionStrategy"!][!ELSE!]NONE[!ENDIF!]
# define COM_OUT_OF_BOUNDS_WRITE_SANITIZER                [!IF "node:exists(ComGeneration/ComOutOfBoundsWriteSanitizer)"!][!IF "ComGeneration/ComOutOfBoundsWriteSanitizer = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_OUT_OF_BOUNDS_READ_SANITIZER                 [!IF "node:exists(ComGeneration/ComOutOfBoundsReadSanitizer)"!][!IF "ComGeneration/ComOutOfBoundsReadSanitizer = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_REDUCE_CONSTANT_DATA2_DEFINE                 [!IF "node:exists(ComGeneration/ComReduceConstantData2Define)"!][!IF "ComGeneration/ComReduceConstantData2Define = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COM_BOOL_DATA_IN_ARRAY_OF_STRUCT_STRATEGY        [!IF "node:exists(ComGeneration/ComBoolDataInArrayOfStructStrategy)"!][!"ComGeneration/ComBoolDataInArrayOfStructStrategy"!][!ELSE!]BITFIELD[!ENDIF!]
# define COM_DEDUPLICATE_INDIRECTED_DATA                  [!IF "node:exists(ComGeneration/ComDeduplicateIndirectedData)"!][!IF "ComGeneration/ComDeduplicateIndirectedData = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define COM_DATA_DEDUPLICATION_STRATEGY                  [!IF "node:exists(ComGeneration/ComDataDeduplicationStrategy)"!][!"ComGeneration/ComDataDeduplicationStrategy"!][!ELSE!]WITH_CAST[!ENDIF!]
# define COM_REDUCE_BOOL_DATA_BY_NEGATION_THRESHOLD       [!IF "node:exists(ComGeneration/ComReduceBoolDataByNegationThreshold)"!](([!"ComGeneration/ComReduceBoolDataByNegationThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define COM_REDUCE_BOOL_DATA_BY_NUMERICAL_COMPARISON_THRESHOLD [!IF "node:exists(ComGeneration/ComReduceBoolDataByNumericalComparisonThreshold)"!](([!"ComGeneration/ComReduceBoolDataByNumericalComparisonThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define COM_REDUCE_BOOL_DATA_BY_NUMERICAL_RELATION_THRESHOLD [!IF "node:exists(ComGeneration/ComReduceBoolDataByNumericalRelationThreshold)"!](([!"ComGeneration/ComReduceBoolDataByNumericalRelationThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define COM_REDUCE_BOOL_DATA_BY_NUMERICAL_OPERAND_STRATEGY [!IF "node:exists(ComGeneration/ComReduceBoolDataByNumericalOperandStrategy)"!][!"ComGeneration/ComReduceBoolDataByNumericalOperandStrategy"!][!ELSE!]WITH_ANY_VALUE[!ENDIF!]
# define COM_REDUCE_NUMERICAL_DATA_BY_OFFSET_THRESHOLD    [!IF "node:exists(ComGeneration/ComReduceNumericalDataByOffsetThreshold)"!](([!"ComGeneration/ComReduceNumericalDataByOffsetThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define COM_REDUCE_NUMERICAL_DATA_BY_ARRAY_SUBTRACTION_THRESHOLD [!IF "node:exists(ComGeneration/ComReduceNumericalDataByArraySubtractionThreshold)"!](([!"ComGeneration/ComReduceNumericalDataByArraySubtractionThreshold"!]u))[!ELSE!](2u)[!ENDIF!]
# define COM_REDUCE_DATA_BY_STREAMING                     [!IF "node:exists(ComGeneration/ComReduceDataByStreaming)"!][!IF "ComGeneration/ComReduceDataByStreaming = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_SHORT_SYMBOLS                                [!IF "node:exists(ComGeneration/ComShortSymbols)"!][!IF "ComGeneration/ComShortSymbols = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_INTERFACES_FOR_DEACTIVATED_DATA              [!IF "node:exists(ComGeneration/ComInterfacesForDeactivatedData)"!][!IF "ComGeneration/ComInterfacesForDeactivatedData = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_REFERRING_KEYS_IN_COMMENTS                   [!IF "node:exists(ComGeneration/ComReferringKeysInComments)"!][!IF "ComGeneration/ComReferringKeysInComments = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_NUMBER_OF_ELEMENTS_COMMENT_THRESHOLD         [!IF "node:exists(ComGeneration/ComNumberOfElementsCommentThreshold)"!](([!"ComGeneration/ComNumberOfElementsCommentThreshold"!]u))[!ELSE!](1000u)[!ENDIF!]
# define COM_ENABLE_ADDITIONAL_RAM_DEBUG_DATA             [!IF "node:exists(ComGeneration/ComEnableAdditionalRAMDebugData)"!][!IF "ComGeneration/ComEnableAdditionalRAMDebugData = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define COM_TX_PROCESSING_ISR_LOCK_THRESHOLD             [!IF "node:exists(ComOptimization/ComTxProcessingISRLockThreshold)"!](([!"ComOptimization/ComTxProcessingISRLockThreshold"!]u))[!ELSE!](1u)[!ENDIF!]
# define COM_RX_PROCESSING_ISR_LOCK_THRESHOLD             [!IF "node:exists(ComOptimization/ComRxProcessingISRLockThreshold)"!](([!"ComOptimization/ComRxProcessingISRLockThreshold"!]u))[!ELSE!](1u)[!ENDIF!]
# define COM_GATEWAY_PROCESSING_ISR_LOCK_THRESHOLD        [!IF "node:exists(ComOptimization/ComGatewayProcessingISRLockThreshold)"!](([!"ComOptimization/ComGatewayProcessingISRLockThreshold"!]u))[!ELSE!](1u)[!ENDIF!]
# define COM_GATEWAY_DESCRIPTION_PROCESSING_ISR_LOCK_THRESHOLD [!IF "node:exists(ComOptimization/ComGatewayDescriptionProcessingISRLockThreshold)"!](([!"ComOptimization/ComGatewayDescriptionProcessingISRLockThreshold"!]u))[!ELSE!](1u)[!ENDIF!]
# define COM_I_PDU_GROUP_ISR_LOCK_THRESHOLD               [!IF "node:exists(ComOptimization/ComIPduGroupISRLockThreshold)"!](([!"ComOptimization/ComIPduGroupISRLockThreshold"!]u))[!ELSE!](1u)[!ENDIF!]
# define COM_NUM_OF_GW_MAPPING                            ([!"num:i(count(ComConfig/ComGwMapping/*))"!]u)
# define COM_NUM_OF_I_PDU                                 ([!"num:i(count(ComConfig/ComIPdu/*))"!]u)
# define COM_NUM_OF_I_PDU_GROUP                           ([!"num:i(count(ComConfig/ComIPduGroup/*))"!]u)
# define COM_NUM_OF_SIGNAL                                ([!"num:i(count(ComConfig/ComSignal/*))"!]u)
# define COM_NUM_OF_SIGNAL_GROUP                          ([!"num:i(count(ComConfig/ComSignalGroup/*))"!]u)
# define COM_NUM_OF_MAIN_FUNCTION_RX                      ([!"num:i(count(ComConfig/ComMainFunctionRx/*))"!]u)
# define COM_NUM_OF_MAIN_FUNCTION_TX                      ([!"num:i(count(ComConfig/ComMainFunctionTx/*))"!]u)
# define COM_NUM_OF_MAIN_FUNCTION_ROUTE_SIGNALS           ([!"num:i(count(ComConfig/ComMainFunctionRouteSignals/*))"!]u)
# define COM_NUM_OF_CROSS_PARTITION_ROUTING_QUEUE         ([!"num:i(count(ComConfig/ComCrossPartitionRoutingQueue/*))"!]u)

/* Symbolic Name Values */
[!IF "node:exists(ComConfig/ComIPdu)"!][!//
[!LOOP "ComConfig/ComIPdu/*"!][!//
[!IF "node:exists(ComIPduHandleId)"!][!//
# define ComConf_ComIPdu_[!"@name"!] ([!"ComIPduHandleId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(ComConfig/ComIPduGroup)"!][!//
[!LOOP "ComConfig/ComIPduGroup/*"!][!//
[!IF "node:exists(ComIPduGroupHandleId)"!][!//
# define ComConf_ComIPduGroup_[!"@name"!] ([!"ComIPduGroupHandleId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(ComConfig/ComSignal)"!][!//
[!LOOP "ComConfig/ComSignal/*"!][!//
[!IF "node:exists(ComHandleId)"!][!//
# define ComConf_ComSignal_[!"@name"!] ([!"ComHandleId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(ComConfig/ComSignalGroup)"!][!//
[!LOOP "ComConfig/ComSignalGroup/*"!][!//
[!IF "node:exists(ComHandleId)"!][!//
# define ComConf_ComSignalGroup_[!"@name"!] ([!"ComHandleId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(ComConfig/ComMainFunctionRx)"!][!//
[!LOOP "ComConfig/ComMainFunctionRx/*"!][!//
[!IF "node:exists(ComMainFunctionRxHandleId)"!][!//
# define ComConf_ComMainFunctionRx_[!"@name"!] ([!"ComMainFunctionRxHandleId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(ComConfig/ComMainFunctionTx)"!][!//
[!LOOP "ComConfig/ComMainFunctionTx/*"!][!//
[!IF "node:exists(ComMainFunctionTxHandleId)"!][!//
# define ComConf_ComMainFunctionTx_[!"@name"!] ([!"ComMainFunctionTxHandleId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(ComConfig/ComMainFunctionRouteSignals)"!][!//
[!LOOP "ComConfig/ComMainFunctionRouteSignals/*"!][!//
[!IF "node:exists(ComMainFunctionRouteSignalsHandleId)"!][!//
# define ComConf_ComMainFunctionRouteSignals_[!"@name"!] ([!"ComMainFunctionRouteSignalsHandleId"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

#endif /* COM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: Com_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
