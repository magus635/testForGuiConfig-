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

# define COM_RETRY_FAILED_TRANSMIT_REQUESTS               STD_OFF
# define COM_ENABLE_SIGNAL_GROUP_ARRAY_API                STD_OFF
# define COM_VERSION_INFO_API                             STD_OFF
# define COM_STRICT_REPETITION_PERIOD                     STD_OFF
# define COM_MIXEDMODEPERIODICSUPPRESSION                 STD_OFF
# define COM_FLT_EPSILON                                  1
# define COM_DBL_EPSILON                                  1
# define COM_CONFIGURATION_ID                             ((0u))
# define COM_DATA_MEM_SIZE                                (0u)
# define COM_MAX_I_PDU_CNT                                (0u)
# define COM_RX_DEFERRED_EVENT_CACHE_SIZE                 (0u)
# define COM_RX_DEFERRED_NOTIFICATION_CACHE_SIZE          ((0u))
# define COM_RX_IMMEDIATE_NOTIFICATION_CACHE_SIZE         ((0u))
# define COM_CONFIGURATION_USE_DET                        STD_ON
# define COM_SAFE_BSW_CHECKS                              STD_ON
# define COM_ENABLE_MDT_FOR_CYCLIC_TRANSMISSION           STD_ON
# define COM_SUPPORTED_I_PDU_GROUPS                       ((0u))
# define COM_META_DATA_SUPPORT                            STD_OFF
# define COM_DESCRIPTION_GATEWAY                          STD_OFF
# define COM_SIGNAL_GATEWAY                               NONE
# define COM_MULTI_PARTITION                              STD_OFF
# define COM_OUT_OF_BOUNDS_WRITE_PROTECTION_STRATEGY      NONE
# define COM_OUT_OF_BOUNDS_WRITE_SANITIZER                STD_OFF
# define COM_OUT_OF_BOUNDS_READ_SANITIZER                 STD_OFF
# define COM_REDUCE_CONSTANT_DATA2_DEFINE                 STD_ON
# define COM_BOOL_DATA_IN_ARRAY_OF_STRUCT_STRATEGY        BITFIELD
# define COM_DEDUPLICATE_INDIRECTED_DATA                  STD_ON
# define COM_DATA_DEDUPLICATION_STRATEGY                  WITH_CAST
# define COM_REDUCE_BOOL_DATA_BY_NEGATION_THRESHOLD       ((2u))
# define COM_REDUCE_BOOL_DATA_BY_NUMERICAL_COMPARISON_THRESHOLD ((2u))
# define COM_REDUCE_BOOL_DATA_BY_NUMERICAL_RELATION_THRESHOLD ((2u))
# define COM_REDUCE_BOOL_DATA_BY_NUMERICAL_OPERAND_STRATEGY WITH_ANY_VALUE
# define COM_REDUCE_NUMERICAL_DATA_BY_OFFSET_THRESHOLD    ((2u))
# define COM_REDUCE_NUMERICAL_DATA_BY_ARRAY_SUBTRACTION_THRESHOLD ((2u))
# define COM_REDUCE_DATA_BY_STREAMING                     STD_OFF
# define COM_SHORT_SYMBOLS                                STD_OFF
# define COM_INTERFACES_FOR_DEACTIVATED_DATA              STD_OFF
# define COM_REFERRING_KEYS_IN_COMMENTS                   STD_OFF
# define COM_NUMBER_OF_ELEMENTS_COMMENT_THRESHOLD         ((1000u))
# define COM_ENABLE_ADDITIONAL_RAM_DEBUG_DATA             STD_OFF
# define COM_TX_PROCESSING_ISR_LOCK_THRESHOLD             ((1u))
# define COM_RX_PROCESSING_ISR_LOCK_THRESHOLD             ((1u))
# define COM_GATEWAY_PROCESSING_ISR_LOCK_THRESHOLD        ((1u))
# define COM_GATEWAY_DESCRIPTION_PROCESSING_ISR_LOCK_THRESHOLD ((1u))
# define COM_I_PDU_GROUP_ISR_LOCK_THRESHOLD               ((1u))
# define COM_NUM_OF_GW_MAPPING                            (0u)
# define COM_NUM_OF_I_PDU                                 (10u)
# define COM_NUM_OF_I_PDU_GROUP                           (2u)
# define COM_NUM_OF_SIGNAL                                (51u)
# define COM_NUM_OF_SIGNAL_GROUP                          (0u)
# define COM_NUM_OF_MAIN_FUNCTION_RX                      (1u)
# define COM_NUM_OF_MAIN_FUNCTION_TX                      (1u)
# define COM_NUM_OF_MAIN_FUNCTION_ROUTE_SIGNALS           (0u)
# define COM_NUM_OF_CROSS_PARTITION_ROUTING_QUEUE         (0u)

