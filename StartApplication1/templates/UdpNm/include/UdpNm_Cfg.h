[!INCLUDE "../UdpNm_Common.m"!][!//
[!CALL "UdpNm_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: UdpNm_Cfg.h
 *            Module: UdpNm
 *         Generator: AUTOSAR BSW Configurator (EB Template)
 *********************************************************************************************************************/

#if !defined (UDPNM_CFG_H)
# define UDPNM_CFG_H

/**********************************************************************************************************************
 * MISRA JUSTIFICATION
 *********************************************************************************************************************/
/* PRQA S 0857 EOF */ /* MD_MSR_1.1_857 */
/* PRQA S 0779 EOF */ /* MD_CSL_0779 */

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "ComStack_Types.h"
#include "NmStack_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
/* Symbolic name defines for UdpNmTxPdus */
/**
 * \defgroup UdpNmHandleIds Handle IDs.
 * \{
 */
/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "text:split($u_ordered_ch_names, ',')"!][!//
[!VAR "c_nm" = "."!][!//
[!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
[!IF "node:name(.) = $c_nm"!][!//
[!LOOP "*"!][!//
[!IF "node:exists(UdpNmTxConfirmationPduId)"!][!//
#define UdpNmConf_UdpNmTxPdu_[!"node:name(.)"!]                               [!"num:i(UdpNmTxConfirmationPduId)"!]u
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
/**\} */

/* Symbolic name defines for UdpNmTxUserDataPdus */
/**
 * \defgroup UdpNmHandleIds Handle IDs.
 * \{
 */
/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "text:split($u_ordered_ch_names, ',')"!][!//
[!VAR "c_nm" = "."!][!//
[!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
[!IF "node:name(.) = $c_nm"!][!//
[!LOOP "*"!][!//
[!IF "node:exists(UdpNmTxUserDataPduId)"!][!//
#define UdpNmConf_UdpNmUserDataTxPdu_[!"node:name(.)"!]               [!"num:i(UdpNmTxUserDataPduId)"!]u
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
/**\} */

/* Symbolic name defines for UdpNmRxPdus */
/**
 * \defgroup UdpNmHandleIds Handle IDs.
 * \{
 */
/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "text:split($u_ordered_ch_names, ',')"!][!//
[!VAR "c_nm" = "."!][!//
[!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
[!IF "node:name(.) = $c_nm and node:exists(UdpNmRxPdu)"!][!//
[!LOOP "UdpNmRxPdu/*"!][!//
#define UdpNmConf_UdpNmRxPdu_[!"node:name(.)"!]                               [!"num:i(UdpNmRxPduId)"!]u
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
/**\} */

/* Options */
#define UDPNM_USER_DATA_ENABLED                         [!"$u_user_data"!]
#define UDPNM_PASSIVE_MODE_ENABLED                      [!"$u_passive"!]
#define UDPNM_VERSION_INFO_API                          [!"$u_ver_info"!]
#define UDPNM_PDU_RX_INDICATION_ENABLED                 [!"$u_pdu_rx_ind"!]
#define UDPNM_STATE_CHANGE_IND_ENABLED                  [!"$u_state_chg_ind"!]
#define UDPNM_REMOTE_SLEEP_IND_ENABLED                  [!"$u_rem_sleep_ind"!]
#define UDPNM_BUS_SYNCHRONIZATION_ENABLED               [!"$u_bus_sync"!]
#define UDPNM_COM_USER_DATA_SUPPORT                     [!"$u_com_user_data"!]
#define UDPNM_COORDINATOR_SYNC_SUPPORT                  [!"$u_coord_sync"!]
#define UDPNM_RUNTIME_MEASUREMENT_SUPPORT               [!"$u_rtm"!]
#define UDPNM_RUNTIME_ERROR_REPORT                      [!"$u_rt_err_rpt"!]
#define UDPNM_PDUR_UDPNM_TXCONFIRMATION                 [!"$u_pdur_txconf"!]
#define UDPNM_CAR_WUP_FILTER_FEATURE_ENABLED            [!"$u_car_wup_flt_feat"!]
#define UDPNM_IMMEDIATE_NM_TX_FEATURE_ENABLED           [!"$u_imm_nm_tx_feat"!]
#define UDPNM_ACTIVE_WUP_BIT_FEATURE_ENABLED            [!"$u_act_wup_feat"!]
#define UDPNM_PN_FEATURE_ENABLED                        [!"$u_pn_feature"!]
#define UDPNM_PN_ERA_CALC_FEATURE_ENABLED               [!"$u_pn_era_en"!]
#define UDPNM_PN_EIRA_CALC_FEATURE_ENABLED              [!"$u_pn_eira_en"!]
#define UDPNM_BUSNM_SPECIFIC_PDU_RX_INDICATION_ENABLED  [!"$u_busnm_spec_rx"!]
#define UDPNM_ALLOW_TRIGGERED_MSG_TRANSMISSION          [!"$u_trig_msg_feat"!]

#define UDPNM_SYNC_SHUTDOWN_FEATURE_TX_ENABLED          [!"$u_sync_tx_feat"!]
#define UDPNM_SYNC_SHUTDOWN_FEATURE_RX_ENABLED          [!"$u_sync_rx_feat"!]
#define UDPNM_PNSR_MSG_TIMEOUT_TICK_EQ_ONE              [!"$u_pnsr_to_eq_one"!]
#define UDPNM_PNC_ID_COUNTING_START_FROM_PNC_VECTOR     [!"$u_pnc_id_from_vec"!]

[!IF "$u_opt_ch = 'STD_ON'"!][!//
#define UDPNM_OPTIMIZE_CHANNEL_ENABLED
[!ENDIF!][!//

#define UDPNM_EXPECTED_GENERATOR_COMPATIBILITY_VERSION  0x0700u

/* Invalid Channel Handle */
#define UDPNM_INVALID_CHANNEL      0xFFu

/* Pdu CBV / NID Position Defines */
#define UDPNM_PDU_OFF              0xFFu
#define UDPNM_PDU_BYTE_0           0x00u
#define UDPNM_PDU_BYTE_1           0x01u

/* PN Calculation */
#if ( UDPNM_PN_EIRA_CALC_FEATURE_ENABLED == STD_ON ) || ( UDPNM_PN_ERA_CALC_FEATURE_ENABLED == STD_ON )
# define UDPNM_PN_CALC_FEATURE_ENABLED
#endif

#if defined (UDPNM_ISDEF_PNEIRACALCENABLED)
#else
# define UDPNM_ISDEF_PNEIRACALCENABLED                     [!"$u_isdef_pneiracalc"!]
#endif

#if defined (UDPNM_ISDEF_PNENABLEDINVARIANT)
#else
# define UDPNM_ISDEF_PNENABLEDINVARIANT                    [!"$u_isdef_pnenabled_var"!]
#endif

/**********************************************************************************************************************
    General Defines
**********************************************************************************************************************/
#ifndef UDPNM_DEV_ERROR_DETECT
#define UDPNM_DEV_ERROR_DETECT [!"$u_dev_err_det"!]
#endif
#ifndef UDPNM_DEV_ERROR_REPORT
#define UDPNM_DEV_ERROR_REPORT [!"$u_dev_err_rpt"!]
#endif
#ifndef UDPNM_USE_DUMMY_STATEMENT
#define UDPNM_USE_DUMMY_STATEMENT [!"$u_dummy_stmt"!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef UDPNM_DUMMY_STATEMENT
#define UDPNM_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef UDPNM_DUMMY_STATEMENT_CONST
#define UDPNM_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef UDPNM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define UDPNM_ATOMIC_BIT_ACCESS_IN_BITFIELD [!"$u_atomic_bf"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef UDPNM_ATOMIC_VARIABLE_ACCESS
#define UDPNM_ATOMIC_VARIABLE_ACCESS [!"$u_atomic_var"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef UDPNM_PROCESSOR_TONGXIN_THA6206
#define UDPNM_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef UDPNM_COMP_LLVMHIGHTEC
#define UDPNM_COMP_LLVMHIGHTEC
#endif
#ifndef UDPNM_GEN_GENERATOR_MSR
#define UDPNM_GEN_GENERATOR_MSR
#endif
#ifndef [!"$u_bitorder_macro"!]
#define [!"$u_bitorder_macro"!] /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef UDPNM_CONFIGURATION_VARIANT_PRECOMPILE
#define UDPNM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef UDPNM_CONFIGURATION_VARIANT_LINKTIME
#define UDPNM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef UDPNM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define UDPNM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef UDPNM_CONFIGURATION_VARIANT
#define UDPNM_CONFIGURATION_VARIANT UDPNM_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef UDPNM_POSTBUILD_VARIANT_SUPPORT
#define UDPNM_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/**
  \defgroup  UdpNmPCDataSwitches  UdpNm Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/
#define UDPNM_CHANNELCONFIG                                                                         STD_ON
#define UDPNM_ACTIVEPNCCOORDINATORCHANNELOFCHANNELCONFIG                                            [!"$sw_ActivePncCoord"!]
#define UDPNM_ACTIVEWAKEUPBITENABLEDOFCHANNELCONFIG                                                 [!"$sw_ActiveWupBit"!]
#define UDPNM_ALLMESSAGESKEEPAWAKEOFCHANNELCONFIG                                                   [!"$sw_AllMsgKeepAwake"!]
#define UDPNM_CARWAKEUPBITMASKOFCHANNELCONFIG                                                       [!"$sw_CarWupBitMask"!]
#define UDPNM_CARWAKEUPBYTEPOSITIONOFCHANNELCONFIG                                                  [!"$sw_CarWupBytePos"!]
#define UDPNM_CARWAKEUPFILTERENABLEDOFCHANNELCONFIG                                                 [!"$sw_CarWupFilterEn"!]
#define UDPNM_CARWAKEUPFILTERNODEIDOFCHANNELCONFIG                                                  [!"$sw_CarWupFilterNodeId"!]
#define UDPNM_CARWAKEUPRXENABLEDOFCHANNELCONFIG                                                     [!"$sw_CarWupRxEn"!]
#define UDPNM_CHANNELIDOFCHANNELCONFIG                                                              [!"$sw_ChannelId"!]
#define UDPNM_COMCONTROLENABLEDOFCHANNELCONFIG                                                      [!"$sw_ComControlEn"!]
#define UDPNM_CRIBITALWAYSENABLEDOFCHANNELCONFIG                                                    [!"$sw_CriBitAlwaysEn"!]
#define UDPNM_IMMEDIATENMCYCLETIMEOFCHANNELCONFIG                                                   [!"$sw_ImmNmCycleTime"!]
#define UDPNM_IMMEDIATENMTRANSMISSIONSOFCHANNELCONFIG                                               [!"$sw_ImmNmTrans"!]
#define UDPNM_IMMEDIATERESTARTENABLEDOFCHANNELCONFIG                                                [!"$sw_ImmRestartEn"!]
#define UDPNM_MSGCYCLETIMEOFCHANNELCONFIG                                                           [!"$sw_MsgCycleTime"!]
#define UDPNM_MSGTIMEOUTTIMEOFCHANNELCONFIG                                                         [!"$sw_MsgTimeoutTime"!]
#define UDPNM_NODEDETECTIONENABLEDOFCHANNELCONFIG                                                   [!"$sw_NodeDetectionEn"!]
#define UDPNM_NODEIDENABLEDOFCHANNELCONFIG                                                          [!"$sw_NodeIdEn"!]
#define UDPNM_PDUCBVPOSITIONOFCHANNELCONFIG                                                         [!"$sw_PduCbvPos"!]
#define UDPNM_PDUNIDPOSITIONOFCHANNELCONFIG                                                         [!"$sw_PduNidPos"!]
#define UDPNM_PNERACALCENABLEDOFCHANNELCONFIG                                                       [!"$sw_PnEraCalcEn"!]
#define UDPNM_PNERARXPDUIDOFCHANNELCONFIG                                                           [!"$sw_PnEraRxPduId"!]
#define UDPNM_PNHANDLEMULTIPLENETWORKREQUESTOFCHANNELCONFIG                                         [!"$sw_PnHandleMultiReq"!]
#define UDPNM_PNSYNCSHUTDOWNMESSAGETIMEOUTTIMEOFCHANNELCONFIG                                       [!"$sw_PnSyncMsgTo"!]
#define UDPNM_PNSYNCSHUTDOWNRETRANSMISSIONDURATIONOFCHANNELCONFIG                                   [!"$sw_PnSyncRetrans"!]
#define UDPNM_REMOTESLEEPINDTIMEOFCHANNELCONFIG                                                     [!"$sw_RemoteSleepIndTime"!]
#define UDPNM_REPEATMESSAGETIMEOFCHANNELCONFIG                                                      [!"$sw_RepeatMessageTime"!]
#define UDPNM_REPEATMSGINDENABLEDOFCHANNELCONFIG                                                    [!"$sw_RepeatMsgIndEn"!]
#define UDPNM_RETRYFIRSTMESSAGEREQUESTOFCHANNELCONFIG                                               [!"$sw_RetryFirstMsgReq"!]
#define UDPNM_SYNCHRONIZEDPNCSHUTDOWNENABLEDOFCHANNELCONFIG                                         [!"$sw_SyncPncShutdownEn"!]
#define UDPNM_TIMEOUTTIMEOFCHANNELCONFIG                                                            [!"$sw_TimeoutTime"!]
#define UDPNM_WAITBUSSLEEPTIMEOFCHANNELCONFIG                                                       [!"$sw_WaitBusSleepTime"!]
#define UDPNM_COMMSTATE                                                                             [!"$sw_CommState"!]
#define UDPNM_COORDREADYTOSLEEPSTATE                                                                [!"$sw_CoordReadyToSleepState"!]
#define UDPNM_FINALMAGICNUMBER                                                                      STD_OFF
#define UDPNM_GENERATORCOMPATIBILITYVERSION                                                         STD_OFF
#define UDPNM_IMMEDIATENMMSGCOUNT                                                                   [!"$sw_ImmNmMsgCount"!]
#define UDPNM_IMMEDIATERESTARTFAILEDFLAG                                                            [!"$sw_ImmRestartFailedFlag"!]
#define UDPNM_INITDATAHASHCODE                                                                      STD_OFF
#define UDPNM_MODULEINITIALIZED                                                                     [!"$sw_ModuleInitialized"!]
#define UDPNM_MSGCONFIRMATIONFLAG                                                                   [!"$sw_MsgConfirmationFlag"!]
#define UDPNM_MSGINDICATIONFLAG                                                                     [!"$sw_MsgIndicationFlag"!]
#define UDPNM_MSGREQUEST                                                                            [!"$sw_MsgRequest"!]
#define UDPNM_MSGTIMEOUTTIMER                                                                       [!"$sw_MsgTimeoutTimer"!]
#define UDPNM_MSGTIMER                                                                              [!"$sw_MsgTimer"!]
#define UDPNM_NETWORKRESTARTFLAG                                                                    [!"$sw_NetworkRestartFlag"!]
#define UDPNM_NMSTATE                                                                               [!"$sw_NmState"!]
#define UDPNM_PBCHANNELCONFIG                                                                       [!"$sw_PbChannelConfig"!]
#define UDPNM_ALLOWTRIGGEREDMSGTRANSMISSIONOFPBCHANNELCONFIG                                        [!"$sw_AllowTriggeredMsgTx"!]
#define UDPNM_MSGCYCLEOFFSETOFPBCHANNELCONFIG                                                       [!"$sw_MsgCycleOffset"!]
#define UDPNM_NODEIDOFPBCHANNELCONFIG                                                               [!"$sw_NodeId"!]
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!][!//
#define UDPNM_PBPNCCLUSTERCONFIGEXTENDIDXOFPBCHANNELCONFIG                                          STD_ON
#define UDPNM_PBPNCCLUSTERCONFIGEXTSTARTIDXOFPBCHANNELCONFIG                                        STD_ON
#define UDPNM_PBPNCCLUSTERCONFIGEXTUSEDOFPBCHANNELCONFIG                                            STD_ON
[!ENDIF!][!//
#define UDPNM_PNENABLEDOFPBCHANNELCONFIG                                                            [!"$sw_PnEnabled"!]
#define UDPNM_PNRESETTIMEOFPBCHANNELCONFIG                                                          [!"$sw_PnResetTime"!]
#define UDPNM_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                                  [!"$sw_RxMessageData"!]
#define UDPNM_RXMESSAGEDATALENGTHOFPBCHANNELCONFIG                                                  [!"$sw_RxMessageData"!]
#define UDPNM_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                                [!"$sw_RxMessageData"!]
#define UDPNM_RXMESSAGEDATAUSEDOFPBCHANNELCONFIG                                                    [!"$sw_RxMessageData"!]
#define UDPNM_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                                 [!"$sw_RxMsg_CBV"!]
#define UDPNM_RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG                                                [!"$sw_RxMsg_CBV"!]
#define UDPNM_RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG                                       [!"$sw_RxMsg_CarWupByte"!]
#define UDPNM_RXMESSAGEDATA_CARWAKEUPBYTEUSEDOFPBCHANNELCONFIG                                      [!"$sw_RxMsg_CarWupByte"!]
#define UDPNM_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                                 [!"$sw_RxMsg_NID"!]
#define UDPNM_RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG                                                [!"$sw_RxMsg_NID"!]
#define UDPNM_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                         [!"$sw_RxMsg_UD"!]
#define UDPNM_RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG                                         [!"$sw_RxMsg_UD"!]
#define UDPNM_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                       [!"$sw_RxMsg_UD"!]
#define UDPNM_RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG                                           [!"$sw_RxMsg_UD"!]
#define UDPNM_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                                  [!"$sw_TxMessageData"!]
#define UDPNM_TXMESSAGEDATALENGTHOFPBCHANNELCONFIG                                                  [!"$sw_TxMessageData"!]
#define UDPNM_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                                [!"$sw_TxMessageData"!]
#define UDPNM_TXMESSAGEDATAUSEDOFPBCHANNELCONFIG                                                    [!"$sw_TxMessageData"!]
#define UDPNM_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                                 [!"$sw_TxMsg_CBV"!]
#define UDPNM_TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG                                                [!"$sw_TxMsg_CBV"!]
#define UDPNM_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                                 [!"$sw_TxMsg_NID"!]
#define UDPNM_TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG                                                [!"$sw_TxMsg_NID"!]
#define UDPNM_TXMESSAGEDATA_PNFILTERMASKENDIDXOFPBCHANNELCONFIG                                     [!"$sw_TxMsg_PnMask"!]
#define UDPNM_TXMESSAGEDATA_PNFILTERMASKSTARTIDXOFPBCHANNELCONFIG                                   [!"$sw_TxMsg_PnMask"!]
#define UDPNM_TXMESSAGEDATA_PNFILTERMASKUSEDOFPBCHANNELCONFIG                                       [!"$sw_TxMsg_PnMask"!]
#define UDPNM_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                         [!"$sw_TxMsg_UD"!]
#define UDPNM_TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG                                         [!"$sw_TxMsg_UD"!]
#define UDPNM_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                       [!"$sw_TxMsg_UD"!]
#define UDPNM_TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG                                           [!"$sw_TxMsg_UD"!]
#define UDPNM_TXPDUIDOFPBCHANNELCONFIG                                                              [!"$sw_TxPduId"!]
#define UDPNM_TXUSERDATAPDUIDOFPBCHANNELCONFIG                                                      [!"$sw_TxUserDataPduId"!]
#define UDPNM_PBPNCCLUSTERCONFIGEXT                                                                 [!"$sw_PbPncClusterConfigExt"!]
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!][!//
#define UDPNM_PNCLUSTERRESETTIMEREXTENDIDXOFPBPNCCLUSTERCONFIGEXT                                   STD_ON
#define UDPNM_PNCLUSTERRESETTIMEREXTSTARTIDXOFPBPNCCLUSTERCONFIGEXT                                 STD_ON
#define UDPNM_PNCLUSTERRESETTIMEREXTUSEDOFPBPNCCLUSTERCONFIGEXT                                     STD_ON
[!ENDIF!][!//
#define UDPNM_PDUIDTOCHINDEX                                                                        STD_OFF
#define UDPNM_PNCLUSTERREQ                                                                          [!"$sw_PnClusterReq"!]
#define UDPNM_PNCLUSTERREQEXT                                                                       [!"$sw_PnClusterReqExt"!]
#define UDPNM_PNCLUSTERREQEXTNEW                                                                    [!"$sw_PnClusterReqExtNew"!]
#define UDPNM_PNCLUSTERREQNEW                                                                       [!"$sw_PnClusterReqNew"!]
#define UDPNM_PNCLUSTERRESETTIMER                                                                   [!"$sw_PnClusterResetTimer"!]
#define UDPNM_PNCLUSTERRESETTIMEREXT                                                                [!"$sw_PnClusterResetTimerExt"!]
#define UDPNM_PNEIRACALCENABLED                                                                     [!"$sw_PnEiraCalcEnabled"!]
#define UDPNM_PNEIRARXPDUID                                                                         [!"$sw_PnEiraRxPduId"!]
#define UDPNM_PNENABLEDINVARIANT                                                                    [!"$sw_PnEnabledInVariant"!]
#define UDPNM_PNINFOBYTECONFIG                                                                      [!"$sw_PnInfoByteConfig"!]
#define UDPNM_PNCLUSTERRESETTIMERENDIDXOFPNINFOBYTECONFIG                                           [!"$sw_PnClusterResetTimer"!]
#define UDPNM_PNCLUSTERRESETTIMERSTARTIDXOFPNINFOBYTECONFIG                                         [!"$sw_PnClusterResetTimer"!]
#define UDPNM_PNCLUSTERRESETTIMERUSEDOFPNINFOBYTECONFIG                                             [!"$sw_PnClusterResetTimer"!]
#define UDPNM_PNFILTERMASKOFPNINFOBYTECONFIG                                                        [!"$sw_PnInfoByteConfig"!]
#define UDPNM_PNINFOLENGTH                                                                          [!"$sw_PnInfoLength"!]
#define UDPNM_PNINFOOFFSET                                                                          [!"$sw_PnInfoOffset"!]
#define UDPNM_PNSYNCSHUTDOWNERRORREACTIONENABLED                                                    [!"$sw_PnSyncShutdownErrReact"!]
#define UDPNM_PNSRMESSAGETRANSMISSIONONGOING                                                        [!"$sw_PnsrMsgTxOngoing"!]
#define UDPNM_REMOTESLEEPINDSTATE                                                                   [!"$sw_RemoteSleepIndState"!]
#define UDPNM_REMOTESLEEPTIMER                                                                      [!"$sw_RemoteSleepTimer"!]
#define UDPNM_REPEATMSGBITINDFLAG                                                                   [!"$sw_RepeatMsgBitIndFlag"!]
#define UDPNM_REPEATMSGREQFLAG                                                                      [!"$sw_RepeatMsgReqFlag"!]
#define UDPNM_REPEATMSGTIMER                                                                        [!"$sw_RepeatMsgTimer"!]
#define UDPNM_RETRYFIRSTMESSAGEREQUESTFLAG                                                          [!"$sw_RetryFirstMsgReqFlag"!]
#define UDPNM_RXMESSAGEDATA                                                                         [!"$sw_RxMessageData"!]
#define UDPNM_SIZEOFCHANNELCONFIG                                                                   STD_ON
#define UDPNM_SIZEOFCOMMSTATE                                                                       [!"$sw_CommState"!]
#define UDPNM_SIZEOFCOORDREADYTOSLEEPSTATE                                                          [!"$sw_CoordReadyToSleepState"!]
#define UDPNM_SIZEOFIMMEDIATENMMSGCOUNT                                                             [!"$sw_ImmNmMsgCount"!]
#define UDPNM_SIZEOFIMMEDIATERESTARTFAILEDFLAG                                                      [!"$sw_ImmRestartFailedFlag"!]
#define UDPNM_SIZEOFMSGCONFIRMATIONFLAG                                                             [!"$sw_MsgConfirmationFlag"!]
#define UDPNM_SIZEOFMSGINDICATIONFLAG                                                               [!"$sw_MsgIndicationFlag"!]
#define UDPNM_SIZEOFMSGREQUEST                                                                      [!"$sw_MsgRequest"!]
#define UDPNM_SIZEOFMSGTIMEOUTTIMER                                                                 [!"$sw_MsgTimeoutTimer"!]
#define UDPNM_SIZEOFMSGTIMER                                                                        [!"$sw_MsgTimer"!]
#define UDPNM_SIZEOFNETWORKRESTARTFLAG                                                              [!"$sw_NetworkRestartFlag"!]
#define UDPNM_SIZEOFNMSTATE                                                                         [!"$sw_NmState"!]
#define UDPNM_SIZEOFPBCHANNELCONFIG                                                                 [!"$sw_PbChannelConfig"!]
#define UDPNM_SIZEOFPBPNCCLUSTERCONFIGEXT                                                           [!"$sw_PbPncClusterConfigExt"!]
#define UDPNM_SIZEOFPDUIDTOCHINDEX                                                                  STD_OFF
#define UDPNM_SIZEOFPNCLUSTERREQ                                                                    [!"$sw_PnClusterReq"!]
#define UDPNM_SIZEOFPNCLUSTERREQEXT                                                                 [!"$sw_PnClusterReqExt"!]
#define UDPNM_SIZEOFPNCLUSTERREQEXTNEW                                                              [!"$sw_PnClusterReqExtNew"!]
#define UDPNM_SIZEOFPNCLUSTERREQNEW                                                                 [!"$sw_PnClusterReqNew"!]
#define UDPNM_SIZEOFPNINFOBYTECONFIG                                                                [!"$sw_PnInfoByteConfig"!]
#define UDPNM_SIZEOFPNSRMESSAGETRANSMISSIONONGOING                                                  [!"$sw_PnsrMsgTxOngoing"!]
#define UDPNM_SIZEOFREMOTESLEEPINDSTATE                                                             [!"$sw_RemoteSleepIndState"!]
#define UDPNM_SIZEOFREMOTESLEEPTIMER                                                                [!"$sw_RemoteSleepTimer"!]
#define UDPNM_SIZEOFREPEATMSGBITINDFLAG                                                             [!"$sw_RepeatMsgBitIndFlag"!]
#define UDPNM_SIZEOFREPEATMSGREQFLAG                                                                [!"$sw_RepeatMsgReqFlag"!]
#define UDPNM_SIZEOFREPEATMSGTIMER                                                                  [!"$sw_RepeatMsgTimer"!]
#define UDPNM_SIZEOFRETRYFIRSTMESSAGEREQUESTFLAG                                                    [!"$sw_RetryFirstMsgReqFlag"!]
#define UDPNM_SIZEOFSYNCPNCSHUTDOWNREQ                                                              [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SIZEOFSYNCPNCSHUTDOWNREQEXT                                                           [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SIZEOFSYNCPNCSHUTDOWNREQNEW                                                           [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SIZEOFSYSTONMCHIND                                                                    [!"$sw_SysToNmChInd"!]
#define UDPNM_SIZEOFTIMEOUTTIMER                                                                    [!"$sw_TimeoutTimer"!]
#define UDPNM_SIZEOFTXCONTROLSTATE                                                                  [!"$sw_TxControlState"!]
#define UDPNM_SIZEOFTXCONTROLSTATEREQUEST                                                           [!"$sw_TxControlStateRequest"!]
#define UDPNM_SIZEOFTXMESSAGEDATA                                                                   [!"$sw_TxMessageData"!]
#define UDPNM_SIZEOFWAITBUSSLEEPTIMER                                                               [!"$sw_WaitBusSleepTimer"!]
#define UDPNM_SYNCPNCSHUTDOWNREQ                                                                    [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SYNCPNCSHUTDOWNREQEXT                                                                 [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SYNCPNCSHUTDOWNREQNEW                                                                 [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SYSTONMCHIND                                                                          [!"$sw_SysToNmChInd"!]
#define UDPNM_TIMEOUTTIMER                                                                          [!"$sw_TimeoutTimer"!]
#define UDPNM_TXCONTROLSTATE                                                                        [!"$sw_TxControlState"!]
#define UDPNM_TXCONTROLSTATEREQUEST                                                                 [!"$sw_TxControlStateRequest"!]
#define UDPNM_TXMESSAGEDATA                                                                         [!"$sw_TxMessageData"!]
#define UDPNM_WAITBUSSLEEPTIMER                                                                     [!"$sw_WaitBusSleepTimer"!]
#define UDPNM_PCCONFIG                                                                              STD_ON
#define UDPNM_CHANNELCONFIGOFPCCONFIG                                                               STD_ON
#define UDPNM_COMMSTATEOFPCCONFIG                                                                   [!"$sw_CommState"!]
#define UDPNM_COORDREADYTOSLEEPSTATEOFPCCONFIG                                                      [!"$sw_CoordReadyToSleepState"!]
#define UDPNM_FINALMAGICNUMBEROFPCCONFIG                                                            STD_OFF
#define UDPNM_GENERATORCOMPATIBILITYVERSIONOFPCCONFIG                                               STD_OFF
#define UDPNM_INITDATAHASHCODEOFPCCONFIG                                                            STD_OFF
#define UDPNM_MODULEINITIALIZEDOFPCCONFIG                                                           [!"$sw_ModuleInitialized"!]
#define UDPNM_MSGCONFIRMATIONFLAGOFPCCONFIG                                                         [!"$sw_MsgConfirmationFlag"!]
#define UDPNM_MSGINDICATIONFLAGOFPCCONFIG                                                           [!"$sw_MsgIndicationFlag"!]
#define UDPNM_MSGREQUESTOFPCCONFIG                                                                  [!"$sw_MsgRequest"!]
#define UDPNM_MSGTIMEOUTTIMEROFPCCONFIG                                                             [!"$sw_MsgTimeoutTimer"!]
#define UDPNM_MSGTIMEROFPCCONFIG                                                                    [!"$sw_MsgTimer"!]
#define UDPNM_NETWORKRESTARTFLAGOFPCCONFIG                                                          [!"$sw_NetworkRestartFlag"!]
#define UDPNM_NMSTATEOFPCCONFIG                                                                     [!"$sw_NmState"!]
#define UDPNM_PBCHANNELCONFIGOFPCCONFIG                                                             [!"$sw_PbChannelConfig"!]
#define UDPNM_PNEIRACALCENABLEDOFPCCONFIG                                                           [!"$sw_PnEiraCalcEnabled"!]
#define UDPNM_PNEIRARXPDUIDOFPCCONFIG                                                               [!"$sw_PnEiraRxPduId"!]
#define UDPNM_PNENABLEDINVARIANTOFPCCONFIG                                                          [!"$sw_PnEnabledInVariant"!]
#define UDPNM_PNINFOLENGTHOFPCCONFIG                                                                [!"$sw_PnInfoLength"!]
#define UDPNM_PNINFOOFFSETOFPCCONFIG                                                                [!"$sw_PnInfoOffset"!]
#define UDPNM_PNSYNCSHUTDOWNERRORREACTIONENABLEDOFPCCONFIG                                          [!"$sw_PnSyncShutdownErrReact"!]
#define UDPNM_REPEATMSGTIMEROFPCCONFIG                                                              [!"$sw_RepeatMsgTimer"!]
#define UDPNM_RXMESSAGEDATAOFPCCONFIG                                                               [!"$sw_RxMessageData"!]
#define UDPNM_SIZEOFCHANNELCONFIGOFPCCONFIG                                                         STD_ON
#define UDPNM_SIZEOFCOMMSTATEOFPCCONFIG                                                             [!"$sw_CommState"!]
#define UDPNM_SIZEOFCOORDREADYTOSLEEPSTATEOFPCCONFIG                                                [!"$sw_CoordReadyToSleepState"!]
#define UDPNM_SIZEOFIMMEDIATENMMSGCOUNTOFPCCONFIG                                                   [!"$sw_ImmNmMsgCount"!]
#define UDPNM_SIZEOFIMMEDIATERESTARTFAILEDFLAGOFPCCONFIG                                            [!"$sw_ImmRestartFailedFlag"!]
#define UDPNM_SIZEOFMSGCONFIRMATIONFLAGOFPCCONFIG                                                   [!"$sw_MsgConfirmationFlag"!]
#define UDPNM_SIZEOFMSGINDICATIONFLAGOFPCCONFIG                                                     [!"$sw_MsgIndicationFlag"!]
#define UDPNM_SIZEOFMSGREQUESTOFPCCONFIG                                                            [!"$sw_MsgRequest"!]
#define UDPNM_SIZEOFMSGTIMEOUTTIMEROFPCCONFIG                                                       [!"$sw_MsgTimeoutTimer"!]
#define UDPNM_SIZEOFMSGTIMEROFPCCONFIG                                                              [!"$sw_MsgTimer"!]
#define UDPNM_SIZEOFNETWORKRESTARTFLAGOFPCCONFIG                                                    [!"$sw_NetworkRestartFlag"!]
#define UDPNM_SIZEOFNMSTATEOFPCCONFIG                                                               [!"$sw_NmState"!]
#define UDPNM_SIZEOFPBCHANNELCONFIGOFPCCONFIG                                                       [!"$sw_PbChannelConfig"!]
#define UDPNM_SIZEOFPBPNCCLUSTERCONFIGEXTOFPCCONFIG                                                 [!"$sw_PbPncClusterConfigExt"!]
#define UDPNM_SIZEOFPDUIDTOCHINDEXOFPCCONFIG                                                        STD_OFF
#define UDPNM_SIZEOFPNCLUSTERREQEXTNEWOFPCCONFIG                                                    [!"$sw_PnClusterReqExtNew"!]
#define UDPNM_SIZEOFPNCLUSTERREQEXTOFPCCONFIG                                                       [!"$sw_PnClusterReqExt"!]
#define UDPNM_SIZEOFPNCLUSTERREQNEWOFPCCONFIG                                                       [!"$sw_PnClusterReqNew"!]
#define UDPNM_SIZEOFPNCLUSTERREQOFPCCONFIG                                                          [!"$sw_PnClusterReq"!]
#define UDPNM_SIZEOFPNINFOBYTECONFIGOFPCCONFIG                                                      [!"$sw_PnInfoByteConfig"!]
#define UDPNM_SIZEOFPNSRMESSAGETRANSMISSIONONGOINGOFPCCONFIG                                        [!"$sw_PnsrMsgTxOngoing"!]
#define UDPNM_SIZEOFREMOTESLEEPINDSTATEOFPCCONFIG                                                   [!"$sw_RemoteSleepIndState"!]
#define UDPNM_SIZEOFREMOTESLEEPTIMEROFPCCONFIG                                                      [!"$sw_RemoteSleepTimer"!]
#define UDPNM_SIZEOFREPEATMSGBITINDFLAGOFPCCONFIG                                                   [!"$sw_RepeatMsgBitIndFlag"!]
#define UDPNM_SIZEOFREPEATMSGREQFLAGOFPCCONFIG                                                      [!"$sw_RepeatMsgReqFlag"!]
#define UDPNM_SIZEOFREPEATMSGTIMEROFPCCONFIG                                                        [!"$sw_RepeatMsgTimer"!]
#define UDPNM_SIZEOFRETRYFIRSTMESSAGEREQUESTFLAGOFPCCONFIG                                          [!"$sw_RetryFirstMsgReqFlag"!]
#define UDPNM_SIZEOFSYNCPNCSHUTDOWNREQEXTOFPCCONFIG                                                 [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SIZEOFSYNCPNCSHUTDOWNREQNEWOFPCCONFIG                                                 [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SIZEOFSYNCPNCSHUTDOWNREQOFPCCONFIG                                                    [!"$sw_SyncPncShutdownReq"!]
#define UDPNM_SIZEOFSYSTONMCHINDOFPCCONFIG                                                          [!"$sw_SysToNmChInd"!]
#define UDPNM_SIZEOFTIMEOUTTIMEROFPCCONFIG                                                          [!"$sw_TimeoutTimer"!]
#define UDPNM_SIZEOFTXCONTROLSTATEOFPCCONFIG                                                        [!"$sw_TxControlState"!]
#define UDPNM_SIZEOFTXCONTROLSTATEREQUESTOFPCCONFIG                                                 [!"$sw_TxControlStateRequest"!]
#define UDPNM_SIZEOFTXMESSAGEDATAOFPCCONFIG                                                         [!"$sw_TxMessageData"!]
#define UDPNM_SIZEOFWAITBUSSLEEPTIMEROFPCCONFIG                                                     [!"$sw_WaitBusSleepTimer"!]
#define UDPNM_SYSTONMCHINDOFPCCONFIG                                                                [!"$sw_SysToNmChInd"!]
#define UDPNM_TIMEOUTTIMEROFPCCONFIG                                                                [!"$sw_TimeoutTimer"!]
#define UDPNM_TXCONTROLSTATEOFPCCONFIG                                                              [!"$sw_TxControlState"!]
#define UDPNM_TXCONTROLSTATEREQUESTOFPCCONFIG                                                       [!"$sw_TxControlStateRequest"!]
#define UDPNM_TXMESSAGEDATAOFPCCONFIG                                                               [!"$sw_TxMessageData"!]
#define UDPNM_WAITBUSSLEEPTIMEROFPCCONFIG                                                           [!"$sw_WaitBusSleepTimer"!]
/**
  \}
*/

/**
  \defgroup  UdpNmPCMinNumericValueDefines  UdpNm Min Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the minimum value in numerical based data.
  \{
*/
[!IF "$sw_CommState = 'STD_ON'"!]#define UDPNM_MIN_COMMSTATE                                                                         0u
[!ENDIF!][!//
#define UDPNM_MIN_COORDREADYTOSLEEPSTATE                                                            0u
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]#define UDPNM_MIN_IMMEDIATENMMSGCOUNT                                                               0u
[!ENDIF!][!//
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UDPNM_MIN_MSGREQUEST                                                                        0u
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UDPNM_MIN_MSGTIMEOUTTIMER                                                                   0u
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UDPNM_MIN_MSGTIMER                                                                          0u
[!ENDIF!][!//
#define UDPNM_MIN_NETWORKRESTARTFLAG                                                                0u
#define UDPNM_MIN_NMSTATE                                                                           0u
[!IF "$sw_PnClusterReq = 'STD_ON'"!]#define UDPNM_MIN_PNCLUSTERREQ                                                                      0u
#define UDPNM_MIN_PNCLUSTERREQNEW                                                                   0u
#define UDPNM_MIN_PNCLUSTERRESETTIMER                                                               0u
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]#define UDPNM_MIN_PNCLUSTERREQEXT                                                                   0u
#define UDPNM_MIN_PNCLUSTERREQEXTNEW                                                                0u
#define UDPNM_MIN_PNCLUSTERRESETTIMEREXT                                                            0u
[!ENDIF!][!//
[!IF "$sw_RemoteSleepTimer = 'STD_ON'"!]#define UDPNM_MIN_REMOTESLEEPTIMER                                                                  0u
[!ENDIF!][!//
#define UDPNM_MIN_REPEATMSGTIMER                                                                    0u
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UDPNM_MIN_RXMESSAGEDATA                                                                     0u
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]#define UDPNM_MIN_SYNCPNCSHUTDOWNREQ                                                                0u
#define UDPNM_MIN_SYNCPNCSHUTDOWNREQEXT                                                             0u
#define UDPNM_MIN_SYNCPNCSHUTDOWNREQNEW                                                             0u
[!ENDIF!][!//
#define UDPNM_MIN_TIMEOUTTIMER                                                                      0u
#define UDPNM_MIN_TXCONTROLSTATE                                                                    0u
#define UDPNM_MIN_TXCONTROLSTATEREQUEST                                                             0u
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UDPNM_MIN_TXMESSAGEDATA                                                                     0u
[!ENDIF!][!//
#define UDPNM_MIN_WAITBUSSLEEPTIMER                                                                 0u
/**
  \}
*/

/**
  \defgroup  UdpNmPCMaxNumericValueDefines  UdpNm Max Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the maximum value in numerical based data.
  \{
*/
[!IF "$sw_CommState = 'STD_ON'"!]#define UDPNM_MAX_COMMSTATE                                                                         255u
[!ENDIF!][!//
#define UDPNM_MAX_COORDREADYTOSLEEPSTATE                                                            255u
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]#define UDPNM_MAX_IMMEDIATENMMSGCOUNT                                                               255u
[!ENDIF!][!//
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UDPNM_MAX_MSGREQUEST                                                                        255u
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UDPNM_MAX_MSGTIMEOUTTIMER                                                                   65535u
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UDPNM_MAX_MSGTIMER                                                                          65535u
[!ENDIF!][!//
#define UDPNM_MAX_NETWORKRESTARTFLAG                                                                255u
#define UDPNM_MAX_NMSTATE                                                                           255u
[!IF "$sw_PnClusterReq = 'STD_ON'"!]#define UDPNM_MAX_PNCLUSTERREQ                                                                      255u
#define UDPNM_MAX_PNCLUSTERREQNEW                                                                   255u
#define UDPNM_MAX_PNCLUSTERRESETTIMER                                                               65535u
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]#define UDPNM_MAX_PNCLUSTERREQEXT                                                                   255u
#define UDPNM_MAX_PNCLUSTERREQEXTNEW                                                                255u
#define UDPNM_MAX_PNCLUSTERRESETTIMEREXT                                                            65535u
[!ENDIF!][!//
[!IF "$sw_RemoteSleepTimer = 'STD_ON'"!]#define UDPNM_MAX_REMOTESLEEPTIMER                                                                  65535u
[!ENDIF!][!//
#define UDPNM_MAX_REPEATMSGTIMER                                                                    65535u
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UDPNM_MAX_RXMESSAGEDATA                                                                     255u
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]#define UDPNM_MAX_SYNCPNCSHUTDOWNREQ                                                                255u
#define UDPNM_MAX_SYNCPNCSHUTDOWNREQEXT                                                             255u
#define UDPNM_MAX_SYNCPNCSHUTDOWNREQNEW                                                             255u
[!ENDIF!][!//
#define UDPNM_MAX_TIMEOUTTIMER                                                                      65535u
#define UDPNM_MAX_TXCONTROLSTATE                                                                    255u
#define UDPNM_MAX_TXCONTROLSTATEREQUEST                                                             255u
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UDPNM_MAX_TXMESSAGEDATA                                                                     255u
[!ENDIF!][!//
#define UDPNM_MAX_WAITBUSSLEEPTIMER                                                                 4294967295u
/**
  \}
*/

/**
  \defgroup  UdpNmPCNoReferenceDefines  UdpNm No Reference Defines (PRE_COMPILE)
  \brief  These defines are used to indicate unused indexes in data relations.
  \{
*/
[!IF "$sw_PnEraRxPduId = 'STD_ON'"!]#define UDPNM_NO_PNERARXPDUIDOFCHANNELCONFIG                                                        255u
[!ENDIF!][!//
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]#define UDPNM_NO_PBPNCCLUSTERCONFIGEXTENDIDXOFPBCHANNELCONFIG                                       [!"$no_PbPncExtIdx"!]
#define UDPNM_NO_PBPNCCLUSTERCONFIGEXTSTARTIDXOFPBCHANNELCONFIG                                     [!"$no_PbPncExtIdx"!]
#define UDPNM_NO_PNCLUSTERRESETTIMEREXTENDIDXOFPBPNCCLUSTERCONFIGEXT                                [!"$no_PnRstExtIdx"!]
#define UDPNM_NO_PNCLUSTERRESETTIMEREXTSTARTIDXOFPBPNCCLUSTERCONFIGEXT                              [!"$no_PnRstExtIdx"!]
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
#define UDPNM_NO_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                               [!"$no_RxBufIdx"!]
#define UDPNM_NO_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                             [!"$no_RxBufIdx"!]
[!IF "$sw_RxMsg_CBV = 'STD_ON'"!]#define UDPNM_NO_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                              [!"$no_RxBufIdx"!]
[!ENDIF!][!//
[!IF "$sw_RxMsg_CarWupByte = 'STD_ON'"!]#define UDPNM_NO_RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG                                    [!"$no_RxBufIdx"!]
[!ENDIF!][!//
[!IF "$sw_RxMsg_NID = 'STD_ON'"!]#define UDPNM_NO_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                              [!"$no_RxBufIdx"!]
[!ENDIF!][!//
#define UDPNM_NO_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                      [!"$no_RxBufIdx"!]
#define UDPNM_NO_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                    [!"$no_RxBufIdx"!]
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
#define UDPNM_NO_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                               [!"$no_TxBufIdx"!]
#define UDPNM_NO_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                             [!"$no_TxBufIdx"!]
[!IF "$sw_TxMsg_CBV = 'STD_ON'"!]#define UDPNM_NO_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                              [!"$no_TxBufIdx"!]
[!ENDIF!][!//
[!IF "$sw_TxMsg_NID = 'STD_ON'"!]#define UDPNM_NO_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                              [!"$no_TxBufIdx"!]
[!ENDIF!][!//
[!IF "$sw_TxMsg_PnMask = 'STD_ON'"!]#define UDPNM_NO_TXMESSAGEDATA_PNFILTERMASKENDIDXOFPBCHANNELCONFIG                                  [!"$no_TxBufIdx"!]
#define UDPNM_NO_TXMESSAGEDATA_PNFILTERMASKSTARTIDXOFPBCHANNELCONFIG                                [!"$no_TxBufIdx"!]
[!ENDIF!][!//
#define UDPNM_NO_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                      [!"$no_TxBufIdx"!]
#define UDPNM_NO_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                    [!"$no_TxBufIdx"!]
[!ENDIF!][!//
[!IF "$sw_TxPduId = 'STD_ON'"!]#define UDPNM_NO_TXPDUIDOFPBCHANNELCONFIG                                                           255u
[!ENDIF!][!//
[!IF "$sw_TxUserDataPduId = 'STD_ON'"!]#define UDPNM_NO_TXUSERDATAPDUIDOFPBCHANNELCONFIG                                                   255u
[!ENDIF!][!//
[!IF "$sw_PnEiraRxPduId = 'STD_ON'"!]#define UDPNM_NO_PNEIRARXPDUID                                                                      255u
[!ENDIF!][!//
[!IF "$sw_PnClusterResetTimer = 'STD_ON'"!]#define UDPNM_NO_PNCLUSTERRESETTIMERENDIDXOFPNINFOBYTECONFIG                                        [!"$no_PnRstIdx"!]
#define UDPNM_NO_PNCLUSTERRESETTIMERSTARTIDXOFPNINFOBYTECONFIG                                      [!"$no_PnRstIdx"!]
[!ENDIF!][!//
#define UDPNM_NO_SYSTONMCHIND                                                                       255u
/**
  \}
*/

/**
  \defgroup  UdpNmPCIsReducedToDefineDefines  UdpNm Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/
[!IF "$sw_ActivePncCoord = 'STD_ON'"!]#define UDPNM_ISDEF_ACTIVEPNCCOORDINATORCHANNELOFCHANNELCONFIG                                      STD_OFF
[!ENDIF!][!//
[!IF "$sw_ActiveWupBit = 'STD_ON'"!]#define UDPNM_ISDEF_ACTIVEWAKEUPBITENABLEDOFCHANNELCONFIG                                           STD_OFF
[!ENDIF!][!//
[!IF "$sw_AllMsgKeepAwake = 'STD_ON'"!]#define UDPNM_ISDEF_ALLMESSAGESKEEPAWAKEOFCHANNELCONFIG                                             STD_OFF
[!ENDIF!][!//
[!IF "$sw_CarWupBitMask = 'STD_ON'"!]#define UDPNM_ISDEF_CARWAKEUPBITMASKOFCHANNELCONFIG                                                 STD_OFF
[!ENDIF!][!//
[!IF "$sw_CarWupBytePos = 'STD_ON'"!]#define UDPNM_ISDEF_CARWAKEUPBYTEPOSITIONOFCHANNELCONFIG                                            STD_OFF
[!ENDIF!][!//
[!IF "$sw_CarWupFilterEn = 'STD_ON'"!]#define UDPNM_ISDEF_CARWAKEUPFILTERENABLEDOFCHANNELCONFIG                                           STD_OFF
[!ENDIF!][!//
[!IF "$sw_CarWupFilterNodeId = 'STD_ON'"!]#define UDPNM_ISDEF_CARWAKEUPFILTERNODEIDOFCHANNELCONFIG                                            STD_OFF
[!ENDIF!][!//
[!IF "$sw_CarWupRxEn = 'STD_ON'"!]#define UDPNM_ISDEF_CARWAKEUPRXENABLEDOFCHANNELCONFIG                                               STD_OFF
[!ENDIF!][!//
#define UDPNM_ISDEF_CHANNELIDOFCHANNELCONFIG                                                        STD_OFF
[!IF "$sw_ComControlEn = 'STD_ON'"!]#define UDPNM_ISDEF_COMCONTROLENABLEDOFCHANNELCONFIG                                                STD_OFF
[!ENDIF!][!//
[!IF "$sw_CriBitAlwaysEn = 'STD_ON'"!]#define UDPNM_ISDEF_CRIBITALWAYSENABLEDOFCHANNELCONFIG                                              STD_OFF
[!ENDIF!][!//
[!IF "$sw_ImmNmCycleTime = 'STD_ON'"!]#define UDPNM_ISDEF_IMMEDIATENMCYCLETIMEOFCHANNELCONFIG                                             STD_OFF
[!ENDIF!][!//
[!IF "$sw_ImmNmTrans = 'STD_ON'"!]#define UDPNM_ISDEF_IMMEDIATENMTRANSMISSIONSOFCHANNELCONFIG                                         STD_OFF
[!ENDIF!][!//
[!IF "$sw_ImmRestartEn = 'STD_ON'"!]#define UDPNM_ISDEF_IMMEDIATERESTARTENABLEDOFCHANNELCONFIG                                          STD_OFF
[!ENDIF!][!//
#define UDPNM_ISDEF_MSGCYCLETIMEOFCHANNELCONFIG                                                     STD_OFF
#define UDPNM_ISDEF_MSGTIMEOUTTIMEOFCHANNELCONFIG                                                   STD_OFF
[!IF "$sw_NodeDetectionEn = 'STD_ON'"!]#define UDPNM_ISDEF_NODEDETECTIONENABLEDOFCHANNELCONFIG                                             STD_OFF
[!ENDIF!][!//
[!IF "$sw_NodeIdEn = 'STD_ON'"!]#define UDPNM_ISDEF_NODEIDENABLEDOFCHANNELCONFIG                                                    STD_OFF
[!ENDIF!][!//
[!IF "$sw_PduCbvPos = 'STD_ON'"!]#define UDPNM_ISDEF_PDUCBVPOSITIONOFCHANNELCONFIG                                                   STD_OFF
[!ENDIF!][!//
[!IF "$sw_PduNidPos = 'STD_ON'"!]#define UDPNM_ISDEF_PDUNIDPOSITIONOFCHANNELCONFIG                                                   STD_OFF
[!ENDIF!][!//
[!IF "$sw_PnEraCalcEn = 'STD_ON'"!]#define UDPNM_ISDEF_PNERACALCENABLEDOFCHANNELCONFIG                                                 STD_OFF
[!ENDIF!][!//
[!IF "$sw_PnEraRxPduId = 'STD_ON'"!]#define UDPNM_ISDEF_PNERARXPDUIDOFCHANNELCONFIG                                                     STD_OFF
[!ENDIF!][!//
[!IF "$sw_PnHandleMultiReq = 'STD_ON'"!]#define UDPNM_ISDEF_PNHANDLEMULTIPLENETWORKREQUESTOFCHANNELCONFIG                                   STD_OFF
[!ENDIF!][!//
[!IF "$sw_PnSyncMsgTo = 'STD_ON'"!]#define UDPNM_ISDEF_PNSYNCSHUTDOWNMESSAGETIMEOUTTIMEOFCHANNELCONFIG                                 STD_OFF
[!ENDIF!][!//
[!IF "$sw_PnSyncRetrans = 'STD_ON'"!]#define UDPNM_ISDEF_PNSYNCSHUTDOWNRETRANSMISSIONDURATIONOFCHANNELCONFIG                             STD_OFF
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndTime = 'STD_ON'"!]#define UDPNM_ISDEF_REMOTESLEEPINDTIMEOFCHANNELCONFIG                                               STD_OFF
[!ENDIF!][!//
#define UDPNM_ISDEF_REPEATMESSAGETIMEOFCHANNELCONFIG                                                STD_OFF
[!IF "$sw_RepeatMsgIndEn = 'STD_ON'"!]#define UDPNM_ISDEF_REPEATMSGINDENABLEDOFCHANNELCONFIG                                              STD_OFF
[!ENDIF!][!//
[!IF "$sw_RetryFirstMsgReq = 'STD_ON'"!]#define UDPNM_ISDEF_RETRYFIRSTMESSAGEREQUESTOFCHANNELCONFIG                                         STD_OFF
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownEn = 'STD_ON'"!]#define UDPNM_ISDEF_SYNCHRONIZEDPNCSHUTDOWNENABLEDOFCHANNELCONFIG                                   STD_OFF
[!ENDIF!][!//
#define UDPNM_ISDEF_TIMEOUTTIMEOFCHANNELCONFIG                                                      STD_OFF
#define UDPNM_ISDEF_WAITBUSSLEEPTIMEOFCHANNELCONFIG                                                 STD_OFF
[!IF "$sw_AllowTriggeredMsgTx = 'STD_ON'"!]#define UDPNM_ISDEF_ALLOWTRIGGEREDMSGTRANSMISSIONOFPBCHANNELCONFIG                                  STD_OFF
[!ENDIF!][!//
#define UDPNM_ISDEF_MSGCYCLEOFFSETOFPBCHANNELCONFIG                                                 STD_OFF
[!IF "$sw_NodeId = 'STD_ON'"!]#define UDPNM_ISDEF_NODEIDOFPBCHANNELCONFIG                                                         STD_OFF
[!ENDIF!][!//
[!IF "$sw_PnEnabled = 'STD_ON'"!]#define UDPNM_ISDEF_PNENABLEDOFPBCHANNELCONFIG                                                      STD_OFF
[!ENDIF!][!//
[!IF "$sw_PnResetTime = 'STD_ON'"!]#define UDPNM_ISDEF_PNRESETTIMEOFPBCHANNELCONFIG                                                    STD_OFF
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
#define UDPNM_ISDEF_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                            STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATALENGTHOFPBCHANNELCONFIG                                            STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                          STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATAUSEDOFPBCHANNELCONFIG                                              STD_OFF
[!IF "$sw_RxMsg_CBV = 'STD_ON'"!]#define UDPNM_ISDEF_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                           STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG                                          STD_OFF
[!ENDIF!][!//
[!IF "$sw_RxMsg_CarWupByte = 'STD_ON'"!]#define UDPNM_ISDEF_RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG                                 STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATA_CARWAKEUPBYTEUSEDOFPBCHANNELCONFIG                                STD_OFF
[!ENDIF!][!//
[!IF "$sw_RxMsg_NID = 'STD_ON'"!]#define UDPNM_ISDEF_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                           STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG                                          STD_OFF
[!ENDIF!][!//
#define UDPNM_ISDEF_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                   STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG                                   STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                 STD_OFF
#define UDPNM_ISDEF_RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG                                     STD_OFF
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
#define UDPNM_ISDEF_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                            STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATALENGTHOFPBCHANNELCONFIG                                            STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                          STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATAUSEDOFPBCHANNELCONFIG                                              STD_OFF
[!IF "$sw_TxMsg_CBV = 'STD_ON'"!]#define UDPNM_ISDEF_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                           STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG                                          STD_OFF
[!ENDIF!][!//
[!IF "$sw_TxMsg_NID = 'STD_ON'"!]#define UDPNM_ISDEF_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                           STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG                                          STD_OFF
[!ENDIF!][!//
[!IF "$sw_TxMsg_PnMask = 'STD_ON'"!]#define UDPNM_ISDEF_TXMESSAGEDATA_PNFILTERMASKENDIDXOFPBCHANNELCONFIG                               STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATA_PNFILTERMASKSTARTIDXOFPBCHANNELCONFIG                             STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATA_PNFILTERMASKUSEDOFPBCHANNELCONFIG                                 STD_OFF
[!ENDIF!][!//
#define UDPNM_ISDEF_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                   STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG                                   STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                 STD_OFF
#define UDPNM_ISDEF_TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG                                     STD_OFF
[!ENDIF!][!//
[!IF "$sw_TxPduId = 'STD_ON'"!]#define UDPNM_ISDEF_TXPDUIDOFPBCHANNELCONFIG                                                        STD_OFF
[!ENDIF!][!//
[!IF "$sw_TxUserDataPduId = 'STD_ON'"!]#define UDPNM_ISDEF_TXUSERDATAPDUIDOFPBCHANNELCONFIG                                                STD_OFF
[!ENDIF!][!//
#define UDPNM_ISDEF_SYSTONMCHIND                                                                    STD_OFF
#define UDPNM_ISDEF_CHANNELCONFIGOFPCCONFIG                                                         STD_ON
[!IF "$sw_CommState = 'STD_ON'"!]#define UDPNM_ISDEF_COMMSTATEOFPCCONFIG                                                             STD_ON
[!ENDIF!][!//
#define UDPNM_ISDEF_COORDREADYTOSLEEPSTATEOFPCCONFIG                                                STD_ON
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]#define UDPNM_ISDEF_MODULEINITIALIZEDOFPCCONFIG                                                     STD_ON
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UDPNM_ISDEF_MSGCONFIRMATIONFLAGOFPCCONFIG                                                   STD_ON
[!ENDIF!][!//
#define UDPNM_ISDEF_MSGINDICATIONFLAGOFPCCONFIG                                                     STD_ON
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UDPNM_ISDEF_MSGREQUESTOFPCCONFIG                                                            STD_ON
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UDPNM_ISDEF_MSGTIMEOUTTIMEROFPCCONFIG                                                       STD_ON
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UDPNM_ISDEF_MSGTIMEROFPCCONFIG                                                              STD_ON
[!ENDIF!][!//
#define UDPNM_ISDEF_NETWORKRESTARTFLAGOFPCCONFIG                                                    STD_ON
#define UDPNM_ISDEF_NMSTATEOFPCCONFIG                                                               STD_ON
#define UDPNM_ISDEF_PBCHANNELCONFIGOFPCCONFIG                                                       STD_ON
#define UDPNM_ISDEF_REPEATMSGTIMEROFPCCONFIG                                                        STD_ON
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UDPNM_ISDEF_RXMESSAGEDATAOFPCCONFIG                                                         STD_ON
[!ENDIF!][!//
#define UDPNM_ISDEF_SYSTONMCHINDOFPCCONFIG                                                          STD_ON
#define UDPNM_ISDEF_TIMEOUTTIMEROFPCCONFIG                                                          STD_ON
#define UDPNM_ISDEF_TXCONTROLSTATEOFPCCONFIG                                                        STD_ON
#define UDPNM_ISDEF_TXCONTROLSTATEREQUESTOFPCCONFIG                                                 STD_ON
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UDPNM_ISDEF_TXMESSAGEDATAOFPCCONFIG                                                         STD_ON
[!ENDIF!][!//
#define UDPNM_ISDEF_WAITBUSSLEEPTIMEROFPCCONFIG                                                     STD_ON
/**
  \}
*/

/**
  \defgroup  UdpNmPCEqualsAlwaysToDefines  UdpNm Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/
#define UDPNM_EQ2_CHANNELIDOFCHANNELCONFIG
#define UDPNM_EQ2_MSGCYCLETIMEOFCHANNELCONFIG
#define UDPNM_EQ2_MSGTIMEOUTTIMEOFCHANNELCONFIG
[!IF "$sw_NodeIdEn = 'STD_ON'"!]#define UDPNM_EQ2_NODEIDENABLEDOFCHANNELCONFIG
[!ENDIF!][!//
[!IF "$sw_PduCbvPos = 'STD_ON'"!]#define UDPNM_EQ2_PDUCBVPOSITIONOFCHANNELCONFIG
[!ENDIF!][!//
[!IF "$sw_PduNidPos = 'STD_ON'"!]#define UDPNM_EQ2_PDUNIDPOSITIONOFCHANNELCONFIG
[!ENDIF!][!//
#define UDPNM_EQ2_REPEATMESSAGETIMEOFCHANNELCONFIG
#define UDPNM_EQ2_TIMEOUTTIMEOFCHANNELCONFIG
#define UDPNM_EQ2_WAITBUSSLEEPTIMEOFCHANNELCONFIG
#define UDPNM_EQ2_MSGCYCLEOFFSETOFPBCHANNELCONFIG
[!IF "$sw_NodeId = 'STD_ON'"!]#define UDPNM_EQ2_NODEIDOFPBCHANNELCONFIG
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
#define UDPNM_EQ2_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_RXMESSAGEDATALENGTHOFPBCHANNELCONFIG
#define UDPNM_EQ2_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_RXMESSAGEDATAUSEDOFPBCHANNELCONFIG
[!IF "$sw_RxMsg_CBV = 'STD_ON'"!]#define UDPNM_EQ2_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG
[!ENDIF!][!//
[!IF "$sw_RxMsg_NID = 'STD_ON'"!]#define UDPNM_EQ2_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG
[!ENDIF!][!//
#define UDPNM_EQ2_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG
#define UDPNM_EQ2_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
#define UDPNM_EQ2_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_TXMESSAGEDATALENGTHOFPBCHANNELCONFIG
#define UDPNM_EQ2_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_TXMESSAGEDATAUSEDOFPBCHANNELCONFIG
[!IF "$sw_TxMsg_CBV = 'STD_ON'"!]#define UDPNM_EQ2_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG
[!ENDIF!][!//
[!IF "$sw_TxMsg_NID = 'STD_ON'"!]#define UDPNM_EQ2_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG
[!ENDIF!][!//
#define UDPNM_EQ2_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG
#define UDPNM_EQ2_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG
#define UDPNM_EQ2_TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG
[!ENDIF!][!//
[!IF "$sw_TxPduId = 'STD_ON'"!]#define UDPNM_EQ2_TXPDUIDOFPBCHANNELCONFIG
[!ENDIF!][!//
[!IF "$sw_TxUserDataPduId = 'STD_ON'"!]#define UDPNM_EQ2_TXUSERDATAPDUIDOFPBCHANNELCONFIG
[!ENDIF!][!//
#define UDPNM_EQ2_SYSTONMCHIND
#define UDPNM_EQ2_CHANNELCONFIGOFPCCONFIG                                                           UdpNm_ChannelConfig
[!IF "$sw_CommState = 'STD_ON'"!]#define UDPNM_EQ2_COMMSTATEOFPCCONFIG                                                               UdpNm_CommState.raw
[!ENDIF!][!//
#define UDPNM_EQ2_COORDREADYTOSLEEPSTATEOFPCCONFIG                                                  UdpNm_CoordReadyToSleepState.raw
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]#define UDPNM_EQ2_MODULEINITIALIZEDOFPCCONFIG                                                       (&(UdpNm_ModuleInitialized))
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UDPNM_EQ2_MSGCONFIRMATIONFLAGOFPCCONFIG                                                     UdpNm_MsgConfirmationFlag.raw
[!ENDIF!][!//
#define UDPNM_EQ2_MSGINDICATIONFLAGOFPCCONFIG                                                       UdpNm_MsgIndicationFlag.raw
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UDPNM_EQ2_MSGREQUESTOFPCCONFIG                                                              UdpNm_MsgRequest.raw
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UDPNM_EQ2_MSGTIMEOUTTIMEROFPCCONFIG                                                         UdpNm_MsgTimeoutTimer.raw
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UDPNM_EQ2_MSGTIMEROFPCCONFIG                                                                UdpNm_MsgTimer.raw
[!ENDIF!][!//
#define UDPNM_EQ2_NETWORKRESTARTFLAGOFPCCONFIG                                                      UdpNm_NetworkRestartFlag.raw
#define UDPNM_EQ2_NMSTATEOFPCCONFIG                                                                 UdpNm_NmState.raw
#define UDPNM_EQ2_PBCHANNELCONFIGOFPCCONFIG                                                         UdpNm_PbChannelConfig
#define UDPNM_EQ2_REPEATMSGTIMEROFPCCONFIG                                                          UdpNm_RepeatMsgTimer.raw
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UDPNM_EQ2_RXMESSAGEDATAOFPCCONFIG                                                           UdpNm_RxMessageData
[!ENDIF!][!//
#define UDPNM_EQ2_SYSTONMCHINDOFPCCONFIG                                                            UdpNm_SysToNmChInd
#define UDPNM_EQ2_TIMEOUTTIMEROFPCCONFIG                                                            UdpNm_TimeoutTimer.raw
#define UDPNM_EQ2_TXCONTROLSTATEOFPCCONFIG                                                          UdpNm_TxControlState.raw
#define UDPNM_EQ2_TXCONTROLSTATEREQUESTOFPCCONFIG                                                   UdpNm_TxControlStateRequest.raw
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UDPNM_EQ2_TXMESSAGEDATAOFPCCONFIG                                                           UdpNm_TxMessageData
[!ENDIF!][!//
#define UDPNM_EQ2_WAITBUSSLEEPTIMEROFPCCONFIG                                                       UdpNm_WaitBusSleepTimer.raw
/**
  \}
*/

/**
  \defgroup  UdpNmPCSymbolicInitializationPointers  UdpNm Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/
#define UdpNm_Config_Ptr                                                                            NULL_PTR  /**< symbolic identifier which shall be used to initialize 'UdpNm' */
/**
  \}
*/

/**
  \defgroup  UdpNmPCInitializationSymbols  UdpNm Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/
#define UdpNm_Config                                                                                NULL_PTR  /**< symbolic identifier which could be used to initialize 'UdpNm */
/**
  \}
*/

/**
  \defgroup  UdpNmPCGeneral  UdpNm General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/
#define UDPNM_CHECK_INIT_POINTER                                                                    STD_OFF
#define UDPNM_FINAL_MAGIC_NUMBER                                                                    0x211Eu
#define UDPNM_INDIVIDUAL_POSTBUILD                                                                  STD_OFF
#define UDPNM_INIT_DATA                                                                             UDPNM_CONST
#define UDPNM_INIT_DATA_HASH_CODE                                                                   1834652678
#define UDPNM_USE_ECUM_BSW_ERROR_HOOK                                                               STD_OFF
#define UDPNM_USE_INIT_POINTER                                                                      STD_OFF
/**
  \}
*/

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/**
  \defgroup  UdpNmPBDataSwitches  UdpNm Data Switches  (POST_BUILD)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/
#define UDPNM_PBCONFIG                                                                              STD_OFF
#define UDPNM_LTCONFIGIDXOFPBCONFIG                                                                 STD_OFF
#define UDPNM_PCCONFIGIDXOFPBCONFIG                                                                 STD_OFF
/**
  \}
*/

/**********************************************************************************************************************
  GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/**
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**
  \defgroup  UdpNmPCGetConstantDuplicatedRootDataMacros  UdpNm Get Constant Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated by constance root data elements.
  \{
*/
#define UdpNm_GetChannelConfigOfPCConfig()                                                          UdpNm_ChannelConfig
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_GetCommStateOfPCConfig()                                                              UdpNm_CommState.raw
[!ENDIF!][!//
#define UdpNm_GetCoordReadyToSleepStateOfPCConfig()                                                 UdpNm_CoordReadyToSleepState.raw
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]#define UdpNm_GetImmediateNmMsgCountOfPCConfig()                                                    UdpNm_ImmediateNmMsgCount.raw
[!ENDIF!][!//
[!IF "$sw_ImmRestartFailedFlag = 'STD_ON'"!]#define UdpNm_GetImmediateRestartFailedFlagOfPCConfig()                                             UdpNm_ImmediateRestartFailedFlag.raw
[!ENDIF!][!//
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]#define UdpNm_GetModuleInitializedOfPCConfig()                                                      (&(UdpNm_ModuleInitialized))
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_GetMsgConfirmationFlagOfPCConfig()                                                    UdpNm_MsgConfirmationFlag.raw
[!ENDIF!][!//
#define UdpNm_GetMsgIndicationFlagOfPCConfig()                                                      UdpNm_MsgIndicationFlag.raw
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_GetMsgRequestOfPCConfig()                                                             UdpNm_MsgRequest.raw
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_GetMsgTimeoutTimerOfPCConfig()                                                        UdpNm_MsgTimeoutTimer.raw
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_GetMsgTimerOfPCConfig()                                                               UdpNm_MsgTimer.raw
[!ENDIF!][!//
#define UdpNm_GetNetworkRestartFlagOfPCConfig()                                                     UdpNm_NetworkRestartFlag.raw
#define UdpNm_GetNmStateOfPCConfig()                                                                UdpNm_NmState.raw
#define UdpNm_GetPbChannelConfigOfPCConfig()                                                        UdpNm_PbChannelConfig
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]#define UdpNm_GetPbPncClusterConfigExtOfPCConfig()                                                  UdpNm_PbPncClusterConfigExt
[!ENDIF!][!//
[!IF "$sw_PnClusterReq = 'STD_ON'"!]#define UdpNm_GetPnClusterReqOfPCConfig()                                                           UdpNm_PnClusterReq
#define UdpNm_GetPnClusterReqNewOfPCConfig()                                                        UdpNm_PnClusterReqNew
#define UdpNm_GetPnClusterResetTimerOfPCConfig()                                                    UdpNm_PnClusterResetTimer
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]#define UdpNm_GetPnClusterReqExtOfPCConfig()                                                        UdpNm_PnClusterReqExt
#define UdpNm_GetPnClusterReqExtNewOfPCConfig()                                                     UdpNm_PnClusterReqExtNew
#define UdpNm_GetPnClusterResetTimerExtOfPCConfig()                                                 UdpNm_PnClusterResetTimerExt
[!ENDIF!][!//
[!IF "$sw_PnEiraCalcEnabled = 'STD_ON'"!]#define UdpNm_IsPnEiraCalcEnabledOfPCConfig()                                                       TRUE
[!ENDIF!][!//
[!IF "$sw_PnEiraRxPduId = 'STD_ON'"!]#define UdpNm_GetPnEiraRxPduIdOfPCConfig()                                                          [!"$u_pn_eira_rx_sym"!]
[!ENDIF!][!//
[!IF "$sw_PnEnabledInVariant = 'STD_ON'"!]#define UdpNm_IsPnEnabledInVariantOfPCConfig()                                                      TRUE
[!ENDIF!][!//
[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!]#define UdpNm_GetPnInfoByteConfigOfPCConfig()                                                       UdpNm_PnInfoByteConfig
[!ENDIF!][!//
[!IF "$sw_PnInfoLength = 'STD_ON'"!]#define UdpNm_GetPnInfoLengthOfPCConfig()                                                           [!"num:i($u_pn_info_len)"!]u
[!ENDIF!][!//
[!IF "$sw_PnInfoOffset = 'STD_ON'"!]#define UdpNm_GetPnInfoOffsetOfPCConfig()                                                           [!"num:i($u_pn_info_off)"!]u
[!ENDIF!][!//
[!IF "$sw_PnSyncShutdownErrReact = 'STD_ON'"!]#define UdpNm_IsPnSyncShutdownErrorReactionEnabledOfPCConfig()                                      TRUE
[!ENDIF!][!//
[!IF "$sw_PnsrMsgTxOngoing = 'STD_ON'"!]#define UdpNm_GetPnsrMessageTransmissionOngoingOfPCConfig()                                         UdpNm_PnsrMessageTransmissionOngoing.raw
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndState = 'STD_ON'"!]#define UdpNm_GetRemoteSleepIndStateOfPCConfig()                                                    UdpNm_RemoteSleepIndState.raw
#define UdpNm_GetRemoteSleepTimerOfPCConfig()                                                       UdpNm_RemoteSleepTimer.raw
[!ENDIF!][!//
[!IF "$sw_RepeatMsgBitIndFlag = 'STD_ON'"!]#define UdpNm_GetRepeatMsgBitIndFlagOfPCConfig()                                                    UdpNm_RepeatMsgBitIndFlag.raw
#define UdpNm_GetRepeatMsgReqFlagOfPCConfig()                                                       UdpNm_RepeatMsgReqFlag.raw
[!ENDIF!][!//
#define UdpNm_GetRepeatMsgTimerOfPCConfig()                                                         UdpNm_RepeatMsgTimer.raw
[!IF "$sw_RetryFirstMsgReqFlag = 'STD_ON'"!]#define UdpNm_GetRetryFirstMessageRequestFlagOfPCConfig()                                           UdpNm_RetryFirstMessageRequestFlag.raw
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_GetRxMessageDataOfPCConfig()                                                          UdpNm_RxMessageData
[!ENDIF!][!//
#define UdpNm_GetSizeOfChannelConfigOfPCConfig()                                                    [!"num:i($u_ch_cnt)"!]u
#define UdpNm_GetSizeOfPbChannelConfigOfPCConfig()                                                  [!"num:i($u_ch_cnt)"!]u
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]#define UdpNm_GetSizeOfPbPncClusterConfigExtOfPCConfig()                                            [!"num:i($u_pb_pnc_ext_cnt)"!]u
[!ENDIF!][!//
[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!]#define UdpNm_GetSizeOfPnInfoByteConfigOfPCConfig()                                                 [!"num:i($u_pn_info_cnt)"!]u
[!ENDIF!][!//
#define UdpNm_GetSizeOfSysToNmChIndOfPCConfig()                                                     [!"num:i($u_sys_ch_cnt)"!]u
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_GetSizeOfTxMessageDataOfPCConfig()                                                    [!"num:i($u_tot_tx_bytes)"!]u
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]#define UdpNm_GetSyncPncShutdownReqOfPCConfig()                                                     UdpNm_SyncPncShutdownReq
#define UdpNm_GetSyncPncShutdownReqExtOfPCConfig()                                                  UdpNm_SyncPncShutdownReqExt
#define UdpNm_GetSyncPncShutdownReqNewOfPCConfig()                                                  UdpNm_SyncPncShutdownReqNew
[!ENDIF!][!//
#define UdpNm_GetSysToNmChIndOfPCConfig()                                                           UdpNm_SysToNmChInd
#define UdpNm_GetTimeoutTimerOfPCConfig()                                                           UdpNm_TimeoutTimer.raw
#define UdpNm_GetTxControlStateOfPCConfig()                                                         UdpNm_TxControlState.raw
#define UdpNm_GetTxControlStateRequestOfPCConfig()                                                  UdpNm_TxControlStateRequest.raw
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_GetTxMessageDataOfPCConfig()                                                          UdpNm_TxMessageData
[!ENDIF!][!//
#define UdpNm_GetWaitBusSleepTimerOfPCConfig()                                                      UdpNm_WaitBusSleepTimer.raw
/**
  \}
*/

/**
  \defgroup  UdpNmPCGetDuplicatedRootDataMacros  UdpNm Get Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated root data elements.
  \{
*/
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_GetSizeOfCommStateOfPCConfig()                                                        UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfCoordReadyToSleepStateOfPCConfig()                                           UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]#define UdpNm_GetSizeOfImmediateNmMsgCountOfPCConfig()                                              UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_ImmRestartFailedFlag = 'STD_ON'"!]#define UdpNm_GetSizeOfImmediateRestartFailedFlagOfPCConfig()                                       UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_GetSizeOfMsgConfirmationFlagOfPCConfig()                                              UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfMsgIndicationFlagOfPCConfig()                                                UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_GetSizeOfMsgRequestOfPCConfig()                                                       UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_GetSizeOfMsgTimeoutTimerOfPCConfig()                                                  UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_GetSizeOfMsgTimerOfPCConfig()                                                         UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfNetworkRestartFlagOfPCConfig()                                               UdpNm_GetSizeOfChannelConfigOfPCConfig()
#define UdpNm_GetSizeOfNmStateOfPCConfig()                                                          UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!IF "$sw_PnClusterReq = 'STD_ON'"!]#define UdpNm_GetSizeOfPnClusterReqOfPCConfig()                                                     UdpNm_GetSizeOfPnInfoByteConfigOfPCConfig()
#define UdpNm_GetSizeOfPnClusterReqNewOfPCConfig()                                                  UdpNm_GetSizeOfPnInfoByteConfigOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]#define UdpNm_GetSizeOfPnClusterReqExtOfPCConfig()                                                  UdpNm_GetSizeOfPbPncClusterConfigExtOfPCConfig()
#define UdpNm_GetSizeOfPnClusterReqExtNewOfPCConfig()                                               UdpNm_GetSizeOfPbPncClusterConfigExtOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_PnsrMsgTxOngoing = 'STD_ON'"!]#define UdpNm_GetSizeOfPnsrMessageTransmissionOngoingOfPCConfig()                                   UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndState = 'STD_ON'"!]#define UdpNm_GetSizeOfRemoteSleepIndStateOfPCConfig()                                              UdpNm_GetSizeOfChannelConfigOfPCConfig()
#define UdpNm_GetSizeOfRemoteSleepTimerOfPCConfig()                                                 UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_RepeatMsgBitIndFlag = 'STD_ON'"!]#define UdpNm_GetSizeOfRepeatMsgBitIndFlagOfPCConfig()                                              UdpNm_GetSizeOfChannelConfigOfPCConfig()
#define UdpNm_GetSizeOfRepeatMsgReqFlagOfPCConfig()                                                 UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfRepeatMsgTimerOfPCConfig()                                                   UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!IF "$sw_RetryFirstMsgReqFlag = 'STD_ON'"!]#define UdpNm_GetSizeOfRetryFirstMessageRequestFlagOfPCConfig()                                     UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]#define UdpNm_GetSizeOfSyncPncShutdownReqOfPCConfig()                                               UdpNm_GetSizeOfPbPncClusterConfigExtOfPCConfig()
#define UdpNm_GetSizeOfSyncPncShutdownReqExtOfPCConfig()                                            UdpNm_GetSizeOfPbPncClusterConfigExtOfPCConfig()
#define UdpNm_GetSizeOfSyncPncShutdownReqNewOfPCConfig()                                            UdpNm_GetSizeOfPbPncClusterConfigExtOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfTimeoutTimerOfPCConfig()                                                     UdpNm_GetSizeOfChannelConfigOfPCConfig()
#define UdpNm_GetSizeOfTxControlStateOfPCConfig()                                                   UdpNm_GetSizeOfChannelConfigOfPCConfig()
#define UdpNm_GetSizeOfTxControlStateRequestOfPCConfig()                                            UdpNm_GetSizeOfChannelConfigOfPCConfig()
#define UdpNm_GetSizeOfWaitBusSleepTimerOfPCConfig()                                                UdpNm_GetSizeOfChannelConfigOfPCConfig()
/**
  \}
*/

/**
  \defgroup  UdpNmPCGetDataMacros  UdpNm Get Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/
[!IF "$sw_ActivePncCoord = 'STD_ON'"!]#define UdpNm_IsActivePncCoordinatorChannelOfChannelConfig(Index)                                   ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].ActivePncCoordinatorChannelOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_ActiveWupBit = 'STD_ON'"!]#define UdpNm_IsActiveWakeUpBitEnabledOfChannelConfig(Index)                                        ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].ActiveWakeUpBitEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_AllMsgKeepAwake = 'STD_ON'"!]#define UdpNm_IsAllMessagesKeepAwakeOfChannelConfig(Index)                                          ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].AllMessagesKeepAwakeOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_CarWupBitMask = 'STD_ON'"!]#define UdpNm_GetCarWakeUpBitMaskOfChannelConfig(Index)                                             (UdpNm_GetChannelConfigOfPCConfig()[(Index)].CarWakeUpBitMaskOfChannelConfig)
#define UdpNm_GetCarWakeUpBytePositionOfChannelConfig(Index)                                        (UdpNm_GetChannelConfigOfPCConfig()[(Index)].CarWakeUpBytePositionOfChannelConfig)
#define UdpNm_IsCarWakeUpRxEnabledOfChannelConfig(Index)                                            ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].CarWakeUpRxEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_CarWupFilterEn = 'STD_ON'"!]#define UdpNm_IsCarWakeUpFilterEnabledOfChannelConfig(Index)                                        ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].CarWakeUpFilterEnabledOfChannelConfig) != FALSE)
#define UdpNm_GetCarWakeUpFilterNodeIdOfChannelConfig(Index)                                        (UdpNm_GetChannelConfigOfPCConfig()[(Index)].CarWakeUpFilterNodeIdOfChannelConfig)
[!ENDIF!][!//
#define UdpNm_GetChannelIdOfChannelConfig(Index)                                                    ((NetworkHandleType)UdpNm_GetChannelConfigOfPCConfig()[(Index)].ChannelIdOfChannelConfig)
[!IF "$sw_ComControlEn = 'STD_ON'"!]#define UdpNm_IsComControlEnabledOfChannelConfig(Index)                                             ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].ComControlEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_CriBitAlwaysEn = 'STD_ON'"!]#define UdpNm_IsCriBitAlwaysEnabledOfChannelConfig(Index)                                           ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].CriBitAlwaysEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_ImmNmCycleTime = 'STD_ON'"!]#define UdpNm_GetImmediateNmCycleTimeOfChannelConfig(Index)                                         (UdpNm_GetChannelConfigOfPCConfig()[(Index)].ImmediateNmCycleTimeOfChannelConfig)
#define UdpNm_GetImmediateNmTransmissionsOfChannelConfig(Index)                                     (UdpNm_GetChannelConfigOfPCConfig()[(Index)].ImmediateNmTransmissionsOfChannelConfig)
[!ENDIF!][!//
[!IF "$sw_ImmRestartEn = 'STD_ON'"!]#define UdpNm_IsImmediateRestartEnabledOfChannelConfig(Index)                                       ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].ImmediateRestartEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
#define UdpNm_GetMsgCycleTimeOfChannelConfig(Index)                                                 (UdpNm_GetChannelConfigOfPCConfig()[(Index)].MsgCycleTimeOfChannelConfig)
#define UdpNm_GetMsgTimeoutTimeOfChannelConfig(Index)                                               (UdpNm_GetChannelConfigOfPCConfig()[(Index)].MsgTimeoutTimeOfChannelConfig)
[!IF "$sw_NodeDetectionEn = 'STD_ON'"!]#define UdpNm_IsNodeDetectionEnabledOfChannelConfig(Index)                                          ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].NodeDetectionEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_NodeIdEn = 'STD_ON'"!]#define UdpNm_IsNodeIdEnabledOfChannelConfig(Index)                                                 ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].NodeIdEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_PduCbvPos = 'STD_ON'"!]#define UdpNm_GetPduCbvPositionOfChannelConfig(Index)                                               (UdpNm_GetChannelConfigOfPCConfig()[(Index)].PduCbvPositionOfChannelConfig)
[!ENDIF!][!//
[!IF "$sw_PduNidPos = 'STD_ON'"!]#define UdpNm_GetPduNidPositionOfChannelConfig(Index)                                               (UdpNm_GetChannelConfigOfPCConfig()[(Index)].PduNidPositionOfChannelConfig)
[!ENDIF!][!//
[!IF "$sw_PnEraCalcEn = 'STD_ON'"!]#define UdpNm_IsPnEraCalcEnabledOfChannelConfig(Index)                                              ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].PnEraCalcEnabledOfChannelConfig) != FALSE)
#define UdpNm_GetPnEraRxPduIdOfChannelConfig(Index)                                                 (UdpNm_GetChannelConfigOfPCConfig()[(Index)].PnEraRxPduIdOfChannelConfig)
[!ENDIF!][!//
[!IF "$sw_PnHandleMultiReq = 'STD_ON'"!]#define UdpNm_IsPnHandleMultipleNetworkRequestOfChannelConfig(Index)                                ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].PnHandleMultipleNetworkRequestOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_PnSyncMsgTo = 'STD_ON'"!]#define UdpNm_GetPnSyncShutdownMessageTimeoutTimeOfChannelConfig(Index)                             (UdpNm_GetChannelConfigOfPCConfig()[(Index)].PnSyncShutdownMessageTimeoutTimeOfChannelConfig)
[!ENDIF!][!//
[!IF "$sw_PnSyncRetrans = 'STD_ON'"!]#define UdpNm_GetPnSyncShutdownRetransmissionDurationOfChannelConfig(Index)                         (UdpNm_GetChannelConfigOfPCConfig()[(Index)].PnSyncShutdownRetransmissionDurationOfChannelConfig)
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndTime = 'STD_ON'"!]#define UdpNm_GetRemoteSleepIndTimeOfChannelConfig(Index)                                           (UdpNm_GetChannelConfigOfPCConfig()[(Index)].RemoteSleepIndTimeOfChannelConfig)
[!ENDIF!][!//
#define UdpNm_GetRepeatMessageTimeOfChannelConfig(Index)                                            (UdpNm_GetChannelConfigOfPCConfig()[(Index)].RepeatMessageTimeOfChannelConfig)
[!IF "$sw_RepeatMsgIndEn = 'STD_ON'"!]#define UdpNm_IsRepeatMsgIndEnabledOfChannelConfig(Index)                                           ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].RepeatMsgIndEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_RetryFirstMsgReq = 'STD_ON'"!]#define UdpNm_IsRetryFirstMessageRequestOfChannelConfig(Index)                                      ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].RetryFirstMessageRequestOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownEn = 'STD_ON'"!]#define UdpNm_IsSynchronizedPncShutdownEnabledOfChannelConfig(Index)                                ((UdpNm_GetChannelConfigOfPCConfig()[(Index)].SynchronizedPncShutdownEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
#define UdpNm_GetTimeoutTimeOfChannelConfig(Index)                                                  (UdpNm_GetChannelConfigOfPCConfig()[(Index)].TimeoutTimeOfChannelConfig)
#define UdpNm_GetWaitBusSleepTimeOfChannelConfig(Index)                                             (UdpNm_GetChannelConfigOfPCConfig()[(Index)].WaitBusSleepTimeOfChannelConfig)
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_GetCommState(Index)                                                                   (UdpNm_GetCommStateOfPCConfig()[(Index)])
[!ENDIF!][!//
#define UdpNm_GetCoordReadyToSleepState(Index)                                                      (UdpNm_GetCoordReadyToSleepStateOfPCConfig()[(Index)])
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]#define UdpNm_GetImmediateNmMsgCount(Index)                                                         (UdpNm_GetImmediateNmMsgCountOfPCConfig()[(Index)])
[!ENDIF!][!//
[!IF "$sw_ImmRestartFailedFlag = 'STD_ON'"!]#define UdpNm_IsImmediateRestartFailedFlag(Index)                                                   ((UdpNm_GetImmediateRestartFailedFlagOfPCConfig()[(Index)]) != FALSE)
[!ENDIF!][!//
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]#define UdpNm_IsModuleInitialized()                                                                 (((*(UdpNm_GetModuleInitializedOfPCConfig()))) != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_IsMsgConfirmationFlag(Index)                                                          ((UdpNm_GetMsgConfirmationFlagOfPCConfig()[(Index)]) != FALSE)
[!ENDIF!][!//
#define UdpNm_IsMsgIndicationFlag(Index)                                                            ((UdpNm_GetMsgIndicationFlagOfPCConfig()[(Index)]) != FALSE)
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_GetMsgRequest(Index)                                                                  (UdpNm_GetMsgRequestOfPCConfig()[(Index)])
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_GetMsgTimeoutTimer(Index)                                                             (UdpNm_GetMsgTimeoutTimerOfPCConfig()[(Index)])
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_GetMsgTimer(Index)                                                                    (UdpNm_GetMsgTimerOfPCConfig()[(Index)])
[!ENDIF!][!//
#define UdpNm_GetNetworkRestartFlag(Index)                                                          (UdpNm_GetNetworkRestartFlagOfPCConfig()[(Index)])
#define UdpNm_GetNmState(Index)                                                                     (UdpNm_GetNmStateOfPCConfig()[(Index)])
[!IF "$sw_AllowTriggeredMsgTx = 'STD_ON'"!]#define UdpNm_IsAllowTriggeredMsgTransmissionOfPbChannelConfig(Index)                               ((UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].AllowTriggeredMsgTransmissionOfPbChannelConfig) != FALSE)
[!ENDIF!][!//
#define UdpNm_GetMsgCycleOffsetOfPbChannelConfig(Index)                                             (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].MsgCycleOffsetOfPbChannelConfig)
[!IF "$sw_NodeId = 'STD_ON'"!]#define UdpNm_GetNodeIdOfPbChannelConfig(Index)                                                     (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].NodeIdOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]#define UdpNm_GetPbPncClusterConfigExtEndIdxOfPbChannelConfig(Index)                                (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].PbPncClusterConfigExtEndIdxOfPbChannelConfig)
#define UdpNm_GetPbPncClusterConfigExtStartIdxOfPbChannelConfig(Index)                              (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].PbPncClusterConfigExtStartIdxOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_PnEnabled = 'STD_ON'"!]#define UdpNm_IsPnEnabledOfPbChannelConfig(Index)                                                   ((UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].PnEnabledOfPbChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$sw_PnResetTime = 'STD_ON'"!]#define UdpNm_GetPnResetTimeOfPbChannelConfig(Index)                                                (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].PnResetTimeOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
#define UdpNm_GetRxMessageDataEndIdxOfPbChannelConfig(Index)                                        (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageDataEndIdxOfPbChannelConfig)
#define UdpNm_GetRxMessageDataLengthOfPbChannelConfig(Index)                                        (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageDataLengthOfPbChannelConfig)
#define UdpNm_GetRxMessageDataStartIdxOfPbChannelConfig(Index)                                      (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageDataStartIdxOfPbChannelConfig)
[!IF "$sw_RxMsg_CBV = 'STD_ON'"!]#define UdpNm_GetRxMessageData_CBVIdxOfPbChannelConfig(Index)                                       (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_CBVIdxOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_RxMsg_CarWupByte = 'STD_ON'"!]#define UdpNm_GetRxMessageData_CarWakeUpByteIdxOfPbChannelConfig(Index)                             (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_CarWakeUpByteIdxOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_RxMsg_NID = 'STD_ON'"!]#define UdpNm_GetRxMessageData_NIDIdxOfPbChannelConfig(Index)                                       (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_NIDIdxOfPbChannelConfig)
[!ENDIF!][!//
#define UdpNm_GetRxMessageData_UserDataEndIdxOfPbChannelConfig(Index)                               (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_UserDataEndIdxOfPbChannelConfig)
#define UdpNm_GetRxMessageData_UserDataLengthOfPbChannelConfig(Index)                               (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_UserDataLengthOfPbChannelConfig)
#define UdpNm_GetRxMessageData_UserDataStartIdxOfPbChannelConfig(Index)                             (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_UserDataStartIdxOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
#define UdpNm_GetTxMessageDataEndIdxOfPbChannelConfig(Index)                                        (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageDataEndIdxOfPbChannelConfig)
#define UdpNm_GetTxMessageDataLengthOfPbChannelConfig(Index)                                        (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageDataLengthOfPbChannelConfig)
#define UdpNm_GetTxMessageDataStartIdxOfPbChannelConfig(Index)                                      (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageDataStartIdxOfPbChannelConfig)
[!IF "$sw_TxMsg_CBV = 'STD_ON'"!]#define UdpNm_GetTxMessageData_CBVIdxOfPbChannelConfig(Index)                                       (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_CBVIdxOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_TxMsg_NID = 'STD_ON'"!]#define UdpNm_GetTxMessageData_NIDIdxOfPbChannelConfig(Index)                                       (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_NIDIdxOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_TxMsg_PnMask = 'STD_ON'"!]#define UdpNm_GetTxMessageData_PnFilterMaskEndIdxOfPbChannelConfig(Index)                           (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_PnFilterMaskEndIdxOfPbChannelConfig)
#define UdpNm_GetTxMessageData_PnFilterMaskStartIdxOfPbChannelConfig(Index)                         (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_PnFilterMaskStartIdxOfPbChannelConfig)
[!ENDIF!][!//
#define UdpNm_GetTxMessageData_UserDataEndIdxOfPbChannelConfig(Index)                               (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_UserDataEndIdxOfPbChannelConfig)
#define UdpNm_GetTxMessageData_UserDataLengthOfPbChannelConfig(Index)                               (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_UserDataLengthOfPbChannelConfig)
#define UdpNm_GetTxMessageData_UserDataStartIdxOfPbChannelConfig(Index)                             (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_UserDataStartIdxOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_TxPduId = 'STD_ON'"!]#define UdpNm_GetTxPduIdOfPbChannelConfig(Index)                                                    (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxPduIdOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_TxUserDataPduId = 'STD_ON'"!]#define UdpNm_GetTxUserDataPduIdOfPbChannelConfig(Index)                                            (UdpNm_GetPbChannelConfigOfPCConfig()[(Index)].TxUserDataPduIdOfPbChannelConfig)
[!ENDIF!][!//
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]#define UdpNm_GetPnClusterResetTimerExtEndIdxOfPbPncClusterConfigExt(Index)                         (UdpNm_GetPbPncClusterConfigExtOfPCConfig()[(Index)].PnClusterResetTimerExtEndIdxOfPbPncClusterConfigExt)
#define UdpNm_GetPnClusterResetTimerExtStartIdxOfPbPncClusterConfigExt(Index)                       (UdpNm_GetPbPncClusterConfigExtOfPCConfig()[(Index)].PnClusterResetTimerExtStartIdxOfPbPncClusterConfigExt)
[!ENDIF!][!//
[!IF "$sw_PnClusterReq = 'STD_ON'"!]#define UdpNm_GetPnClusterReq(Index)                                                                (UdpNm_GetPnClusterReqOfPCConfig()[(Index)])
#define UdpNm_GetPnClusterReqNew(Index)                                                             (UdpNm_GetPnClusterReqNewOfPCConfig()[(Index)])
#define UdpNm_GetPnClusterResetTimer(Index)                                                         (UdpNm_GetPnClusterResetTimerOfPCConfig()[(Index)])
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]#define UdpNm_GetPnClusterReqExt(Index)                                                             (UdpNm_GetPnClusterReqExtOfPCConfig()[(Index)])
#define UdpNm_GetPnClusterReqExtNew(Index)                                                          (UdpNm_GetPnClusterReqExtNewOfPCConfig()[(Index)])
#define UdpNm_GetPnClusterResetTimerExt(Index)                                                      (UdpNm_GetPnClusterResetTimerExtOfPCConfig()[(Index)])
[!ENDIF!][!//
[!IF "$sw_PnEiraCalcEnabled = 'STD_ON'"!]#define UdpNm_IsPnEiraCalcEnabled()                                                                 ((UdpNm_IsPnEiraCalcEnabledOfPCConfig()) != FALSE)
[!ENDIF!][!//
[!IF "$sw_PnEiraRxPduId = 'STD_ON'"!]#define UdpNm_GetPnEiraRxPduId()                                                                    (UdpNm_GetPnEiraRxPduIdOfPCConfig())
[!ENDIF!][!//
[!IF "$sw_PnEnabledInVariant = 'STD_ON'"!]#define UdpNm_IsPnEnabledInVariant()                                                                ((UdpNm_IsPnEnabledInVariantOfPCConfig()) != FALSE)
[!ENDIF!][!//
[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!][!//
[!IF "$sw_PnClusterResetTimer = 'STD_ON'"!]#define UdpNm_GetPnClusterResetTimerEndIdxOfPnInfoByteConfig(Index)                                 (UdpNm_GetPnInfoByteConfigOfPCConfig()[(Index)].PnClusterResetTimerEndIdxOfPnInfoByteConfig)
#define UdpNm_GetPnClusterResetTimerStartIdxOfPnInfoByteConfig(Index)                               (UdpNm_GetPnInfoByteConfigOfPCConfig()[(Index)].PnClusterResetTimerStartIdxOfPnInfoByteConfig)
[!ENDIF!][!//
#define UdpNm_GetPnFilterMaskOfPnInfoByteConfig(Index)                                              (UdpNm_GetPnInfoByteConfigOfPCConfig()[(Index)].PnFilterMaskOfPnInfoByteConfig)
[!ENDIF!][!//
[!IF "$sw_PnInfoLength = 'STD_ON'"!]#define UdpNm_GetPnInfoLength()                                                                     (UdpNm_GetPnInfoLengthOfPCConfig())
[!ENDIF!][!//
[!IF "$sw_PnInfoOffset = 'STD_ON'"!]#define UdpNm_GetPnInfoOffset()                                                                     (UdpNm_GetPnInfoOffsetOfPCConfig())
[!ENDIF!][!//
[!IF "$sw_PnSyncShutdownErrReact = 'STD_ON'"!]#define UdpNm_IsPnSyncShutdownErrorReactionEnabled()                                                ((UdpNm_IsPnSyncShutdownErrorReactionEnabledOfPCConfig()) != FALSE)
[!ENDIF!][!//
[!IF "$sw_PnsrMsgTxOngoing = 'STD_ON'"!]#define UdpNm_IsPnsrMessageTransmissionOngoing(Index)                                               ((UdpNm_GetPnsrMessageTransmissionOngoingOfPCConfig()[(Index)]) != FALSE)
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndState = 'STD_ON'"!]#define UdpNm_IsRemoteSleepIndState(Index)                                                          ((UdpNm_GetRemoteSleepIndStateOfPCConfig()[(Index)]) != FALSE)
#define UdpNm_GetRemoteSleepTimer(Index)                                                            (UdpNm_GetRemoteSleepTimerOfPCConfig()[(Index)])
[!ENDIF!][!//
[!IF "$sw_RepeatMsgBitIndFlag = 'STD_ON'"!]#define UdpNm_IsRepeatMsgBitIndFlag(Index)                                                          ((UdpNm_GetRepeatMsgBitIndFlagOfPCConfig()[(Index)]) != FALSE)
#define UdpNm_IsRepeatMsgReqFlag(Index)                                                             ((UdpNm_GetRepeatMsgReqFlagOfPCConfig()[(Index)]) != FALSE)
[!ENDIF!][!//
#define UdpNm_GetRepeatMsgTimer(Index)                                                              (UdpNm_GetRepeatMsgTimerOfPCConfig()[(Index)])
[!IF "$sw_RetryFirstMsgReqFlag = 'STD_ON'"!]#define UdpNm_IsRetryFirstMessageRequestFlag(Index)                                                 ((UdpNm_GetRetryFirstMessageRequestFlagOfPCConfig()[(Index)]) != FALSE)
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_GetRxMessageData(Index)                                                               (UdpNm_GetRxMessageDataOfPCConfig()[(Index)])
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]#define UdpNm_GetSyncPncShutdownReq(Index)                                                          (UdpNm_GetSyncPncShutdownReqOfPCConfig()[(Index)])
#define UdpNm_GetSyncPncShutdownReqExt(Index)                                                       (UdpNm_GetSyncPncShutdownReqExtOfPCConfig()[(Index)])
#define UdpNm_GetSyncPncShutdownReqNew(Index)                                                       (UdpNm_GetSyncPncShutdownReqNewOfPCConfig()[(Index)])
[!ENDIF!][!//
#define UdpNm_GetSysToNmChInd(Index)                                                                (UdpNm_GetSysToNmChIndOfPCConfig()[(Index)])
#define UdpNm_GetTimeoutTimer(Index)                                                                (UdpNm_GetTimeoutTimerOfPCConfig()[(Index)])
#define UdpNm_GetTxControlState(Index)                                                              (UdpNm_GetTxControlStateOfPCConfig()[(Index)])
#define UdpNm_GetTxControlStateRequest(Index)                                                       (UdpNm_GetTxControlStateRequestOfPCConfig()[(Index)])
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_GetTxMessageData(Index)                                                               (UdpNm_GetTxMessageDataOfPCConfig()[(Index)])
[!ENDIF!][!//
#define UdpNm_GetWaitBusSleepTimer(Index)                                                           (UdpNm_GetWaitBusSleepTimerOfPCConfig()[(Index)])
/**
  \}
*/

/**
  \defgroup  UdpNmPCGetDeduplicatedDataMacros  UdpNm Get Deduplicated Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated data elements.
  \{
*/
[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
#define UdpNm_IsRxMessageDataUsedOfPbChannelConfig(Index)                                           (((boolean)(UdpNm_GetRxMessageDataLengthOfPbChannelConfig(Index) != 0u)) != FALSE)
[!IF "$sw_RxMsg_CBV = 'STD_ON'"!]#define UdpNm_IsRxMessageData_CBVUsedOfPbChannelConfig(Index)                                       (((boolean)(UdpNm_GetRxMessageData_CBVIdxOfPbChannelConfig(Index) != UDPNM_NO_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG)) != FALSE)
[!ENDIF!][!//
[!IF "$sw_RxMsg_NID = 'STD_ON'"!]#define UdpNm_IsRxMessageData_NIDUsedOfPbChannelConfig(Index)                                       (((boolean)(UdpNm_GetRxMessageData_NIDIdxOfPbChannelConfig(Index) != UDPNM_NO_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG)) != FALSE)
[!ENDIF!][!//
#define UdpNm_IsRxMessageData_UserDataUsedOfPbChannelConfig(Index)                                  (((boolean)(UdpNm_GetRxMessageData_UserDataLengthOfPbChannelConfig(Index) != 0u)) != FALSE)
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
#define UdpNm_IsTxMessageDataUsedOfPbChannelConfig(Index)                                           (((boolean)(UdpNm_GetTxMessageDataLengthOfPbChannelConfig(Index) != 0u)) != FALSE)
[!IF "$sw_TxMsg_CBV = 'STD_ON'"!]#define UdpNm_IsTxMessageData_CBVUsedOfPbChannelConfig(Index)                                       (((boolean)(UdpNm_GetTxMessageData_CBVIdxOfPbChannelConfig(Index) != UDPNM_NO_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG)) != FALSE)
[!ENDIF!][!//
[!IF "$sw_TxMsg_NID = 'STD_ON'"!]#define UdpNm_IsTxMessageData_NIDUsedOfPbChannelConfig(Index)                                       (((boolean)(UdpNm_GetTxMessageData_NIDIdxOfPbChannelConfig(Index) != UDPNM_NO_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG)) != FALSE)
[!ENDIF!][!//
#define UdpNm_IsTxMessageData_UserDataUsedOfPbChannelConfig(Index)                                  (((boolean)(UdpNm_GetTxMessageData_UserDataLengthOfPbChannelConfig(Index) != 0u)) != FALSE)
[!ENDIF!][!//
#define UdpNm_GetSizeOfChannelConfig()                                                              UdpNm_GetSizeOfChannelConfigOfPCConfig()
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_GetSizeOfCommState()                                                                  UdpNm_GetSizeOfCommStateOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfCoordReadyToSleepState()                                                     UdpNm_GetSizeOfCoordReadyToSleepStateOfPCConfig()
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_GetSizeOfMsgConfirmationFlag()                                                        UdpNm_GetSizeOfMsgConfirmationFlagOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfMsgIndicationFlag()                                                          UdpNm_GetSizeOfMsgIndicationFlagOfPCConfig()
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_GetSizeOfMsgRequest()                                                                 UdpNm_GetSizeOfMsgRequestOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_GetSizeOfMsgTimeoutTimer()                                                            UdpNm_GetSizeOfMsgTimeoutTimerOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_GetSizeOfMsgTimer()                                                                   UdpNm_GetSizeOfMsgTimerOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfNetworkRestartFlag()                                                         UdpNm_GetSizeOfNetworkRestartFlagOfPCConfig()
#define UdpNm_GetSizeOfNmState()                                                                    UdpNm_GetSizeOfNmStateOfPCConfig()
#define UdpNm_GetSizeOfPbChannelConfig()                                                            UdpNm_GetSizeOfPbChannelConfigOfPCConfig()
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]#define UdpNm_GetSizeOfPbPncClusterConfigExt()                                                      UdpNm_GetSizeOfPbPncClusterConfigExtOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_PnClusterReq = 'STD_ON'"!]#define UdpNm_GetSizeOfPnClusterReqNew()                                                            UdpNm_GetSizeOfPnClusterReqNewOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]#define UdpNm_GetSizeOfPnClusterReqExtNew()                                                         UdpNm_GetSizeOfPnClusterReqExtNewOfPCConfig()
[!ENDIF!][!//
[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!]#define UdpNm_GetSizeOfPnInfoByteConfig()                                                           UdpNm_GetSizeOfPnInfoByteConfigOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfRepeatMsgTimer()                                                             UdpNm_GetSizeOfRepeatMsgTimerOfPCConfig()
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]#define UdpNm_GetSizeOfSyncPncShutdownReqNew()                                                      UdpNm_GetSizeOfSyncPncShutdownReqNewOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfSysToNmChInd()                                                               UdpNm_GetSizeOfSysToNmChIndOfPCConfig()
#define UdpNm_GetSizeOfTimeoutTimer()                                                               UdpNm_GetSizeOfTimeoutTimerOfPCConfig()
#define UdpNm_GetSizeOfTxControlState()                                                             UdpNm_GetSizeOfTxControlStateOfPCConfig()
#define UdpNm_GetSizeOfTxControlStateRequest()                                                      UdpNm_GetSizeOfTxControlStateRequestOfPCConfig()
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_GetSizeOfTxMessageData()                                                              UdpNm_GetSizeOfTxMessageDataOfPCConfig()
[!ENDIF!][!//
#define UdpNm_GetSizeOfWaitBusSleepTimer()                                                          UdpNm_GetSizeOfWaitBusSleepTimerOfPCConfig()
/**
  \}
*/

/**
  \defgroup  UdpNmPCSetDataMacros  UdpNm Set Data Macros (PRE_COMPILE)
  \brief  These macros can be used to write data.
  \{
*/
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_SetCommState(Index, Value)                                                            UdpNm_GetCommStateOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
#define UdpNm_SetCoordReadyToSleepState(Index, Value)                                               UdpNm_GetCoordReadyToSleepStateOfPCConfig()[(Index)] = (Value)
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]#define UdpNm_SetImmediateNmMsgCount(Index, Value)                                                  UdpNm_GetImmediateNmMsgCountOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_ImmRestartFailedFlag = 'STD_ON'"!]#define UdpNm_SetImmediateRestartFailedFlag(Index, Value)                                           UdpNm_GetImmediateRestartFailedFlagOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]#define UdpNm_SetModuleInitialized(Value)                                                           (*(UdpNm_GetModuleInitializedOfPCConfig())) = (Value)
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_SetMsgConfirmationFlag(Index, Value)                                                  UdpNm_GetMsgConfirmationFlagOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
#define UdpNm_SetMsgIndicationFlag(Index, Value)                                                    UdpNm_GetMsgIndicationFlagOfPCConfig()[(Index)] = (Value)
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_SetMsgRequest(Index, Value)                                                           UdpNm_GetMsgRequestOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_SetMsgTimeoutTimer(Index, Value)                                                      UdpNm_GetMsgTimeoutTimerOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_SetMsgTimer(Index, Value)                                                             UdpNm_GetMsgTimerOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
#define UdpNm_SetNetworkRestartFlag(Index, Value)                                                   UdpNm_GetNetworkRestartFlagOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetNmState(Index, Value)                                                              UdpNm_GetNmStateOfPCConfig()[(Index)] = (Value)
[!IF "$sw_PnClusterReq = 'STD_ON'"!]#define UdpNm_SetPnClusterReq(Index, Value)                                                         UdpNm_GetPnClusterReqOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetPnClusterReqNew(Index, Value)                                                      UdpNm_GetPnClusterReqNewOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetPnClusterResetTimer(Index, Value)                                                  UdpNm_GetPnClusterResetTimerOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]#define UdpNm_SetPnClusterReqExt(Index, Value)                                                      UdpNm_GetPnClusterReqExtOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetPnClusterReqExtNew(Index, Value)                                                   UdpNm_GetPnClusterReqExtNewOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetPnClusterResetTimerExt(Index, Value)                                               UdpNm_GetPnClusterResetTimerExtOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_PnsrMsgTxOngoing = 'STD_ON'"!]#define UdpNm_SetPnsrMessageTransmissionOngoing(Index, Value)                                       UdpNm_GetPnsrMessageTransmissionOngoingOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndState = 'STD_ON'"!]#define UdpNm_SetRemoteSleepIndState(Index, Value)                                                  UdpNm_GetRemoteSleepIndStateOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetRemoteSleepTimer(Index, Value)                                                     UdpNm_GetRemoteSleepTimerOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_RepeatMsgBitIndFlag = 'STD_ON'"!]#define UdpNm_SetRepeatMsgBitIndFlag(Index, Value)                                                  UdpNm_GetRepeatMsgBitIndFlagOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetRepeatMsgReqFlag(Index, Value)                                                     UdpNm_GetRepeatMsgReqFlagOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
#define UdpNm_SetRepeatMsgTimer(Index, Value)                                                       UdpNm_GetRepeatMsgTimerOfPCConfig()[(Index)] = (Value)
[!IF "$sw_RetryFirstMsgReqFlag = 'STD_ON'"!]#define UdpNm_SetRetryFirstMessageRequestFlag(Index, Value)                                         UdpNm_GetRetryFirstMessageRequestFlagOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_SetRxMessageData(Index, Value)                                                        UdpNm_GetRxMessageDataOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]#define UdpNm_SetSyncPncShutdownReq(Index, Value)                                                   UdpNm_GetSyncPncShutdownReqOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetSyncPncShutdownReqExt(Index, Value)                                                UdpNm_GetSyncPncShutdownReqExtOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetSyncPncShutdownReqNew(Index, Value)                                                UdpNm_GetSyncPncShutdownReqNewOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
#define UdpNm_SetTimeoutTimer(Index, Value)                                                         UdpNm_GetTimeoutTimerOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetTxControlState(Index, Value)                                                       UdpNm_GetTxControlStateOfPCConfig()[(Index)] = (Value)
#define UdpNm_SetTxControlStateRequest(Index, Value)                                                UdpNm_GetTxControlStateRequestOfPCConfig()[(Index)] = (Value)
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_SetTxMessageData(Index, Value)                                                        UdpNm_GetTxMessageDataOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
#define UdpNm_SetWaitBusSleepTimer(Index, Value)                                                    UdpNm_GetWaitBusSleepTimerOfPCConfig()[(Index)] = (Value)
/**
  \}
*/

/**
  \defgroup  UdpNmPCGetAddressOfDataMacros  UdpNm Get Address Of Data Macros (PRE_COMPILE)
  \brief  These macros can be used to get the data by the address operator.
  \{
*/
#define UdpNm_GetAddrNmState(Index)                                                                 (&UdpNm_GetNmState(Index))
[!IF "$sw_PnClusterReq = 'STD_ON'"!]#define UdpNm_GetAddrPnClusterReq(Index)                                                            (&UdpNm_GetPnClusterReq(Index))
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]#define UdpNm_GetAddrPnClusterReqExt(Index)                                                         (&UdpNm_GetPnClusterReqExt(Index))
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_GetAddrRxMessageData(Index)                                                           (&UdpNm_GetRxMessageData(Index))
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_GetAddrTxMessageData(Index)                                                           (&UdpNm_GetTxMessageData(Index))
[!ENDIF!][!//
/**
  \}
*/

/**
  \defgroup  UdpNmPCHasMacros  UdpNm Has Macros (PRE_COMPILE)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the CONFIGURATION_VARIANT PRE-COMPILE, TRUE or FALSE in the CONFIGURATION_VARIANT POST-BUILD.
  \{
*/
#define UdpNm_HasChannelConfig()                                                                    (TRUE != FALSE)
#define UdpNm_HasChannelIdOfChannelConfig()                                                         (TRUE != FALSE)
#define UdpNm_HasMsgCycleTimeOfChannelConfig()                                                      (TRUE != FALSE)
#define UdpNm_HasMsgTimeoutTimeOfChannelConfig()                                                    (TRUE != FALSE)
[!IF "$sw_NodeIdEn = 'STD_ON'"!]#define UdpNm_HasNodeIdEnabledOfChannelConfig()                                                     (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_PduCbvPos = 'STD_ON'"!]#define UdpNm_HasPduCbvPositionOfChannelConfig()                                                    (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_PduNidPos = 'STD_ON'"!]#define UdpNm_HasPduNidPositionOfChannelConfig()                                                    (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasRepeatMessageTimeOfChannelConfig()                                                 (TRUE != FALSE)
#define UdpNm_HasTimeoutTimeOfChannelConfig()                                                       (TRUE != FALSE)
#define UdpNm_HasWaitBusSleepTimeOfChannelConfig()                                                  (TRUE != FALSE)
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_HasCommState()                                                                        (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasCoordReadyToSleepState()                                                           (TRUE != FALSE)
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]#define UdpNm_HasModuleInitialized()                                                                (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_HasMsgConfirmationFlag()                                                              (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasMsgIndicationFlag()                                                                (TRUE != FALSE)
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_HasMsgRequest()                                                                       (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_HasMsgTimeoutTimer()                                                                  (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_HasMsgTimer()                                                                         (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasNetworkRestartFlag()                                                               (TRUE != FALSE)
#define UdpNm_HasNmState()                                                                          (TRUE != FALSE)
#define UdpNm_HasPbChannelConfig()                                                                  (TRUE != FALSE)
#define UdpNm_HasMsgCycleOffsetOfPbChannelConfig()                                                  (TRUE != FALSE)
[!IF "$sw_NodeId = 'STD_ON'"!]#define UdpNm_HasNodeIdOfPbChannelConfig()                                                          (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
#define UdpNm_HasRxMessageDataEndIdxOfPbChannelConfig()                                             (TRUE != FALSE)
#define UdpNm_HasRxMessageDataLengthOfPbChannelConfig()                                             (TRUE != FALSE)
#define UdpNm_HasRxMessageDataStartIdxOfPbChannelConfig()                                           (TRUE != FALSE)
#define UdpNm_HasRxMessageDataUsedOfPbChannelConfig()                                               (TRUE != FALSE)
[!IF "$sw_RxMsg_CBV = 'STD_ON'"!]#define UdpNm_HasRxMessageData_CBVIdxOfPbChannelConfig()                                            (TRUE != FALSE)
#define UdpNm_HasRxMessageData_CBVUsedOfPbChannelConfig()                                           (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_RxMsg_NID = 'STD_ON'"!]#define UdpNm_HasRxMessageData_NIDIdxOfPbChannelConfig()                                            (TRUE != FALSE)
#define UdpNm_HasRxMessageData_NIDUsedOfPbChannelConfig()                                           (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasRxMessageData_UserDataEndIdxOfPbChannelConfig()                                    (TRUE != FALSE)
#define UdpNm_HasRxMessageData_UserDataLengthOfPbChannelConfig()                                    (TRUE != FALSE)
#define UdpNm_HasRxMessageData_UserDataStartIdxOfPbChannelConfig()                                  (TRUE != FALSE)
#define UdpNm_HasRxMessageData_UserDataUsedOfPbChannelConfig()                                      (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
#define UdpNm_HasTxMessageDataEndIdxOfPbChannelConfig()                                             (TRUE != FALSE)
#define UdpNm_HasTxMessageDataLengthOfPbChannelConfig()                                             (TRUE != FALSE)
#define UdpNm_HasTxMessageDataStartIdxOfPbChannelConfig()                                           (TRUE != FALSE)
#define UdpNm_HasTxMessageDataUsedOfPbChannelConfig()                                               (TRUE != FALSE)
[!IF "$sw_TxMsg_CBV = 'STD_ON'"!]#define UdpNm_HasTxMessageData_CBVIdxOfPbChannelConfig()                                            (TRUE != FALSE)
#define UdpNm_HasTxMessageData_CBVUsedOfPbChannelConfig()                                           (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_TxMsg_NID = 'STD_ON'"!]#define UdpNm_HasTxMessageData_NIDIdxOfPbChannelConfig()                                            (TRUE != FALSE)
#define UdpNm_HasTxMessageData_NIDUsedOfPbChannelConfig()                                           (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasTxMessageData_UserDataEndIdxOfPbChannelConfig()                                    (TRUE != FALSE)
#define UdpNm_HasTxMessageData_UserDataLengthOfPbChannelConfig()                                    (TRUE != FALSE)
#define UdpNm_HasTxMessageData_UserDataStartIdxOfPbChannelConfig()                                  (TRUE != FALSE)
#define UdpNm_HasTxMessageData_UserDataUsedOfPbChannelConfig()                                      (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_TxPduId = 'STD_ON'"!]#define UdpNm_HasTxPduIdOfPbChannelConfig()                                                         (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_TxUserDataPduId = 'STD_ON'"!]#define UdpNm_HasTxUserDataPduIdOfPbChannelConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasRepeatMsgTimer()                                                                   (TRUE != FALSE)
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_HasRxMessageData()                                                                    (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfChannelConfig()                                                              (TRUE != FALSE)
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_HasSizeOfCommState()                                                                  (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfCoordReadyToSleepState()                                                     (TRUE != FALSE)
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_HasSizeOfMsgConfirmationFlag()                                                        (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfMsgIndicationFlag()                                                          (TRUE != FALSE)
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_HasSizeOfMsgRequest()                                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_HasSizeOfMsgTimeoutTimer()                                                            (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_HasSizeOfMsgTimer()                                                                   (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfNetworkRestartFlag()                                                         (TRUE != FALSE)
#define UdpNm_HasSizeOfNmState()                                                                    (TRUE != FALSE)
#define UdpNm_HasSizeOfPbChannelConfig()                                                            (TRUE != FALSE)
#define UdpNm_HasSizeOfRepeatMsgTimer()                                                             (TRUE != FALSE)
#define UdpNm_HasSizeOfSysToNmChInd()                                                               (TRUE != FALSE)
#define UdpNm_HasSizeOfTimeoutTimer()                                                               (TRUE != FALSE)
#define UdpNm_HasSizeOfTxControlState()                                                             (TRUE != FALSE)
#define UdpNm_HasSizeOfTxControlStateRequest()                                                      (TRUE != FALSE)
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_HasSizeOfTxMessageData()                                                              (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfWaitBusSleepTimer()                                                          (TRUE != FALSE)
#define UdpNm_HasSysToNmChInd()                                                                     (TRUE != FALSE)
#define UdpNm_HasTimeoutTimer()                                                                     (TRUE != FALSE)
#define UdpNm_HasTxControlState()                                                                   (TRUE != FALSE)
#define UdpNm_HasTxControlStateRequest()                                                            (TRUE != FALSE)
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_HasTxMessageData()                                                                    (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasWaitBusSleepTimer()                                                                (TRUE != FALSE)
#define UdpNm_HasPCConfig()                                                                         (TRUE != FALSE)
#define UdpNm_HasChannelConfigOfPCConfig()                                                          (TRUE != FALSE)
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_HasCommStateOfPCConfig()                                                              (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasCoordReadyToSleepStateOfPCConfig()                                                 (TRUE != FALSE)
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]#define UdpNm_HasModuleInitializedOfPCConfig()                                                      (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_HasMsgConfirmationFlagOfPCConfig()                                                    (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasMsgIndicationFlagOfPCConfig()                                                      (TRUE != FALSE)
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_HasMsgRequestOfPCConfig()                                                             (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_HasMsgTimeoutTimerOfPCConfig()                                                        (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_HasMsgTimerOfPCConfig()                                                               (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasNetworkRestartFlagOfPCConfig()                                                     (TRUE != FALSE)
#define UdpNm_HasNmStateOfPCConfig()                                                                (TRUE != FALSE)
#define UdpNm_HasPbChannelConfigOfPCConfig()                                                        (TRUE != FALSE)
#define UdpNm_HasRepeatMsgTimerOfPCConfig()                                                         (TRUE != FALSE)
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_HasRxMessageDataOfPCConfig()                                                          (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfChannelConfigOfPCConfig()                                                    (TRUE != FALSE)
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_HasSizeOfCommStateOfPCConfig()                                                        (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfCoordReadyToSleepStateOfPCConfig()                                           (TRUE != FALSE)
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]#define UdpNm_HasSizeOfMsgConfirmationFlagOfPCConfig()                                              (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfMsgIndicationFlagOfPCConfig()                                                (TRUE != FALSE)
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_HasSizeOfMsgRequestOfPCConfig()                                                       (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_HasSizeOfMsgTimeoutTimerOfPCConfig()                                                  (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_HasSizeOfMsgTimerOfPCConfig()                                                         (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfNetworkRestartFlagOfPCConfig()                                               (TRUE != FALSE)
#define UdpNm_HasSizeOfNmStateOfPCConfig()                                                          (TRUE != FALSE)
#define UdpNm_HasSizeOfPbChannelConfigOfPCConfig()                                                  (TRUE != FALSE)
#define UdpNm_HasSizeOfRepeatMsgTimerOfPCConfig()                                                   (TRUE != FALSE)
#define UdpNm_HasSizeOfSysToNmChIndOfPCConfig()                                                     (TRUE != FALSE)
#define UdpNm_HasSizeOfTimeoutTimerOfPCConfig()                                                     (TRUE != FALSE)
#define UdpNm_HasSizeOfTxControlStateOfPCConfig()                                                   (TRUE != FALSE)
#define UdpNm_HasSizeOfTxControlStateRequestOfPCConfig()                                            (TRUE != FALSE)
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_HasSizeOfTxMessageDataOfPCConfig()                                                    (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasSizeOfWaitBusSleepTimerOfPCConfig()                                                (TRUE != FALSE)
#define UdpNm_HasSysToNmChIndOfPCConfig()                                                           (TRUE != FALSE)
#define UdpNm_HasTimeoutTimerOfPCConfig()                                                           (TRUE != FALSE)
#define UdpNm_HasTxControlStateOfPCConfig()                                                         (TRUE != FALSE)
#define UdpNm_HasTxControlStateRequestOfPCConfig()                                                  (TRUE != FALSE)
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_HasTxMessageDataOfPCConfig()                                                          (TRUE != FALSE)
[!ENDIF!][!//
#define UdpNm_HasWaitBusSleepTimerOfPCConfig()                                                      (TRUE != FALSE)
/**
  \}
*/

/**
  \defgroup  UdpNmPCIncrementDataMacros  UdpNm Increment Data Macros (PRE_COMPILE)
  \brief  These macros can be used to increment VAR data with numerical nature.
  \{
*/
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_IncCommState(Index)                                                                   UdpNm_GetCommState(Index)++
[!ENDIF!][!//
#define UdpNm_IncCoordReadyToSleepState(Index)                                                      UdpNm_GetCoordReadyToSleepState(Index)++
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]#define UdpNm_IncImmediateNmMsgCount(Index)                                                         UdpNm_GetImmediateNmMsgCount(Index)++
[!ENDIF!][!//
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_IncMsgRequest(Index)                                                                  UdpNm_GetMsgRequest(Index)++
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_IncMsgTimeoutTimer(Index)                                                             UdpNm_GetMsgTimeoutTimer(Index)++
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_IncMsgTimer(Index)                                                                    UdpNm_GetMsgTimer(Index)++
[!ENDIF!][!//
#define UdpNm_IncNetworkRestartFlag(Index)                                                          UdpNm_GetNetworkRestartFlag(Index)++
#define UdpNm_IncNmState(Index)                                                                     UdpNm_GetNmState(Index)++
[!IF "$sw_RemoteSleepTimer = 'STD_ON'"!]#define UdpNm_IncRemoteSleepTimer(Index)                                                            UdpNm_GetRemoteSleepTimer(Index)++
[!ENDIF!][!//
#define UdpNm_IncRepeatMsgTimer(Index)                                                              UdpNm_GetRepeatMsgTimer(Index)++
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_IncRxMessageData(Index)                                                               UdpNm_GetRxMessageData(Index)++
[!ENDIF!][!//
#define UdpNm_IncTimeoutTimer(Index)                                                                UdpNm_GetTimeoutTimer(Index)++
#define UdpNm_IncTxControlState(Index)                                                              UdpNm_GetTxControlState(Index)++
#define UdpNm_IncTxControlStateRequest(Index)                                                       UdpNm_GetTxControlStateRequest(Index)++
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_IncTxMessageData(Index)                                                               UdpNm_GetTxMessageData(Index)++
[!ENDIF!][!//
#define UdpNm_IncWaitBusSleepTimer(Index)                                                           UdpNm_GetWaitBusSleepTimer(Index)++
/**
  \}
*/

/**
  \defgroup  UdpNmPCDecrementDataMacros  UdpNm Decrement Data Macros (PRE_COMPILE)
  \brief  These macros can be used to decrement VAR data with numerical nature.
  \{
*/
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_DecCommState(Index)                                                                   UdpNm_GetCommState(Index)--
[!ENDIF!][!//
#define UdpNm_DecCoordReadyToSleepState(Index)                                                      UdpNm_GetCoordReadyToSleepState(Index)--
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]#define UdpNm_DecImmediateNmMsgCount(Index)                                                         UdpNm_GetImmediateNmMsgCount(Index)--
[!ENDIF!][!//
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_DecMsgRequest(Index)                                                                  UdpNm_GetMsgRequest(Index)--
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_DecMsgTimeoutTimer(Index)                                                             UdpNm_GetMsgTimeoutTimer(Index)--
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_DecMsgTimer(Index)                                                                    UdpNm_GetMsgTimer(Index)--
[!ENDIF!][!//
#define UdpNm_DecNetworkRestartFlag(Index)                                                          UdpNm_GetNetworkRestartFlag(Index)--
#define UdpNm_DecNmState(Index)                                                                     UdpNm_GetNmState(Index)--
[!IF "$sw_PnClusterResetTimer = 'STD_ON'"!]#define UdpNm_DecPnClusterResetTimer(Index)                                                         UdpNm_GetPnClusterResetTimer(Index)--
[!ENDIF!][!//
[!IF "$sw_PnClusterResetTimerExt = 'STD_ON'"!]#define UdpNm_DecPnClusterResetTimerExt(Index)                                                      UdpNm_GetPnClusterResetTimerExt(Index)--
[!ENDIF!][!//
[!IF "$sw_RemoteSleepTimer = 'STD_ON'"!]#define UdpNm_DecRemoteSleepTimer(Index)                                                            UdpNm_GetRemoteSleepTimer(Index)--
[!ENDIF!][!//
#define UdpNm_DecRepeatMsgTimer(Index)                                                              UdpNm_GetRepeatMsgTimer(Index)--
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_DecRxMessageData(Index)                                                               UdpNm_GetRxMessageData(Index)--
[!ENDIF!][!//
#define UdpNm_DecTimeoutTimer(Index)                                                                UdpNm_GetTimeoutTimer(Index)--
#define UdpNm_DecTxControlState(Index)                                                              UdpNm_GetTxControlState(Index)--
#define UdpNm_DecTxControlStateRequest(Index)                                                       UdpNm_GetTxControlStateRequest(Index)--
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_DecTxMessageData(Index)                                                               UdpNm_GetTxMessageData(Index)--
[!ENDIF!][!//
#define UdpNm_DecWaitBusSleepTimer(Index)                                                           UdpNm_GetWaitBusSleepTimer(Index)--
/**
  \}
*/

/**
  \defgroup  UdpNmPCAddDataMacros  UdpNm Add Data Macros (PRE_COMPILE)
  \brief  These macros can be used to add VAR data with numerical nature.
  \{
*/
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_AddCommState(Index, Value)                                                            UdpNm_SetCommState(Index, (UdpNm_GetCommState(Index) + Value))
[!ENDIF!][!//
#define UdpNm_AddCoordReadyToSleepState(Index, Value)                                               UdpNm_SetCoordReadyToSleepState(Index, (UdpNm_GetCoordReadyToSleepState(Index) + Value))
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_AddMsgRequest(Index, Value)                                                           UdpNm_SetMsgRequest(Index, (UdpNm_GetMsgRequest(Index) + Value))
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_AddMsgTimeoutTimer(Index, Value)                                                      UdpNm_SetMsgTimeoutTimer(Index, (UdpNm_GetMsgTimeoutTimer(Index) + Value))
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_AddMsgTimer(Index, Value)                                                             UdpNm_SetMsgTimer(Index, (UdpNm_GetMsgTimer(Index) + Value))
[!ENDIF!][!//
#define UdpNm_AddNetworkRestartFlag(Index, Value)                                                   UdpNm_SetNetworkRestartFlag(Index, (UdpNm_GetNetworkRestartFlag(Index) + Value))
#define UdpNm_AddNmState(Index, Value)                                                              UdpNm_SetNmState(Index, (UdpNm_GetNmState(Index) + Value))
#define UdpNm_AddRepeatMsgTimer(Index, Value)                                                       UdpNm_SetRepeatMsgTimer(Index, (UdpNm_GetRepeatMsgTimer(Index) + Value))
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_AddRxMessageData(Index, Value)                                                        UdpNm_SetRxMessageData(Index, (UdpNm_GetRxMessageData(Index) + Value))
[!ENDIF!][!//
#define UdpNm_AddTimeoutTimer(Index, Value)                                                         UdpNm_SetTimeoutTimer(Index, (UdpNm_GetTimeoutTimer(Index) + Value))
#define UdpNm_AddTxControlState(Index, Value)                                                       UdpNm_SetTxControlState(Index, (UdpNm_GetTxControlState(Index) + Value))
#define UdpNm_AddTxControlStateRequest(Index, Value)                                                UdpNm_SetTxControlStateRequest(Index, (UdpNm_GetTxControlStateRequest(Index) + Value))
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_AddTxMessageData(Index, Value)                                                        UdpNm_SetTxMessageData(Index, (UdpNm_GetTxMessageData(Index) + Value))
[!ENDIF!][!//
#define UdpNm_AddWaitBusSleepTimer(Index, Value)                                                    UdpNm_SetWaitBusSleepTimer(Index, (UdpNm_GetWaitBusSleepTimer(Index) + Value))
/**
  \}
*/

/**
  \defgroup  UdpNmPCSubstractDataMacros  UdpNm Substract Data Macros (PRE_COMPILE)
  \brief  These macros can be used to substract VAR data with numerical nature.
  \{
*/
[!IF "$sw_CommState = 'STD_ON'"!]#define UdpNm_SubCommState(Index, Value)                                                            UdpNm_SetCommState(Index, (UdpNm_GetCommState(Index) - Value))
[!ENDIF!][!//
#define UdpNm_SubCoordReadyToSleepState(Index, Value)                                               UdpNm_SetCoordReadyToSleepState(Index, (UdpNm_GetCoordReadyToSleepState(Index) - Value))
[!IF "$sw_MsgRequest = 'STD_ON'"!]#define UdpNm_SubMsgRequest(Index, Value)                                                           UdpNm_SetMsgRequest(Index, (UdpNm_GetMsgRequest(Index) - Value))
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]#define UdpNm_SubMsgTimeoutTimer(Index, Value)                                                      UdpNm_SetMsgTimeoutTimer(Index, (UdpNm_GetMsgTimeoutTimer(Index) - Value))
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]#define UdpNm_SubMsgTimer(Index, Value)                                                             UdpNm_SetMsgTimer(Index, (UdpNm_GetMsgTimer(Index) - Value))
[!ENDIF!][!//
#define UdpNm_SubNetworkRestartFlag(Index, Value)                                                   UdpNm_SetNetworkRestartFlag(Index, (UdpNm_GetNetworkRestartFlag(Index) - Value))
#define UdpNm_SubNmState(Index, Value)                                                              UdpNm_SetNmState(Index, (UdpNm_GetNmState(Index) - Value))
#define UdpNm_SubRepeatMsgTimer(Index, Value)                                                       UdpNm_SetRepeatMsgTimer(Index, (UdpNm_GetRepeatMsgTimer(Index) - Value))
[!IF "$sw_RxMessageData = 'STD_ON'"!]#define UdpNm_SubRxMessageData(Index, Value)                                                        UdpNm_SetRxMessageData(Index, (UdpNm_GetRxMessageData(Index) - Value))
[!ENDIF!][!//
#define UdpNm_SubTimeoutTimer(Index, Value)                                                         UdpNm_SetTimeoutTimer(Index, (UdpNm_GetTimeoutTimer(Index) - Value))
#define UdpNm_SubTxControlState(Index, Value)                                                       UdpNm_SetTxControlState(Index, (UdpNm_GetTxControlState(Index) - Value))
#define UdpNm_SubTxControlStateRequest(Index, Value)                                                UdpNm_SetTxControlStateRequest(Index, (UdpNm_GetTxControlStateRequest(Index) - Value))
[!IF "$sw_TxMessageData = 'STD_ON'"!]#define UdpNm_SubTxMessageData(Index, Value)                                                        UdpNm_SetTxMessageData(Index, (UdpNm_GetTxMessageData(Index) - Value))
[!ENDIF!][!//
#define UdpNm_SubWaitBusSleepTimer(Index, Value)                                                    UdpNm_SetWaitBusSleepTimer(Index, (UdpNm_GetWaitBusSleepTimer(Index) - Value))
/**
  \}
*/

  /* PRQA L:Macros_3453 */
/**
  \}
*/

#if ( UDPNM_SYNCHRONIZEDPNCSHUTDOWNENABLEDOFCHANNELCONFIG == STD_ON )
# define UDPNM_MAX_PN_INFO_LENGTH                          [!"num:i($u_pn_info_len)"!]u
#endif

/**********************************************************************************************************************
  GLOBAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
typedef uint8 UdpNm_SizeOfChannelConfigType;
[!IF "$sw_CommState = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfCommStateType;
[!ENDIF!][!//
typedef uint8 UdpNm_SizeOfCoordReadyToSleepStateType;
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfImmediateNmMsgCountType;
[!ENDIF!][!//
[!IF "$sw_ImmRestartFailedFlag = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfImmediateRestartFailedFlagType;
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfMsgConfirmationFlagType;
[!ENDIF!][!//
typedef uint8 UdpNm_SizeOfMsgIndicationFlagType;
[!IF "$sw_MsgRequest = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfMsgRequestType;
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfMsgTimeoutTimerType;
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfMsgTimerType;
[!ENDIF!][!//
typedef uint8 UdpNm_SizeOfNetworkRestartFlagType;
typedef uint8 UdpNm_SizeOfNmStateType;
typedef uint8 UdpNm_SizeOfPbChannelConfigType;
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfPbPncClusterConfigExtType;
[!ENDIF!][!//
[!IF "$sw_PnClusterReq = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfPnClusterReqType;
typedef uint8 UdpNm_SizeOfPnClusterReqNewType;
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfPnClusterReqExtType;
typedef uint8 UdpNm_SizeOfPnClusterReqExtNewType;
[!ENDIF!][!//
[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfPnInfoByteConfigType;
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfSyncPncShutdownReqType;
typedef uint8 UdpNm_SizeOfSyncPncShutdownReqExtType;
typedef uint8 UdpNm_SizeOfSyncPncShutdownReqNewType;
[!ENDIF!][!//
[!IF "$sw_PnsrMsgTxOngoing = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfPnsrMessageTransmissionOngoingType;
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndState = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfRemoteSleepIndStateType;
typedef uint8 UdpNm_SizeOfRemoteSleepTimerType;
[!ENDIF!][!//
[!IF "$sw_RepeatMsgBitIndFlag = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfRepeatMsgBitIndFlagType;
typedef uint8 UdpNm_SizeOfRepeatMsgReqFlagType;
[!ENDIF!][!//
typedef uint8 UdpNm_SizeOfRepeatMsgTimerType;
[!IF "$sw_RetryFirstMsgReqFlag = 'STD_ON'"!]typedef uint8 UdpNm_SizeOfRetryFirstMessageRequestFlagType;
[!ENDIF!][!//
typedef uint8 UdpNm_SizeOfSysToNmChIndType;
typedef uint8 UdpNm_SizeOfTimeoutTimerType;
typedef uint8 UdpNm_SizeOfTxControlStateType;
typedef uint8 UdpNm_SizeOfTxControlStateRequestType;
[!IF "$sw_TxMessageData = 'STD_ON'"!]typedef [!"$t_TxBufIdx"!] UdpNm_SizeOfTxMessageDataType;
[!ENDIF!][!//
typedef uint8 UdpNm_SizeOfWaitBusSleepTimerType;

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
typedef uint8_least UdpNm_ChannelConfigIterType;
typedef uint8_least UdpNm_PbChannelConfigIterType;
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]typedef uint8_least UdpNm_PbPncClusterConfigExtIterType;
[!ENDIF!][!//
[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!]typedef uint8_least UdpNm_PnInfoByteConfigIterType;
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!]typedef uint8_least UdpNm_RxMessageDataIterType;
[!ENDIF!][!//
typedef uint8_least UdpNm_SysToNmChIndIterType;
[!IF "$sw_TxMessageData = 'STD_ON'"!]typedef uint8_least UdpNm_TxMessageDataIterType;
[!ENDIF!][!//

[!IF "$sw_CommState = 'STD_ON'"!]typedef UdpNm_ChannelConfigIterType UdpNm_CommStateIterType;
[!ENDIF!][!//
typedef UdpNm_ChannelConfigIterType UdpNm_CoordReadyToSleepStateIterType;
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]typedef UdpNm_ChannelConfigIterType UdpNm_MsgConfirmationFlagIterType;
[!ENDIF!][!//
typedef UdpNm_ChannelConfigIterType UdpNm_MsgIndicationFlagIterType;
[!IF "$sw_MsgRequest = 'STD_ON'"!]typedef UdpNm_ChannelConfigIterType UdpNm_MsgRequestIterType;
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]typedef UdpNm_ChannelConfigIterType UdpNm_MsgTimeoutTimerIterType;
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]typedef UdpNm_ChannelConfigIterType UdpNm_MsgTimerIterType;
[!ENDIF!][!//
typedef UdpNm_ChannelConfigIterType UdpNm_NetworkRestartFlagIterType;
typedef UdpNm_ChannelConfigIterType UdpNm_NmStateIterType;
[!IF "$sw_PnClusterReq = 'STD_ON'"!]typedef UdpNm_PnInfoByteConfigIterType UdpNm_PnClusterReqIterType;
typedef UdpNm_PnInfoByteConfigIterType UdpNm_PnClusterReqNewIterType;
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]typedef UdpNm_PbPncClusterConfigExtIterType UdpNm_PnClusterReqExtIterType;
typedef UdpNm_PbPncClusterConfigExtIterType UdpNm_PnClusterReqExtNewIterType;
[!ENDIF!][!//
typedef UdpNm_ChannelConfigIterType UdpNm_RepeatMsgTimerIterType;
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]typedef UdpNm_PbPncClusterConfigExtIterType UdpNm_SyncPncShutdownReqIterType;
typedef UdpNm_PbPncClusterConfigExtIterType UdpNm_SyncPncShutdownReqExtIterType;
typedef UdpNm_PbPncClusterConfigExtIterType UdpNm_SyncPncShutdownReqNewIterType;
[!ENDIF!][!//
typedef UdpNm_ChannelConfigIterType UdpNm_TimeoutTimerIterType;
typedef UdpNm_ChannelConfigIterType UdpNm_TxControlStateIterType;
typedef UdpNm_ChannelConfigIterType UdpNm_TxControlStateRequestIterType;
typedef UdpNm_ChannelConfigIterType UdpNm_WaitBusSleepTimerIterType;

[!IF "$sw_ActivePncCoord = 'STD_ON'"!]typedef boolean UdpNm_ActivePncCoordinatorChannelOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_ActiveWupBit = 'STD_ON'"!]typedef boolean UdpNm_ActiveWakeUpBitEnabledOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_AllMsgKeepAwake = 'STD_ON'"!]typedef boolean UdpNm_AllMessagesKeepAwakeOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_CarWupBitMask = 'STD_ON'"!]typedef uint8 UdpNm_CarWakeUpBitMaskOfChannelConfigType;
typedef uint8 UdpNm_CarWakeUpBytePositionOfChannelConfigType;
typedef boolean UdpNm_CarWakeUpRxEnabledOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_CarWupFilterEn = 'STD_ON'"!]typedef boolean UdpNm_CarWakeUpFilterEnabledOfChannelConfigType;
typedef uint8 UdpNm_CarWakeUpFilterNodeIdOfChannelConfigType;
[!ENDIF!][!//
typedef uint8 UdpNm_ChannelIdOfChannelConfigType;
[!IF "$sw_ComControlEn = 'STD_ON'"!]typedef boolean UdpNm_ComControlEnabledOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_CriBitAlwaysEn = 'STD_ON'"!]typedef boolean UdpNm_CriBitAlwaysEnabledOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_ImmNmCycleTime = 'STD_ON'"!]typedef [!"$t_ImmNmCycleTime"!] UdpNm_ImmediateNmCycleTimeOfChannelConfigType;
typedef uint8 UdpNm_ImmediateNmTransmissionsOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_ImmRestartEn = 'STD_ON'"!]typedef boolean UdpNm_ImmediateRestartEnabledOfChannelConfigType;
[!ENDIF!][!//
typedef [!"$t_MsgCycleTime"!] UdpNm_MsgCycleTimeOfChannelConfigType;
typedef [!"$t_MsgTimeoutTime"!] UdpNm_MsgTimeoutTimeOfChannelConfigType;
[!IF "$sw_NodeDetectionEn = 'STD_ON'"!]typedef boolean UdpNm_NodeDetectionEnabledOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_NodeIdEn = 'STD_ON'"!]typedef boolean UdpNm_NodeIdEnabledOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PduCbvPos = 'STD_ON'"!]typedef uint8 UdpNm_PduCbvPositionOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PduNidPos = 'STD_ON'"!]typedef uint8 UdpNm_PduNidPositionOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PnEraCalcEn = 'STD_ON'"!]typedef boolean UdpNm_PnEraCalcEnabledOfChannelConfigType;
typedef PduIdType UdpNm_PnEraRxPduIdOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PnHandleMultiReq = 'STD_ON'"!]typedef boolean UdpNm_PnHandleMultipleNetworkRequestOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PnSyncMsgTo = 'STD_ON'"!]typedef [!"$t_PnSyncMsgTo"!] UdpNm_PnSyncShutdownMessageTimeoutTimeOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PnSyncRetrans = 'STD_ON'"!]typedef [!"$t_PnSyncRetrans"!] UdpNm_PnSyncShutdownRetransmissionDurationOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndTime = 'STD_ON'"!]typedef [!"$t_RemoteSleepIndTime"!] UdpNm_RemoteSleepIndTimeOfChannelConfigType;
[!ENDIF!][!//
typedef [!"$t_RepeatMessageTime"!] UdpNm_RepeatMessageTimeOfChannelConfigType;
[!IF "$sw_RepeatMsgIndEn = 'STD_ON'"!]typedef boolean UdpNm_RepeatMsgIndEnabledOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_RetryFirstMsgReq = 'STD_ON'"!]typedef boolean UdpNm_RetryFirstMessageRequestOfChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownEn = 'STD_ON'"!]typedef boolean UdpNm_SynchronizedPncShutdownEnabledOfChannelConfigType;
[!ENDIF!][!//
typedef [!"$t_TimeoutTime"!] UdpNm_TimeoutTimeOfChannelConfigType;
typedef [!"$t_WaitBusSleepTime"!] UdpNm_WaitBusSleepTimeOfChannelConfigType;
[!IF "$sw_CommState = 'STD_ON'"!]typedef uint8 UdpNm_CommStateType;
[!ENDIF!][!//
typedef uint8 UdpNm_CoordReadyToSleepStateType;
[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!]typedef uint8 UdpNm_ImmediateNmMsgCountType;
[!ENDIF!][!//
[!IF "$sw_ImmRestartFailedFlag = 'STD_ON'"!]typedef boolean UdpNm_ImmediateRestartFailedFlagType;
[!ENDIF!][!//
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]typedef boolean UdpNm_ModuleInitializedType;
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]typedef boolean UdpNm_MsgConfirmationFlagType;
[!ENDIF!][!//
typedef boolean UdpNm_MsgIndicationFlagType;
[!IF "$sw_MsgRequest = 'STD_ON'"!]typedef uint8 UdpNm_MsgRequestType;
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]typedef uint16 UdpNm_MsgTimeoutTimerType;
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]typedef uint16 UdpNm_MsgTimerType;
[!ENDIF!][!//
typedef uint8 UdpNm_NetworkRestartFlagType;
typedef uint8 UdpNm_NmStateType;
[!IF "$sw_AllowTriggeredMsgTx = 'STD_ON'"!]typedef boolean UdpNm_AllowTriggeredMsgTransmissionOfPbChannelConfigType;
[!ENDIF!][!//
typedef [!"$t_MsgCycleOffset"!] UdpNm_MsgCycleOffsetOfPbChannelConfigType;
[!IF "$sw_NodeId = 'STD_ON'"!]typedef uint8 UdpNm_NodeIdOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]typedef [!"$t_PbPncExtIdx"!] UdpNm_PbPncClusterConfigExtEndIdxOfPbChannelConfigType;
typedef [!"$t_PbPncExtIdx"!] UdpNm_PbPncClusterConfigExtStartIdxOfPbChannelConfigType;
typedef boolean UdpNm_PbPncClusterConfigExtUsedOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PnEnabled = 'STD_ON'"!]typedef boolean UdpNm_PnEnabledOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PnResetTime = 'STD_ON'"!]typedef [!"$t_PnResetTime"!] UdpNm_PnResetTimeOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageDataEndIdxOfPbChannelConfigType;
typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageDataLengthOfPbChannelConfigType;
typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageDataStartIdxOfPbChannelConfigType;
typedef boolean UdpNm_RxMessageDataUsedOfPbChannelConfigType;
[!IF "$sw_RxMsg_CBV = 'STD_ON'"!]typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageData_CBVIdxOfPbChannelConfigType;
typedef boolean UdpNm_RxMessageData_CBVUsedOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_RxMsg_CarWupByte = 'STD_ON'"!]typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageData_CarWakeUpByteIdxOfPbChannelConfigType;
typedef boolean UdpNm_RxMessageData_CarWakeUpByteUsedOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_RxMsg_NID = 'STD_ON'"!]typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageData_NIDIdxOfPbChannelConfigType;
typedef boolean UdpNm_RxMessageData_NIDUsedOfPbChannelConfigType;
[!ENDIF!][!//
typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageData_UserDataEndIdxOfPbChannelConfigType;
typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageData_UserDataLengthOfPbChannelConfigType;
typedef [!"$t_RxBufIdx"!] UdpNm_RxMessageData_UserDataStartIdxOfPbChannelConfigType;
typedef boolean UdpNm_RxMessageData_UserDataUsedOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageDataEndIdxOfPbChannelConfigType;
typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageDataLengthOfPbChannelConfigType;
typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageDataStartIdxOfPbChannelConfigType;
typedef boolean UdpNm_TxMessageDataUsedOfPbChannelConfigType;
[!IF "$sw_TxMsg_CBV = 'STD_ON'"!]typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageData_CBVIdxOfPbChannelConfigType;
typedef boolean UdpNm_TxMessageData_CBVUsedOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_TxMsg_NID = 'STD_ON'"!]typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageData_NIDIdxOfPbChannelConfigType;
typedef boolean UdpNm_TxMessageData_NIDUsedOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_TxMsg_PnMask = 'STD_ON'"!]typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageData_PnFilterMaskEndIdxOfPbChannelConfigType;
typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageData_PnFilterMaskStartIdxOfPbChannelConfigType;
typedef boolean UdpNm_TxMessageData_PnFilterMaskUsedOfPbChannelConfigType;
[!ENDIF!][!//
typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageData_UserDataEndIdxOfPbChannelConfigType;
typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageData_UserDataLengthOfPbChannelConfigType;
typedef [!"$t_TxBufIdx"!] UdpNm_TxMessageData_UserDataStartIdxOfPbChannelConfigType;
typedef boolean UdpNm_TxMessageData_UserDataUsedOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_TxPduId = 'STD_ON'"!]typedef uint8 UdpNm_TxPduIdOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_TxUserDataPduId = 'STD_ON'"!]typedef uint8 UdpNm_TxUserDataPduIdOfPbChannelConfigType;
[!ENDIF!][!//
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]typedef [!"$t_PnRstExtIdx"!] UdpNm_PnClusterResetTimerExtEndIdxOfPbPncClusterConfigExtType;
typedef [!"$t_PnRstExtIdx"!] UdpNm_PnClusterResetTimerExtStartIdxOfPbPncClusterConfigExtType;
typedef boolean UdpNm_PnClusterResetTimerExtUsedOfPbPncClusterConfigExtType;
[!ENDIF!][!//
[!IF "$sw_PnClusterReq = 'STD_ON'"!]typedef uint8 UdpNm_PnClusterReqType;
typedef uint8 UdpNm_PnClusterReqNewType;
typedef uint16 UdpNm_PnClusterResetTimerType;
[!ENDIF!][!//
[!IF "$sw_PnClusterReqExt = 'STD_ON'"!]typedef uint8 UdpNm_PnClusterReqExtType;
typedef uint8 UdpNm_PnClusterReqExtNewType;
typedef uint16 UdpNm_PnClusterResetTimerExtType;
[!ENDIF!][!//
[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!][!//
[!IF "$sw_PnClusterResetTimer = 'STD_ON'"!]typedef [!"$t_PnRstIdx"!] UdpNm_PnClusterResetTimerEndIdxOfPnInfoByteConfigType;
typedef [!"$t_PnRstIdx"!] UdpNm_PnClusterResetTimerStartIdxOfPnInfoByteConfigType;
typedef boolean UdpNm_PnClusterResetTimerUsedOfPnInfoByteConfigType;
[!ENDIF!][!//
typedef uint8 UdpNm_PnFilterMaskOfPnInfoByteConfigType;
[!ENDIF!][!//
[!IF "$sw_PnsrMsgTxOngoing = 'STD_ON'"!]typedef boolean UdpNm_PnsrMessageTransmissionOngoingType;
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndState = 'STD_ON'"!]typedef boolean UdpNm_RemoteSleepIndStateType;
typedef uint16 UdpNm_RemoteSleepTimerType;
[!ENDIF!][!//
[!IF "$sw_RepeatMsgBitIndFlag = 'STD_ON'"!]typedef boolean UdpNm_RepeatMsgBitIndFlagType;
typedef boolean UdpNm_RepeatMsgReqFlagType;
[!ENDIF!][!//
typedef uint16 UdpNm_RepeatMsgTimerType;
[!IF "$sw_RetryFirstMsgReqFlag = 'STD_ON'"!]typedef boolean UdpNm_RetryFirstMessageRequestFlagType;
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!]typedef uint8 UdpNm_RxMessageDataType;
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!]typedef uint8 UdpNm_SyncPncShutdownReqType;
typedef uint8 UdpNm_SyncPncShutdownReqExtType;
typedef uint8 UdpNm_SyncPncShutdownReqNewType;
[!ENDIF!][!//
typedef uint8 UdpNm_SysToNmChIndType;
typedef uint16 UdpNm_TimeoutTimerType;
typedef uint8 UdpNm_TxControlStateType;
typedef uint8 UdpNm_TxControlStateRequestType;
[!IF "$sw_TxMessageData = 'STD_ON'"!]typedef uint8 UdpNm_TxMessageDataType;
[!ENDIF!][!//
typedef uint32 UdpNm_WaitBusSleepTimerType;

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
typedef struct sUdpNm_ChannelConfigType
{
[!IF "$sw_ActivePncCoord = 'STD_ON'"!]  UdpNm_ActivePncCoordinatorChannelOfChannelConfigType ActivePncCoordinatorChannelOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_ActiveWupBit = 'STD_ON'"!]  UdpNm_ActiveWakeUpBitEnabledOfChannelConfigType ActiveWakeUpBitEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_AllMsgKeepAwake = 'STD_ON'"!]  UdpNm_AllMessagesKeepAwakeOfChannelConfigType AllMessagesKeepAwakeOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_CarWupFilterEn = 'STD_ON'"!]  UdpNm_CarWakeUpFilterEnabledOfChannelConfigType CarWakeUpFilterEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_CarWupRxEn = 'STD_ON'"!]  UdpNm_CarWakeUpRxEnabledOfChannelConfigType CarWakeUpRxEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_ComControlEn = 'STD_ON'"!]  UdpNm_ComControlEnabledOfChannelConfigType ComControlEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_CriBitAlwaysEn = 'STD_ON'"!]  UdpNm_CriBitAlwaysEnabledOfChannelConfigType CriBitAlwaysEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_ImmRestartEn = 'STD_ON'"!]  UdpNm_ImmediateRestartEnabledOfChannelConfigType ImmediateRestartEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_NodeDetectionEn = 'STD_ON'"!]  UdpNm_NodeDetectionEnabledOfChannelConfigType NodeDetectionEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_NodeIdEn = 'STD_ON'"!]  UdpNm_NodeIdEnabledOfChannelConfigType NodeIdEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PnEraCalcEn = 'STD_ON'"!]  UdpNm_PnEraCalcEnabledOfChannelConfigType PnEraCalcEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PnHandleMultiReq = 'STD_ON'"!]  UdpNm_PnHandleMultipleNetworkRequestOfChannelConfigType PnHandleMultipleNetworkRequestOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_RepeatMsgIndEn = 'STD_ON'"!]  UdpNm_RepeatMsgIndEnabledOfChannelConfigType RepeatMsgIndEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_RetryFirstMsgReq = 'STD_ON'"!]  UdpNm_RetryFirstMessageRequestOfChannelConfigType RetryFirstMessageRequestOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_SyncPncShutdownEn = 'STD_ON'"!]  UdpNm_SynchronizedPncShutdownEnabledOfChannelConfigType SynchronizedPncShutdownEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_CarWupBitMask = 'STD_ON'"!]  UdpNm_CarWakeUpBitMaskOfChannelConfigType CarWakeUpBitMaskOfChannelConfig;
  UdpNm_CarWakeUpBytePositionOfChannelConfigType CarWakeUpBytePositionOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_CarWupFilterEn = 'STD_ON'"!]  UdpNm_CarWakeUpFilterNodeIdOfChannelConfigType CarWakeUpFilterNodeIdOfChannelConfig;
[!ENDIF!][!//
  UdpNm_ChannelIdOfChannelConfigType ChannelIdOfChannelConfig;
[!IF "$sw_ImmNmCycleTime = 'STD_ON'"!]  UdpNm_ImmediateNmCycleTimeOfChannelConfigType ImmediateNmCycleTimeOfChannelConfig;
  UdpNm_ImmediateNmTransmissionsOfChannelConfigType ImmediateNmTransmissionsOfChannelConfig;
[!ENDIF!][!//
  UdpNm_MsgCycleTimeOfChannelConfigType MsgCycleTimeOfChannelConfig;
  UdpNm_MsgTimeoutTimeOfChannelConfigType MsgTimeoutTimeOfChannelConfig;
[!IF "$sw_PduCbvPos = 'STD_ON'"!]  UdpNm_PduCbvPositionOfChannelConfigType PduCbvPositionOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PduNidPos = 'STD_ON'"!]  UdpNm_PduNidPositionOfChannelConfigType PduNidPositionOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PnEraRxPduId = 'STD_ON'"!]  UdpNm_PnEraRxPduIdOfChannelConfigType PnEraRxPduIdOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PnSyncMsgTo = 'STD_ON'"!]  UdpNm_PnSyncShutdownMessageTimeoutTimeOfChannelConfigType PnSyncShutdownMessageTimeoutTimeOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PnSyncRetrans = 'STD_ON'"!]  UdpNm_PnSyncShutdownRetransmissionDurationOfChannelConfigType PnSyncShutdownRetransmissionDurationOfChannelConfig;
[!ENDIF!][!//
[!IF "$sw_RemoteSleepIndTime = 'STD_ON'"!]  UdpNm_RemoteSleepIndTimeOfChannelConfigType RemoteSleepIndTimeOfChannelConfig;
[!ENDIF!][!//
  UdpNm_RepeatMessageTimeOfChannelConfigType RepeatMessageTimeOfChannelConfig;
  UdpNm_TimeoutTimeOfChannelConfigType TimeoutTimeOfChannelConfig;
  UdpNm_WaitBusSleepTimeOfChannelConfigType WaitBusSleepTimeOfChannelConfig;
} UdpNm_ChannelConfigType;

typedef struct sUdpNm_PbChannelConfigType
{
[!IF "$sw_AllowTriggeredMsgTx = 'STD_ON'"!]  UdpNm_AllowTriggeredMsgTransmissionOfPbChannelConfigType AllowTriggeredMsgTransmissionOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PnEnabled = 'STD_ON'"!]  UdpNm_PnEnabledOfPbChannelConfigType PnEnabledOfPbChannelConfig;
[!ENDIF!][!//
  UdpNm_MsgCycleOffsetOfPbChannelConfigType MsgCycleOffsetOfPbChannelConfig;
[!IF "$sw_NodeId = 'STD_ON'"!]  UdpNm_NodeIdOfPbChannelConfigType NodeIdOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!]  UdpNm_PbPncClusterConfigExtEndIdxOfPbChannelConfigType PbPncClusterConfigExtEndIdxOfPbChannelConfig;
  UdpNm_PbPncClusterConfigExtStartIdxOfPbChannelConfigType PbPncClusterConfigExtStartIdxOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_PnResetTime = 'STD_ON'"!]  UdpNm_PnResetTimeOfPbChannelConfigType PnResetTimeOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
  UdpNm_RxMessageDataEndIdxOfPbChannelConfigType RxMessageDataEndIdxOfPbChannelConfig;
  UdpNm_RxMessageDataLengthOfPbChannelConfigType RxMessageDataLengthOfPbChannelConfig;
  UdpNm_RxMessageDataStartIdxOfPbChannelConfigType RxMessageDataStartIdxOfPbChannelConfig;
[!IF "$sw_RxMsg_CBV = 'STD_ON'"!]  UdpNm_RxMessageData_CBVIdxOfPbChannelConfigType RxMessageData_CBVIdxOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_RxMsg_CarWupByte = 'STD_ON'"!]  UdpNm_RxMessageData_CarWakeUpByteIdxOfPbChannelConfigType RxMessageData_CarWakeUpByteIdxOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_RxMsg_NID = 'STD_ON'"!]  UdpNm_RxMessageData_NIDIdxOfPbChannelConfigType RxMessageData_NIDIdxOfPbChannelConfig;
[!ENDIF!][!//
  UdpNm_RxMessageData_UserDataEndIdxOfPbChannelConfigType RxMessageData_UserDataEndIdxOfPbChannelConfig;
  UdpNm_RxMessageData_UserDataLengthOfPbChannelConfigType RxMessageData_UserDataLengthOfPbChannelConfig;
  UdpNm_RxMessageData_UserDataStartIdxOfPbChannelConfigType RxMessageData_UserDataStartIdxOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
  UdpNm_TxMessageDataEndIdxOfPbChannelConfigType TxMessageDataEndIdxOfPbChannelConfig;
  UdpNm_TxMessageDataLengthOfPbChannelConfigType TxMessageDataLengthOfPbChannelConfig;
  UdpNm_TxMessageDataStartIdxOfPbChannelConfigType TxMessageDataStartIdxOfPbChannelConfig;
[!IF "$sw_TxMsg_CBV = 'STD_ON'"!]  UdpNm_TxMessageData_CBVIdxOfPbChannelConfigType TxMessageData_CBVIdxOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_TxMsg_NID = 'STD_ON'"!]  UdpNm_TxMessageData_NIDIdxOfPbChannelConfigType TxMessageData_NIDIdxOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_TxMsg_PnMask = 'STD_ON'"!]  UdpNm_TxMessageData_PnFilterMaskEndIdxOfPbChannelConfigType TxMessageData_PnFilterMaskEndIdxOfPbChannelConfig;
  UdpNm_TxMessageData_PnFilterMaskStartIdxOfPbChannelConfigType TxMessageData_PnFilterMaskStartIdxOfPbChannelConfig;
[!ENDIF!][!//
  UdpNm_TxMessageData_UserDataEndIdxOfPbChannelConfigType TxMessageData_UserDataEndIdxOfPbChannelConfig;
  UdpNm_TxMessageData_UserDataLengthOfPbChannelConfigType TxMessageData_UserDataLengthOfPbChannelConfig;
  UdpNm_TxMessageData_UserDataStartIdxOfPbChannelConfigType TxMessageData_UserDataStartIdxOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_TxPduId = 'STD_ON'"!]  UdpNm_TxPduIdOfPbChannelConfigType TxPduIdOfPbChannelConfig;
[!ENDIF!][!//
[!IF "$sw_TxUserDataPduId = 'STD_ON'"!]  UdpNm_TxUserDataPduIdOfPbChannelConfigType TxUserDataPduIdOfPbChannelConfig;
[!ENDIF!][!//
} UdpNm_PbChannelConfigType;

[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!][!//
typedef struct sUdpNm_PbPncClusterConfigExtType
{
  UdpNm_PnClusterResetTimerExtEndIdxOfPbPncClusterConfigExtType PnClusterResetTimerExtEndIdxOfPbPncClusterConfigExt;
  UdpNm_PnClusterResetTimerExtStartIdxOfPbPncClusterConfigExtType PnClusterResetTimerExtStartIdxOfPbPncClusterConfigExt;
} UdpNm_PbPncClusterConfigExtType;
[!ENDIF!][!//

[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!][!//
typedef struct sUdpNm_PnInfoByteConfigType
{
[!IF "$sw_PnClusterResetTimer = 'STD_ON'"!]  UdpNm_PnClusterResetTimerEndIdxOfPnInfoByteConfigType PnClusterResetTimerEndIdxOfPnInfoByteConfig;
  UdpNm_PnClusterResetTimerStartIdxOfPnInfoByteConfigType PnClusterResetTimerStartIdxOfPnInfoByteConfig;
[!ENDIF!][!//
  UdpNm_PnFilterMaskOfPnInfoByteConfigType PnFilterMaskOfPnInfoByteConfig;
} UdpNm_PnInfoByteConfigType;
[!ENDIF!][!//

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: SYMBOLIC STRUCT & UNION TYPES
**********************************************************************************************************************/
[!MACRO "UdpNm_EmitStructSType", "p_name", "p_active"!][!//
[!IF "$p_active = 'STD_ON'"!][!//
typedef struct UdpNm_[!"$p_name"!]StructSTag
{
[!LOOP "text:split($u_ordered_ch_names, ',')"!][!//
[!CALL "UdpNm_MapGet", "p_map" = "$u_ch_name_to_comm_nm", "p_key" = "."!][!//
  UdpNm_[!"$p_name"!]Type [!"$udpnm_map_val"!];
[!ENDLOOP!][!//
} UdpNm_[!"$p_name"!]StructSType;

[!ENDIF!][!//
[!ENDMACRO!][!//
[!MACRO "UdpNm_EmitUType", "p_name", "p_active"!][!//
[!IF "$p_active = 'STD_ON'"!][!//
typedef union UdpNm_[!"$p_name"!]UTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  UdpNm_[!"$p_name"!]Type raw[[!"num:i($u_ch_cnt)"!]];
  UdpNm_[!"$p_name"!]StructSType str;
} UdpNm_[!"$p_name"!]UType;

[!ENDIF!][!//
[!ENDMACRO!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'CommState'", "p_active" = "$sw_CommState"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'CoordReadyToSleepState'", "p_active" = "$sw_CoordReadyToSleepState"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'ImmediateNmMsgCount'", "p_active" = "$sw_ImmNmMsgCount"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'ImmediateRestartFailedFlag'", "p_active" = "$sw_ImmRestartFailedFlag"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'MsgConfirmationFlag'", "p_active" = "$sw_MsgConfirmationFlag"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'MsgIndicationFlag'", "p_active" = "$sw_MsgIndicationFlag"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'MsgRequest'", "p_active" = "$sw_MsgRequest"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'MsgTimeoutTimer'", "p_active" = "$sw_MsgTimeoutTimer"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'MsgTimer'", "p_active" = "$sw_MsgTimer"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'NetworkRestartFlag'", "p_active" = "$sw_NetworkRestartFlag"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'NmState'", "p_active" = "$sw_NmState"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'PnsrMessageTransmissionOngoing'", "p_active" = "$sw_PnsrMsgTxOngoing"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'RemoteSleepIndState'", "p_active" = "$sw_RemoteSleepIndState"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'RemoteSleepTimer'", "p_active" = "$sw_RemoteSleepTimer"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'RepeatMsgBitIndFlag'", "p_active" = "$sw_RepeatMsgBitIndFlag"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'RepeatMsgReqFlag'", "p_active" = "$sw_RepeatMsgReqFlag"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'RepeatMsgTimer'", "p_active" = "$sw_RepeatMsgTimer"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'RetryFirstMessageRequestFlag'", "p_active" = "$sw_RetryFirstMsgReqFlag"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'TimeoutTimer'", "p_active" = "$sw_TimeoutTimer"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'TxControlState'", "p_active" = "$sw_TxControlState"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'TxControlStateRequest'", "p_active" = "$sw_TxControlStateRequest"!][!//
[!CALL "UdpNm_EmitStructSType", "p_name" = "'WaitBusSleepTimer'", "p_active" = "$sw_WaitBusSleepTimer"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'CommState'", "p_active" = "$sw_CommState"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'CoordReadyToSleepState'", "p_active" = "$sw_CoordReadyToSleepState"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'ImmediateNmMsgCount'", "p_active" = "$sw_ImmNmMsgCount"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'ImmediateRestartFailedFlag'", "p_active" = "$sw_ImmRestartFailedFlag"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'MsgConfirmationFlag'", "p_active" = "$sw_MsgConfirmationFlag"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'MsgIndicationFlag'", "p_active" = "$sw_MsgIndicationFlag"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'MsgRequest'", "p_active" = "$sw_MsgRequest"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'MsgTimeoutTimer'", "p_active" = "$sw_MsgTimeoutTimer"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'MsgTimer'", "p_active" = "$sw_MsgTimer"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'NetworkRestartFlag'", "p_active" = "$sw_NetworkRestartFlag"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'NmState'", "p_active" = "$sw_NmState"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'PnsrMessageTransmissionOngoing'", "p_active" = "$sw_PnsrMsgTxOngoing"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'RemoteSleepIndState'", "p_active" = "$sw_RemoteSleepIndState"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'RemoteSleepTimer'", "p_active" = "$sw_RemoteSleepTimer"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'RepeatMsgBitIndFlag'", "p_active" = "$sw_RepeatMsgBitIndFlag"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'RepeatMsgReqFlag'", "p_active" = "$sw_RepeatMsgReqFlag"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'RepeatMsgTimer'", "p_active" = "$sw_RepeatMsgTimer"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'RetryFirstMessageRequestFlag'", "p_active" = "$sw_RetryFirstMsgReqFlag"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'TimeoutTimer'", "p_active" = "$sw_TimeoutTimer"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'TxControlState'", "p_active" = "$sw_TxControlState"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'TxControlStateRequest'", "p_active" = "$sw_TxControlStateRequest"!][!//
[!CALL "UdpNm_EmitUType", "p_name" = "'WaitBusSleepTimer'", "p_active" = "$sw_WaitBusSleepTimer"!][!//

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: ROOT POINTER & CONFIG TYPES
**********************************************************************************************************************/
typedef P2CONST(UdpNm_ChannelConfigType, TYPEDEF, UDPNM_CONST) UdpNm_ChannelConfigPtrType;
[!IF "$sw_CommState = 'STD_ON'"!]typedef P2VAR(UdpNm_CommStateType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_CommStatePtrType;
[!ENDIF!][!//
typedef P2VAR(UdpNm_CoordReadyToSleepStateType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_CoordReadyToSleepStatePtrType;
[!IF "$sw_ModuleInitialized = 'STD_ON'"!]typedef P2VAR(UdpNm_ModuleInitializedType, TYPEDEF, UDPNM_VAR_CLEARED) UdpNm_ModuleInitializedPtrType;
[!ENDIF!][!//
[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!]typedef P2VAR(UdpNm_MsgConfirmationFlagType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_MsgConfirmationFlagPtrType;
[!ENDIF!][!//
typedef P2VAR(UdpNm_MsgIndicationFlagType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_MsgIndicationFlagPtrType;
[!IF "$sw_MsgRequest = 'STD_ON'"!]typedef P2VAR(UdpNm_MsgRequestType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_MsgRequestPtrType;
[!ENDIF!][!//
[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!]typedef P2VAR(UdpNm_MsgTimeoutTimerType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_MsgTimeoutTimerPtrType;
[!ENDIF!][!//
[!IF "$sw_MsgTimer = 'STD_ON'"!]typedef P2VAR(UdpNm_MsgTimerType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_MsgTimerPtrType;
[!ENDIF!][!//
typedef P2VAR(UdpNm_NetworkRestartFlagType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_NetworkRestartFlagPtrType;
typedef P2VAR(UdpNm_NmStateType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_NmStatePtrType;
typedef P2CONST(UdpNm_PbChannelConfigType, TYPEDEF, UDPNM_CONST) UdpNm_PbChannelConfigPtrType;
typedef P2VAR(UdpNm_RepeatMsgTimerType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_RepeatMsgTimerPtrType;
[!IF "$sw_RxMessageData = 'STD_ON'"!]typedef P2VAR(UdpNm_RxMessageDataType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_RxMessageDataPtrType;
[!ENDIF!][!//
typedef P2CONST(UdpNm_SysToNmChIndType, TYPEDEF, UDPNM_CONST) UdpNm_SysToNmChIndPtrType;
typedef P2VAR(UdpNm_TimeoutTimerType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_TimeoutTimerPtrType;
typedef P2VAR(UdpNm_TxControlStateType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_TxControlStatePtrType;
typedef P2VAR(UdpNm_TxControlStateRequestType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_TxControlStateRequestPtrType;
[!IF "$sw_TxMessageData = 'STD_ON'"!]typedef P2VAR(UdpNm_TxMessageDataType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_TxMessageDataPtrType;
[!ENDIF!][!//
typedef P2VAR(UdpNm_WaitBusSleepTimerType, TYPEDEF, UDPNM_VAR_NO_INIT) UdpNm_WaitBusSleepTimerPtrType;

typedef struct sUdpNm_PCConfigType
{
  uint8 UdpNm_PCConfigNeverUsed;
} UdpNm_PCConfigType;

typedef UdpNm_PCConfigType UdpNm_ConfigType;

/**********************************************************************************************************************
  GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
#define UDPNM_START_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(UdpNm_ChannelConfigType, UDPNM_CONST) UdpNm_ChannelConfig[[!"num:i($u_ch_cnt)"!]];
#define UDPNM_STOP_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(UdpNm_PbChannelConfigType, UDPNM_CONST) UdpNm_PbChannelConfig[[!"num:i($u_ch_cnt)"!]];
#define UDPNM_STOP_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_PbPncClusterConfigExt = 'STD_ON'"!][!//
#define UDPNM_START_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(UdpNm_PbPncClusterConfigExtType, UDPNM_CONST) UdpNm_PbPncClusterConfigExt[[!"num:i($u_pb_pnc_ext_cnt)"!]];
#define UDPNM_STOP_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnInfoByteConfig = 'STD_ON'"!][!//
#define UDPNM_START_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(UdpNm_PnInfoByteConfigType, UDPNM_CONST) UdpNm_PnInfoByteConfig[[!"num:i($u_pn_info_cnt)"!]];
#define UDPNM_STOP_SEC_CONST_UNSPECIFIED
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_CONST_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(UdpNm_SysToNmChIndType, UDPNM_CONST) UdpNm_SysToNmChInd[[!"num:i($u_sys_ch_cnt)"!]];
#define UDPNM_STOP_SEC_CONST_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_CommState = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_CommStateUType, UDPNM_VAR_NO_INIT) UdpNm_CommState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_CoordReadyToSleepStateUType, UDPNM_VAR_NO_INIT) UdpNm_CoordReadyToSleepState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_ImmNmMsgCount = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_ImmediateNmMsgCountUType, UDPNM_VAR_NO_INIT) UdpNm_ImmediateNmMsgCount;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_ImmRestartFailedFlag = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_ImmediateRestartFailedFlagUType, UDPNM_VAR_NO_INIT) UdpNm_ImmediateRestartFailedFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_ModuleInitialized = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_CLEARED_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_ModuleInitializedType, UDPNM_VAR_CLEARED) UdpNm_ModuleInitialized;
#define UDPNM_STOP_SEC_VAR_CLEARED_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_MsgConfirmationFlag = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_MsgConfirmationFlagUType, UDPNM_VAR_NO_INIT) UdpNm_MsgConfirmationFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_MsgIndicationFlagUType, UDPNM_VAR_NO_INIT) UdpNm_MsgIndicationFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_MsgRequest = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_MsgRequestUType, UDPNM_VAR_NO_INIT) UdpNm_MsgRequest;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_MsgTimeoutTimer = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_MsgTimeoutTimerUType, UDPNM_VAR_NO_INIT) UdpNm_MsgTimeoutTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_MsgTimer = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_MsgTimerUType, UDPNM_VAR_NO_INIT) UdpNm_MsgTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_NetworkRestartFlagUType, UDPNM_VAR_NO_INIT) UdpNm_NetworkRestartFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_NmStateUType, UDPNM_VAR_NO_INIT) UdpNm_NmState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_PnClusterReq = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_PnClusterReqType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterReq[[!"num:i($u_pn_info_cnt)"!]];
extern VAR(UdpNm_PnClusterReqNewType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterReqNew[[!"num:i($u_pn_info_cnt)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnClusterReqExt = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_PnClusterReqExtType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterReqExt[[!"num:i($u_pb_pnc_ext_cnt)"!]];
extern VAR(UdpNm_PnClusterReqExtNewType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterReqExtNew[[!"num:i($u_pb_pnc_ext_cnt)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnClusterResetTimer = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_PnClusterResetTimerType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterResetTimer[[!"num:i($u_pn_rst_tot)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnClusterResetTimerExt = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_PnClusterResetTimerExtType, UDPNM_VAR_NO_INIT) UdpNm_PnClusterResetTimerExt[[!"num:i($u_pn_rst_ext_tot)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_PnsrMsgTxOngoing = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_PnsrMessageTransmissionOngoingUType, UDPNM_VAR_NO_INIT) UdpNm_PnsrMessageTransmissionOngoing;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_RemoteSleepIndState = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_RemoteSleepIndStateUType, UDPNM_VAR_NO_INIT) UdpNm_RemoteSleepIndState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_RemoteSleepTimerUType, UDPNM_VAR_NO_INIT) UdpNm_RemoteSleepTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_RepeatMsgBitIndFlag = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_RepeatMsgBitIndFlagUType, UDPNM_VAR_NO_INIT) UdpNm_RepeatMsgBitIndFlag;
extern VAR(UdpNm_RepeatMsgReqFlagUType, UDPNM_VAR_NO_INIT) UdpNm_RepeatMsgReqFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_RepeatMsgTimerUType, UDPNM_VAR_NO_INIT) UdpNm_RepeatMsgTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_RetryFirstMsgReqFlag = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_RetryFirstMessageRequestFlagUType, UDPNM_VAR_NO_INIT) UdpNm_RetryFirstMessageRequestFlag;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_RxMessageData = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_RxMessageDataType, UDPNM_VAR_NO_INIT) UdpNm_RxMessageData[[!"num:i($u_tot_rx_bytes)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$sw_SyncPncShutdownReq = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_SyncPncShutdownReqType, UDPNM_VAR_NO_INIT) UdpNm_SyncPncShutdownReq[[!"num:i($u_pb_pnc_ext_cnt)"!]];
extern VAR(UdpNm_SyncPncShutdownReqExtType, UDPNM_VAR_NO_INIT) UdpNm_SyncPncShutdownReqExt[[!"num:i($u_pb_pnc_ext_cnt)"!]];
extern VAR(UdpNm_SyncPncShutdownReqNewType, UDPNM_VAR_NO_INIT) UdpNm_SyncPncShutdownReqNew[[!"num:i($u_pb_pnc_ext_cnt)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_TimeoutTimerUType, UDPNM_VAR_NO_INIT) UdpNm_TimeoutTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_16
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_TxControlStateUType, UDPNM_VAR_NO_INIT) UdpNm_TxControlState;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_TxControlStateRequestUType, UDPNM_VAR_NO_INIT) UdpNm_TxControlStateRequest;
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$sw_TxMessageData = 'STD_ON'"!][!//
#define UDPNM_START_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_TxMessageDataType, UDPNM_VAR_NO_INIT) UdpNm_TxMessageData[[!"num:i($u_tot_tx_bytes)"!]];
#define UDPNM_STOP_SEC_VAR_NO_INIT_8
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
[!ENDIF!][!//

#define UDPNM_START_SEC_VAR_NO_INIT_32
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(UdpNm_WaitBusSleepTimerUType, UDPNM_VAR_NO_INIT) UdpNm_WaitBusSleepTimer;
#define UDPNM_STOP_SEC_VAR_NO_INIT_32
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  FUNCTIONS
 *********************************************************************************************************************/
#define UDPNM_START_SEC_CODE
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  MAIN FUNCTIONS
 *********************************************************************************************************************/
[!FOR "mf_i" = "0" TO "num:i($u_ch_cnt - 1)"!][!//
FUNC(void, UDPNM_CODE) UdpNm_MainFunction_[!"num:i($mf_i)"!](void);
[!ENDFOR!][!//

extern FUNC( void, UDPNM_CODE ) UdpNm_LocalMainFunctionChannelSelector( CONST( NetworkHandleType, AUTOMATIC ) nmChannelHandle );

#define UDPNM_STOP_SEC_CODE
#include "UdpNm_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
  END OF FILE: UdpNm_Cfg.h
**********************************************************************************************************************/
#endif /* UDPNM_CFG_H */
