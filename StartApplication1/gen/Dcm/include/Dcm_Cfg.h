/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: Dcm_Cfg.h
 *            Module: Dcm
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#if !defined (DCM_CFG_H)
# define DCM_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define DCM_CFG_MAJOR_VERSION                    (22u)
# define DCM_CFG_MINOR_VERSION                    (4u)

# define DCM_DSL_DIAG_RESP_MAX_NUM_RESP_PEND              ((0u))
# define DCM_DSL_DIAG_RESP_ON_SECOND_DECLINED_REQUEST     STD_OFF
# define DCM_DSL_DIAG_RESP_PERIODIC_MSG_PADDING_PATTERN   (0u)
# define DCM_DSP_MAX_DID_TO_READ                          (1u)
# define DCM_DSP_POWER_DOWN_TIME                          (255u)
# define DCM_DSP_DD_DID_CHECK_PER_SOURCE_DID              STD_OFF
# define DCM_DSP_DD_DID_CHECK_CONDITION_READ_PER_SOURCE_DID STD_OFF
# define DCM_DSP_MAX_PERIODIC_DID_TO_READ                 (1u)
# define DCM_DSP_DD_DID_CLEAR_ON_STATE_CHANGE             STD_OFF
# define DCM_DSP_DID_LOOK_UP_FILTER_ENABLED               STD_OFF
# define DCM_DSP_RID_LOOK_UP_FILTER_ENABLED               STD_OFF
# define DCM_DSP_READ_DID_REPORTS_NODI_BYTE               STD_OFF
# define DCM_DSP_READ_PAGED_DATA_PAGE_SIZE                (7u)
# define DCM_DSP_GAP_PADDING_PATTERN                      (0u)
# define DCM_DSP_AUTHENTICATION_ROLE_SIZE                 (1u)
# define DCM_DSP_AUTHENTICATION_WHITE_LIST_DID_MAX_SIZE   (0u)
# define DCM_DSP_AUTHENTICATION_WHITE_LIST_MEMORY_SELECTION_MAX_SIZE (0u)
# define DCM_DSP_AUTHENTICATION_WHITE_LIST_RID_MAX_SIZE   (0u)
# define DCM_DSP_AUTHENTICATION_WHITE_LIST_SERVICES_MAX_SIZE (0u)
# define DCM_DSP_AUTHENTICATION_CHALLENGE_CLIENT_MAX_SIZE (0u)
# define DCM_DSP_AUTHENTICATION_CERTIFICATE_CLIENT_MAX_SIZE (0u)
# define DCM_DSP_AUTHENTICATION_PROOF_OF_OWNERSHIP_CLIENT_MAX_SIZE (0u)
# define DCM_DSP_AUTHENTICATION_CERTIFICATE_ECU_MAX_SIZE  (0u)
# define DCM_DSP_AUTHENTICATION_PROOF_OF_OWNERSHIP_ECU_MAX_SIZE (0u)
# define DCM_DSP_AUTHENTICATION_GENERAL_NRC               (0u)
# define DCM_DSP_AUTHENTICATION_DEFAULT_SESSION_TIME_OUT  (0.0)
# define DCM_DSP_AUTHENTICATION_SET_DEAUTHENTICATED_ROLE_API STD_OFF
# define DCM_DSP_AUTHENTICATION_CERTIFICATE_DATA_MAX_SIZE (1u)
# define DCM_DSP_AUTHENTICATION_USER_SPECIFIC_ROLES       STD_OFF
# define DCM_DSP_AUTHENTICATION_BYPASS_ENABLED            STD_OFF
# define DCM_DSP_CLEAR_DTC_MEMORY_SELECTION_ENABLED       STD_OFF
# define DCM_DSP_CLEAR_DTC_MEMORY_USER_MEMORY_ID          (0u)
# define DCM_DSP_SUBNET_NUMBER                            (0u)
# define DCM_SUPPORT_DTC_SETTING_CONTROL_OPTION_RECORD    STD_OFF
# define DCM_DSP_FAULT_MEMORY_USER_MEMORY_ID              (0u)
# define DCM_DSP_USE_MEMORY_ID                            STD_OFF
# define DCM_DSP_MEMORY_MAX_GAP_SIZE_BETWEEN_TWO_BLOCKS   (0u)
# define DCM_DSP_MEMORY_SUPPORTED_ADDRESS_AND_LENGTH_FORMAT_IDENTIFIER (36u)
# define DCM_DSP_MEMORY_TRANSFER_USE_PORT                 STD_OFF
# define DCM_DSP_ADDRESS_AND_LENGTH_FORMAT_IDENTIFIER     (36u)
# define DCM_DSP_MAX_PERIODIC_DID_SCHEDULER               (5u)
# define DCM_DSP_PERIODIC_DID_STOP_ON_STATE_CHANGE        STD_OFF
# define DCM_DSP_PERIODIC_TRANSMISSION_SLOW_RATE          (1.0)
# define DCM_DSP_PERIODIC_TRANSMISSION_MEDIUM_RATE        (0.1)
# define DCM_DSP_PERIODIC_TRANSMISSION_FAST_RATE          (0.05)
# define DCM_DSP_PERIODIC_TRANSMISSION_DELAY_SLOW_RATE    (1.0)
# define DCM_DSP_PERIODIC_TRANSMISSION_DELAY_MEDIUM_RATE  (0.1)
# define DCM_DSP_PERIODIC_TRANSMISSION_DELAY_FAST_RATE    (0.05)
# define DCM_DSP_ROE_BUF_SIZE                             (0u)
# define DCM_DSP_ROE_INIT_ON_DSC                          STD_OFF
# define DCM_DSP_ROE_INTER_MESSAGE_TIME                   (0.0)
# define DCM_DSP_ROE_MAX_EVENT_LENGTH                     (0u)
# define DCM_DSP_ROE_MAX_NUMBER_OF_RETRY                  (0u)
# define DCM_DSP_ROE_MAX_QUEUE_LENGTH                     (0u)
# define DCM_DSP_ROE_QUEUE_ENABLED                        STD_OFF
# define DCM_DSP_ROE_STRT_MAX_LENGTH                      (3u)
# define DCM_DSP_ROE_SCHEDULER_RATE                       (0.01)
# define DCM_DSP_ROE_MAX_SUPPORTED_DID_LENGTH             (1u)
# define DCM_DSP_ROE_MAX_NUM_CHANGE_OF_DID_EVENTS         (1u)
# define DCM_DSP_ROE_MAX_NUM_COMPARISON_OF_VALUE_EVENTS   (1u)
# define DCM_DSP_ROE_MAX_NUM_STORED_DTC_STATUS_CHANGED_EVENTS (1u)
# define DCM_DSP_ROE_STORAGE_STATE_STORE_EVENT_ENABLED    STD_OFF
# define DCM_DSP_SECURITY_SINGLE_INSTANCE_ATTEMPT_MONITOR STD_OFF
# define DCM_DSP_SECURITY_SINGLE_INSTANCE_DELAY_TIMER     STD_OFF
# define DCM_DSP_SECURITY_RESET_ATTEMPT_COUNTER_ON_TIMEOUT STD_OFF
# define DCM_DSP_SECURITY_BYPASS_ENABLED                  STD_OFF
# define DCM_DSP_SECURITY_RETAIN_ON_SESSION_SELF_TRANSITION STD_OFF
# define DCM_DSP_SESSION_TIMER_S3_SERVER_API_OVERRIDE     STD_OFF
# define DCM_DSP_SESSION_TIMER_S3_SERVER                  (5.0)
# define DCM_DSP_READ_DTC_INFORMATION_SUPPORTED_OBD_UDS_DTC_SEPARATION STD_OFF
# define DCM_DEV_ERROR_DETECT                             STD_ON
# define DCM_REQUEST_MANUFACTURER_NOTIFICATION_ENABLED    STD_OFF
# define DCM_REQUEST_SUPPLIER_NOTIFICATION_ENABLED        STD_OFF
# define DCM_RESPOND_ALL_REQUEST                          STD_ON
# define DCM_TASK_TIME                                    ((0.01))
# define DCM_VERSION_INFO_API                             STD_OFF
# define DCM_DEFENSIVE_BEHAVIOR_ENABLED                   STD_OFF
# define DCM_MAX_NUMBER_ITERATIONS_PER_TASK               (0u)
# define DCM_FINAL_RESPONSE_TO_FBL_ENABLED                STD_ON
# define DCM_RESET_TO_FBL_AFTER_SESSION_FINAL_RESPONSE_ENABLED STD_OFF
# define DCM_CALIBRATION_OF_OBD_IDS_ENABLED               STD_OFF
# define DCM_CALIBRATION_OF_OBD_IDS_MEMORY_TYPE           DCM_OBD_CALIB_MEM_NON_VOLATILE
# define DCM_DSP_DATA_DEFAULT_ENDIANNESS                  LITTLE_ENDIAN
# define DCM_DEM_API_VERSION                              DCM_DEM_API_4_03_00
# define DCM_SECURITY_LEVEL_CHANGE_NOTIFICATION_ENABLED   STD_OFF
# define DCM_SPLIT_TASKS_ENABLED                          STD_OFF
# define DCM_MAIN_FUNCTION_WORKER_TASK_TIME               ((0.01))
# define DCM_STATE_RECOVERY_AFTER_RESET_ENABLED           STD_OFF
# define DCM_KEEP_ALIVE_TIME                              (5.0)
# define DCM_SAFE_BSW_CHECKS                              STD_ON
# define DCM_VIRTUAL_REQUEST_ENABLED                      STD_OFF
# define DCM_SUPPORTED_ID_CALCULATION_SUPPRESSION_ENABLED STD_OFF
# define DCM_DTR_DATA_PROVISION_VIA_DEM_ENABLED           STD_ON
# define DCM_FOREIGN_DIAGNOSTIC_REQUEST_DETECTION_ENABLED STD_OFF
# define DCM_SUPPRESS_RESPONSE_ON_CAN_TP_FUNC_MIXED_ADDR_REQUESTS STD_OFF
# define DCM_SENDER_RECEIVER_PR_PORTS_ENABLED             STD_OFF
# define DCM_MAX_NUMBER_OF_THREADS                        (1u)
# define DCM_KEEP_ALIVE_TIME_START_ON_FUNC3_E80           STD_OFF
# define DCM_AUTOSAR_VERSION                              AUTOSAR_4_02_02
# define DCM_PARALLEL_PROTOCOL_PROCESSING_ENABLED         STD_OFF
# define DCM_SECURE_CODING_DATA_BUFFER_SIZE               (3u)
# define DCM_PAGED_BUFFER_ENABLED                         STD_ON
# define DCM_PAGED_BUFFER_TIMEOUT                         (0.0)
# define DCM_SENDING_NRC7E7F_ON_FUNC_REQUEST_ENABLED      STD_OFF
# define DCM_ACCEPTING_OTHER_CLIENTS_DURING_NON_DEFAULT_SESSION_ENABLED STD_OFF
# define DCM_OMIT_COM_CONTROL_CURRENT_CHANNEL_PARAM_ENABLED STD_OFF
# define DCM_HIGH_PERFORMANCE_PERIODIC_TX_ENABLED         STD_OFF
# define DCM_SPECIFIC_CAUSE_CODE_ENABLED                  STD_OFF
# define DCM_NUM_OF_DSD_SERVICE_TABLE                     (1u)
# define DCM_NUM_OF_DSL_BUFFER                            (1u)
# define DCM_NUM_OF_DSL_CALLBACK_DCM_REQUEST_SERVICE      (0u)
# define DCM_NUM_OF_DSL_PROTOCOL_ROW                      (1u)
# define DCM_NUM_OF_DSL_SERVICE_REQUEST_MANUFACTURER_NOTIFICATION (0u)
# define DCM_NUM_OF_DSL_SERVICE_REQUEST_SUPPLIER_NOTIFICATION (0u)
# define DCM_NUM_OF_DSP_AUTHENTICATION_CONNECTION         (0u)
# define DCM_NUM_OF_DSP_AUTHENTICATION_ROW                (0u)
# define DCM_NUM_OF_DSP_AUTHENTICATION_TRANSMIT_CERTIFICATE (0u)
# define DCM_NUM_OF_DSP_COM_CONTROL_ALL_CHANNEL           (0u)
# define DCM_NUM_OF_DSP_DATA                              (0u)
# define DCM_NUM_OF_DSP_DATA_INFO                         (0u)
# define DCM_NUM_OF_DSP_DID                               (0u)
# define DCM_NUM_OF_DSP_DID_INFO                          (0u)
# define DCM_NUM_OF_DSP_DID_RANGE                         (0u)
# define DCM_NUM_OF_DSP_ECU_RESET_ROW                     (0u)
# define DCM_NUM_OF_DSP_FAULT_MEMORY_FF_RECORD            (0u)
# define DCM_NUM_OF_DSP_FAULT_MEMORY_EXT_DATA_RECORD      (0u)
# define DCM_NUM_OF_DSP_MEMORY_ID_INFO                    (0u)
# define DCM_NUM_OF_DSP_MEMORY_TRANSFER_ID_INFO           (0u)
# define DCM_NUM_OF_DSP_PID                               (0u)
# define DCM_NUM_OF_DSP_REQUEST_CONTROL                   (0u)
# define DCM_NUM_OF_DSP_ROE_EVENT                         (0u)
# define DCM_NUM_OF_DSP_ROE_EVENT_WINDOW_TIME             (0u)
# define DCM_NUM_OF_DSP_ROUTINE                           (0u)
# define DCM_NUM_OF_DSP_ROUTINE_INFO                      (0u)
# define DCM_NUM_OF_DSP_SECURITY_ROW                      (0u)
# define DCM_NUM_OF_DSP_SECURITY_CALLBACK                 (0u)
# define DCM_NUM_OF_DSP_SESSION_ROW                       (2u)
# define DCM_NUM_OF_DSP_SESSION_CALLBACK                  (0u)
# define DCM_NUM_OF_DSP_TEST_RESULT_OBDMID_TID            (0u)
# define DCM_NUM_OF_DSP_TEST_RESULT_TID                   (0u)
# define DCM_NUM_OF_DSP_VEHICLE_SYSTEM_GROUP_ROW          (0u)
# define DCM_NUM_OF_DSP_VEH_INFO                          (0u)
# define DCM_NUM_OF_MODE_CONDITION                        (0u)
# define DCM_NUM_OF_MODE_RULE                             (0u)

/* Symbolic Name Values */

#endif /* DCM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: Dcm_Cfg.h
 *********************************************************************************************************************/