/* Symbolic Name Values */
# define ComConf_ComIPdu_MCU_Temp_0x227_oMotorDomain_6bf380d4_Tx (4u)
# define ComConf_ComIPdu_MCU_Output_0x225_oMotorDomain_a44623e4_Tx (1u)
# define ComConf_ComIPdu_MCU_Sts_0x224_oMotorDomain_7fc4bc72_Tx (3u)
# define ComConf_ComIPdu_MCU_Fault_0x698_oMotorDomain_cd89a728_Tx (0u)
# define ComConf_ComIPdu_MCU_Test_0x697_oMotorDomain_b7f09fa8_Tx (5u)
# define ComConf_ComIPdu_VCU_WhlTq_0x107_oMotorDomain_b4f497ef_Rx (3u)
# define ComConf_ComIPdu_VCU_Control_0x185_oMotorDomain_94877bfd_Rx (1u)
# define ComConf_ComIPdu_VCU_Control2_0x131_oMotorDomain_cf473da7_Rx (0u)
# define ComConf_ComIPdu_VCU_Sts_0x123_oMotorDomain_3eed397c_Rx (2u)
# define ComConf_ComIPdu_MCU_Power_0x226_oMotorDomain_3ea9da5d_Tx (2u)
# define ComConf_ComIPduGroup_MCU_oMotorDomain_Tx_53eea0d5 (1u)
# define ComConf_ComIPduGroup_MCU_oMotorDomain_Rx_05b40753 (0u)
# define ComConf_ComSignal_MCU_RotorTemp_MEAS_oMCU_Temp_0x227_oMotorDomain_8e608be5_Tx (26u)
# define ComConf_ComSignal_MCU_FailCode2_oMCU_Fault_0x698_oMotorDomain_d46455ed_Tx (11u)
# define ComConf_ComSignal_MCU_OffSetStatus_oMCU_Test_0x697_oMotorDomain_9c1c922b_Tx (22u)
# define ComConf_ComSignal_MCU_Spd_MEAS_oMCU_Output_0x225_oMotorDomain_b347d1be_Tx (27u)
# define ComConf_ComSignal_MCU_MaxTrq_EST_oMCU_Sts_0x224_oMotorDomain_ea818f2a_Tx (19u)
# define ComConf_ComSignal_MCU_StatorTemp_MEAS_oMCU_Temp_0x227_oMotorDomain_72fe580d_Tx (28u)
# define ComConf_ComSignal_Rolling_Counter_0x227_oMCU_Temp_0x227_oMotorDomain_a401edc4_Tx (36u)
# define ComConf_ComSignal_Rolling_Counter_0x224_oMCU_Sts_0x224_oMotorDomain_92345e28_Tx (33u)
# define ComConf_ComSignal_MCU_Trq_MEAS_oMCU_Output_0x225_oMotorDomain_cd760538_Tx (31u)
# define ComConf_ComSignal_MCU_FailCode7_oMCU_Fault_0x698_oMotorDomain_e11c1e78_Tx (16u)
# define ComConf_ComSignal_MCU_FailCode3_oMCU_Fault_0x698_oMotorDomain_da83bd3c_Tx (12u)
# define ComConf_ComSignal_MCU_FailCode5_oMCU_Fault_0x698_oMotorDomain_fcd3cfda_Tx (14u)
# define ComConf_ComSignal_MCU_PwrLimitIndicator_oMCU_Sts_0x224_oMotorDomain_88cbc08d_Tx (25u)
# define ComConf_ComSignal_Checksum_0x224_oMCU_Sts_0x224_oMotorDomain_d56521a3_Tx (0u)
# define ComConf_ComSignal_MCU_FailCode8_oMCU_Fault_0x698_oMotorDomain_be94c2c7_Tx (17u)
# define ComConf_ComSignal_MCU_OffSetAngle_oMCU_Test_0x697_oMotorDomain_d984a04b_Tx (21u)
# define ComConf_ComSignal_MCU_Work_STS_oMCU_Sts_0x224_oMotorDomain_5e0ab687_Tx (32u)
# define ComConf_ComSignal_MCU_FailCode6_oMCU_Fault_0x698_oMotorDomain_effbf6a9_Tx (15u)
# define ComConf_ComSignal_MCU_FailCode1_oMCU_Fault_0x698_oMotorDomain_c74c6c9e_Tx (10u)
# define ComConf_ComSignal_MCU_FailCode4_oMCU_Fault_0x698_oMotorDomain_f234270b_Tx (13u)
# define ComConf_ComSignal_Checksum_0x225_oMCU_Output_0x225_oMotorDomain_bce91eca_Tx (1u)
# define ComConf_ComSignal_MCU_MinTrq_EST_oMCU_Sts_0x224_oMotorDomain_1ea6b7f4_Tx (20u)
# define ComConf_ComSignal_MCU_InvTemp_MEAS_oMCU_Temp_0x227_oMotorDomain_f113f682_Tx (18u)
# define ComConf_ComSignal_MCU_AcCurrent_MEAS_oMCU_Output_0x225_oMotorDomain_3ddccbc5_Tx (4u)
# define ComConf_ComSignal_Rolling_Counter_0x225_oMCU_Output_0x225_oMotorDomain_e542eeb7_Tx (34u)
# define ComConf_ComSignal_MCU_CtrMode_STS_oMCU_Output_0x225_oMotorDomain_c0ce26fc_Tx (5u)
# define ComConf_ComSignal_Checksum_0x227_oMCU_Temp_0x227_oMotorDomain_de2ce613_Tx (3u)
# define ComConf_ComSignal_MCU_TempCurrCoolant_oMCU_Temp_0x227_oMotorDomain_395b5d67_Tx (30u)
# define ComConf_ComSignal_MCU_DriveSystem_Err_oMCU_Power_0x226_oMotorDomain_3d3d00df_Tx (7u)
# define ComConf_ComSignal_VCU_MaxIndicatedTorqWhl_oVCU_WhlTq_0x107_oMotorDomain_8d7d2a43_Rx (9u)
# define ComConf_ComSignal_Rolling_Counter_0x123_oVCU_Sts_0x123_oMotorDomain_3253ebe8_Rx (5u)
# define ComConf_ComSignal_MCU_DcVoltage_MEAS_oMCU_Power_0x226_oMotorDomain_dc48c21d_Tx (6u)
# define ComConf_ComSignal_Rolling_Counter_0x185_oVCU_Control_0x185_oMotorDomain_5b106cfa_Rx (7u)
# define ComConf_ComSignal_Checksum_0x185_oVCU_Control_0x185_oMotorDomain_75fdca8b_Rx (3u)
# define ComConf_ComSignal_VCU_MinIndicatedTorqWhl_oVCU_WhlTq_0x107_oMotorDomain_36c1dee8_Rx (10u)
# define ComConf_ComSignal_VCU_GearSelectorReq_oVCU_Sts_0x123_oMotorDomain_582bd49e_Rx (8u)
# define ComConf_ComSignal_Checksum_0x107_oVCU_WhlTq_0x107_oMotorDomain_d293a39a_Rx (0u)
# define ComConf_ComSignal_VCU_Motor_Trq_REQ_oVCU_Control2_0x131_oMotorDomain_a1912e6e_Rx (13u)
# define ComConf_ComSignal_VCU_Motor_Spd_REQ_oVCU_Control2_0x131_oMotorDomain_a53439af_Rx (12u)
# define ComConf_ComSignal_Rolling_Counter_0x107_oVCU_WhlTq_0x107_oMotorDomain_ca5ec9e6_Rx (4u)
# define ComConf_ComSignal_MCU_OverTem_oMCU_Power_0x226_oMotorDomain_ffefffcd_Tx (23u)
# define ComConf_ComSignal_MCU_Sys_STS_oMCU_Power_0x226_oMotorDomain_6ceebcc0_Tx (29u)
# define ComConf_ComSignal_Rolling_Counter_0x131_oVCU_Control2_0x131_oMotorDomain_8273e4d7_Rx (6u)
# define ComConf_ComSignal_Checksum_0x226_oMCU_Power_0x226_oMotorDomain_35fbbaf9_Tx (2u)
# define ComConf_ComSignal_Rolling_Counter_0x226_oMCU_Power_0x226_oMotorDomain_2d36d085_Tx (35u)
# define ComConf_ComSignal_MCU_ErrNum_EST_oMCU_Power_0x226_oMotorDomain_2bda806a_Tx (9u)
# define ComConf_ComSignal_Checksum_0x123_oVCU_Sts_0x123_oMotorDomain_75029463_Rx (1u)
# define ComConf_ComSignal_MCU_Overspeed_oMCU_Power_0x226_oMotorDomain_3db81f7e_Tx (24u)
# define ComConf_ComSignal_Checksum_0x131_oVCU_Control2_0x131_oMotorDomain_a55f48db_Rx (2u)
# define ComConf_ComSignal_MCU_ErrGrade_STS_oMCU_Power_0x226_oMotorDomain_051bd97a_Tx (8u)
# define ComConf_ComSignal_VCU_Motor_CtrMode_REQ_oVCU_Control_0x185_oMotorDomain_f246e0d3_Rx (11u)
# define ComConf_ComMainFunctionRx_ComMainFunctionRx (0u)
# define ComConf_ComMainFunctionTx_ComMainFunctionTx (0u)

#endif /* COM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: Com_Cfg.h
 *********************************************************************************************************************/
