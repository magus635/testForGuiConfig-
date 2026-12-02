[!SELECT "as:modconf('CanIf')[1]"!][!//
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
#define CANIF_TRANSMIT_BUFFER                      [!IF "node:exists(CanIfPublicCfg/CanIfPublicTxBuffering) and (CanIfPublicCfg/CanIfPublicTxBuffering = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_TRANSMIT_BUFFER_PRIO_BY_CANID        [!IF "node:exists(CanIfPrivateCfg/CanIfTxBufferPrioByCanIdSupport) and (CanIfPrivateCfg/CanIfTxBufferPrioByCanIdSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_TRANSMIT_BUFFER_FIFO                 [!IF "node:exists(CanIfPrivateCfg/CanIfTxBufferFifoSupport) and (CanIfPrivateCfg/CanIfTxBufferFifoSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_STATIC_FD_TXQUEUE                    [!IF "node:exists(CanIfPrivateCfg/CanIfStaticFdTxBufferSupport) and (CanIfPrivateCfg/CanIfStaticFdTxBufferSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_WAKEUP_SUPPORT                       [!IF "node:exists(CanIfPrivateCfg/CanIfWakeupSupport) and (CanIfPrivateCfg/CanIfWakeupSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_WAKEUP_VALIDATION                    [!IF "node:exists(CanIfPublicCfg/CanIfPublicWakeupCheckValidSupport) and (CanIfPublicCfg/CanIfPublicWakeupCheckValidSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_WAKEUP_VALID_ALL_RX_MSGS             [!IF "node:exists(CanIfPrivateCfg/CanIfWakeupValidateAllRxMsgs) and (CanIfPrivateCfg/CanIfWakeupValidateAllRxMsgs = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_WAKEUP_VALID_ONLY_NM_RX_MSGS         [!IF "node:exists(CanIfPublicCfg/CanIfPublicWakeupCheckValidByNM) and (CanIfPublicCfg/CanIfPublicWakeupCheckValidByNM = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_CANDRV_WAKEUP_HANDLING               [!IF "node:exists(CanIfPrivateCfg/CanIfWakeupSupport) and (CanIfPrivateCfg/CanIfWakeupSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_DEV_ERROR_DETECT                     [!IF "(not(node:exists(CanIfPublicCfg/CanIfPublicDevErrorDetect)) or (CanIfPublicCfg/CanIfPublicDevErrorDetect = 'true')) or (node:exists(CanIfPublicCfg/CanIfSafeBswChecks) and (CanIfPublicCfg/CanIfSafeBswChecks = 'true'))"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_DEV_ERROR_REPORT                     [!IF "not(node:exists(CanIfPublicCfg/CanIfPublicDevErrorDetect)) or (CanIfPublicCfg/CanIfPublicDevErrorDetect = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_TRANSMIT_CANCELLATION                [!IF "node:exists(CanIfCtrlDrvCfg/*[CanIfCtrlDrvTxCancellation = 'true'])"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_CANCEL_SUPPORT_API                   [!IF "node:exists(CanIfPublicCfg/CanIfPublicCancelTransmitSupport) and (CanIfPublicCfg/CanIfPublicCancelTransmitSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_VERSION_INFO_API                     [!IF "node:exists(CanIfPublicCfg/CanIfPublicVersionInfoApi) and (CanIfPublicCfg/CanIfPublicVersionInfoApi = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_DLC_CHECK                            [!IF "not(node:exists(CanIfPrivateCfg/CanIfPrivateDlcCheck)) or (CanIfPrivateCfg/CanIfPrivateDlcCheck = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_SUPPORT_NMOSEK_INDICATION            [!IF "node:exists(CanIfPrivateCfg/CanIfSupportNmOsek) and (CanIfPrivateCfg/CanIfSupportNmOsek = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_TRCV_HANDLING                        [!IF "node:exists(CanIfPrivateCfg/CanIfTransceiverHandling) and (CanIfPrivateCfg/CanIfTransceiverHandling = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_TRCV_MAPPING                         [!IF "node:exists(CanIfPrivateCfg/CanIfTransceiverMapping) and (CanIfPrivateCfg/CanIfTransceiverMapping = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_PN_TRCV_HANDLING                     [!IF "node:exists(CanIfPublicCfg/CanIfPnTrcvHandlingSupport) and (CanIfPublicCfg/CanIfPnTrcvHandlingSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_EXTENDEDID_SUPPORT                   [!IF "node:exists(CanIfPrivateCfg/CanIfSupportExtendedIds) and (CanIfPrivateCfg/CanIfSupportExtendedIds = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_SETDYNAMICTXID_API                   [!IF "node:exists(CanIfPublicCfg/CanIfPublicSetDynamicTxIdApi) and (CanIfPublicCfg/CanIfPublicSetDynamicTxIdApi = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_SETDYNAMICRXID_API                   [!IF "node:exists(CanIfPublicCfg/CanIfPublicSetDynamicRxIdApi) and (CanIfPublicCfg/CanIfPublicSetDynamicRxIdApi = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_PN_WU_TX_PDU_FILTER                  [!IF "node:exists(CanIfPublicCfg/CanIfPnWakeupTxPduFilterSupport) and (CanIfPublicCfg/CanIfPnWakeupTxPduFilterSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_PUBLIC_TX_CONFIRM_POLLING_SUPPORT    [!IF "node:exists(CanIfPublicCfg/CanIfPublicTxConfirmPollingSupport) and (CanIfPublicCfg/CanIfPublicTxConfirmPollingSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_CHANGE_BAUDRATE_SUPPORT              [!IF "node:exists(CanIfPublicCfg/CanIfPublicChangeBaudrateSupport) and (CanIfPublicCfg/CanIfPublicChangeBaudrateSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_SET_BAUDRATE_API                     [!IF "node:exists(CanIfPublicCfg/CanIfSetBaudrateApi) and (CanIfPublicCfg/CanIfSetBaudrateApi = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_META_DATA_RX_SUPPORT                 [!IF "node:exists(CanIfPublicCfg/CanIfMetaDataSupport) and (CanIfPublicCfg/CanIfMetaDataSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_META_DATA_TX_SUPPORT                 [!IF "node:exists(CanIfPublicCfg/CanIfMetaDataSupport) and (CanIfPublicCfg/CanIfMetaDataSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_J1939_DYN_ADDR_SUPPORT               [!IF "node:exists(CanIfPublicCfg/CanIfJ1939DynAddrSupport)"!][!"CanIfPublicCfg/CanIfJ1939DynAddrSupport"!][!ELSE!]DISABLED[!ENDIF!]
#define CANIF_MULTIPLE_CANDRV_SUPPORT              [!IF "node:exists(CanIfPublicCfg/CanIfPublicMultipleDrvSupport) and (CanIfPublicCfg/CanIfPublicMultipleDrvSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_RX_SEARCH_CONSIDER_MSG_TYPE          [!IF "node:exists(CanIfPrivateCfg/CanIfRxSearchConsiderMsgType) and (CanIfPrivateCfg/CanIfRxSearchConsiderMsgType = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_ECUC_SAFE_BSW_CHECKS                 [!IF "node:exists(CanIfPublicCfg/CanIfSafeBswChecks) and (CanIfPublicCfg/CanIfSafeBswChecks = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_EXTENDED_RAM_CHECK_SUPPORT           [!IF "node:exists(CanIfPublicCfg/CanIfExtendedRamCheckSupport) and (CanIfPublicCfg/CanIfExtendedRamCheckSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_DATA_CHECKSUM_RX_SUPPORT             [!IF "node:exists(CanIfPrivateCfg/CanIfDataChecksumRxSupport) and (CanIfPrivateCfg/CanIfDataChecksumRxSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_DATA_CHECKSUM_TX_SUPPORT             [!IF "node:exists(CanIfPrivateCfg/CanIfDataChecksumTxSupport) and (CanIfPrivateCfg/CanIfDataChecksumTxSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_SET_PDU_RECEPTION_MODE_SUPPORT       [!IF "node:exists(CanIfPrivateCfg/CanIfSetPduReceptionModeSupport) and (CanIfPrivateCfg/CanIfSetPduReceptionModeSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_BUS_MIRRORING_SUPPORT                [!IF "node:exists(CanIfPublicCfg/CanIfBusMirroringSupport) and (CanIfPublicCfg/CanIfBusMirroringSupport = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_ENABLE_SECURITY_EVENT_REPORTING      [!IF "node:exists(CanIfPublicCfg/CanIfEnableSecurityEventReporting) and (CanIfPublicCfg/CanIfEnableSecurityEventReporting = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_SUPPORT_MULTIPARTITION               [!IF "node:exists(CanIfPublicCfg/CanIfSupportMultipartition) and (CanIfPublicCfg/CanIfSupportMultipartition = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANIF_SUPPORT_CAN_XL                       [!IF "node:exists(CanIfPrivateCfg/CanIfSupportCanXL) and (CanIfPrivateCfg/CanIfSupportCanXL = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define CANIF_SEARCH_ALGORITHM                     [!IF "node:exists(CanIfPrivateCfg/CanIfPrivateSoftwareFilterType)"!][!"CanIfPrivateCfg/CanIfPrivateSoftwareFilterType"!][!ELSE!]DOUBLEHASH[!ENDIF!]
#define CANIF_PUBLIC_HANDLE_TYPE_ENUM              [!IF "node:exists(CanIfPublicCfg/CanIfPublicHandleTypeEnum)"!][!"CanIfPublicCfg/CanIfPublicHandleTypeEnum"!][!ELSE!]UINT8[!ENDIF!]
#define CANIF_PUBLIC_NUMBER_OF_CAN_HW_UNITS        [!IF "node:exists(CanIfPublicCfg/CanIfPublicNumberOfCanHwUnits)"!](([!"CanIfPublicCfg/CanIfPublicNumberOfCanHwUnits"!]u))[!ELSE!](1u)[!ENDIF!]

/**********************************************************************************************************************
  \def  Symbolic handles (CAN Controllers / Transceivers / Tx & Rx PDUs)
**********************************************************************************************************************/
[!LOOP "CanIfCtrlDrvCfg/*/CanIfCtrlCfg/*"!][!//
#define CanIfConf_CanIfCtrlCfg_[!"@name"!] ([!"CanIfCtrlId"!]u)
[!ENDLOOP!][!//
[!LOOP "CanIfTrcvDrvCfg/*/CanIfTrcvCfg/*"!][!//
#define CanIfConf_CanIfTrcvCfg_[!"@name"!] ([!"CanIfTrcvId"!]u)
[!ENDLOOP!][!//
[!IF "node:exists(CanIfInitCfg/CanIfTxPduCfg)"!][!//
[!LOOP "CanIfInitCfg/CanIfTxPduCfg/*"!][!//
#define CanIfConf_CanIfTxPduCfg_[!"@name"!] ([!"CanIfTxPduId"!]u)
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(CanIfInitCfg/CanIfRxPduCfg)"!][!//
[!LOOP "CanIfInitCfg/CanIfRxPduCfg/*"!][!//
#define CanIfConf_CanIfRxPduCfg_[!"@name"!] ([!"CanIfRxPduId"!]u)
[!ENDLOOP!][!//
[!ENDIF!][!//

#define CanIf_TxPduHnd_INVALID                     ((PduIdType)0xFFFFu)
#define CanIf_RxPduHnd_INVALID                     ((PduIdType)0xFFFFu)

#endif /* CANIF_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: CanIf_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
