[!AUTOSPACING!]
[!/* Vector MICROSAR CanTp_Cfg.h CSL Template */!]
#if !defined(CANTP_CFG_H)
#define CANTP_CFG_H

#include "ComStack_Types.h"

[!INCLUDE "CanTp_Render.m"!][!//
[!/* Compute General Flags */!][!//
[!VAR "versionInfoApi" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpVersionInfoApi)"!][!VAR "versionInfoApi" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpVersionInfoApi"!][!ENDIF!][!//
[!VAR "devErrorDetect" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpDevErrorDetect)"!][!VAR "devErrorDetect" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpDevErrorDetect"!][!ENDIF!][!//
[!VAR "tcEnabled" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpTc)"!][!VAR "tcEnabled" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpTc"!][!ENDIF!][!//
[!VAR "rcEnabled" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpRc)"!][!VAR "rcEnabled" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpRc"!][!ENDIF!][!//
[!VAR "paddingActive" = "'true'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpPaddingActive)"!][!VAR "paddingActive" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpPaddingActive"!][!ENDIF!][!//
[!VAR "havePaddingByte" = "'true'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpHavePaddingByte)"!][!VAR "havePaddingByte" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpHavePaddingByte"!][!ENDIF!][!//
[!VAR "paddingByteHex" = "'0xCCu'"!][!//
[!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpPaddingByte)"!][!//
[!VAR "paddingByteHex" = "concat('0x', text:toupper(substring(num:inttohex(num:i(as:modconf('CanTp')[1]/CanTpGeneral/CanTpPaddingByte), 2), 3)), 'u')"!][!//
[!ENDIF!][!//
[!VAR "splitMain" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpEnableSplitMainFunction)"!][!VAR "splitMain" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpEnableSplitMainFunction"!][!ENDIF!][!//
[!VAR "stdAddr" = "'true'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportStandardAddressing)"!][!VAR "stdAddr" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportStandardAddressing"!][!ENDIF!][!//
[!VAR "extAddr" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportExtendedAddressing)"!][!VAR "extAddr" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportExtendedAddressing"!][!ENDIF!][!//
[!VAR "mix11Addr" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportMixed11Addressing)"!][!VAR "mix11Addr" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportMixed11Addressing"!][!ENDIF!][!//
[!VAR "mix29Addr" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportMixed29Addressing)"!][!VAR "mix29Addr" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportMixed29Addressing"!][!ENDIF!][!//
[!VAR "normFixedAddr" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportNormalFixedAddressing)"!][!VAR "normFixedAddr" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportNormalFixedAddressing"!][!ENDIF!][!//
[!VAR "custAddr" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportCustomAddressing)"!][!VAR "custAddr" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpSupportCustomAddressing"!][!ENDIF!][!//
[!VAR "onlyFirstFc" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpUseOnlyFirstFc)"!][!VAR "onlyFirstFc" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpUseOnlyFirstFc"!][!ENDIF!][!//
[!VAR "chgParamApi" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpChangeParameterApi)"!][!VAR "chgParamApi" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpChangeParameterApi"!][!ENDIF!][!//
[!VAR "readParamApi" = "'false'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpReadParameterApi)"!][!VAR "readParamApi" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpReadParameterApi"!][!ENDIF!][!//
[!VAR "onlyNotifyInformed" = "'true'"!][!IF "node:exists(as:modconf('CanTp')[1]/CanTpGeneral/CanTpOnlyNotifyInformedAppl)"!][!VAR "onlyNotifyInformed" = "as:modconf('CanTp')[1]/CanTpGeneral/CanTpOnlyNotifyInformedAppl"!][!ENDIF!][!//
#ifndef CANTP_USE_DUMMY_STATEMENT
#define CANTP_USE_DUMMY_STATEMENT STD_ON
#endif
#ifndef CANTP_DUMMY_STATEMENT
#define CANTP_DUMMY_STATEMENT(v) (v)=(v)
#endif
#ifndef CANTP_DUMMY_STATEMENT_CONST
#define CANTP_DUMMY_STATEMENT_CONST(v) (void)(v)
#endif
#ifndef CANTP_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define CANTP_ATOMIC_BIT_ACCESS_IN_BITFIELD STD_OFF
#endif
#ifndef CANTP_ATOMIC_VARIABLE_ACCESS
#define CANTP_ATOMIC_VARIABLE_ACCESS 32u
#endif
#ifndef CANTP_PROCESSOR_TONGXIN_THA6206
#define CANTP_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef CANTP_COMP_LLVMHIGHTEC
#define CANTP_COMP_LLVMHIGHTEC
#endif
#ifndef CANTP_GEN_GENERATOR_MSR
#define CANTP_GEN_GENERATOR_MSR
#endif
#ifndef CANTP_CPUTYPE_BITORDER_LSB2MSB
#define CANTP_CPUTYPE_BITORDER_LSB2MSB
#endif
#ifndef CANTP_CONFIGURATION_VARIANT_PRECOMPILE
#define CANTP_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef CANTP_CONFIGURATION_VARIANT_LINKTIME
#define CANTP_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef CANTP_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define CANTP_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef CANTP_CONFIGURATION_VARIANT
#define CANTP_CONFIGURATION_VARIANT CANTP_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef CANTP_POSTBUILD_VARIANT_SUPPORT
#define CANTP_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif

#define CANTP_CFG_GEN_MAJOR_VERSION                                            7u
#define CANTP_CFG_GEN_MINOR_VERSION                                            0u
#define CANTP_CFG_GEN_PATCH_VERSION                                            2u

#define CANTP_VERSION_INFO_API                                                 [!IF "$versionInfoApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_DEV_ERROR_DETECT                                                                     [!IF "$devErrorDetect = 'true' or as:modconf('CanTp')[1]/CanTpGeneral/CanTpSafeBswChecks = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_DEV_ERROR_REPORT                                                 [!IF "$devErrorDetect = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TC                                                               [!IF "$tcEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_RC                                                               [!IF "$rcEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_INVALID_HDL                                                      ((PduIdType) 255u)
#define CANTP_TASK_CYCLE                                                       [!"num:i($taskCycleMs)"!]u
#define CANTP_MAX_FRAME_LENGTH                                                 [!"num:i($maxFrameLen)"!]u
#define CANTP_MAX_PAYLOAD_LENGTH                                               [!"num:i($maxPayloadLen)"!]u
#define CANTP_MAX_SDU_METADATA_LENGTH                                          0u
#define CANTP_NUM_RX_CHANNELS                                                  CanTp_GetSizeOfRxState()
#define CANTP_NUM_RX_SDUS                                                      [!"num:i($numRxSdus)"!]
#define CANTP_NUM_TX_CHANNELS                                                  CanTp_GetSizeOfTxState()
#define CANTP_NUM_TX_SDUS                                                      [!"num:i($numTxSdus)"!]
#define CANTP_PDU_METADATA_LENGTH                                              4u
#define CANTP_SIZEOF_PDULENGTHTYPE                                             2

#define CanTpSinglePartitionMemory                                             0u

#define CANTP_MODE_FULL_DUPLEX                                                 1u
#define CANTP_MODE_HALF_DUPLEX                                                 0u
#define CANTP_TATYPE_FUNCTIONAL                                                1u
#define CANTP_TATYPE_PHYSICAL                                                  0u
#define CANTP_ADDRESS_FORMAT_CUSTOM                                            5u
#define CANTP_ADDRESS_FORMAT_EXTENDED                                          1u
#define CANTP_ADDRESS_FORMAT_MIXED11                                           2u
#define CANTP_ADDRESS_FORMAT_MIXED29                                           4u
#define CANTP_ADDRESS_FORMAT_NORMALFIXED                                       3u
#define CANTP_ADDRESS_FORMAT_STANDARD                                          0u
#define CANTP_CANTYPE_CAN20                                                    0u
#define CANTP_CANTYPE_CANFD                                                    1u

#define CANTP_GENERATOR_COMPATIBILITY_VERSION                                  0x000C8E46u
#define CANTP_CAN20_PADDING_ACTIVE                                             [!IF "$paddingActive = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_HAVE_PADDING_BYTE                                                [!IF "$havePaddingByte = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_PADDING_PATTERN                                                  [!"$paddingByteHex"!]
#define CANTP_DYN_CHANNEL_ASSIGNMENT                                           STD_OFF
#define CANTP_STANDARD_ADDRESSING                                              [!IF "$stdAddr = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXTENDED_ADDRESSING                                              [!IF "$extAddr = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_MIXED11_ADDRESSING                                               [!IF "$mix11Addr = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_MIXED29_ADDRESSING                                               [!IF "$mix29Addr = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_NORMALFIXED_ADDRESSING                                           [!IF "$normFixedAddr = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_CUSTOM_ADDRESSING                                                [!IF "$custAddr = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SINGLE_RX_BUFFER_OPTIMIZED                                       STD_OFF
#define CANTP_RXTX_MAINFUNCTION_API                                            [!IF "$splitMain = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_CONSTANT_BS                                                                          [!IF "$canTpConf/CanTpGeneral/CanTpEnableConstantBS = 'false'"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_REJECT_FC_WITH_RES_STMIN                                         STD_OFF
#define CANTP_USE_ONLY_FIRST_FC                                                [!IF "$onlyFirstFc = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_ENABLE_CHANGE_PARAM                                              [!IF "$chgParamApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_ENABLE_READ_PARAM                                                [!IF "$readParamApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_ONLY_NOTIFY_INFORMED_APPL                                        [!IF "$onlyNotifyInformed = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TRANSMIT_QUEUE                                                   STD_OFF
#define CANTP_SUPPORT_MULTI_PARTITION                                          STD_OFF
#define CANTP_SUPPORT_LONG_FF                                                  STD_OFF
#define CANTP_PDUR_API_AR_VERSION                                              0x412
#define CANTP_SYNC_TRANSMIT                                                    STD_OFF
#define CANTP_SUPPORT_CANFD                                                    [!IF "$supportCanFd = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_STMIN_BY_APPL                                                    STD_OFF
#define CANTP_DCM_REQUEST_DETECT                                               STD_OFF
#define CANTP_GENERIC_CONNECTIONS                                              STD_OFF
#define CANTP_NON_STRICT_LENGTHCHECK                                           STD_OFF
#define CanTp_ApplStartSeparationTime
#define CANTP_LOLAYER_CANIF                                                    STD_ON
#define CANTP_LOLAYER_TC                                                       STD_OFF
#define CanTp_CanIfCancelTransmit(Dir, ConnId, PduId)
#define CanTp_CanIfTransmit(Dir, ConnId, PduId, Data)                          (CanIf_Transmit((PduId),(Data)))

/* Symbolic Name Handles */
[!LOOP "$rxSdus"!][!//
#define CanTpConf_CanTpRxNSdu_[!"node:name(.)"!] [!"num:i(CanTpRxNSduId)"!]u
[!ENDLOOP!][!//
[!LOOP "$txSdus"!][!//
#define CanTpConf_CanTpTxNSdu_[!"node:name(.)"!] [!"num:i(CanTpTxNSduId)"!]u
[!ENDLOOP!][!//
[!FOR "handle" = "0" TO "$numRxNPdus - 1"!][!//
[!LOOP "$txSdus"!][!//
[!IF "node:exists(CanTpRxFcNPdu/CanTpRxFcNPduId) and num:i(CanTpRxFcNPdu/CanTpRxFcNPduId) = $handle"!][!//
#define CanTpConf_CanTpRxFcNPdu_[!"as:name(CanTpRxFcNPdu)"!] [!"num:i($handle)"!]u
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
[!FOR "handle" = "0" TO "$numRxNPdus - 1"!][!//
[!LOOP "$rxSdus"!][!//
[!IF "node:exists(CanTpRxNPdu/CanTpRxNPduId) and num:i(CanTpRxNPdu/CanTpRxNPduId) = $handle"!][!//
#define CanTpConf_CanTpRxNPdu_[!"as:name(CanTpRxNPdu)"!] [!"num:i($handle)"!]u
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
[!FOR "handle" = "0" TO "$numTxPduMaps - 1"!][!//
[!LOOP "$rxSdus"!][!//
[!IF "node:exists(CanTpTxFcNPdu/CanTpTxFcNPduConfirmationPduId) and num:i(CanTpTxFcNPdu/CanTpTxFcNPduConfirmationPduId) = $handle"!][!//
#define CanTpConf_CanTpTxFcNPdu_[!"as:name(CanTpTxFcNPdu)"!] [!"num:i($handle)"!]u
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
[!FOR "handle" = "0" TO "$numTxPduMaps - 1"!][!//
[!LOOP "$txSdus"!][!//
[!IF "node:exists(CanTpTxNPdu/CanTpTxNPduConfirmationPduId) and num:i(CanTpTxNPdu/CanTpTxNPduConfirmationPduId) = $handle"!][!//
#define CanTpConf_CanTpTxNPdu_[!"as:name(CanTpTxNPdu)"!] [!"num:i($handle)"!]u
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//

/* CSL Precompile Data Switches */
#define CANTP_CALCBS                                                                               [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_COMPATIBILITYVERSION                                                                  STD_ON
#define CANTP_DYNFCPARAMETERS                                                                       STD_OFF
#define CANTP_FINALMAGICNUMBER                                                                      STD_OFF
#define CANTP_INITDATAHASHCODE                                                                      STD_OFF
#define CANTP_LOLAYERFCTS                                                                           STD_OFF
#define CANTP_CANCELTRANSMITFCTOFLOLAYERFCTS                                                        STD_OFF
#define CANTP_TRANSMITFCTOFLOLAYERFCTS                                                              STD_OFF
#define CANTP_METADATAGETTERADDRESS_EXTENSION_8                                                     STD_OFF
#define CANTP_METADATAGETTERCAN_ID_32                                                               STD_OFF
#define CANTP_METADATAGETTERSOURCE_ADDRESS_16                                                       STD_OFF
#define CANTP_METADATAGETTERTARGET_ADDRESS_16                                                       STD_OFF
#define CANTP_METADATASETTERADDRESS_EXTENSION_8                                                     STD_OFF
#define CANTP_METADATASETTERCAN_ID_32                                                               STD_OFF
#define CANTP_METADATASETTERSOURCE_ADDRESS_16                                                       STD_OFF
#define CANTP_METADATASETTERTARGET_ADDRESS_16                                                       STD_OFF
#define CANTP_PARTITIONIDENTIFIERS                                                                  STD_ON
#define CANTP_PCPARTITIONCONFIGIDXOFPARTITIONIDENTIFIERS                                            STD_ON
#define CANTP_PARTITIONSNVOFPARTITIONIDENTIFIERS                                                    STD_ON
#define CANTP_PARTITIONLOOKUPTABLE                                                                  STD_OFF
#define CANTP_OSAPPLICATIONTOCANTPOFPARTITIONLOOKUPTABLE                                            STD_OFF
#define CANTP_RXCHANNELMAP                                                                          STD_OFF
#define CANTP_RXPDU2RXSDUIND                                                                       [!IF "$numRxPdu2RxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_RXPDU2TXSDUIND                                                                       [!IF "$numRxPdu2TxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_RXPDUMAP                                                                             [!IF "$numRxNPdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_ADDRESSINGFORMATOFRXPDUMAP                                                            STD_ON
#define CANTP_GENERICCONNECTIONOFRXPDUMAP                                                           STD_ON
#define CANTP_METADATAGETTERCAN_ID_32IDXOFRXPDUMAP                                                  STD_OFF
#define CANTP_METADATAGETTERCAN_ID_32USEDOFRXPDUMAP                                                 STD_OFF
#define CANTP_PDUMETADATAOFRXPDUMAP                                                                 STD_ON
#define CANTP_RXPDU2RXSDUENDIDXOFRXPDUMAP                                                           STD_ON
#define CANTP_RXPDU2RXSDUPARTITIONIDXOFRXPDUMAP                                                     STD_ON
#define CANTP_RXPDU2RXSDUSTARTIDXOFRXPDUMAP                                                         STD_ON
#define CANTP_RXPDU2RXSDUUSEDOFRXPDUMAP                                                             STD_ON
#define CANTP_RXPDU2TXSDUENDIDXOFRXPDUMAP                                                           STD_ON
#define CANTP_RXPDU2TXSDUPARTITIONIDXOFRXPDUMAP                                                     STD_ON
#define CANTP_RXPDU2TXSDUSTARTIDXOFRXPDUMAP                                                         STD_ON
#define CANTP_RXPDU2TXSDUUSEDOFRXPDUMAP                                                             STD_ON
#define CANTP_RXSDUCFG                                                                             [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_BLOCKSIZEOFRXSDUCFG                                                                   STD_ON
#define CANTP_CANTYPEOFRXSDUCFG                                                                     STD_ON
#define CANTP_CHANNELMODEOFRXSDUCFG                                                                 STD_ON
#define CANTP_GENERICCONNECTIONOFRXSDUCFG                                                           STD_ON
#define CANTP_LOLAYERFCTSIDXOFRXSDUCFG                                                              STD_OFF
#define CANTP_LOLAYERTXFCPDUIDOFRXSDUCFG                                                            STD_ON
#define CANTP_METADATAGETTERADDRESS_EXTENSION_8IDXOFRXSDUCFG                                        STD_OFF
#define CANTP_METADATAGETTERADDRESS_EXTENSION_8USEDOFRXSDUCFG                                       STD_OFF
#define CANTP_METADATASETTERADDRESS_EXTENSION_8IDXOFRXSDUCFG                                        STD_OFF
#define CANTP_METADATASETTERADDRESS_EXTENSION_8USEDOFRXSDUCFG                                       STD_OFF
#define CANTP_METADATASETTERCAN_ID_32IDXOFRXSDUCFG                                                  STD_OFF
#define CANTP_METADATASETTERCAN_ID_32USEDOFRXSDUCFG                                                 STD_OFF
#define CANTP_METADATASETTERSOURCE_ADDRESS_16IDXOFRXSDUCFG                                          STD_OFF
#define CANTP_METADATASETTERSOURCE_ADDRESS_16USEDOFRXSDUCFG                                         STD_OFF
#define CANTP_METADATASETTERTARGET_ADDRESS_16IDXOFRXSDUCFG                                          STD_OFF
#define CANTP_METADATASETTERTARGET_ADDRESS_16USEDOFRXSDUCFG                                         STD_OFF
#define CANTP_NAROFRXSDUCFG                                                                         STD_ON
#define CANTP_NBROFRXSDUCFG                                                                         STD_ON
#define CANTP_NCROFRXSDUCFG                                                                         STD_ON
#define CANTP_PDUMETADATAOFRXSDUCFG                                                                 STD_OFF
#define CANTP_PDURRXSDUIDOFRXSDUCFG                                                                 STD_ON
#define CANTP_RXADDRESSOFRXSDUCFG                                                                   STD_ON
#define CANTP_RXADDRESSINGFORMATOFRXSDUCFG                                                          STD_ON
#define CANTP_RXMAXPAYLOADLENGTHOFRXSDUCFG                                                          STD_ON
#define CANTP_RXPADDINGACTIVATIONOFRXSDUCFG                                                         STD_ON
#define CANTP_RXPDUIDOFRXSDUCFG                                                                     STD_ON
#define CANTP_RXPDUMAPIDXOFRXSDUCFG                                                                 STD_ON
#define CANTP_RXPDUMAPUSEDOFRXSDUCFG                                                                STD_ON
#define CANTP_RXTATYPEOFRXSDUCFG                                                                    STD_ON
#define CANTP_RXWFTMAXOFRXSDUCFG                                                                    STD_ON
#define CANTP_STMINOFRXSDUCFG                                                                       STD_ON
#define CANTP_SDUMETADATALENGTHOFRXSDUCFG                                                           STD_ON
#define CANTP_TXFCADDRESSOFRXSDUCFG                                                                 STD_ON
#define CANTP_TXFCPDUCONFIRMATIONPDUIDOFRXSDUCFG                                                    STD_ON
#define CANTP_TXPDUMAPIDXOFRXSDUCFG                                                                 STD_ON
#define CANTP_TXPDUMAPUSEDOFRXSDUCFG                                                                STD_ON
#define CANTP_TXSDUCFGIDXOFRXSDUCFG                                                                 STD_ON
#define CANTP_TXSDUCFGUSEDOFRXSDUCFG                                                                STD_ON
#define CANTP_UPLAYERFCTSRXFCTPTRIDXOFRXSDUCFG                                                      STD_OFF
#define CANTP_UPLAYERFCTSRXFCTPTRUSEDOFRXSDUCFG                                                     STD_OFF
#define CANTP_RXSDUSNV2HDL                                                                         [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_INVALIDHNDOFRXSDUSNV2HDL                                                              STD_OFF
#define CANTP_RXNSDUHDLIDXOFRXSDUSNV2HDL                                                            STD_ON
#define CANTP_RXNSDUHDLPARTITIONIDXOFRXSDUSNV2HDL                                                   STD_ON
#define CANTP_RXNSDUHDLUSEDOFRXSDUSNV2HDL                                                           STD_ON
#define CANTP_RXSTATE                                                                              [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFCALCBS                                                                         [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFDYNFCPARAMETERS                                                                 STD_OFF
#define CANTP_SIZEOFLOLAYERFCTS                                                                     STD_OFF
#define CANTP_SIZEOFMETADATAGETTERADDRESS_EXTENSION_8                                               STD_OFF
#define CANTP_SIZEOFMETADATAGETTERCAN_ID_32                                                         STD_OFF
#define CANTP_SIZEOFMETADATAGETTERSOURCE_ADDRESS_16                                                 STD_OFF
#define CANTP_SIZEOFMETADATAGETTERTARGET_ADDRESS_16                                                 STD_OFF
#define CANTP_SIZEOFMETADATASETTERADDRESS_EXTENSION_8                                               STD_OFF
#define CANTP_SIZEOFMETADATASETTERCAN_ID_32                                                         STD_OFF
#define CANTP_SIZEOFMETADATASETTERSOURCE_ADDRESS_16                                                 STD_OFF
#define CANTP_SIZEOFMETADATASETTERTARGET_ADDRESS_16                                                 STD_OFF
#define CANTP_SIZEOFPARTITIONIDENTIFIERS                                                            STD_ON
#define CANTP_SIZEOFPARTITIONLOOKUPTABLE                                                            STD_OFF
#define CANTP_SIZEOFRXCHANNELMAP                                                                    STD_OFF
#define CANTP_SIZEOFRXPDU2RXSDUIND                                                                 [!IF "$numRxPdu2RxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXPDU2TXSDUIND                                                                 [!IF "$numRxPdu2TxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXPDUMAP                                                                       [!IF "$numRxNPdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXSDUCFG                                                                       [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXSDUSNV2HDL                                                                   [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXSTATE                                                                        [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXCHANNELMAP                                                                    STD_OFF
#define CANTP_SIZEOFTXPDU2RXSDUIND                                                                 [!IF "$numTxPdu2RxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXPDU2TXSDUIND                                                                 [!IF "$numTxPdu2TxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXPDUMAP                                                                       [!IF "$numTxPduMaps > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXQUEUE                                                                         STD_OFF
#define CANTP_SIZEOFTXSDUCFG                                                                       [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXSDUSNV2HDL                                                                   [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXSEMAPHORES                                                                   [!IF "$numTxPduMaps > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXSTATE                                                                        [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFUPLAYERFCTSRXFCTPTR                                                             STD_OFF
#define CANTP_SIZEOFUPLAYERFCTSTXFCTPTR                                                             STD_OFF
#define CANTP_TXCHANNELMAP                                                                          STD_OFF
#define CANTP_TXPDU2RXSDUIND                                                                       [!IF "$numTxPdu2RxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXPDU2TXSDUIND                                                                       [!IF "$numTxPdu2TxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXPDUMAP                                                                             [!IF "$numTxPduMaps > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_CANIDOFTXPDUMAP                                                                       STD_ON
#define CANTP_MASKOFTXPDUMAP                                                                        STD_ON
#define CANTP_METADATASETTERCAN_ID_32IDXOFTXPDUMAP                                                  STD_OFF
#define CANTP_METADATASETTERCAN_ID_32USEDOFTXPDUMAP                                                 STD_OFF
#define CANTP_TXPDU2RXSDUENDIDXOFTXPDUMAP                                                           STD_ON
#define CANTP_TXPDU2RXSDUPARTITIONIDXOFTXPDUMAP                                                     STD_ON
#define CANTP_TXPDU2RXSDUSTARTIDXOFTXPDUMAP                                                         STD_ON
#define CANTP_TXPDU2RXSDUUSEDOFTXPDUMAP                                                             STD_ON
#define CANTP_TXPDU2TXSDUENDIDXOFTXPDUMAP                                                           STD_ON
#define CANTP_TXPDU2TXSDUPARTITIONIDXOFTXPDUMAP                                                     STD_ON
#define CANTP_TXPDU2TXSDUSTARTIDXOFTXPDUMAP                                                         STD_ON
#define CANTP_TXPDU2TXSDUUSEDOFTXPDUMAP                                                             STD_ON
#define CANTP_TXQUEUE                                                                               STD_OFF
#define CANTP_TXSDUCFG                                                                             [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_CANTYPEOFTXSDUCFG                                                                     STD_ON
#define CANTP_CHANNELMODEOFTXSDUCFG                                                                 STD_ON
#define CANTP_LOLAYERFCTSIDXOFTXSDUCFG                                                              STD_OFF
#define CANTP_LOLAYERTXPDUIDOFTXSDUCFG                                                              STD_ON
#define CANTP_METADATAGETTERADDRESS_EXTENSION_8IDXOFTXSDUCFG                                        STD_OFF
#define CANTP_METADATAGETTERADDRESS_EXTENSION_8USEDOFTXSDUCFG                                       STD_OFF
#define CANTP_METADATAGETTERCAN_ID_32IDXOFTXSDUCFG                                                  STD_OFF
#define CANTP_METADATAGETTERCAN_ID_32USEDOFTXSDUCFG                                                 STD_OFF
#define CANTP_METADATAGETTERSOURCE_ADDRESS_16IDXOFTXSDUCFG                                          STD_OFF
#define CANTP_METADATAGETTERSOURCE_ADDRESS_16USEDOFTXSDUCFG                                         STD_OFF
#define CANTP_METADATAGETTERTARGET_ADDRESS_16IDXOFTXSDUCFG                                          STD_OFF
#define CANTP_METADATAGETTERTARGET_ADDRESS_16USEDOFTXSDUCFG                                         STD_OFF
#define CANTP_METADATASETTERADDRESS_EXTENSION_8IDXOFTXSDUCFG                                        STD_OFF
#define CANTP_METADATASETTERADDRESS_EXTENSION_8USEDOFTXSDUCFG                                       STD_OFF
#define CANTP_METADATASETTERSOURCE_ADDRESS_16IDXOFTXSDUCFG                                          STD_OFF
#define CANTP_METADATASETTERSOURCE_ADDRESS_16USEDOFTXSDUCFG                                         STD_OFF
#define CANTP_METADATASETTERTARGET_ADDRESS_16IDXOFTXSDUCFG                                          STD_OFF
#define CANTP_METADATASETTERTARGET_ADDRESS_16USEDOFTXSDUCFG                                         STD_OFF
#define CANTP_NASOFTXSDUCFG                                                                         STD_ON
#define CANTP_NBSOFTXSDUCFG                                                                         STD_ON
#define CANTP_NCSOFTXSDUCFG                                                                         STD_ON
#define CANTP_PDUMETADATAOFTXSDUCFG                                                                 STD_OFF
#define CANTP_PDURTXSDUIDOFTXSDUCFG                                                                 STD_ON
#define CANTP_RXFCADDRESSOFTXSDUCFG                                                                 STD_ON
#define CANTP_RXFCPDUIDOFTXSDUCFG                                                                   STD_ON
#define CANTP_RXPDUMAPIDXOFTXSDUCFG                                                                 STD_ON
#define CANTP_RXPDUMAPUSEDOFTXSDUCFG                                                                STD_ON
#define CANTP_RXSDUCFGIDXOFTXSDUCFG                                                                 STD_ON
#define CANTP_RXSDUCFGUSEDOFTXSDUCFG                                                                STD_ON
#define CANTP_SDUMETADATALENGTHOFTXSDUCFG                                                           STD_ON
#define CANTP_TRANSMITCANCELLATIONOFTXSDUCFG                                                        STD_ON
#define CANTP_TXADDRESSOFTXSDUCFG                                                                   STD_ON
#define CANTP_TXADDRESSINGFORMATOFTXSDUCFG                                                          STD_ON
#define CANTP_TXMAXPAYLOADLENGTHOFTXSDUCFG                                                          STD_ON
#define CANTP_TXPADDINGACTIVATIONOFTXSDUCFG                                                         STD_ON
#define CANTP_TXPDUCONFIRMATIONPDUIDOFTXSDUCFG                                                      STD_ON
#define CANTP_TXPDUMAPIDXOFTXSDUCFG                                                                 STD_ON
#define CANTP_TXPDUMAPUSEDOFTXSDUCFG                                                                STD_ON
#define CANTP_TXTATYPEOFTXSDUCFG                                                                    STD_ON
#define CANTP_UPLAYERFCTSTXFCTPTRIDXOFTXSDUCFG                                                      STD_OFF
#define CANTP_UPLAYERFCTSTXFCTPTRUSEDOFTXSDUCFG                                                     STD_OFF
#define CANTP_TXSDUSNV2HDL                                                                         [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_INVALIDHNDOFTXSDUSNV2HDL                                                              STD_OFF
#define CANTP_TXNSDUHDLIDXOFTXSDUSNV2HDL                                                            STD_ON
#define CANTP_TXNSDUHDLPARTITIONIDXOFTXSDUSNV2HDL                                                   STD_ON
#define CANTP_TXNSDUHDLUSEDOFTXSDUSNV2HDL                                                           STD_ON
#define CANTP_TXSEMAPHORES                                                                         [!IF "$numTxPduMaps > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXSTATE                                                                              [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_UPLAYERFCTSRXFCTPTR                                                                   STD_OFF
#define CANTP_UPLAYERFCTSTXFCTPTR                                                                   STD_OFF
#define CANTP_PCCONFIG                                                                              STD_ON
#define CANTP_FINALMAGICNUMBEROFPCCONFIG                                                            STD_OFF
#define CANTP_INITDATAHASHCODEOFPCCONFIG                                                            STD_OFF
#define CANTP_PCPARTITIONCONFIGOFPCCONFIG                                                           STD_ON
#define CANTP_PARTITIONIDENTIFIERSOFPCCONFIG                                                        STD_ON
#define CANTP_SIZEOFPARTITIONIDENTIFIERSOFPCCONFIG                                                  STD_ON
#define CANTP_PCPARTITIONCONFIG                                                                     STD_ON
#define CANTP_CALCBSOFPCPARTITIONCONFIG                                                            [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_COMPATIBILITYVERSIONOFPCPARTITIONCONFIG                                               STD_ON
#define CANTP_RXPDU2RXSDUINDOFPCPARTITIONCONFIG                                                    [!IF "$numRxPdu2RxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_RXPDU2TXSDUINDOFPCPARTITIONCONFIG                                                    [!IF "$numRxPdu2TxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_RXPDUMAPOFPCPARTITIONCONFIG                                                          [!IF "$numRxNPdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_RXSDUCFGOFPCPARTITIONCONFIG                                                          [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_RXSDUSNV2HDLOFPCPARTITIONCONFIG                                                      [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_RXSTATEOFPCPARTITIONCONFIG                                                           [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFCALCBSOFPCPARTITIONCONFIG                                                      [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFDYNFCPARAMETERSOFPCPARTITIONCONFIG                                              STD_OFF
#define CANTP_SIZEOFLOLAYERFCTSOFPCPARTITIONCONFIG                                                  STD_OFF
#define CANTP_SIZEOFMETADATAGETTERADDRESS_EXTENSION_8OFPCPARTITIONCONFIG                            STD_OFF
#define CANTP_SIZEOFMETADATAGETTERCAN_ID_32OFPCPARTITIONCONFIG                                      STD_OFF
#define CANTP_SIZEOFMETADATAGETTERSOURCE_ADDRESS_16OFPCPARTITIONCONFIG                              STD_OFF
#define CANTP_SIZEOFMETADATAGETTERTARGET_ADDRESS_16OFPCPARTITIONCONFIG                              STD_OFF
#define CANTP_SIZEOFMETADATASETTERADDRESS_EXTENSION_8OFPCPARTITIONCONFIG                            STD_OFF
#define CANTP_SIZEOFMETADATASETTERCAN_ID_32OFPCPARTITIONCONFIG                                      STD_OFF
#define CANTP_SIZEOFMETADATASETTERSOURCE_ADDRESS_16OFPCPARTITIONCONFIG                              STD_OFF
#define CANTP_SIZEOFMETADATASETTERTARGET_ADDRESS_16OFPCPARTITIONCONFIG                              STD_OFF
#define CANTP_SIZEOFPARTITIONLOOKUPTABLEOFPCPARTITIONCONFIG                                         STD_OFF
#define CANTP_SIZEOFRXCHANNELMAPOFPCPARTITIONCONFIG                                                 STD_OFF
#define CANTP_SIZEOFRXPDU2RXSDUINDOFPCPARTITIONCONFIG                                              [!IF "$numRxPdu2RxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXPDU2TXSDUINDOFPCPARTITIONCONFIG                                              [!IF "$numRxPdu2TxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXPDUMAPOFPCPARTITIONCONFIG                                                    [!IF "$numRxNPdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXSDUCFGOFPCPARTITIONCONFIG                                                    [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXSDUSNV2HDLOFPCPARTITIONCONFIG                                                [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFRXSTATEOFPCPARTITIONCONFIG                                                     [!IF "$numRxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXCHANNELMAPOFPCPARTITIONCONFIG                                                 STD_OFF
#define CANTP_SIZEOFTXPDU2RXSDUINDOFPCPARTITIONCONFIG                                              [!IF "$numTxPdu2RxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXPDU2TXSDUINDOFPCPARTITIONCONFIG                                              [!IF "$numTxPdu2TxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXPDUMAPOFPCPARTITIONCONFIG                                                    [!IF "$numTxPduMaps > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXQUEUEOFPCPARTITIONCONFIG                                                      STD_OFF
#define CANTP_SIZEOFTXSDUCFGOFPCPARTITIONCONFIG                                                    [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXSDUSNV2HDLOFPCPARTITIONCONFIG                                                [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXSEMAPHORESOFPCPARTITIONCONFIG                                                [!IF "$numTxPduMaps > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFTXSTATEOFPCPARTITIONCONFIG                                                     [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_SIZEOFUPLAYERFCTSRXFCTPTROFPCPARTITIONCONFIG                                          STD_OFF
#define CANTP_SIZEOFUPLAYERFCTSTXFCTPTROFPCPARTITIONCONFIG                                          STD_OFF
#define CANTP_TXPDU2RXSDUINDOFPCPARTITIONCONFIG                                                    [!IF "$numTxPdu2RxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXPDU2TXSDUINDOFPCPARTITIONCONFIG                                                    [!IF "$numTxPdu2TxSdu > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXPDUMAPOFPCPARTITIONCONFIG                                                          [!IF "$numTxPduMaps > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXSDUCFGOFPCPARTITIONCONFIG                                                          [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXSDUSNV2HDLOFPCPARTITIONCONFIG                                                      [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXSEMAPHORESOFPCPARTITIONCONFIG                                                      [!IF "$numTxPduMaps > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_TXSTATEOFPCPARTITIONCONFIG                                                           [!IF "$numTxSdus > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

/* Min / Max / NoValue Macros */
#define CANTP_MIN_CALCBS                                                                            0u
#define CANTP_MAX_CALCBS                                                                            255u
#define CANTP_NO_RXPDU2RXSDUENDIDXOFRXPDUMAP                                                        255u
#define CANTP_NO_RXPDU2RXSDUPARTITIONIDXOFRXPDUMAP                                                  255u
#define CANTP_NO_RXPDU2RXSDUSTARTIDXOFRXPDUMAP                                                      255u
#define CANTP_NO_RXPDU2TXSDUENDIDXOFRXPDUMAP                                                        255u
#define CANTP_NO_RXPDU2TXSDUPARTITIONIDXOFRXPDUMAP                                                  255u
#define CANTP_NO_RXPDU2TXSDUSTARTIDXOFRXPDUMAP                                                      255u
#define CANTP_NO_RXPDUMAPIDXOFRXSDUCFG                                                              255u
#define CANTP_NO_TXPDUMAPIDXOFRXSDUCFG                                                              255u
#define CANTP_NO_TXSDUCFGIDXOFRXSDUCFG                                                              255u
#define CANTP_NO_RXNSDUHDLIDXOFRXSDUSNV2HDL                                                         255u
#define CANTP_NO_RXNSDUHDLPARTITIONIDXOFRXSDUSNV2HDL                                                255u
#define CANTP_NO_TXPDU2RXSDUENDIDXOFTXPDUMAP                                                        255u
#define CANTP_NO_TXPDU2RXSDUPARTITIONIDXOFTXPDUMAP                                                  255u
#define CANTP_NO_TXPDU2RXSDUSTARTIDXOFTXPDUMAP                                                      255u
#define CANTP_NO_TXPDU2TXSDUENDIDXOFTXPDUMAP                                                        255u
#define CANTP_NO_TXPDU2TXSDUPARTITIONIDXOFTXPDUMAP                                                  255u
#define CANTP_NO_TXPDU2TXSDUSTARTIDXOFTXPDUMAP                                                      255u
#define CANTP_NO_RXPDUMAPIDXOFTXSDUCFG                                                              255u
#define CANTP_NO_RXSDUCFGIDXOFTXSDUCFG                                                              255u
#define CANTP_NO_TXPDUMAPIDXOFTXSDUCFG                                                              255u
#define CANTP_NO_TXNSDUHDLIDXOFTXSDUSNV2HDL                                                         255u
#define CANTP_NO_TXNSDUHDLPARTITIONIDXOFTXSDUSNV2HDL                                                255u

/* Exists & Enum Value Macros */
#define CANTP_EXISTS_NORMAL_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP                                   STD_ON
#define CANTP_EXISTS_EXTENDED_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP                                [!IF "contains($canTpValues, 'CANTP_EXTENDED_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_MIXED11_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP                                 [!IF "contains($canTpValues, 'CANTP_MIXED11_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_NORMALFIXED_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP                             [!IF "contains($canTpValues, 'CANTP_NORMALFIXED_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_MIXED29_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP                                 [!IF "contains($canTpValues, 'CANTP_MIXED29_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CUSTOM_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP                                   STD_OFF
#define CANTP_EXISTS_CAN20_CANTYPEOFRXSDUCFG                                                       [!IF "contains($rxCanTypes, '|CAN20|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CANFD_CANTYPEOFRXSDUCFG                                                       [!IF "contains($rxCanTypes, '|CANFD|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_HALF_DUPLEX_CHANNELMODEOFRXSDUCFG                                             [!IF "contains($rxChannelModes, '|HALF_DUPLEX|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_FULL_DUPLEX_CHANNELMODEOFRXSDUCFG                                             [!IF "contains($rxChannelModes, '|FULL_DUPLEX|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_NORMAL_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG                                [!IF "contains($rxAddressFormats, '|NORMAL_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_EXTENDED_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG                              [!IF "contains($rxAddressFormats, '|EXTENDED_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_MIXED11_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG                               [!IF "contains($rxAddressFormats, '|MIXED11_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_NORMALFIXED_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG                           [!IF "contains($rxAddressFormats, '|NORMALFIXED_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_MIXED29_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG                               [!IF "contains($rxAddressFormats, '|MIXED29_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CUSTOM_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG                                 STD_OFF
#define CANTP_EXISTS_PHYSICAL_RXTATYPEOFRXSDUCFG                                                    [!IF "$hasPhysRx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_FUNCTIONAL_RXTATYPEOFRXSDUCFG                                                  [!IF "$hasFuncRx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CANFD_PHYSICAL_RXTATYPEOFRXSDUCFG                                              [!IF "$hasPhysRx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CANFD_FUNCTIONAL_RXTATYPEOFRXSDUCFG                                            [!IF "$hasFuncRx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CAN20_CANTYPEOFTXSDUCFG                                                       [!IF "contains($txCanTypes, '|CAN20|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CANFD_CANTYPEOFTXSDUCFG                                                       [!IF "contains($txCanTypes, '|CANFD|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_HALF_DUPLEX_CHANNELMODEOFTXSDUCFG                                             [!IF "contains($txChannelModes, '|HALF_DUPLEX|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_FULL_DUPLEX_CHANNELMODEOFTXSDUCFG                                             [!IF "contains($txChannelModes, '|FULL_DUPLEX|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_NORMAL_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG                                [!IF "contains($txAddressFormats, '|NORMAL_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_EXTENDED_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG                              [!IF "contains($txAddressFormats, '|EXTENDED_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_MIXED11_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG                               [!IF "contains($txAddressFormats, '|MIXED11_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_NORMALFIXED_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG                           [!IF "contains($txAddressFormats, '|NORMALFIXED_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_MIXED29_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG                               [!IF "contains($txAddressFormats, '|MIXED29_ADDRESSING|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CUSTOM_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG                                 STD_OFF
#define CANTP_EXISTS_PHYSICAL_TXTATYPEOFTXSDUCFG                                                    [!IF "$hasPhysTx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_FUNCTIONAL_TXTATYPEOFTXSDUCFG                                                  [!IF "$hasFuncTx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CANFD_PHYSICAL_TXTATYPEOFTXSDUCFG                                              [!IF "$hasPhysTx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_EXISTS_CANFD_FUNCTIONAL_TXTATYPEOFTXSDUCFG                                            [!IF "$hasFuncTx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define CANTP_NORMAL_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP                                          0x00u
[!IF "contains($rxCanTypes, '|CAN20|')"!][!//
#define CANTP_CAN20_CANTYPEOFRXSDUCFG                                                               0x00u
[!ENDIF!][!//
[!IF "contains($rxCanTypes, '|CANFD|')"!][!//
#define CANTP_CANFD_CANTYPEOFRXSDUCFG                                                               0x01u
[!ENDIF!][!//
[!IF "contains($rxChannelModes, '|HALF_DUPLEX|')"!][!//
#define CANTP_HALF_DUPLEX_CHANNELMODEOFRXSDUCFG 0x00u
[!ENDIF!][!//
#define CANTP_FULL_DUPLEX_CHANNELMODEOFRXSDUCFG                                                     0x01u
#define CANTP_NORMAL_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG                                        0x00u
[!IF "contains($rxAddressFormats, '|EXTENDED_ADDRESSING|')"!][!//
#define CANTP_EXTENDED_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG 0x01u
[!ENDIF!][!//
[!IF "contains($canTpValues, 'CANTP_EXTENDED_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP|')"!][!//
#define CANTP_EXTENDED_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP 0x01u
[!ENDIF!][!//
[!IF "contains($rxAddressFormats, '|MIXED11_ADDRESSING|')"!][!//
#define CANTP_MIXED11_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG 0x02u
[!ENDIF!][!//
[!IF "contains($canTpValues, 'CANTP_MIXED11_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP|')"!][!//
#define CANTP_MIXED11_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP 0x02u
[!ENDIF!][!//
[!IF "contains($rxAddressFormats, '|NORMALFIXED_ADDRESSING|')"!][!//
#define CANTP_NORMALFIXED_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG 0x03u
[!ENDIF!][!//
[!IF "contains($canTpValues, 'CANTP_NORMALFIXED_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP|')"!][!//
#define CANTP_NORMALFIXED_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP 0x03u
[!ENDIF!][!//
[!IF "contains($rxAddressFormats, '|MIXED29_ADDRESSING|')"!][!//
#define CANTP_MIXED29_ADDRESSING_RXADDRESSINGFORMATOFRXSDUCFG 0x04u
[!ENDIF!][!//
[!IF "contains($canTpValues, 'CANTP_MIXED29_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP|')"!][!//
#define CANTP_MIXED29_ADDRESSING_ADDRESSINGFORMATOFRXPDUMAP 0x04u
[!ENDIF!][!//
#define CANTP_PHYSICAL_RXTATYPEOFRXSDUCFG                                                           0x00u
#define CANTP_FUNCTIONAL_RXTATYPEOFRXSDUCFG                                                         0x01u
#define CANTP_CANFD_PHYSICAL_RXTATYPEOFRXSDUCFG                                                     0x00u
#define CANTP_CANFD_FUNCTIONAL_RXTATYPEOFRXSDUCFG                                                   0x01u
[!IF "contains($txCanTypes, '|CAN20|')"!][!//
#define CANTP_CAN20_CANTYPEOFTXSDUCFG                                                               0x00u
[!ENDIF!][!//
[!IF "contains($txCanTypes, '|CANFD|')"!][!//
#define CANTP_CANFD_CANTYPEOFTXSDUCFG                                                               0x01u
[!ENDIF!][!//
[!IF "contains($txChannelModes, '|HALF_DUPLEX|')"!][!//
#define CANTP_HALF_DUPLEX_CHANNELMODEOFTXSDUCFG 0x00u
[!ENDIF!][!//
#define CANTP_FULL_DUPLEX_CHANNELMODEOFTXSDUCFG                                                     0x01u
#define CANTP_NORMAL_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG                                        0x00u
[!IF "contains($txAddressFormats, '|EXTENDED_ADDRESSING|')"!][!//
#define CANTP_EXTENDED_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG 0x01u
[!ENDIF!][!//
[!IF "contains($txAddressFormats, '|MIXED11_ADDRESSING|')"!][!//
#define CANTP_MIXED11_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG 0x02u
[!ENDIF!][!//
[!IF "contains($txAddressFormats, '|NORMALFIXED_ADDRESSING|')"!][!//
#define CANTP_NORMALFIXED_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG 0x03u
[!ENDIF!][!//
[!IF "contains($txAddressFormats, '|MIXED29_ADDRESSING|')"!][!//
#define CANTP_MIXED29_ADDRESSING_TXADDRESSINGFORMATOFTXSDUCFG 0x04u
[!ENDIF!][!//
#define CANTP_PHYSICAL_TXTATYPEOFTXSDUCFG                                                           0x00u
#define CANTP_CANFD_PHYSICAL_TXTATYPEOFTXSDUCFG                                                     0x00u

/* ISDEF Macros */
#define CANTP_ISDEF_PCPARTITIONCONFIGIDXOFPARTITIONIDENTIFIERS                                      STD_OFF
#define CANTP_ISDEF_PARTITIONSNVOFPARTITIONIDENTIFIERS                                              STD_OFF
#define CANTP_ISDEF_RXPDU2RXSDUIND                                                                 [!IF "$numRxPdu2RxSdu = 1"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_ISDEF_RXPDU2TXSDUIND                                                                 [!IF "$numRxPdu2TxSdu = 1"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_ISDEF_ADDRESSINGFORMATOFRXPDUMAP                                                     [!IF "contains($canTpVariableFields, '|AddressingFormatOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_GENERICCONNECTIONOFRXPDUMAP                                                     STD_ON
#define CANTP_ISDEF_PDUMETADATAOFRXPDUMAP                                                           STD_ON
#define CANTP_ISDEF_RXPDU2RXSDUENDIDXOFRXPDUMAP                                                    [!IF "contains($canTpVariableFields, '|RxPdu2RxSduEndIdxOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDU2RXSDUPARTITIONIDXOFRXPDUMAP                                              [!IF "contains($canTpVariableFields, '|RxPdu2RxSduPartitionIdxOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDU2RXSDUSTARTIDXOFRXPDUMAP                                                  [!IF "contains($canTpVariableFields, '|RxPdu2RxSduStartIdxOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDU2RXSDUUSEDOFRXPDUMAP                                                      [!IF "contains($canTpVariableFields, '|RxPdu2RxSduUsedOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDU2TXSDUENDIDXOFRXPDUMAP                                                    [!IF "contains($canTpVariableFields, '|RxPdu2TxSduEndIdxOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDU2TXSDUPARTITIONIDXOFRXPDUMAP                                              [!IF "contains($canTpVariableFields, '|RxPdu2TxSduPartitionIdxOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDU2TXSDUSTARTIDXOFRXPDUMAP                                                  [!IF "contains($canTpVariableFields, '|RxPdu2TxSduStartIdxOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDU2TXSDUUSEDOFRXPDUMAP                                                      [!IF "contains($canTpVariableFields, '|RxPdu2TxSduUsedOfRxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_BLOCKSIZEOFRXSDUCFG                                                            [!IF "contains($canTpVariableFields, '|BlockSizeOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_CANTYPEOFRXSDUCFG                                                              [!IF "contains($canTpVariableFields, '|CanTypeOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_CHANNELMODEOFRXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|ChannelModeOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_GENERICCONNECTIONOFRXSDUCFG                                                     STD_ON
#define CANTP_ISDEF_LOLAYERTXFCPDUIDOFRXSDUCFG                                                     [!IF "contains($canTpVariableFields, '|LoLayerTxFcPduIdOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_NAROFRXSDUCFG                                                                  [!IF "contains($canTpVariableFields, '|NArOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_NBROFRXSDUCFG                                                                  [!IF "contains($canTpVariableFields, '|NBrOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_NCROFRXSDUCFG                                                                  [!IF "contains($canTpVariableFields, '|NCrOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_PDURRXSDUIDOFRXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|PduRRxSduIdOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXADDRESSOFRXSDUCFG                                                            [!IF "contains($canTpVariableFields, '|RxAddressOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXADDRESSINGFORMATOFRXSDUCFG                                                   [!IF "contains($canTpVariableFields, '|RxAddressingFormatOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXMAXPAYLOADLENGTHOFRXSDUCFG                                                   [!IF "contains($canTpVariableFields, '|RxMaxPayloadLengthOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPADDINGACTIVATIONOFRXSDUCFG                                                  [!IF "contains($canTpVariableFields, '|RxPaddingActivationOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDUIDOFRXSDUCFG                                                              [!IF "contains($canTpVariableFields, '|RxPduIdOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDUMAPIDXOFRXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|RxPduMapIdxOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDUMAPUSEDOFRXSDUCFG                                                         [!IF "contains($canTpVariableFields, '|RxPduMapUsedOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXTATYPEOFRXSDUCFG                                                             [!IF "contains($canTpVariableFields, '|RxTaTypeOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXWFTMAXOFRXSDUCFG                                                             [!IF "contains($canTpVariableFields, '|RxWftMaxOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_STMINOFRXSDUCFG                                                                [!IF "contains($canTpVariableFields, '|STminOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_SDUMETADATALENGTHOFRXSDUCFG                                                     STD_ON
#define CANTP_ISDEF_TXFCADDRESSOFRXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|TxFcAddressOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXFCPDUCONFIRMATIONPDUIDOFRXSDUCFG                                             [!IF "contains($canTpVariableFields, '|TxFcPduConfirmationPduIdOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDUMAPIDXOFRXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|TxPduMapIdxOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDUMAPUSEDOFRXSDUCFG                                                         [!IF "contains($canTpVariableFields, '|TxPduMapUsedOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXSDUCFGIDXOFRXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|TxSduCfgIdxOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXSDUCFGUSEDOFRXSDUCFG                                                         [!IF "contains($canTpVariableFields, '|TxSduCfgUsedOfRxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXNSDUHDLIDXOFRXSDUSNV2HDL                                                      STD_OFF
#define CANTP_ISDEF_RXNSDUHDLPARTITIONIDXOFRXSDUSNV2HDL                                             STD_ON
#define CANTP_ISDEF_RXNSDUHDLUSEDOFRXSDUSNV2HDL                                                     STD_ON
#define CANTP_ISDEF_TXPDU2RXSDUIND                                                                 [!IF "$numTxPdu2RxSdu = 1"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_ISDEF_TXPDU2TXSDUIND                                                                 [!IF "$numTxPdu2TxSdu = 1"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANTP_ISDEF_CANIDOFTXPDUMAP                                                                [!IF "contains($canTpVariableFields, '|CanIdOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_MASKOFTXPDUMAP                                                                 [!IF "contains($canTpVariableFields, '|MaskOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDU2RXSDUENDIDXOFTXPDUMAP                                                    [!IF "contains($canTpVariableFields, '|TxPdu2RxSduEndIdxOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDU2RXSDUPARTITIONIDXOFTXPDUMAP                                              [!IF "contains($canTpVariableFields, '|TxPdu2RxSduPartitionIdxOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDU2RXSDUSTARTIDXOFTXPDUMAP                                                  [!IF "contains($canTpVariableFields, '|TxPdu2RxSduStartIdxOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDU2RXSDUUSEDOFTXPDUMAP                                                      [!IF "contains($canTpVariableFields, '|TxPdu2RxSduUsedOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDU2TXSDUENDIDXOFTXPDUMAP                                                    [!IF "contains($canTpVariableFields, '|TxPdu2TxSduEndIdxOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDU2TXSDUPARTITIONIDXOFTXPDUMAP                                              [!IF "contains($canTpVariableFields, '|TxPdu2TxSduPartitionIdxOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDU2TXSDUSTARTIDXOFTXPDUMAP                                                  [!IF "contains($canTpVariableFields, '|TxPdu2TxSduStartIdxOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDU2TXSDUUSEDOFTXPDUMAP                                                      [!IF "contains($canTpVariableFields, '|TxPdu2TxSduUsedOfTxPduMap|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_CANTYPEOFTXSDUCFG                                                              [!IF "contains($canTpVariableFields, '|CanTypeOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_CHANNELMODEOFTXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|ChannelModeOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_LOLAYERTXPDUIDOFTXSDUCFG                                                       [!IF "contains($canTpVariableFields, '|LoLayerTxPduIdOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_NASOFTXSDUCFG                                                                  [!IF "contains($canTpVariableFields, '|NAsOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_NBSOFTXSDUCFG                                                                  [!IF "contains($canTpVariableFields, '|NBsOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_NCSOFTXSDUCFG                                                                  [!IF "contains($canTpVariableFields, '|NCsOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_PDURTXSDUIDOFTXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|PduRTxSduIdOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXFCADDRESSOFTXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|RxFcAddressOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXFCPDUIDOFTXSDUCFG                                                            [!IF "contains($canTpVariableFields, '|RxFcPduIdOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDUMAPIDXOFTXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|RxPduMapIdxOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXPDUMAPUSEDOFTXSDUCFG                                                         [!IF "contains($canTpVariableFields, '|RxPduMapUsedOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXSDUCFGIDXOFTXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|RxSduCfgIdxOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_RXSDUCFGUSEDOFTXSDUCFG                                                         [!IF "contains($canTpVariableFields, '|RxSduCfgUsedOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_SDUMETADATALENGTHOFTXSDUCFG                                                     STD_ON
#define CANTP_ISDEF_TRANSMITCANCELLATIONOFTXSDUCFG                                                 [!IF "contains($canTpVariableFields, '|TransmitCancellationOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXADDRESSOFTXSDUCFG                                                            [!IF "contains($canTpVariableFields, '|TxAddressOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXADDRESSINGFORMATOFTXSDUCFG                                                   [!IF "contains($canTpVariableFields, '|TxAddressingFormatOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXMAXPAYLOADLENGTHOFTXSDUCFG                                                   [!IF "contains($canTpVariableFields, '|TxMaxPayloadLengthOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPADDINGACTIVATIONOFTXSDUCFG                                                  [!IF "contains($canTpVariableFields, '|TxPaddingActivationOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDUCONFIRMATIONPDUIDOFTXSDUCFG                                               [!IF "contains($canTpVariableFields, '|TxPduConfirmationPduIdOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDUMAPIDXOFTXSDUCFG                                                          [!IF "contains($canTpVariableFields, '|TxPduMapIdxOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXPDUMAPUSEDOFTXSDUCFG                                                         [!IF "contains($canTpVariableFields, '|TxPduMapUsedOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXTATYPEOFTXSDUCFG                                                             [!IF "contains($canTpVariableFields, '|TxTaTypeOfTxSduCfg|')"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#define CANTP_ISDEF_TXNSDUHDLIDXOFTXSDUSNV2HDL                                                      STD_ON
#define CANTP_ISDEF_TXNSDUHDLPARTITIONIDXOFTXSDUSNV2HDL                                             STD_ON
#define CANTP_ISDEF_TXNSDUHDLUSEDOFTXSDUSNV2HDL                                                     STD_ON
#define CANTP_ISDEF_PCPARTITIONCONFIGOFPCCONFIG                                                     STD_ON
#define CANTP_ISDEF_PARTITIONIDENTIFIERSOFPCCONFIG                                                  STD_ON
#define CANTP_ISDEF_CALCBSOFPCPARTITIONCONFIG                                                       STD_ON
#define CANTP_ISDEF_RXPDU2RXSDUINDOFPCPARTITIONCONFIG                                               STD_ON
#define CANTP_ISDEF_RXPDU2TXSDUINDOFPCPARTITIONCONFIG                                               STD_ON
#define CANTP_ISDEF_RXPDUMAPOFPCPARTITIONCONFIG                                                     STD_ON
#define CANTP_ISDEF_RXSDUCFGOFPCPARTITIONCONFIG                                                     STD_ON
#define CANTP_ISDEF_RXSDUSNV2HDLOFPCPARTITIONCONFIG                                                 STD_ON
#define CANTP_ISDEF_RXSTATEOFPCPARTITIONCONFIG                                                      STD_ON
#define CANTP_ISDEF_TXPDU2RXSDUINDOFPCPARTITIONCONFIG                                               STD_ON
#define CANTP_ISDEF_TXPDU2TXSDUINDOFPCPARTITIONCONFIG                                               STD_ON
#define CANTP_ISDEF_TXPDUMAPOFPCPARTITIONCONFIG                                                     STD_ON
#define CANTP_ISDEF_TXSDUCFGOFPCPARTITIONCONFIG                                                     STD_ON
#define CANTP_ISDEF_TXSDUSNV2HDLOFPCPARTITIONCONFIG                                                 STD_ON
#define CANTP_ISDEF_TXSEMAPHORESOFPCPARTITIONCONFIG                                                 STD_ON
#define CANTP_ISDEF_TXSTATEOFPCPARTITIONCONFIG                                                      STD_ON

/* EQ2 Constant Macros */
#define CANTP_EQ2_PCPARTITIONCONFIGIDXOFPARTITIONIDENTIFIERS
#define CANTP_EQ2_PARTITIONSNVOFPARTITIONIDENTIFIERS
#define CANTP_EQ2_RXPDU2RXSDUIND                                                                   [!IF "$numRxPdu2RxSdu = 1"!][!"text:split($rxPdu2RxSdu, '|')[1]"!][!ENDIF!]
#define CANTP_EQ2_RXPDU2TXSDUIND                                                                   [!IF "$numRxPdu2TxSdu = 1"!][!"text:split($rxPdu2TxSdu, '|')[1]"!][!ENDIF!]
#define CANTP_EQ2_ADDRESSINGFORMATOFRXPDUMAP                                                       [!IF "not(contains($canTpVariableFields, '|AddressingFormatOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~AddressingFormatOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_GENERICCONNECTIONOFRXPDUMAP                                                       FALSE
#define CANTP_EQ2_PDUMETADATAOFRXPDUMAP                                                             FALSE
#define CANTP_EQ2_RXPDU2RXSDUENDIDXOFRXPDUMAP                                                      [!IF "not(contains($canTpVariableFields, '|RxPdu2RxSduEndIdxOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~RxPdu2RxSduEndIdxOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDU2RXSDUPARTITIONIDXOFRXPDUMAP                                                [!IF "not(contains($canTpVariableFields, '|RxPdu2RxSduPartitionIdxOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~RxPdu2RxSduPartitionIdxOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDU2RXSDUSTARTIDXOFRXPDUMAP                                                    [!IF "not(contains($canTpVariableFields, '|RxPdu2RxSduStartIdxOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~RxPdu2RxSduStartIdxOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDU2RXSDUUSEDOFRXPDUMAP                                                        [!IF "not(contains($canTpVariableFields, '|RxPdu2RxSduUsedOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~RxPdu2RxSduUsedOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDU2TXSDUENDIDXOFRXPDUMAP                                                      [!IF "not(contains($canTpVariableFields, '|RxPdu2TxSduEndIdxOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~RxPdu2TxSduEndIdxOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDU2TXSDUPARTITIONIDXOFRXPDUMAP                                                [!IF "not(contains($canTpVariableFields, '|RxPdu2TxSduPartitionIdxOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~RxPdu2TxSduPartitionIdxOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDU2TXSDUSTARTIDXOFRXPDUMAP                                                    [!IF "not(contains($canTpVariableFields, '|RxPdu2TxSduStartIdxOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~RxPdu2TxSduStartIdxOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDU2TXSDUUSEDOFRXPDUMAP                                                        [!IF "not(contains($canTpVariableFields, '|RxPdu2TxSduUsedOfRxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~RxPdu2TxSduUsedOfRxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_BLOCKSIZEOFRXSDUCFG                                                              [!IF "not(contains($canTpVariableFields, '|BlockSizeOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~BlockSizeOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_CANTYPEOFRXSDUCFG                                                                [!IF "not(contains($canTpVariableFields, '|CanTypeOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~CanTypeOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_CHANNELMODEOFRXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|ChannelModeOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~ChannelModeOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_GENERICCONNECTIONOFRXSDUCFG                                                       FALSE
#define CANTP_EQ2_LOLAYERTXFCPDUIDOFRXSDUCFG                                                       [!IF "not(contains($canTpVariableFields, '|LoLayerTxFcPduIdOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~LoLayerTxFcPduIdOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_NAROFRXSDUCFG                                                                    [!IF "not(contains($canTpVariableFields, '|NArOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~NArOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_NBROFRXSDUCFG                                                                    [!IF "not(contains($canTpVariableFields, '|NBrOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~NBrOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_NCROFRXSDUCFG                                                                    [!IF "not(contains($canTpVariableFields, '|NCrOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~NCrOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_PDURRXSDUIDOFRXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|PduRRxSduIdOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~PduRRxSduIdOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXADDRESSOFRXSDUCFG                                                              [!IF "not(contains($canTpVariableFields, '|RxAddressOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxAddressOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXADDRESSINGFORMATOFRXSDUCFG                                                     [!IF "not(contains($canTpVariableFields, '|RxAddressingFormatOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxAddressingFormatOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXMAXPAYLOADLENGTHOFRXSDUCFG                                                     [!IF "not(contains($canTpVariableFields, '|RxMaxPayloadLengthOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxMaxPayloadLengthOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPADDINGACTIVATIONOFRXSDUCFG                                                    [!IF "not(contains($canTpVariableFields, '|RxPaddingActivationOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxPaddingActivationOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDUIDOFRXSDUCFG                                                                [!IF "not(contains($canTpVariableFields, '|RxPduIdOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxPduIdOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDUMAPIDXOFRXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|RxPduMapIdxOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxPduMapIdxOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDUMAPUSEDOFRXSDUCFG                                                           [!IF "not(contains($canTpVariableFields, '|RxPduMapUsedOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxPduMapUsedOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXTATYPEOFRXSDUCFG                                                               [!IF "not(contains($canTpVariableFields, '|RxTaTypeOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxTaTypeOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXWFTMAXOFRXSDUCFG                                                               [!IF "not(contains($canTpVariableFields, '|RxWftMaxOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxWftMaxOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_STMINOFRXSDUCFG                                                                  [!IF "not(contains($canTpVariableFields, '|STminOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~STminOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_SDUMETADATALENGTHOFRXSDUCFG                                                       0u
#define CANTP_EQ2_TXFCADDRESSOFRXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|TxFcAddressOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxFcAddressOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXFCPDUCONFIRMATIONPDUIDOFRXSDUCFG                                               [!IF "not(contains($canTpVariableFields, '|TxFcPduConfirmationPduIdOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxFcPduConfirmationPduIdOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDUMAPIDXOFRXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|TxPduMapIdxOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxPduMapIdxOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDUMAPUSEDOFRXSDUCFG                                                           [!IF "not(contains($canTpVariableFields, '|TxPduMapUsedOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxPduMapUsedOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXSDUCFGIDXOFRXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|TxSduCfgIdxOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxSduCfgIdxOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXSDUCFGUSEDOFRXSDUCFG                                                           [!IF "not(contains($canTpVariableFields, '|TxSduCfgUsedOfRxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxSduCfgUsedOfRxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXNSDUHDLIDXOFRXSDUSNV2HDL
#define CANTP_EQ2_RXNSDUHDLPARTITIONIDXOFRXSDUSNV2HDL                                               0u
#define CANTP_EQ2_RXNSDUHDLUSEDOFRXSDUSNV2HDL                                                       TRUE
#define CANTP_EQ2_TXPDU2RXSDUIND                                                                   [!IF "$numTxPdu2RxSdu = 1"!][!"text:split($txPdu2RxSdu, '|')[1]"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2TXSDUIND                                                                   [!IF "$numTxPdu2TxSdu = 1"!][!"text:split($txPdu2TxSdu, '|')[1]"!][!ENDIF!]
#define CANTP_EQ2_CANIDOFTXPDUMAP                                                                  [!IF "not(contains($canTpVariableFields, '|CanIdOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~CanIdOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_MASKOFTXPDUMAP                                                                   [!IF "not(contains($canTpVariableFields, '|MaskOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~MaskOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2RXSDUENDIDXOFTXPDUMAP                                                      [!IF "not(contains($canTpVariableFields, '|TxPdu2RxSduEndIdxOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~TxPdu2RxSduEndIdxOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2RXSDUPARTITIONIDXOFTXPDUMAP                                                [!IF "not(contains($canTpVariableFields, '|TxPdu2RxSduPartitionIdxOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~TxPdu2RxSduPartitionIdxOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2RXSDUSTARTIDXOFTXPDUMAP                                                    [!IF "not(contains($canTpVariableFields, '|TxPdu2RxSduStartIdxOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~TxPdu2RxSduStartIdxOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2RXSDUUSEDOFTXPDUMAP                                                        [!IF "not(contains($canTpVariableFields, '|TxPdu2RxSduUsedOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~TxPdu2RxSduUsedOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2TXSDUENDIDXOFTXPDUMAP                                                      [!IF "not(contains($canTpVariableFields, '|TxPdu2TxSduEndIdxOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~TxPdu2TxSduEndIdxOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2TXSDUPARTITIONIDXOFTXPDUMAP                                                [!IF "not(contains($canTpVariableFields, '|TxPdu2TxSduPartitionIdxOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~TxPdu2TxSduPartitionIdxOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2TXSDUSTARTIDXOFTXPDUMAP                                                    [!IF "not(contains($canTpVariableFields, '|TxPdu2TxSduStartIdxOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~TxPdu2TxSduStartIdxOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDU2TXSDUUSEDOFTXPDUMAP                                                        [!IF "not(contains($canTpVariableFields, '|TxPdu2TxSduUsedOfTxPduMap|'))"!][!"substring-before(substring-after($canTpValues, '~TxPdu2TxSduUsedOfTxPduMap:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_CANTYPEOFTXSDUCFG                                                                [!IF "not(contains($canTpVariableFields, '|CanTypeOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~CanTypeOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_CHANNELMODEOFTXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|ChannelModeOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~ChannelModeOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_LOLAYERTXPDUIDOFTXSDUCFG                                                         [!IF "not(contains($canTpVariableFields, '|LoLayerTxPduIdOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~LoLayerTxPduIdOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_NASOFTXSDUCFG                                                                    [!IF "not(contains($canTpVariableFields, '|NAsOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~NAsOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_NBSOFTXSDUCFG                                                                    [!IF "not(contains($canTpVariableFields, '|NBsOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~NBsOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_NCSOFTXSDUCFG                                                                    [!IF "not(contains($canTpVariableFields, '|NCsOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~NCsOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_PDURTXSDUIDOFTXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|PduRTxSduIdOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~PduRTxSduIdOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXFCADDRESSOFTXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|RxFcAddressOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxFcAddressOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXFCPDUIDOFTXSDUCFG                                                              [!IF "not(contains($canTpVariableFields, '|RxFcPduIdOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxFcPduIdOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDUMAPIDXOFTXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|RxPduMapIdxOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxPduMapIdxOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXPDUMAPUSEDOFTXSDUCFG                                                           [!IF "not(contains($canTpVariableFields, '|RxPduMapUsedOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxPduMapUsedOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXSDUCFGIDXOFTXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|RxSduCfgIdxOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxSduCfgIdxOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_RXSDUCFGUSEDOFTXSDUCFG                                                           [!IF "not(contains($canTpVariableFields, '|RxSduCfgUsedOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~RxSduCfgUsedOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_SDUMETADATALENGTHOFTXSDUCFG                                                       0u
#define CANTP_EQ2_TRANSMITCANCELLATIONOFTXSDUCFG                                                   [!IF "not(contains($canTpVariableFields, '|TransmitCancellationOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TransmitCancellationOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXADDRESSOFTXSDUCFG                                                              [!IF "not(contains($canTpVariableFields, '|TxAddressOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxAddressOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXADDRESSINGFORMATOFTXSDUCFG                                                     [!IF "not(contains($canTpVariableFields, '|TxAddressingFormatOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxAddressingFormatOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXMAXPAYLOADLENGTHOFTXSDUCFG                                                     [!IF "not(contains($canTpVariableFields, '|TxMaxPayloadLengthOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxMaxPayloadLengthOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPADDINGACTIVATIONOFTXSDUCFG                                                    [!IF "not(contains($canTpVariableFields, '|TxPaddingActivationOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxPaddingActivationOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDUCONFIRMATIONPDUIDOFTXSDUCFG                                                 [!IF "not(contains($canTpVariableFields, '|TxPduConfirmationPduIdOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxPduConfirmationPduIdOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDUMAPIDXOFTXSDUCFG                                                            [!IF "not(contains($canTpVariableFields, '|TxPduMapIdxOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxPduMapIdxOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXPDUMAPUSEDOFTXSDUCFG                                                           [!IF "not(contains($canTpVariableFields, '|TxPduMapUsedOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxPduMapUsedOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXTATYPEOFTXSDUCFG                                                               [!IF "not(contains($canTpVariableFields, '|TxTaTypeOfTxSduCfg|'))"!][!"substring-before(substring-after($canTpValues, '~TxTaTypeOfTxSduCfg:0='), '|')"!][!ENDIF!]
#define CANTP_EQ2_TXNSDUHDLIDXOFTXSDUSNV2HDL                                                        0u
#define CANTP_EQ2_TXNSDUHDLPARTITIONIDXOFTXSDUSNV2HDL                                               0u
#define CANTP_EQ2_TXNSDUHDLUSEDOFTXSDUSNV2HDL                                                       TRUE
#define CANTP_EQ2_PCPARTITIONCONFIGOFPCCONFIG                                                       CanTp_PCPartitionConfig
#define CANTP_EQ2_PARTITIONIDENTIFIERSOFPCCONFIG                                                    CanTp_PartitionIdentifiers
#define CANTP_EQ2_CALCBSOFPCPARTITIONCONFIG                                                         CanTp_CalcBS
#define CANTP_EQ2_RXPDU2RXSDUINDOFPCPARTITIONCONFIG                                                 CanTp_RxPdu2RxSduInd
#define CANTP_EQ2_RXPDU2TXSDUINDOFPCPARTITIONCONFIG                                                 CanTp_RxPdu2TxSduInd
#define CANTP_EQ2_RXPDUMAPOFPCPARTITIONCONFIG                                                       CanTp_RxPduMap
#define CANTP_EQ2_RXSDUCFGOFPCPARTITIONCONFIG                                                       CanTp_RxSduCfg
#define CANTP_EQ2_RXSDUSNV2HDLOFPCPARTITIONCONFIG                                                   CanTp_RxSduSnv2Hdl
#define CANTP_EQ2_RXSTATEOFPCPARTITIONCONFIG                                                        CanTp_RxState
#define CANTP_EQ2_TXPDU2RXSDUINDOFPCPARTITIONCONFIG                                                 CanTp_TxPdu2RxSduInd
#define CANTP_EQ2_TXPDU2TXSDUINDOFPCPARTITIONCONFIG                                                 CanTp_TxPdu2TxSduInd
#define CANTP_EQ2_TXPDUMAPOFPCPARTITIONCONFIG                                                       CanTp_TxPduMap
#define CANTP_EQ2_TXSDUCFGOFPCPARTITIONCONFIG                                                       CanTp_TxSduCfg
#define CANTP_EQ2_TXSDUSNV2HDLOFPCPARTITIONCONFIG                                                   CanTp_TxSduSnv2Hdl
#define CANTP_EQ2_TXSEMAPHORESOFPCPARTITIONCONFIG                                                   CanTp_TxSemaphores
#define CANTP_EQ2_TXSTATEOFPCPARTITIONCONFIG                                                        CanTp_TxState

#define CanTp_Config_Ptr                                                                            NULL_PTR
#define CanTp_Config                                                                                NULL_PTR
#define CANTP_CHECK_INIT_POINTER                                                                    STD_OFF
#define CANTP_FINAL_MAGIC_NUMBER                                                                    0x231Eu
#define CANTP_INDIVIDUAL_POSTBUILD                                                                  STD_OFF
#define CANTP_INIT_DATA                                                                             CANTP_CONST
#define CANTP_INIT_DATA_HASH_CODE                                                                   835452236
#define CANTP_USE_ECUM_BSW_ERROR_HOOK                                                               STD_OFF
#define CANTP_USE_INIT_POINTER                                                                      STD_OFF
#define CanTp_PartitionIndexOfCSLForCanTpSinglePartitionMemory                                      0u

/* CSL PCConfig / PCPartitionConfig Accessors */
#define CanTp_GetPartitionIdentifiersOfPCConfig()                                                   CanTp_PartitionIdentifiers
#define CanTp_GetSizeOfPartitionIdentifiersOfPCConfig()                                             1u
#define CanTp_GetCalcBSOfPCPartitionConfig(partitionIndex)                                         [!IF "$numRxSdus > 0"!]CanTp_CalcBS[!ELSE!]NULL_PTR[!ENDIF!]
#define CanTp_GetCompatibilityVersionOfPCPartitionConfig(partitionIndex)                            822854u
#define CanTp_GetRxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)                                  CanTp_RxPdu2RxSduInd
#define CanTp_GetRxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)                                  CanTp_RxPdu2TxSduInd
#define CanTp_GetRxPduMapOfPCPartitionConfig()                                                      CanTp_RxPduMap
#define CanTp_GetRxSduCfgOfPCPartitionConfig(partitionIndex)                                        CanTp_RxSduCfg
#define CanTp_GetRxSduSnv2HdlOfPCPartitionConfig()                                                  CanTp_RxSduSnv2Hdl
#define CanTp_GetRxStateOfPCPartitionConfig(partitionIndex)                                        [!IF "$numRxSdus > 0"!]CanTp_RxState[!ELSE!]NULL_PTR[!ENDIF!]
#define CanTp_GetSizeOfCalcBSOfPCPartitionConfig(partitionIndex)                                   [!"num:i($numRxSdus)"!]u
#define CanTp_GetSizeOfRxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)                           [!"num:i($numRxPdu2RxSdu)"!]u
#define CanTp_GetSizeOfRxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)                           [!"num:i($numRxPdu2TxSdu)"!]u
#define CanTp_GetSizeOfRxPduMapOfPCPartitionConfig()                                               [!"num:i($numRxNPdus)"!]u
#define CanTp_GetSizeOfRxSduCfgOfPCPartitionConfig(partitionIndex)                                 [!"num:i($numRxSdus)"!]u
#define CanTp_GetSizeOfRxSduSnv2HdlOfPCPartitionConfig()                                           [!"num:i($numRxSdus)"!]u
#define CanTp_GetSizeOfRxStateOfPCPartitionConfig(partitionIndex)                                  [!"num:i($numRxSdus)"!]u
#define CanTp_GetSizeOfTxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)                           [!"num:i($numTxPdu2RxSdu)"!]u
#define CanTp_GetSizeOfTxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)                           [!"num:i($numTxPdu2TxSdu)"!]u
#define CanTp_GetSizeOfTxPduMapOfPCPartitionConfig()                                               [!"num:i($numTxPduMaps)"!]u
#define CanTp_GetSizeOfTxSduCfgOfPCPartitionConfig(partitionIndex)                                 [!"num:i($numTxSdus)"!]u
#define CanTp_GetSizeOfTxSduSnv2HdlOfPCPartitionConfig()                                           [!"num:i($numTxSdus)"!]u
#define CanTp_GetSizeOfTxSemaphoresOfPCPartitionConfig(partitionIndex)                             [!"num:i($numTxPduMaps)"!]u
#define CanTp_GetSizeOfTxStateOfPCPartitionConfig(partitionIndex)                                  [!"num:i($numTxSdus)"!]u
#define CanTp_GetTxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)                                  CanTp_TxPdu2RxSduInd
#define CanTp_GetTxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)                                  CanTp_TxPdu2TxSduInd
#define CanTp_GetTxPduMapOfPCPartitionConfig()                                                      CanTp_TxPduMap
#define CanTp_GetTxSduCfgOfPCPartitionConfig(partitionIndex)                                        CanTp_TxSduCfg
#define CanTp_GetTxSduSnv2HdlOfPCPartitionConfig()                                                  CanTp_TxSduSnv2Hdl
#define CanTp_GetTxSemaphoresOfPCPartitionConfig(partitionIndex)                                   [!IF "$numTxPduMaps > 0"!]CanTp_TxSemaphores[!ELSE!]NULL_PTR[!ENDIF!]
#define CanTp_GetTxStateOfPCPartitionConfig(partitionIndex)                                        [!IF "$numTxSdus > 0"!]CanTp_TxState[!ELSE!]NULL_PTR[!ENDIF!]

/* CSL Data Getters */
#define CanTp_GetCalcBS(Index, partitionIndex)                                                      (CanTp_GetCalcBSOfPCPartitionConfig(partitionIndex)[(Index)])
#define CanTp_GetPCPartitionConfigIdxOfPartitionIdentifiers(Index)                                  (CanTp_GetPartitionIdentifiersOfPCConfig()[(Index)].PCPartitionConfigIdxOfPartitionIdentifiers)
#define CanTp_GetPartitionSNVOfPartitionIdentifiers(Index)                                          (CanTp_GetPartitionIdentifiersOfPCConfig()[(Index)].PartitionSNVOfPartitionIdentifiers)
#define CanTp_GetRxPdu2RxSduInd(Index, partitionIndex)                                             [!IF "$numRxPdu2RxSdu > 1"!](CanTp_GetRxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)[(Index)])[!ELSE!][!IF "$numRxPdu2RxSdu = 1"!][!"text:split($rxPdu2RxSdu, '|')[1]"!][!ELSE!]0u[!ENDIF!][!ENDIF!]
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'AddressingFormat'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2RxSduEndIdx'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2RxSduPartitionIdx'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2RxSduStartIdx'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2TxSduEndIdx'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2TxSduPartitionIdx'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2TxSduStartIdx'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'BlockSize'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'CanType'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'ChannelMode'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'LoLayerTxFcPduId'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'NAr'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'NBr'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'NCr'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'PduRRxSduId'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxAddress'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxAddressingFormat'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxMaxPayloadLength'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxPaddingActivation'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxPduId'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxPduMapIdx'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxTaType'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxWftMax'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'STmin'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'TxFcAddress'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'TxFcPduConfirmationPduId'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'TxPduMapIdx'", "phase" = "'stored'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'TxSduCfgIdx'", "phase" = "'stored'"!][!//
#define CanTp_GetRxNSduHdlIdxOfRxSduSnv2Hdl(Index)                                                 [!IF "$numRxSdus > 1"!](CanTp_GetRxSduSnv2HdlOfPCPartitionConfig()[(Index)].RxNSduHdlIdxOfRxSduSnv2Hdl)[!ELSE!]0u[!ENDIF!]
#define CanTp_GetRxState(Index, partitionIndex)                                                     (CanTp_GetRxStateOfPCPartitionConfig(partitionIndex)[(Index)])
#define CanTp_GetTxSemaphores(Index, partitionIndex)                                                (CanTp_GetTxSemaphoresOfPCPartitionConfig(partitionIndex)[(Index)])
#define CanTp_GetTxState(Index, partitionIndex)                                                     (CanTp_GetTxStateOfPCPartitionConfig(partitionIndex)[(Index)])
#define CanTp_GetCompatibilityVersion(partitionIndex)                                               CanTp_GetCompatibilityVersionOfPCPartitionConfig(partitionIndex)
#define CanTp_GetRxPdu2TxSduInd(Index, partitionIndex)                                             [!IF "$numRxPdu2TxSdu > 1"!](CanTp_GetRxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)[(Index)])[!ELSE!][!IF "$numRxPdu2TxSdu = 1"!][!"text:split($rxPdu2TxSdu, '|')[1]"!][!ELSE!]0u[!ENDIF!][!ENDIF!]
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'AddressingFormat'", "phase" = "'constant'"!][!//
#define CanTp_IsGenericConnectionOfRxPduMap(Index)                                                  (((FALSE)) != FALSE)
#define CanTp_IsPduMetadataOfRxPduMap(Index)                                                        (((FALSE)) != FALSE)
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2RxSduEndIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2RxSduPartitionIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2RxSduStartIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2RxSduUsed'", "indexField" = "'RxPdu2RxSduStartIdx'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2TxSduEndIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2TxSduPartitionIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2TxSduStartIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'RxPduMap'", "field" = "'RxPdu2TxSduUsed'", "indexField" = "'RxPdu2TxSduStartIdx'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'BlockSize'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'CanType'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'ChannelMode'", "phase" = "'constant'"!][!//
#define CanTp_IsGenericConnectionOfRxSduCfg(Index, partitionIndex)                                  (((FALSE)) != FALSE)
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'LoLayerTxFcPduId'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'NAr'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'NBr'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'NCr'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'PduRRxSduId'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxAddress'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxAddressingFormat'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxMaxPayloadLength'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxPaddingActivation'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxPduId'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxPduMapIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'RxSduCfg'", "field" = "'RxPduMapUsed'", "indexField" = "'RxPduMapIdx'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxTaType'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'RxWftMax'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'STmin'", "phase" = "'constant'"!][!//
#define CanTp_GetSduMetadataLengthOfRxSduCfg(Index, partitionIndex)                                 0u
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'TxFcAddress'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'TxFcPduConfirmationPduId'", "phase" = "'constant'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'TxPduMapIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'RxSduCfg'", "field" = "'TxPduMapUsed'", "indexField" = "'TxPduMapIdx'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'RxSduCfg'", "field" = "'TxSduCfgIdx'", "phase" = "'constant'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'RxSduCfg'", "field" = "'TxSduCfgUsed'", "indexField" = "'TxSduCfgIdx'"!][!//
#define CanTp_GetRxNSduHdlPartitionIdxOfRxSduSnv2Hdl(Index)                                         0u
#define CanTp_IsRxNSduHdlUsedOfRxSduSnv2Hdl(Index)                                                  (((TRUE)) != FALSE)
#define CanTp_GetSizeOfCalcBS(partitionIndex)                                                       CanTp_GetSizeOfCalcBSOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfPartitionIdentifiers()                                                       CanTp_GetSizeOfPartitionIdentifiersOfPCConfig()
#define CanTp_GetSizeOfRxPdu2RxSduInd(partitionIndex)                                               CanTp_GetSizeOfRxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfRxPdu2TxSduInd(partitionIndex)                                               CanTp_GetSizeOfRxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfRxPduMap()                                                                   CanTp_GetSizeOfRxPduMapOfPCPartitionConfig()
#define CanTp_GetSizeOfRxSduCfg(partitionIndex)                                                     CanTp_GetSizeOfRxSduCfgOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfRxSduSnv2Hdl()                                                               CanTp_GetSizeOfRxSduSnv2HdlOfPCPartitionConfig()
#define CanTp_GetSizeOfRxState(partitionIndex)                                                      CanTp_GetSizeOfRxStateOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfTxPdu2RxSduInd(partitionIndex)                                               CanTp_GetSizeOfTxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfTxPdu2TxSduInd(partitionIndex)                                               CanTp_GetSizeOfTxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfTxPduMap()                                                                   CanTp_GetSizeOfTxPduMapOfPCPartitionConfig()
#define CanTp_GetSizeOfTxSduCfg(partitionIndex)                                                     CanTp_GetSizeOfTxSduCfgOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfTxSduSnv2Hdl()                                                               CanTp_GetSizeOfTxSduSnv2HdlOfPCPartitionConfig()
#define CanTp_GetSizeOfTxSemaphores(partitionIndex)                                                 CanTp_GetSizeOfTxSemaphoresOfPCPartitionConfig(partitionIndex)
#define CanTp_GetSizeOfTxState(partitionIndex)                                                      CanTp_GetSizeOfTxStateOfPCPartitionConfig(partitionIndex)
#define CanTp_GetTxPdu2RxSduInd(Index, partitionIndex) [!IF "$numTxPdu2RxSdu > 1"!](CanTp_GetTxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)[(Index)])[!ELSE!][!IF "$numTxPdu2RxSdu = 1"!][!"text:split($txPdu2RxSdu, '|')[1]"!][!ELSE!]0u[!ENDIF!][!ENDIF!]
#define CanTp_GetTxPdu2TxSduInd(Index, partitionIndex) [!IF "$numTxPdu2TxSdu > 1"!](CanTp_GetTxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)[(Index)])[!ELSE!][!IF "$numTxPdu2TxSdu = 1"!][!"text:split($txPdu2TxSdu, '|')[1]"!][!ELSE!]0u[!ENDIF!][!ENDIF!]
[!CALL "CanTp_FieldGetter", "table" = "'TxPduMap'", "field" = "'CanId'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxPduMap'", "field" = "'Mask'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxPduMap'", "field" = "'TxPdu2RxSduEndIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxPduMap'", "field" = "'TxPdu2RxSduPartitionIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxPduMap'", "field" = "'TxPdu2RxSduStartIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'TxPduMap'", "field" = "'TxPdu2RxSduUsed'", "indexField" = "'TxPdu2RxSduStartIdx'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxPduMap'", "field" = "'TxPdu2TxSduEndIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxPduMap'", "field" = "'TxPdu2TxSduPartitionIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxPduMap'", "field" = "'TxPdu2TxSduStartIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'TxPduMap'", "field" = "'TxPdu2TxSduUsed'", "indexField" = "'TxPdu2TxSduStartIdx'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'CanType'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'ChannelMode'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'LoLayerTxPduId'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'NAs'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'NBs'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'NCs'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'PduRTxSduId'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'RxFcAddress'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'RxFcPduId'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'RxPduMapIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'TxSduCfg'", "field" = "'RxPduMapUsed'", "indexField" = "'RxPduMapIdx'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'RxSduCfgIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'TxSduCfg'", "field" = "'RxSduCfgUsed'", "indexField" = "'RxSduCfgIdx'"!][!//
#define CanTp_GetSduMetadataLengthOfTxSduCfg(Index, partitionIndex) 0u
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'TransmitCancellation'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'TxAddress'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'TxAddressingFormat'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'TxMaxPayloadLength'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'TxPaddingActivation'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'TxPduConfirmationPduId'", "phase" = "'both'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'TxPduMapIdx'", "phase" = "'both'"!][!//
[!CALL "CanTp_UsedGetter", "table" = "'TxSduCfg'", "field" = "'TxPduMapUsed'", "indexField" = "'TxPduMapIdx'"!][!//
[!CALL "CanTp_FieldGetter", "table" = "'TxSduCfg'", "field" = "'TxTaType'", "phase" = "'both'"!][!//
#define CanTp_GetTxNSduHdlIdxOfTxSduSnv2Hdl(Index) [!IF "$numTxSdus > 1"!](CanTp_GetTxSduSnv2HdlOfPCPartitionConfig()[(Index)].TxNSduHdlIdxOfTxSduSnv2Hdl)[!ELSE!]0u[!ENDIF!]
#define CanTp_GetTxNSduHdlPartitionIdxOfTxSduSnv2Hdl(Index) 0u
#define CanTp_IsTxNSduHdlUsedOfTxSduSnv2Hdl(Index) (((TRUE)) != FALSE)

/* CSL Setters, Address Getters, Has, Inc, Dec, Add, Sub Macros */
#define CanTp_SetCalcBS(Index, Value, partitionIndex)                                               CanTp_GetCalcBSOfPCPartitionConfig(partitionIndex)[(Index)] = (Value)
#define CanTp_SetRxState(Index, Value, partitionIndex)                                              CanTp_GetRxStateOfPCPartitionConfig(partitionIndex)[(Index)] = (Value)
#define CanTp_SetTxSemaphores(Index, Value, partitionIndex)                                         CanTp_GetTxSemaphoresOfPCPartitionConfig(partitionIndex)[(Index)] = (Value)
#define CanTp_SetTxState(Index, Value, partitionIndex)                                              CanTp_GetTxStateOfPCPartitionConfig(partitionIndex)[(Index)] = (Value)
#define CanTp_GetAddrCalcBS(Index, partitionIndex)                                                  (&CanTp_GetCalcBS(((Index)), (partitionIndex)))
#define CanTp_GetAddrRxState(Index, partitionIndex)                                                 (&CanTp_GetRxState(((Index)), (partitionIndex)))
#define CanTp_GetAddrTxSemaphores(Index, partitionIndex)                                            (&CanTp_GetTxSemaphores(((Index)), (partitionIndex)))
#define CanTp_GetAddrTxState(Index, partitionIndex)                                                 (&CanTp_GetTxState(((Index)), (partitionIndex)))
#define CanTp_HasCalcBS(partitionIndex)                                                             (TRUE != FALSE)
#define CanTp_HasCompatibilityVersion(partitionIndex)                                               (TRUE != FALSE)
#define CanTp_HasPartitionIdentifiers()                                                             (TRUE != FALSE)
#define CanTp_HasPCPartitionConfigIdxOfPartitionIdentifiers()                                       (TRUE != FALSE)
#define CanTp_HasPartitionSNVOfPartitionIdentifiers()                                               (TRUE != FALSE)
#define CanTp_HasRxPdu2RxSduInd(partitionIndex)                                                     (TRUE != FALSE)
#define CanTp_HasRxPdu2TxSduInd(partitionIndex)                                                     (TRUE != FALSE)
#define CanTp_HasRxPduMap()                                                                         (TRUE != FALSE)
#define CanTp_HasAddressingFormatOfRxPduMap()                                                       (TRUE != FALSE)
#define CanTp_HasGenericConnectionOfRxPduMap()                                                      (TRUE != FALSE)
#define CanTp_HasPduMetadataOfRxPduMap()                                                            (TRUE != FALSE)
#define CanTp_HasRxPdu2RxSduEndIdxOfRxPduMap()                                                      (TRUE != FALSE)
#define CanTp_HasRxPdu2RxSduPartitionIdxOfRxPduMap()                                                (TRUE != FALSE)
#define CanTp_HasRxPdu2RxSduStartIdxOfRxPduMap()                                                    (TRUE != FALSE)
#define CanTp_HasRxPdu2RxSduUsedOfRxPduMap()                                                        (TRUE != FALSE)
#define CanTp_HasRxPdu2TxSduEndIdxOfRxPduMap()                                                      (TRUE != FALSE)
#define CanTp_HasRxPdu2TxSduPartitionIdxOfRxPduMap()                                                (TRUE != FALSE)
#define CanTp_HasRxPdu2TxSduStartIdxOfRxPduMap()                                                    (TRUE != FALSE)
#define CanTp_HasRxPdu2TxSduUsedOfRxPduMap()                                                        (TRUE != FALSE)
#define CanTp_HasRxSduCfg(partitionIndex)                                                           (TRUE != FALSE)
#define CanTp_HasBlockSizeOfRxSduCfg(partitionIndex)                                                (TRUE != FALSE)
#define CanTp_HasCanTypeOfRxSduCfg(partitionIndex)                                                  (TRUE != FALSE)
#define CanTp_HasChannelModeOfRxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasGenericConnectionOfRxSduCfg(partitionIndex)                                        (TRUE != FALSE)
#define CanTp_HasLoLayerTxFcPduIdOfRxSduCfg(partitionIndex)                                         (TRUE != FALSE)
#define CanTp_HasNArOfRxSduCfg(partitionIndex)                                                      (TRUE != FALSE)
#define CanTp_HasNBrOfRxSduCfg(partitionIndex)                                                      (TRUE != FALSE)
#define CanTp_HasNCrOfRxSduCfg(partitionIndex)                                                      (TRUE != FALSE)
#define CanTp_HasPduRRxSduIdOfRxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasRxAddressOfRxSduCfg(partitionIndex)                                                (TRUE != FALSE)
#define CanTp_HasRxAddressingFormatOfRxSduCfg(partitionIndex)                                       (TRUE != FALSE)
#define CanTp_HasRxMaxPayloadLengthOfRxSduCfg(partitionIndex)                                       (TRUE != FALSE)
#define CanTp_HasRxPaddingActivationOfRxSduCfg(partitionIndex)                                      (TRUE != FALSE)
#define CanTp_HasRxPduIdOfRxSduCfg(partitionIndex)                                                  (TRUE != FALSE)
#define CanTp_HasRxPduMapIdxOfRxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasRxPduMapUsedOfRxSduCfg(partitionIndex)                                             (TRUE != FALSE)
#define CanTp_HasRxTaTypeOfRxSduCfg(partitionIndex)                                                 (TRUE != FALSE)
#define CanTp_HasRxWftMaxOfRxSduCfg(partitionIndex)                                                 (TRUE != FALSE)
#define CanTp_HasSTminOfRxSduCfg(partitionIndex)                                                    (TRUE != FALSE)
#define CanTp_HasSduMetadataLengthOfRxSduCfg(partitionIndex)                                        (TRUE != FALSE)
#define CanTp_HasTxFcAddressOfRxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasTxFcPduConfirmationPduIdOfRxSduCfg(partitionIndex)                                 (TRUE != FALSE)
#define CanTp_HasTxPduMapIdxOfRxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasTxPduMapUsedOfRxSduCfg(partitionIndex)                                             (TRUE != FALSE)
#define CanTp_HasTxSduCfgIdxOfRxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasTxSduCfgUsedOfRxSduCfg(partitionIndex)                                             (TRUE != FALSE)
#define CanTp_HasRxSduSnv2Hdl()                                                                     (TRUE != FALSE)
#define CanTp_HasRxNSduHdlIdxOfRxSduSnv2Hdl()                                                       (TRUE != FALSE)
#define CanTp_HasRxNSduHdlPartitionIdxOfRxSduSnv2Hdl()                                              (TRUE != FALSE)
#define CanTp_HasRxNSduHdlUsedOfRxSduSnv2Hdl()                                                      (TRUE != FALSE)
#define CanTp_HasRxState(partitionIndex)                                                            (TRUE != FALSE)
#define CanTp_HasSizeOfCalcBS(partitionIndex)                                                       (TRUE != FALSE)
#define CanTp_HasSizeOfPartitionIdentifiers()                                                       (TRUE != FALSE)
#define CanTp_HasSizeOfRxPdu2RxSduInd(partitionIndex)                                               (TRUE != FALSE)
#define CanTp_HasSizeOfRxPdu2TxSduInd(partitionIndex)                                               (TRUE != FALSE)
#define CanTp_HasSizeOfRxPduMap()                                                                   (TRUE != FALSE)
#define CanTp_HasSizeOfRxSduCfg(partitionIndex)                                                     (TRUE != FALSE)
#define CanTp_HasSizeOfRxSduSnv2Hdl()                                                               (TRUE != FALSE)
#define CanTp_HasSizeOfRxState(partitionIndex)                                                      (TRUE != FALSE)
#define CanTp_HasSizeOfTxPdu2RxSduInd(partitionIndex)                                               (TRUE != FALSE)
#define CanTp_HasSizeOfTxPdu2TxSduInd(partitionIndex)                                               (TRUE != FALSE)
#define CanTp_HasSizeOfTxPduMap()                                                                   (TRUE != FALSE)
#define CanTp_HasSizeOfTxSduCfg(partitionIndex)                                                     (TRUE != FALSE)
#define CanTp_HasSizeOfTxSduSnv2Hdl()                                                               (TRUE != FALSE)
#define CanTp_HasSizeOfTxSemaphores(partitionIndex)                                                 (TRUE != FALSE)
#define CanTp_HasSizeOfTxState(partitionIndex)                                                      (TRUE != FALSE)
#define CanTp_HasTxPdu2RxSduInd(partitionIndex)                                                     (TRUE != FALSE)
#define CanTp_HasTxPdu2TxSduInd(partitionIndex)                                                     (TRUE != FALSE)
#define CanTp_HasTxPduMap()                                                                         (TRUE != FALSE)
#define CanTp_HasCanIdOfTxPduMap()                                                                  (TRUE != FALSE)
#define CanTp_HasMaskOfTxPduMap()                                                                   (TRUE != FALSE)
#define CanTp_HasTxPdu2RxSduEndIdxOfTxPduMap()                                                      (TRUE != FALSE)
#define CanTp_HasTxPdu2RxSduPartitionIdxOfTxPduMap()                                                (TRUE != FALSE)
#define CanTp_HasTxPdu2RxSduStartIdxOfTxPduMap()                                                    (TRUE != FALSE)
#define CanTp_HasTxPdu2RxSduUsedOfTxPduMap()                                                        (TRUE != FALSE)
#define CanTp_HasTxPdu2TxSduEndIdxOfTxPduMap()                                                      (TRUE != FALSE)
#define CanTp_HasTxPdu2TxSduPartitionIdxOfTxPduMap()                                                (TRUE != FALSE)
#define CanTp_HasTxPdu2TxSduStartIdxOfTxPduMap()                                                    (TRUE != FALSE)
#define CanTp_HasTxPdu2TxSduUsedOfTxPduMap()                                                        (TRUE != FALSE)
#define CanTp_HasTxSduCfg(partitionIndex)                                                           (TRUE != FALSE)
#define CanTp_HasCanTypeOfTxSduCfg(partitionIndex)                                                  (TRUE != FALSE)
#define CanTp_HasChannelModeOfTxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasLoLayerTxPduIdOfTxSduCfg(partitionIndex)                                           (TRUE != FALSE)
#define CanTp_HasNAsOfTxSduCfg(partitionIndex)                                                      (TRUE != FALSE)
#define CanTp_HasNBsOfTxSduCfg(partitionIndex)                                                      (TRUE != FALSE)
#define CanTp_HasNCsOfTxSduCfg(partitionIndex)                                                      (TRUE != FALSE)
#define CanTp_HasPduRTxSduIdOfTxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasRxFcAddressOfTxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasRxFcPduIdOfTxSduCfg(partitionIndex)                                                (TRUE != FALSE)
#define CanTp_HasRxPduMapIdxOfTxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasRxPduMapUsedOfTxSduCfg(partitionIndex)                                             (TRUE != FALSE)
#define CanTp_HasRxSduCfgIdxOfTxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasRxSduCfgUsedOfTxSduCfg(partitionIndex)                                             (TRUE != FALSE)
#define CanTp_HasSduMetadataLengthOfTxSduCfg(partitionIndex)                                        (TRUE != FALSE)
#define CanTp_HasTransmitCancellationOfTxSduCfg(partitionIndex)                                     (TRUE != FALSE)
#define CanTp_HasTxAddressOfTxSduCfg(partitionIndex)                                                (TRUE != FALSE)
#define CanTp_HasTxAddressingFormatOfTxSduCfg(partitionIndex)                                       (TRUE != FALSE)
#define CanTp_HasTxMaxPayloadLengthOfTxSduCfg(partitionIndex)                                       (TRUE != FALSE)
#define CanTp_HasTxPaddingActivationOfTxSduCfg(partitionIndex)                                      (TRUE != FALSE)
#define CanTp_HasTxPduConfirmationPduIdOfTxSduCfg(partitionIndex)                                   (TRUE != FALSE)
#define CanTp_HasTxPduMapIdxOfTxSduCfg(partitionIndex)                                              (TRUE != FALSE)
#define CanTp_HasTxPduMapUsedOfTxSduCfg(partitionIndex)                                             (TRUE != FALSE)
#define CanTp_HasTxTaTypeOfTxSduCfg(partitionIndex)                                                 (TRUE != FALSE)
#define CanTp_HasTxSduSnv2Hdl()                                                                     (TRUE != FALSE)
#define CanTp_HasTxNSduHdlIdxOfTxSduSnv2Hdl()                                                       (TRUE != FALSE)
#define CanTp_HasTxNSduHdlPartitionIdxOfTxSduSnv2Hdl()                                              (TRUE != FALSE)
#define CanTp_HasTxNSduHdlUsedOfTxSduSnv2Hdl()                                                      (TRUE != FALSE)
#define CanTp_HasTxSemaphores(partitionIndex)                                                       (TRUE != FALSE)
#define CanTp_HasTxState(partitionIndex)                                                            (TRUE != FALSE)
#define CanTp_HasPCConfig()                                                                         (TRUE != FALSE)
#define CanTp_HasPCPartitionConfigOfPCConfig()                                                      (TRUE != FALSE)
#define CanTp_HasPartitionIdentifiersOfPCConfig()                                                   (TRUE != FALSE)
#define CanTp_HasSizeOfPartitionIdentifiersOfPCConfig()                                             (TRUE != FALSE)
#define CanTp_HasPCPartitionConfig()                                                                (TRUE != FALSE)
#define CanTp_HasCalcBSOfPCPartitionConfig(partitionIndex)                                          (TRUE != FALSE)
#define CanTp_HasCompatibilityVersionOfPCPartitionConfig(partitionIndex)                            (TRUE != FALSE)
#define CanTp_HasRxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)                                  (TRUE != FALSE)
#define CanTp_HasRxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)                                  (TRUE != FALSE)
#define CanTp_HasRxPduMapOfPCPartitionConfig()                                                      (TRUE != FALSE)
#define CanTp_HasRxSduCfgOfPCPartitionConfig(partitionIndex)                                        (TRUE != FALSE)
#define CanTp_HasRxSduSnv2HdlOfPCPartitionConfig()                                                  (TRUE != FALSE)
#define CanTp_HasRxStateOfPCPartitionConfig(partitionIndex)                                         (TRUE != FALSE)
#define CanTp_HasSizeOfCalcBSOfPCPartitionConfig(partitionIndex)                                    (TRUE != FALSE)
#define CanTp_HasSizeOfRxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)                            (TRUE != FALSE)
#define CanTp_HasSizeOfRxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)                            (TRUE != FALSE)
#define CanTp_HasSizeOfRxPduMapOfPCPartitionConfig()                                                (TRUE != FALSE)
#define CanTp_HasSizeOfRxSduCfgOfPCPartitionConfig(partitionIndex)                                  (TRUE != FALSE)
#define CanTp_HasSizeOfRxSduSnv2HdlOfPCPartitionConfig()                                            (TRUE != FALSE)
#define CanTp_HasSizeOfRxStateOfPCPartitionConfig(partitionIndex)                                   (TRUE != FALSE)
#define CanTp_HasSizeOfTxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)                            (TRUE != FALSE)
#define CanTp_HasSizeOfTxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)                            (TRUE != FALSE)
#define CanTp_HasSizeOfTxPduMapOfPCPartitionConfig()                                                (TRUE != FALSE)
#define CanTp_HasSizeOfTxSduCfgOfPCPartitionConfig(partitionIndex)                                  (TRUE != FALSE)
#define CanTp_HasSizeOfTxSduSnv2HdlOfPCPartitionConfig()                                            (TRUE != FALSE)
#define CanTp_HasSizeOfTxSemaphoresOfPCPartitionConfig(partitionIndex)                              (TRUE != FALSE)
#define CanTp_HasSizeOfTxStateOfPCPartitionConfig(partitionIndex)                                   (TRUE != FALSE)
#define CanTp_HasTxPdu2RxSduIndOfPCPartitionConfig(partitionIndex)                                  (TRUE != FALSE)
#define CanTp_HasTxPdu2TxSduIndOfPCPartitionConfig(partitionIndex)                                  (TRUE != FALSE)
#define CanTp_HasTxPduMapOfPCPartitionConfig()                                                      (TRUE != FALSE)
#define CanTp_HasTxSduCfgOfPCPartitionConfig(partitionIndex)                                        (TRUE != FALSE)
#define CanTp_HasTxSduSnv2HdlOfPCPartitionConfig()                                                  (TRUE != FALSE)
#define CanTp_HasTxSemaphoresOfPCPartitionConfig(partitionIndex)                                    (TRUE != FALSE)
#define CanTp_HasTxStateOfPCPartitionConfig(partitionIndex)                                         (TRUE != FALSE)
#define CanTp_IncCalcBS(Index, partitionIndex)                                                      CanTp_GetCalcBS(((Index)), (partitionIndex))++
#define CanTp_IncRxState(Index, partitionIndex)                                                     CanTp_GetRxState(((Index)), (partitionIndex))++
#define CanTp_IncTxSemaphores(Index, partitionIndex)                                                CanTp_GetTxSemaphores(((Index)), (partitionIndex))++
#define CanTp_IncTxState(Index, partitionIndex)                                                     CanTp_GetTxState(((Index)), (partitionIndex))++
#define CanTp_DecCalcBS(Index, partitionIndex)                                                      CanTp_GetCalcBS(((Index)), (partitionIndex))--
#define CanTp_DecRxState(Index, partitionIndex)                                                     CanTp_GetRxState(((Index)), (partitionIndex))--
#define CanTp_DecTxSemaphores(Index, partitionIndex)                                                CanTp_GetTxSemaphores(((Index)), (partitionIndex))--
#define CanTp_DecTxState(Index, partitionIndex)                                                     CanTp_GetTxState(((Index)), (partitionIndex))--
#define CanTp_AddCalcBS(Index, Value, partitionIndex)                                               CanTp_SetCalcBS(Index, (CanTp_GetCalcBS(((Index)), (partitionIndex)) + Value), partitionIndex)
#define CanTp_AddRxState(Index, Value, partitionIndex)                                              CanTp_SetRxState(Index, (CanTp_GetRxState(((Index)), (partitionIndex)) + Value), partitionIndex)
#define CanTp_AddTxSemaphores(Index, Value, partitionIndex)                                         CanTp_SetTxSemaphores(Index, (CanTp_GetTxSemaphores(((Index)), (partitionIndex)) + Value), partitionIndex)
#define CanTp_AddTxState(Index, Value, partitionIndex)                                              CanTp_SetTxState(Index, (CanTp_GetTxState(((Index)), (partitionIndex)) + Value), partitionIndex)
#define CanTp_SubCalcBS(Index, Value, partitionIndex)                                               CanTp_SetCalcBS(Index, (CanTp_GetCalcBS(((Index)), (partitionIndex)) - Value), partitionIndex)
#define CanTp_SubRxState(Index, Value, partitionIndex)                                              CanTp_SetRxState(Index, (CanTp_GetRxState(((Index)), (partitionIndex)) - Value), partitionIndex)
#define CanTp_SubTxSemaphores(Index, Value, partitionIndex)                                         CanTp_SetTxSemaphores(Index, (CanTp_GetTxSemaphores(((Index)), (partitionIndex)) - Value), partitionIndex)
#define CanTp_SubTxState(Index, Value, partitionIndex)                                              CanTp_SetTxState(Index, (CanTp_GetTxState(((Index)), (partitionIndex)) - Value), partitionIndex)
#define CANTP_LTCONFIG                                                                              STD_OFF
#define CANTP_LTPARTITIONCONFIGOFLTCONFIG                                                           STD_OFF
#define CANTP_LTPARTITIONCONFIG                                                                     STD_OFF
#define CANTP_PBCONFIG                                                                              STD_OFF
#define CANTP_LTCONFIGIDXOFPBCONFIG                                                                 STD_OFF
#define CANTP_PBPARTITIONCONFIGOFPBCONFIG                                                           STD_OFF
#define CANTP_PCCONFIGIDXOFPBCONFIG                                                                 STD_OFF
#define CANTP_PBPARTITIONCONFIG                                                                     STD_OFF

[!SELECT "as:modconf('CanTp')[1]/CanTpGeneral"!][!//
[!IF "node:exists(CanTpUserConfigFile)"!][!//
#include "[!"string:trim(node:value(CanTpUserConfigFile))"!]"
[!ENDIF!][!//
[!ENDSELECT!][!//
#endif /* CANTP_CFG_H */
