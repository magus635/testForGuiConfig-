/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: CanIf_Cfg.h
 *            Module: CanIf
 *         Generator: AUTOSAR BSW Configurator (EB Template - aligned with If_AsrIfCan.jar)
 *********************************************************************************************************************/

#if !defined(CANIF_CFG_H)
#define CANIF_CFG_H

/**********************************************************************************************************************
  \file  Includes
**********************************************************************************************************************/
#include "Std_Types.h"
#include "CanIf_Types.h"

/**********************************************************************************************************************
  \def  Version defines
**********************************************************************************************************************/
#define CANIF_CFG_MAJOR_VERSION                    (12u)
#define CANIF_CFG_MINOR_VERSION                    (0u)
#define IF_ASRIFCAN_GENTOOL_CFG5_MAJOR_VERSION     (0x0Cu)
#define IF_ASRIFCAN_GENTOOL_CFG5_MINOR_VERSION     (0x00u)
#define IF_ASRIFCAN_GENTOOL_CFG5_PATCH_VERSION     (0x00u)

/**********************************************************************************************************************
  \def  Switches
**********************************************************************************************************************/
/* Signals if Tx-buffer is enabled at all in CanIf. The value is determined from parameter "CanIfPublicTxBuffering". */
#define CANIF_TRANSMIT_BUFFER                      STD_ON
#define CANIF_TRANSMIT_BUFFER_PRIO_BY_CANID        STD_ON
#define CANIF_TRANSMIT_BUFFER_FIFO                 STD_OFF
#define CANIF_STATIC_FD_TXQUEUE                    STD_OFF
#define CANIF_WAKEUP_SUPPORT                       STD_OFF
#define CANIF_WAKEUP_VALIDATION                    STD_OFF
#define CANIF_WAKEUP_VALID_ALL_RX_MSGS             STD_OFF
#define CANIF_WAKEUP_VALID_ONLY_NM_RX_MSGS         STD_OFF
#define CANIF_CANDRV_WAKEUP_HANDLING               STD_OFF
#define CANIF_DEV_ERROR_DETECT                     STD_ON
#define CANIF_DEV_ERROR_REPORT                     STD_ON
#define CANIF_TRANSMIT_CANCELLATION                STD_OFF
#define CANIF_CANCEL_SUPPORT_API                   STD_OFF
#define CANIF_VERSION_INFO_API                     STD_OFF
#define CANIF_DLC_CHECK                            STD_ON
#define CANIF_SUPPORT_NMOSEK_INDICATION            STD_OFF
#define CANIF_TRCV_HANDLING                        STD_ON
#define CANIF_TRCV_MAPPING                         STD_OFF
#define CANIF_PN_TRCV_HANDLING                     STD_OFF
#define CANIF_EXTENDEDID_SUPPORT                   STD_ON
#define CANIF_SETDYNAMICTXID_API                   STD_OFF
#define CANIF_SETDYNAMICRXID_API                   STD_OFF
#define CANIF_PN_WU_TX_PDU_FILTER                  STD_OFF
#define CANIF_PUBLIC_TX_CONFIRM_POLLING_SUPPORT    STD_OFF
#define CANIF_CHANGE_BAUDRATE_SUPPORT              STD_OFF
#define CANIF_SET_BAUDRATE_API                     STD_OFF
#define CANIF_META_DATA_RX_SUPPORT                 STD_OFF
#define CANIF_META_DATA_TX_SUPPORT                 STD_OFF
#define CANIF_J1939_DYN_ADDR_SUPPORT               DISABLED
#define CANIF_MULTIPLE_CANDRV_SUPPORT              STD_OFF
#define CANIF_RX_SEARCH_CONSIDER_MSG_TYPE          STD_OFF
#define CANIF_ECUC_SAFE_BSW_CHECKS                 STD_OFF
#define CANIF_EXTENDED_RAM_CHECK_SUPPORT           STD_OFF
#define CANIF_DATA_CHECKSUM_RX_SUPPORT             STD_OFF
#define CANIF_DATA_CHECKSUM_TX_SUPPORT             STD_OFF
#define CANIF_SET_PDU_RECEPTION_MODE_SUPPORT       STD_OFF
#define CANIF_BUS_MIRRORING_SUPPORT                STD_OFF
#define CANIF_ENABLE_SECURITY_EVENT_REPORTING      STD_OFF
#define CANIF_SUPPORT_MULTIPARTITION               STD_OFF
#define CANIF_SUPPORT_CAN_XL                       STD_OFF

#define CANIF_SEARCH_ALGORITHM                     LINEAR
#define CANIF_PUBLIC_HANDLE_TYPE_ENUM              UINT8
#define CANIF_PUBLIC_NUMBER_OF_CAN_HW_UNITS        ((1u))

/**********************************************************************************************************************
  \def  Symbolic handles (CAN Controllers / Transceivers / Tx & Rx PDUs)
**********************************************************************************************************************/
#define CanIfConf_CanIfCtrlCfg_CT_MotorDomain_f3e5a0ca (0u)
#define CanIfConf_CanIfTrcvCfg_CanIfTrcvCfg (0u)
#define CanIfConf_CanIfTxPduCfg_MCU_Sts_0x224_oMotorDomain_a30f148b_Tx (6u)
#define CanIfConf_CanIfTxPduCfg_MCU_Temp_0x227_oMotorDomain_42a7c85e_Tx (3u)
#define CanIfConf_CanIfTxPduCfg_MCU_Fault_0x698_oMotorDomain_a4ade6be_Tx (1u)
#define CanIfConf_CanIfTxPduCfg_MCU_Output_0x225_oMotorDomain_30e745c0_Tx (5u)
#define CanIfConf_CanIfTxPduCfg_MCU_Test_0x697_oMotorDomain_bbea7a3e_Tx (2u)
#define CanIfConf_CanIfTxPduCfg_MCU_Power_0x226_oMotorDomain_1f21f5a2_Tx (4u)
#define CanIfConf_CanIfTxPduCfg_MCU_DiagResp_0x7DF_Tp_oMotorDomain_0f32ae27_Tx (0u)
#define CanIfConf_CanIfRxPduCfg_VCU_Sts_0x123_oMotorDomain_1bbe900d_Rx (4u)
#define CanIfConf_CanIfRxPduCfg_VCU_WhlTq_0x107_oMotorDomain_addd49c3_Rx (5u)
#define CanIfConf_CanIfRxPduCfg_VCU_Control2_0x131_oMotorDomain_5925537a_Rx (3u)
#define CanIfConf_CanIfRxPduCfg_VCU_Control_0x185_oMotorDomain_15d20f98_Rx (2u)
#define CanIfConf_CanIfRxPduCfg_Tester_DiagPhysReqToMcu_0x7E4_Tp_oMotorDomain_10577a35_Rx (1u)
#define CanIfConf_CanIfRxPduCfg_Tester_DiagFuncReq_0x7EC_Tp_oMotorDomain_6ec16750_Rx (0u)

#define CanIf_TxPduHnd_INVALID                     ((PduIdType)0xFFFFu)
#define CanIf_RxPduHnd_INVALID                     ((PduIdType)0xFFFFu)

#endif /* CANIF_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: CanIf_Cfg.h
 *********************************************************************************************************************/
