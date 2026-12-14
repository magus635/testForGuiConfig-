[!AUTOSPACING!]
[!/* CanNm configuration and CSL public interface. */!][!//
[!INCLUDE "CanNm_Layout.m"!][!//
[!VAR "bitOrder" = "string(node:value(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder))"!][!//
[!VAR "ecuGeneral" = "as:modconf('EcuC')[1]/EcucGeneral"!][!//
[!VAR "dummyKind" = "'SelfAssignment'"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetGeneral)"!][!//
[!VAR "dummyKind" = "string(node:value(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind))"!][!//
[!ELSEIF "$ecuGeneral/DummyStatement = 'false'"!][!VAR "dummyKind" = "'None'"!][!//
[!ENDIF!][!//
[!VAR "atomWidth" = "'32u'"!][!//
[!IF "$ecuGeneral/AtomicVariableAccess = 'Atomic8BitAccess'"!][!VAR "atomWidth" = "'8u'"!][!//
[!ELSEIF "$ecuGeneral/AtomicVariableAccess = 'Atomic16BitAccess'"!][!VAR "atomWidth" = "'16u'"!][!//
[!ELSEIF "$ecuGeneral/AtomicVariableAccess = 'Atomic64BitAccess'"!][!VAR "atomWidth" = "'64u'"!][!//
[!ENDIF!][!//
#if !defined (CANNM_CFG_H)
# define CANNM_CFG_H

#include "ComStack_Types.h"
#include "NmStack_Types.h"

#define CANNM_NUMBER_OF_CANNM_CHANNELS                                                             [!"num:i($channelCount)"!]u
[!CALL "CanNm_Symbols", "kind" = "'CanNmTxPdu'", "values" = "$symTx"!][!//
[!CALL "CanNm_Symbols", "kind" = "'CanNmUserDataTxPdu'", "values" = "$symUser"!][!//
[!CALL "CanNm_Symbols", "kind" = "'CanNmRxPdu'", "values" = "$symRx"!][!//




#define CANNM_BUS_LOAD_REDUCTION_ENABLED                                                           [!IF "$nmCfg/CanNmBusLoadReductionEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_IMMEDIATE_TXCONF_ENABLED                                                             [!IF "$nmCfg/CanNmImmediateTxconfEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_USER_DATA_ENABLED                                                                    [!IF "$nmCfg/CanNmUserDataEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PASSIVE_MODE_ENABLED                                                                 [!IF "$nmCfg/CanNmPassiveModeEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_VERSION_INFO_API                                                                     [!IF "$nmCfg/CanNmVersionInfoApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_DISABLE_TX_ERR_REPORT                                                                [!IF "$nmCfg/CanNmDisableTxErrReport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PDU_RX_INDICATION_ENABLED                                                            [!IF "$nmCfg/CanNmPduRxIndicationEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_STATE_CHANGE_IND_ENABLED                                                             [!IF "$nmCfg/CanNmStateChangeIndEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_REMOTE_SLEEP_IND_ENABLED                                                             [!IF "$nmCfg/CanNmRemoteSleepIndEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_BUS_SYNCHRONIZATION_ENABLED                                                          [!IF "$nmCfg/CanNmBusSynchronizationEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_COM_USER_DATA_SUPPORT                                                                [!IF "$nmCfg/CanNmComUserDataSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_COORDINATOR_SYNC_SUPPORT                                                             [!IF "$nmCfg/CanNmCoordinatorSyncSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RUNTIME_MEASUREMENT_SUPPORT                                                          [!IF "$nmCfg/CanNmRuntimeMeasurementSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RUNTIME_ERROR_REPORT                                                                 [!IF "$nmCfg/CanNmRuntimeErrorReport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PDUR_CANNM_TXCONFIRMATION                                                            [!IF "$confirmToPduR = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CAR_WUP_RX_FEATURE_ENABLED                                                           [!IF "$carWakeup = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CAR_WUP_FILTER_FEATURE_ENABLED                                                       [!IF "$carFilter = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_IMMEDIATE_NM_TX_FEATURE_ENABLED                                                      [!IF "$immediateTx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ACTIVE_WUP_BIT_FEATURE_ENABLED                                                       [!IF "$activeWakeup = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PN_FEATURE_ENABLED                        STD_OFF
#define CANNM_PN_ERA_CALC_FEATURE_ENABLED               STD_OFF
#define CANNM_PN_EIRA_CALC_FEATURE_ENABLED              STD_OFF
#define CANNM_PN_TX_TIMEOUT_EXCEPTION_FEATURE_ENABLED   STD_OFF
#define CANNM_BUSNM_SPECIFIC_PDU_RX_INDICATION_ENABLED                                             [!IF "$nmFeatures/NmBusNmSpecificPduRxIndicationEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ALLOW_TRIGGERED_MSG_TRANSMISSION                                                     [!IF "$allowTriggered = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define CANNM_SYNC_SHUTDOWN_FEATURE_TX_ENABLED          STD_OFF
#define CANNM_SYNC_SHUTDOWN_FEATURE_RX_ENABLED          STD_OFF
#define CANNM_PNSR_MSG_TIMEOUT_TICK_EQ_ONE              STD_OFF
#define CANNM_PNC_ID_COUNTING_START_FROM_PNC_VECTOR     STD_OFF

[!IF "$nmCfg/CanNmApiOptimization = 'true'"!][!//
#define CANNM_OPTIMIZE_CHANNEL_ENABLED
[!ENDIF!][!//
#define CANNM_EXPECTED_GENERATOR_COMPATIBILITY_VERSION  0x1200u

#define CANNM_INVALID_CHANNEL  0xFFu

#define CANNM_PDU_OFF          0xFFu
#define CANNM_PDU_BYTE_0       0x00u
#define CANNM_PDU_BYTE_1       0x01u

#if ( CANNM_PN_EIRA_CALC_FEATURE_ENABLED == STD_ON ) || ( CANNM_PN_ERA_CALC_FEATURE_ENABLED == STD_ON )
# define CANNM_PN_CALC_FEATURE_ENABLED
#endif

#if defined (CANNM_ISDEF_PNEIRACALCENABLED)
#else
# define CANNM_ISDEF_PNEIRACALCENABLED                     STD_ON
#endif

#if defined (CANNM_ISDEF_PNINFOLENGTH)
#else
# define CANNM_ISDEF_PNINFOLENGTH                          STD_ON
#endif

[!IF "$nmCfg/CanNmCanIfRangeConfigDLCCheck = 'true'"!][!//
#define CANNM_CANIF_RANGE_CONFIG_DLC_CHECK
[!ENDIF!][!//

#ifndef CANNM_DEV_ERROR_DETECT
#define CANNM_DEV_ERROR_DETECT                                                                     [!IF "$nmCfg/CanNmDevErrorDetect = 'true' or $nmCfg/CanNmSafeBswChecks = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#endif
#ifndef CANNM_DEV_ERROR_REPORT
#define CANNM_DEV_ERROR_REPORT                                                                     [!IF "$nmCfg/CanNmDevErrorDetect = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#endif
#ifndef CANNM_USE_DUMMY_STATEMENT
#define CANNM_USE_DUMMY_STATEMENT                                                                  [!IF "$dummyKind = 'None'"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!]
#endif
#ifndef CANNM_DUMMY_STATEMENT
#define CANNM_DUMMY_STATEMENT(v)                                                                   [!IF "$dummyKind != 'None'"!][!IF "$dummyKind = 'VoidCast'"!](void)(v)[!ELSE!](v)=(v)[!ENDIF!][!ENDIF!]
#endif
#ifndef CANNM_DUMMY_STATEMENT_CONST
#define CANNM_DUMMY_STATEMENT_CONST(v)                                                             [!IF "$dummyKind != 'None'"!](void)(v)[!ENDIF!]
#endif
#ifndef CANNM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define CANNM_ATOMIC_BIT_ACCESS_IN_BITFIELD                                                        [!IF "$ecuGeneral/AtomicBitAccessInBitfield = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#endif
#ifndef CANNM_ATOMIC_VARIABLE_ACCESS
#define CANNM_ATOMIC_VARIABLE_ACCESS                                                               [!"$atomWidth"!]
#endif
#ifndef CANNM_PROCESSOR_TONGXIN_THA6206
#define CANNM_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef CANNM_COMP_LLVMHIGHTEC
#define CANNM_COMP_LLVMHIGHTEC
#endif
#ifndef CANNM_GEN_GENERATOR_MSR
#define CANNM_GEN_GENERATOR_MSR
#endif
[!IF "$bitOrder = 'MSB_to_LSB'"!]#ifndef CANNM_CPUTYPE_BITORDER_MSB2LSB[!ELSE!]#ifndef CANNM_CPUTYPE_BITORDER_LSB2MSB[!ENDIF!]
[!IF "$bitOrder = 'MSB_to_LSB'"!]#define CANNM_CPUTYPE_BITORDER_MSB2LSB[!ELSE!]#define CANNM_CPUTYPE_BITORDER_LSB2MSB[!ENDIF!]
#endif
#ifndef CANNM_CONFIGURATION_VARIANT_PRECOMPILE
#define CANNM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef CANNM_CONFIGURATION_VARIANT_LINKTIME
#define CANNM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef CANNM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define CANNM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef CANNM_CONFIGURATION_VARIANT
#define CANNM_CONFIGURATION_VARIANT CANNM_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef CANNM_POSTBUILD_VARIANT_SUPPORT
#define CANNM_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif

/* CSL data presence */
#define CANNM_CHANNELCONFIG                                                                        [!IF "contains($enabledData, '|CHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ACTIVEPNCCOORDINATORCHANNELOFCHANNELCONFIG                                            STD_OFF
#define CANNM_ACTIVEWAKEUPBITENABLEDOFCHANNELCONFIG                                                [!IF "contains($enabledData, '|ACTIVEWAKEUPBITENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ALLMESSAGESKEEPAWAKEOFCHANNELCONFIG                                                   STD_OFF
#define CANNM_BUSLOADREDUCTIONACTIVEOFCHANNELCONFIG                                                [!IF "contains($enabledData, '|BUSLOADREDUCTIONACTIVEOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CARWAKEUPBITMASKOFCHANNELCONFIG                                                      [!IF "contains($enabledData, '|CARWAKEUPBITMASKOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CARWAKEUPBYTEPOSITIONOFCHANNELCONFIG                                                 [!IF "contains($enabledData, '|CARWAKEUPBYTEPOSITIONOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CARWAKEUPFILTERENABLEDOFCHANNELCONFIG                                                [!IF "contains($enabledData, '|CARWAKEUPFILTERENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CARWAKEUPFILTERNODEIDOFCHANNELCONFIG                                                 [!IF "contains($enabledData, '|CARWAKEUPFILTERNODEIDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CARWAKEUPRXENABLEDOFCHANNELCONFIG                                                    [!IF "contains($enabledData, '|CARWAKEUPRXENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CHANNELIDOFCHANNELCONFIG                                                             [!IF "contains($enabledData, '|CHANNELIDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_COMCONTROLENABLEDOFCHANNELCONFIG                                                     [!IF "contains($enabledData, '|COMCONTROLENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_CRIBITALWAYSENABLEDOFCHANNELCONFIG                                                   [!IF "contains($enabledData, '|CRIBITALWAYSENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ERRORWAITBUSSLEEPTIMEOFCHANNELCONFIG                                                  STD_OFF
#define CANNM_IMMEDIATENMCYCLETIMEOFCHANNELCONFIG                                                  [!IF "contains($enabledData, '|IMMEDIATENMCYCLETIMEOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_IMMEDIATENMTRANSMISSIONSOFCHANNELCONFIG                                              [!IF "contains($enabledData, '|IMMEDIATENMTRANSMISSIONSOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_IMMEDIATERESTARTENABLEDOFCHANNELCONFIG                                               [!IF "contains($enabledData, '|IMMEDIATERESTARTENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGCYCLETIMEOFCHANNELCONFIG                                                          [!IF "contains($enabledData, '|MSGCYCLETIMEOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGTIMEOUTTIMEOFCHANNELCONFIG                                                        [!IF "contains($enabledData, '|MSGTIMEOUTTIMEOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_NODEDETECTIONENABLEDOFCHANNELCONFIG                                                  [!IF "contains($enabledData, '|NODEDETECTIONENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_NODEIDENABLEDOFCHANNELCONFIG                                                         [!IF "contains($enabledData, '|NODEIDENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PDUCBVPOSITIONOFCHANNELCONFIG                                                        [!IF "contains($enabledData, '|PDUCBVPOSITIONOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PDUNIDPOSITIONOFCHANNELCONFIG                                                        [!IF "contains($enabledData, '|PDUNIDPOSITIONOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PNCALLTXTIMEOUTEXCEPTIONOFCHANNELCONFIG                                               STD_OFF
#define CANNM_PNERACALCENABLEDOFCHANNELCONFIG                                                       STD_OFF
#define CANNM_PNERARXPDUIDOFCHANNELCONFIG                                                           STD_OFF
#define CANNM_PNHANDLEMULTIPLENETWORKREQUESTOFCHANNELCONFIG                                         STD_OFF
#define CANNM_REMOTESLEEPINDTIMEOFCHANNELCONFIG                                                    [!IF "contains($enabledData, '|REMOTESLEEPINDTIMEOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_REPEATMESSAGETIMEOFCHANNELCONFIG                                                     [!IF "contains($enabledData, '|REPEATMESSAGETIMEOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_REPEATMSGINDENABLEDOFCHANNELCONFIG                                                   [!IF "contains($enabledData, '|REPEATMSGINDENABLEDOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RETRYFIRSTMESSAGEREQUESTOFCHANNELCONFIG                                              [!IF "contains($enabledData, '|RETRYFIRSTMESSAGEREQUESTOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SYNCHRONIZEDPNCSHUTDOWNENABLEDOFCHANNELCONFIG                                         STD_OFF
#define CANNM_TIMEOUTTIMEOFCHANNELCONFIG                                                           [!IF "contains($enabledData, '|TIMEOUTTIMEOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_WAITBUSSLEEPTIMEOFCHANNELCONFIG                                                      [!IF "contains($enabledData, '|WAITBUSSLEEPTIMEOFCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_COMMSTATE                                                                            [!IF "contains($enabledData, '|COMMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_COORDREADYTOSLEEPSTATE                                                               [!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_FINALMAGICNUMBER                                                                      STD_OFF
#define CANNM_GENERATORCOMPATIBILITYVERSION                                                         STD_OFF
#define CANNM_IMMEDIATENMMSGCOUNT                                                                  [!IF "contains($enabledData, '|IMMEDIATENMMSGCOUNT|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_IMMEDIATERESTARTFAILED                                                               [!IF "contains($enabledData, '|IMMEDIATERESTARTFAILED|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_INITDATAHASHCODE                                                                      STD_OFF
#define CANNM_MODULEINITIALIZED                                                                    [!IF "contains($enabledData, '|MODULEINITIALIZED|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGCONFIRMATIONFLAG                                                                  [!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGINDICATIONFLAG                                                                    [!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGREQUEST                                                                           [!IF "contains($enabledData, '|MSGREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGTIMEOUTTIMER                                                                      [!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGTIMER                                                                             [!IF "contains($enabledData, '|MSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_NETWORKRESTARTFLAG                                                                   [!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_NMSTATE                                                                              [!IF "contains($enabledData, '|NMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PBCHANNELCONFIG                                                                      [!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ALLOWTRIGGEREDMSGTRANSMISSIONOFPBCHANNELCONFIG                                       [!IF "contains($enabledData, '|ALLOWTRIGGEREDMSGTRANSMISSIONOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGCYCLEOFFSETOFPBCHANNELCONFIG                                                      [!IF "contains($enabledData, '|MSGCYCLEOFFSETOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGREDUCEDTIMEOFPBCHANNELCONFIG                                                      [!IF "contains($enabledData, '|MSGREDUCEDTIMEOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_NODEIDOFPBCHANNELCONFIG                                                              [!IF "contains($enabledData, '|NODEIDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PNENABLEDOFPBCHANNELCONFIG                                                            STD_OFF
#define CANNM_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                                 [!IF "contains($enabledData, '|RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATALENGTHOFPBCHANNELCONFIG                                                 [!IF "contains($enabledData, '|RXMESSAGEDATALENGTHOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                               [!IF "contains($enabledData, '|RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATAUSEDOFPBCHANNELCONFIG                                                   [!IF "contains($enabledData, '|RXMESSAGEDATAUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                                [!IF "contains($enabledData, '|RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG                                               [!IF "contains($enabledData, '|RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG                                      [!IF "contains($enabledData, '|RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_CARWAKEUPBYTEUSEDOFPBCHANNELCONFIG                                     [!IF "contains($enabledData, '|RXMESSAGEDATA_CARWAKEUPBYTEUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                                [!IF "contains($enabledData, '|RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG                                               [!IF "contains($enabledData, '|RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                        [!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG                                        [!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                      [!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG                                          [!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                                 [!IF "contains($enabledData, '|TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATALENGTHOFPBCHANNELCONFIG                                                 [!IF "contains($enabledData, '|TXMESSAGEDATALENGTHOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                               [!IF "contains($enabledData, '|TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATAUSEDOFPBCHANNELCONFIG                                                   [!IF "contains($enabledData, '|TXMESSAGEDATAUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                                [!IF "contains($enabledData, '|TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG                                               [!IF "contains($enabledData, '|TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                                [!IF "contains($enabledData, '|TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG                                               [!IF "contains($enabledData, '|TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA_PNFILTERMASKENDIDXOFPBCHANNELCONFIG                                     STD_OFF
#define CANNM_TXMESSAGEDATA_PNFILTERMASKSTARTIDXOFPBCHANNELCONFIG                                   STD_OFF
#define CANNM_TXMESSAGEDATA_PNFILTERMASKUSEDOFPBCHANNELCONFIG                                       STD_OFF
#define CANNM_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                        [!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG                                        [!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                      [!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG                                          [!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXPDUIDOFPBCHANNELCONFIG                                                             [!IF "contains($enabledData, '|TXPDUIDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXUSERDATAPDUIDOFPBCHANNELCONFIG                                                     [!IF "contains($enabledData, '|TXUSERDATAPDUIDOFPBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PBPNCCLUSTERCONFIGEXT                                                                 STD_OFF
#define CANNM_PDUIDTOCHINDEX                                                                        STD_OFF
#define CANNM_PNCLUSTERREQ                                                                          STD_OFF
#define CANNM_PNCLUSTERREQEXT                                                                       STD_OFF
#define CANNM_PNCLUSTERREQEXTNEW                                                                    STD_OFF
#define CANNM_PNCLUSTERREQNEW                                                                       STD_OFF
#define CANNM_PNCLUSTERRESETTIMER                                                                   STD_OFF
#define CANNM_PNCLUSTERRESETTIMEREXT                                                                STD_OFF
#define CANNM_PNEIRACALCENABLED                                                                     STD_OFF
#define CANNM_PNEIRARXPDUID                                                                         STD_OFF
#define CANNM_PNINFOBYTECONFIG                                                                      STD_OFF
#define CANNM_PNCLUSTERRESETTIMERENDIDXOFPNINFOBYTECONFIG                                           STD_OFF
#define CANNM_PNCLUSTERRESETTIMERSTARTIDXOFPNINFOBYTECONFIG                                         STD_OFF
#define CANNM_PNCLUSTERRESETTIMERUSEDOFPNINFOBYTECONFIG                                             STD_OFF
#define CANNM_PNFILTERMASKOFPNINFOBYTECONFIG                                                        STD_OFF
#define CANNM_PNINFOLENGTH                                                                          STD_OFF
#define CANNM_PNINFOOFFSET                                                                          STD_OFF
#define CANNM_PNMESSAGEFILTERDEACTIVATIONINDICATED                                                  STD_OFF
#define CANNM_PNMESSAGEFILTERENABLED                                                                STD_OFF
#define CANNM_PNRESETTIME                                                                           STD_OFF
#define CANNM_PNSYNCSHUTDOWNERRORREACTIONENABLED                                                    STD_OFF
#define CANNM_PNSYNCSHUTDOWNMESSAGETIMEOUTTIME                                                      STD_OFF
#define CANNM_PNSYNCSHUTDOWNRETRANSMISSIONDURATION                                                  STD_OFF
#define CANNM_PNSRMESSAGETRANSMISSIONONGOING                                                        STD_OFF
#define CANNM_REMOTESLEEPINDSTATE                                                                  [!IF "contains($enabledData, '|REMOTESLEEPINDSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_REMOTESLEEPTIMER                                                                     [!IF "contains($enabledData, '|REMOTESLEEPTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_REPEATMSGBITINDFLAG                                                                  [!IF "contains($enabledData, '|REPEATMSGBITINDFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_REPEATMSGREQFLAG                                                                     [!IF "contains($enabledData, '|REPEATMSGREQFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_REPEATMSGTIMER                                                                       [!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RETRYFIRSTMESSAGEREQUESTFLAG                                                         [!IF "contains($enabledData, '|RETRYFIRSTMESSAGEREQUESTFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATA                                                                        [!IF "contains($enabledData, '|RXMESSAGEDATA|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFCHANNELCONFIG                                                                  [!IF "contains($enabledData, '|CHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFCOMMSTATE                                                                      [!IF "contains($enabledData, '|COMMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFCOORDREADYTOSLEEPSTATE                                                         [!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFIMMEDIATENMMSGCOUNT                                                            [!IF "contains($enabledData, '|IMMEDIATENMMSGCOUNT|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFIMMEDIATERESTARTFAILED                                                         [!IF "contains($enabledData, '|IMMEDIATERESTARTFAILED|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGCONFIRMATIONFLAG                                                            [!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGINDICATIONFLAG                                                              [!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGREQUEST                                                                     [!IF "contains($enabledData, '|MSGREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGTIMEOUTTIMER                                                                [!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGTIMER                                                                       [!IF "contains($enabledData, '|MSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFNETWORKRESTARTFLAG                                                             [!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFNMSTATE                                                                        [!IF "contains($enabledData, '|NMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFPBCHANNELCONFIG                                                                [!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFPBPNCCLUSTERCONFIGEXT                                                           STD_OFF
#define CANNM_SIZEOFPDUIDTOCHINDEX                                                                  STD_OFF
#define CANNM_SIZEOFPNCLUSTERREQ                                                                    STD_OFF
#define CANNM_SIZEOFPNCLUSTERREQEXT                                                                 STD_OFF
#define CANNM_SIZEOFPNCLUSTERREQEXTNEW                                                              STD_OFF
#define CANNM_SIZEOFPNCLUSTERREQNEW                                                                 STD_OFF
#define CANNM_SIZEOFPNINFOBYTECONFIG                                                                STD_OFF
#define CANNM_SIZEOFPNMESSAGEFILTERDEACTIVATIONINDICATED                                            STD_OFF
#define CANNM_SIZEOFPNMESSAGEFILTERENABLED                                                          STD_OFF
#define CANNM_SIZEOFPNSRMESSAGETRANSMISSIONONGOING                                                  STD_OFF
#define CANNM_SIZEOFREMOTESLEEPINDSTATE                                                            [!IF "contains($enabledData, '|REMOTESLEEPINDSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFREMOTESLEEPTIMER                                                               [!IF "contains($enabledData, '|REMOTESLEEPTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFREPEATMSGBITINDFLAG                                                            [!IF "contains($enabledData, '|REPEATMSGBITINDFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFREPEATMSGREQFLAG                                                               [!IF "contains($enabledData, '|REPEATMSGREQFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFREPEATMSGTIMER                                                                 [!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFRETRYFIRSTMESSAGEREQUESTFLAG                                                   [!IF "contains($enabledData, '|RETRYFIRSTMESSAGEREQUESTFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFSYNCPNCSHUTDOWNREQ                                                              STD_OFF
#define CANNM_SIZEOFSYNCPNCSHUTDOWNREQEXT                                                           STD_OFF
#define CANNM_SIZEOFSYNCPNCSHUTDOWNREQNEW                                                           STD_OFF
#define CANNM_SIZEOFSYSTONMCHIND                                                                   [!IF "contains($enabledData, '|SYSTONMCHIND|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFTIMEOUTTIMER                                                                   [!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFTXCONTROLSTATE                                                                 [!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFTXCONTROLSTATEREQUEST                                                          [!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFTXMESSAGEDATA                                                                  [!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFWAITBUSSLEEPTIMER                                                              [!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SYNCPNCSHUTDOWNREQ                                                                    STD_OFF
#define CANNM_SYNCPNCSHUTDOWNREQEXT                                                                 STD_OFF
#define CANNM_SYNCPNCSHUTDOWNREQNEW                                                                 STD_OFF
#define CANNM_SYSTONMCHIND                                                                         [!IF "contains($enabledData, '|SYSTONMCHIND|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TIMEOUTTIMER                                                                         [!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXCONTROLSTATE                                                                       [!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXCONTROLSTATEREQUEST                                                                [!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATA                                                                        [!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_WAITBUSSLEEPTIMER                                                                    [!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PCCONFIG                                                                              STD_ON
#define CANNM_CHANNELCONFIGOFPCCONFIG                                                              [!IF "contains($enabledData, '|CHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_COMMSTATEOFPCCONFIG                                                                  [!IF "contains($enabledData, '|COMMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_COORDREADYTOSLEEPSTATEOFPCCONFIG                                                     [!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_FINALMAGICNUMBEROFPCCONFIG                                                            STD_OFF
#define CANNM_GENERATORCOMPATIBILITYVERSIONOFPCCONFIG                                               STD_OFF
#define CANNM_INITDATAHASHCODEOFPCCONFIG                                                            STD_OFF
#define CANNM_MODULEINITIALIZEDOFPCCONFIG                                                          [!IF "contains($enabledData, '|MODULEINITIALIZED|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGCONFIRMATIONFLAGOFPCCONFIG                                                        [!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGINDICATIONFLAGOFPCCONFIG                                                          [!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGREQUESTOFPCCONFIG                                                                 [!IF "contains($enabledData, '|MSGREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGTIMEOUTTIMEROFPCCONFIG                                                            [!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_MSGTIMEROFPCCONFIG                                                                   [!IF "contains($enabledData, '|MSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_NETWORKRESTARTFLAGOFPCCONFIG                                                         [!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_NMSTATEOFPCCONFIG                                                                    [!IF "contains($enabledData, '|NMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PBCHANNELCONFIGOFPCCONFIG                                                            [!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_PNEIRACALCENABLEDOFPCCONFIG                                                           STD_OFF
#define CANNM_PNEIRARXPDUIDOFPCCONFIG                                                               STD_OFF
#define CANNM_PNINFOLENGTHOFPCCONFIG                                                                STD_OFF
#define CANNM_PNINFOOFFSETOFPCCONFIG                                                                STD_OFF
#define CANNM_PNRESETTIMEOFPCCONFIG                                                                 STD_OFF
#define CANNM_PNSYNCSHUTDOWNERRORREACTIONENABLEDOFPCCONFIG                                          STD_OFF
#define CANNM_PNSYNCSHUTDOWNMESSAGETIMEOUTTIMEOFPCCONFIG                                            STD_OFF
#define CANNM_PNSYNCSHUTDOWNRETRANSMISSIONDURATIONOFPCCONFIG                                        STD_OFF
#define CANNM_REPEATMSGTIMEROFPCCONFIG                                                             [!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_RXMESSAGEDATAOFPCCONFIG                                                              [!IF "contains($enabledData, '|RXMESSAGEDATA|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFCHANNELCONFIGOFPCCONFIG                                                        [!IF "contains($enabledData, '|CHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFCOMMSTATEOFPCCONFIG                                                            [!IF "contains($enabledData, '|COMMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFCOORDREADYTOSLEEPSTATEOFPCCONFIG                                               [!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFIMMEDIATENMMSGCOUNTOFPCCONFIG                                                  [!IF "contains($enabledData, '|IMMEDIATENMMSGCOUNT|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFIMMEDIATERESTARTFAILEDOFPCCONFIG                                               [!IF "contains($enabledData, '|IMMEDIATERESTARTFAILED|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGCONFIRMATIONFLAGOFPCCONFIG                                                  [!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGINDICATIONFLAGOFPCCONFIG                                                    [!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGREQUESTOFPCCONFIG                                                           [!IF "contains($enabledData, '|MSGREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGTIMEOUTTIMEROFPCCONFIG                                                      [!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFMSGTIMEROFPCCONFIG                                                             [!IF "contains($enabledData, '|MSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFNETWORKRESTARTFLAGOFPCCONFIG                                                   [!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFNMSTATEOFPCCONFIG                                                              [!IF "contains($enabledData, '|NMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFPBCHANNELCONFIGOFPCCONFIG                                                      [!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFPBPNCCLUSTERCONFIGEXTOFPCCONFIG                                                 STD_OFF
#define CANNM_SIZEOFPDUIDTOCHINDEXOFPCCONFIG                                                        STD_OFF
#define CANNM_SIZEOFPNCLUSTERREQEXTNEWOFPCCONFIG                                                    STD_OFF
#define CANNM_SIZEOFPNCLUSTERREQEXTOFPCCONFIG                                                       STD_OFF
#define CANNM_SIZEOFPNCLUSTERREQNEWOFPCCONFIG                                                       STD_OFF
#define CANNM_SIZEOFPNCLUSTERREQOFPCCONFIG                                                          STD_OFF
#define CANNM_SIZEOFPNINFOBYTECONFIGOFPCCONFIG                                                      STD_OFF
#define CANNM_SIZEOFPNMESSAGEFILTERDEACTIVATIONINDICATEDOFPCCONFIG                                  STD_OFF
#define CANNM_SIZEOFPNMESSAGEFILTERENABLEDOFPCCONFIG                                                STD_OFF
#define CANNM_SIZEOFPNSRMESSAGETRANSMISSIONONGOINGOFPCCONFIG                                        STD_OFF
#define CANNM_SIZEOFREMOTESLEEPINDSTATEOFPCCONFIG                                                  [!IF "contains($enabledData, '|REMOTESLEEPINDSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFREMOTESLEEPTIMEROFPCCONFIG                                                     [!IF "contains($enabledData, '|REMOTESLEEPTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFREPEATMSGBITINDFLAGOFPCCONFIG                                                  [!IF "contains($enabledData, '|REPEATMSGBITINDFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFREPEATMSGREQFLAGOFPCCONFIG                                                     [!IF "contains($enabledData, '|REPEATMSGREQFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFREPEATMSGTIMEROFPCCONFIG                                                       [!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFRETRYFIRSTMESSAGEREQUESTFLAGOFPCCONFIG                                         [!IF "contains($enabledData, '|RETRYFIRSTMESSAGEREQUESTFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFSYNCPNCSHUTDOWNREQEXTOFPCCONFIG                                                 STD_OFF
#define CANNM_SIZEOFSYNCPNCSHUTDOWNREQNEWOFPCCONFIG                                                 STD_OFF
#define CANNM_SIZEOFSYNCPNCSHUTDOWNREQOFPCCONFIG                                                    STD_OFF
#define CANNM_SIZEOFSYSTONMCHINDOFPCCONFIG                                                         [!IF "contains($enabledData, '|SYSTONMCHIND|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFTIMEOUTTIMEROFPCCONFIG                                                         [!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFTXCONTROLSTATEOFPCCONFIG                                                       [!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFTXCONTROLSTATEREQUESTOFPCCONFIG                                                [!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFTXMESSAGEDATAOFPCCONFIG                                                        [!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SIZEOFWAITBUSSLEEPTIMEROFPCCONFIG                                                    [!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_SYSTONMCHINDOFPCCONFIG                                                               [!IF "contains($enabledData, '|SYSTONMCHIND|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TIMEOUTTIMEROFPCCONFIG                                                               [!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXCONTROLSTATEOFPCCONFIG                                                             [!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXCONTROLSTATEREQUESTOFPCCONFIG                                                      [!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_TXMESSAGEDATAOFPCCONFIG                                                              [!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_WAITBUSSLEEPTIMEROFPCCONFIG                                                          [!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define CANNM_MIN_COMMSTATE                                                                         0u
#define CANNM_MIN_COORDREADYTOSLEEPSTATE                                                            0u
#define CANNM_MIN_MSGREQUEST                                                                        0u
#define CANNM_MIN_MSGTIMEOUTTIMER                                                                   0u
#define CANNM_MIN_MSGTIMER                                                                          0u
#define CANNM_MIN_NETWORKRESTARTFLAG                                                                0u
#define CANNM_MIN_NMSTATE                                                                           0u
#define CANNM_MIN_REPEATMSGTIMER                                                                    0u
#define CANNM_MIN_RXMESSAGEDATA                                                                     0u
#define CANNM_MIN_TIMEOUTTIMER                                                                      0u
#define CANNM_MIN_TXCONTROLSTATE                                                                    0u
#define CANNM_MIN_TXCONTROLSTATEREQUEST                                                             0u
#define CANNM_MIN_TXMESSAGEDATA                                                                     0u
#define CANNM_MIN_WAITBUSSLEEPTIMER                                                                 0u

#define CANNM_MAX_COMMSTATE                                                                         255u
#define CANNM_MAX_COORDREADYTOSLEEPSTATE                                                            255u
#define CANNM_MAX_MSGREQUEST                                                                        255u
#define CANNM_MAX_MSGTIMEOUTTIMER                                                                   65535u
#define CANNM_MAX_MSGTIMER                                                                          65535u
#define CANNM_MAX_NETWORKRESTARTFLAG                                                                255u
#define CANNM_MAX_NMSTATE                                                                           255u
#define CANNM_MAX_REPEATMSGTIMER                                                                    65535u
#define CANNM_MAX_RXMESSAGEDATA                                                                     255u
#define CANNM_MAX_TIMEOUTTIMER                                                                      65535u
#define CANNM_MAX_TXCONTROLSTATE                                                                    255u
#define CANNM_MAX_TXCONTROLSTATEREQUEST                                                             255u
#define CANNM_MAX_TXMESSAGEDATA                                                                     255u
#define CANNM_MAX_WAITBUSSLEEPTIMER                                                                 65535u

#define CANNM_NO_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                              [!"$rxIdxLimit"!]
#define CANNM_NO_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                            [!"$rxIdxLimit"!]
#define CANNM_NO_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                             [!"$rxIdxLimit"!]
#define CANNM_NO_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                             [!"$rxIdxLimit"!]
#define CANNM_NO_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                     [!"$rxIdxLimit"!]
#define CANNM_NO_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                   [!"$rxIdxLimit"!]
#define CANNM_NO_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                              [!"$txIdxLimit"!]
#define CANNM_NO_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                            [!"$txIdxLimit"!]
#define CANNM_NO_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                             [!"$txIdxLimit"!]
#define CANNM_NO_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                             [!"$txIdxLimit"!]
#define CANNM_NO_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                     [!"$txIdxLimit"!]
#define CANNM_NO_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                   [!"$txIdxLimit"!]
#define CANNM_NO_TXPDUIDOFPBCHANNELCONFIG                                                          [!"$pduIdLimit"!]
#define CANNM_NO_TXUSERDATAPDUIDOFPBCHANNELCONFIG                                                  [!"$pduIdLimit"!]
#define CANNM_NO_SYSTONMCHIND                                                                       255u

#define CANNM_ISDEF_CHANNELIDOFCHANNELCONFIG                                                        STD_OFF
#define CANNM_ISDEF_MSGCYCLETIMEOFCHANNELCONFIG                                                     STD_OFF
#define CANNM_ISDEF_MSGTIMEOUTTIMEOFCHANNELCONFIG                                                   STD_OFF
#define CANNM_ISDEF_NODEIDENABLEDOFCHANNELCONFIG                                                    STD_OFF
#define CANNM_ISDEF_PDUCBVPOSITIONOFCHANNELCONFIG                                                   STD_OFF
#define CANNM_ISDEF_PDUNIDPOSITIONOFCHANNELCONFIG                                                   STD_OFF
#define CANNM_ISDEF_REMOTESLEEPINDTIMEOFCHANNELCONFIG                                               STD_OFF
#define CANNM_ISDEF_REPEATMESSAGETIMEOFCHANNELCONFIG                                                STD_OFF
#define CANNM_ISDEF_TIMEOUTTIMEOFCHANNELCONFIG                                                      STD_OFF
#define CANNM_ISDEF_WAITBUSSLEEPTIMEOFCHANNELCONFIG                                                 STD_OFF
#define CANNM_ISDEF_MSGCYCLEOFFSETOFPBCHANNELCONFIG                                                 STD_OFF
#define CANNM_ISDEF_NODEIDOFPBCHANNELCONFIG                                                         STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                            STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATALENGTHOFPBCHANNELCONFIG                                            STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                          STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATAUSEDOFPBCHANNELCONFIG                                              STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                           STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG                                          STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                           STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG                                          STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                   STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG                                   STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                 STD_OFF
#define CANNM_ISDEF_RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG                                     STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG                                            STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATALENGTHOFPBCHANNELCONFIG                                            STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG                                          STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATAUSEDOFPBCHANNELCONFIG                                              STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG                                           STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG                                          STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG                                           STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG                                          STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG                                   STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG                                   STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG                                 STD_OFF
#define CANNM_ISDEF_TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG                                     STD_OFF
#define CANNM_ISDEF_TXPDUIDOFPBCHANNELCONFIG                                                        STD_OFF
#define CANNM_ISDEF_TXUSERDATAPDUIDOFPBCHANNELCONFIG                                                STD_OFF
#define CANNM_ISDEF_SYSTONMCHIND                                                                    STD_OFF
/* Pre-compile config pointers */
#define CANNM_ISDEF_CHANNELCONFIGOFPCCONFIG                                                        [!IF "contains($enabledData, '|CHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_COMMSTATEOFPCCONFIG                                                            [!IF "contains($enabledData, '|COMMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_COORDREADYTOSLEEPSTATEOFPCCONFIG                                               [!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_MODULEINITIALIZEDOFPCCONFIG                                                    [!IF "contains($enabledData, '|MODULEINITIALIZED|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_MSGCONFIRMATIONFLAGOFPCCONFIG                                                  [!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_MSGINDICATIONFLAGOFPCCONFIG                                                    [!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_MSGREQUESTOFPCCONFIG                                                           [!IF "contains($enabledData, '|MSGREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_MSGTIMEOUTTIMEROFPCCONFIG                                                      [!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_MSGTIMEROFPCCONFIG                                                             [!IF "contains($enabledData, '|MSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_NETWORKRESTARTFLAGOFPCCONFIG                                                   [!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_NMSTATEOFPCCONFIG                                                              [!IF "contains($enabledData, '|NMSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_PBCHANNELCONFIGOFPCCONFIG                                                      [!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_REPEATMSGTIMEROFPCCONFIG                                                       [!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_RXMESSAGEDATAOFPCCONFIG                                                        [!IF "contains($enabledData, '|RXMESSAGEDATA|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_SYSTONMCHINDOFPCCONFIG                                                         [!IF "contains($enabledData, '|SYSTONMCHIND|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_TIMEOUTTIMEROFPCCONFIG                                                         [!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_TXCONTROLSTATEOFPCCONFIG                                                       [!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_TXCONTROLSTATEREQUESTOFPCCONFIG                                                [!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_TXMESSAGEDATAOFPCCONFIG                                                        [!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define CANNM_ISDEF_WAITBUSSLEEPTIMEROFPCCONFIG                                                    [!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define CANNM_EQ2_CHANNELIDOFCHANNELCONFIG
#define CANNM_EQ2_MSGCYCLETIMEOFCHANNELCONFIG
#define CANNM_EQ2_MSGTIMEOUTTIMEOFCHANNELCONFIG
#define CANNM_EQ2_NODEIDENABLEDOFCHANNELCONFIG
#define CANNM_EQ2_PDUCBVPOSITIONOFCHANNELCONFIG
#define CANNM_EQ2_PDUNIDPOSITIONOFCHANNELCONFIG
#define CANNM_EQ2_REMOTESLEEPINDTIMEOFCHANNELCONFIG
#define CANNM_EQ2_REPEATMESSAGETIMEOFCHANNELCONFIG
#define CANNM_EQ2_TIMEOUTTIMEOFCHANNELCONFIG
#define CANNM_EQ2_WAITBUSSLEEPTIMEOFCHANNELCONFIG
#define CANNM_EQ2_MSGCYCLEOFFSETOFPBCHANNELCONFIG
#define CANNM_EQ2_NODEIDOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATALENGTHOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATAUSEDOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATALENGTHOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATAUSEDOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG
#define CANNM_EQ2_TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG
#define CANNM_EQ2_TXPDUIDOFPBCHANNELCONFIG
#define CANNM_EQ2_TXUSERDATAPDUIDOFPBCHANNELCONFIG
#define CANNM_EQ2_SYSTONMCHIND
/* Constant accessors */
#define CANNM_EQ2_CHANNELCONFIGOFPCCONFIG                                                           CanNm_ChannelConfig
#define CANNM_EQ2_COMMSTATEOFPCCONFIG                                                               CanNm_CommState.raw
#define CANNM_EQ2_COORDREADYTOSLEEPSTATEOFPCCONFIG                                                  CanNm_CoordReadyToSleepState.raw
#define CANNM_EQ2_MODULEINITIALIZEDOFPCCONFIG                                                       (&(CanNm_ModuleInitialized))
#define CANNM_EQ2_MSGCONFIRMATIONFLAGOFPCCONFIG                                                     CanNm_MsgConfirmationFlag.raw
#define CANNM_EQ2_MSGINDICATIONFLAGOFPCCONFIG                                                       CanNm_MsgIndicationFlag.raw
#define CANNM_EQ2_MSGREQUESTOFPCCONFIG                                                              CanNm_MsgRequest.raw
#define CANNM_EQ2_MSGTIMEOUTTIMEROFPCCONFIG                                                         CanNm_MsgTimeoutTimer.raw
#define CANNM_EQ2_MSGTIMEROFPCCONFIG                                                                CanNm_MsgTimer.raw
#define CANNM_EQ2_NETWORKRESTARTFLAGOFPCCONFIG                                                      CanNm_NetworkRestartFlag.raw
#define CANNM_EQ2_NMSTATEOFPCCONFIG                                                                 CanNm_NmState.raw
#define CANNM_EQ2_PBCHANNELCONFIGOFPCCONFIG                                                         CanNm_PbChannelConfig
#define CANNM_EQ2_REPEATMSGTIMEROFPCCONFIG                                                          CanNm_RepeatMsgTimer.raw
#define CANNM_EQ2_RXMESSAGEDATAOFPCCONFIG                                                           CanNm_RxMessageData
#define CANNM_EQ2_SYSTONMCHINDOFPCCONFIG                                                            CanNm_SysToNmChInd
#define CANNM_EQ2_TIMEOUTTIMEROFPCCONFIG                                                            CanNm_TimeoutTimer.raw
#define CANNM_EQ2_TXCONTROLSTATEOFPCCONFIG                                                          CanNm_TxControlState.raw
#define CANNM_EQ2_TXCONTROLSTATEREQUESTOFPCCONFIG                                                   CanNm_TxControlStateRequest.raw
#define CANNM_EQ2_TXMESSAGEDATAOFPCCONFIG                                                           CanNm_TxMessageData
#define CANNM_EQ2_WAITBUSSLEEPTIMEROFPCCONFIG                                                       CanNm_WaitBusSleepTimer.raw

#define CanNm_Config_Ptr                                                                            NULL_PTR

#define CanNm_Config                                                                                NULL_PTR

#define CANNM_CHECK_INIT_POINTER                                                                    STD_OFF
#define CANNM_FINAL_MAGIC_NUMBER                                                                    0x1F1Eu
#define CANNM_INDIVIDUAL_POSTBUILD                                                                  STD_OFF
#define CANNM_INIT_DATA                                                                             CANNM_CONST
#define CANNM_INIT_DATA_HASH_CODE                                                                   305197115
#define CANNM_USE_ECUM_BSW_ERROR_HOOK                                                               STD_OFF
#define CANNM_USE_INIT_POINTER                                                                      STD_OFF

#define CANNM_PBCONFIG                                                                              STD_OFF
#define CANNM_LTCONFIGIDXOFPBCONFIG                                                                 STD_OFF
#define CANNM_PCCONFIGIDXOFPBCONFIG                                                                 STD_OFF

#define CanNm_GetChannelConfigOfPCConfig()                                                          [!IF "contains($enabledData, '|CHANNELCONFIG|')"!]CanNm_ChannelConfig[!ELSE!]((CanNm_ChannelConfigType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetCommStateOfPCConfig()                                                              [!IF "contains($enabledData, '|COMMSTATE|')"!]CanNm_CommState.raw[!ELSE!]((CanNm_CommStateType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetCoordReadyToSleepStateOfPCConfig()                                                 [!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]CanNm_CoordReadyToSleepState.raw[!ELSE!]((CanNm_CoordReadyToSleepStateType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetModuleInitializedOfPCConfig()                                                      [!IF "contains($enabledData, '|MODULEINITIALIZED|')"!](&(CanNm_ModuleInitialized))[!ELSE!]((CanNm_ModuleInitializedType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetMsgConfirmationFlagOfPCConfig()                                                    [!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]CanNm_MsgConfirmationFlag.raw[!ELSE!]((CanNm_MsgConfirmationFlagType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetMsgIndicationFlagOfPCConfig()                                                      [!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]CanNm_MsgIndicationFlag.raw[!ELSE!]((CanNm_MsgIndicationFlagType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetMsgRequestOfPCConfig()                                                             [!IF "contains($enabledData, '|MSGREQUEST|')"!]CanNm_MsgRequest.raw[!ELSE!]((CanNm_MsgRequestType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetMsgTimeoutTimerOfPCConfig()                                                        [!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]CanNm_MsgTimeoutTimer.raw[!ELSE!]((CanNm_MsgTimeoutTimerType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetMsgTimerOfPCConfig()                                                               [!IF "contains($enabledData, '|MSGTIMER|')"!]CanNm_MsgTimer.raw[!ELSE!]((CanNm_MsgTimerType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetNetworkRestartFlagOfPCConfig()                                                     [!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]CanNm_NetworkRestartFlag.raw[!ELSE!]((CanNm_NetworkRestartFlagType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetNmStateOfPCConfig()                                                                [!IF "contains($enabledData, '|NMSTATE|')"!]CanNm_NmState.raw[!ELSE!]((CanNm_NmStateType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetPbChannelConfigOfPCConfig()                                                        [!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]CanNm_PbChannelConfig[!ELSE!]((CanNm_PbChannelConfigType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetRepeatMsgTimerOfPCConfig()                                                         [!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]CanNm_RepeatMsgTimer.raw[!ELSE!]((CanNm_RepeatMsgTimerType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetRxMessageDataOfPCConfig()                                                          [!IF "contains($enabledData, '|RXMESSAGEDATA|')"!]CanNm_RxMessageData[!ELSE!]((CanNm_RxMessageDataType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetSizeOfChannelConfigOfPCConfig()                                                   [!"num:i($channelCount)"!]u
#define CanNm_GetSizeOfPbChannelConfigOfPCConfig()                                                 [!"num:i($channelCount)"!]u
#define CanNm_GetSizeOfSysToNmChIndOfPCConfig()                                                    [!"num:i($systemCount)"!]u
#define CanNm_GetSizeOfTxMessageDataOfPCConfig()                                                   [!"num:i($txOffset)"!]u
#define CanNm_GetSysToNmChIndOfPCConfig()                                                           [!IF "contains($enabledData, '|SYSTONMCHIND|')"!]CanNm_SysToNmChInd[!ELSE!]((CanNm_SysToNmChIndType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetTimeoutTimerOfPCConfig()                                                           [!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]CanNm_TimeoutTimer.raw[!ELSE!]((CanNm_TimeoutTimerType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetTxControlStateOfPCConfig()                                                         [!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]CanNm_TxControlState.raw[!ELSE!]((CanNm_TxControlStateType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetTxControlStateRequestOfPCConfig()                                                  [!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]CanNm_TxControlStateRequest.raw[!ELSE!]((CanNm_TxControlStateRequestType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetTxMessageDataOfPCConfig()                                                          [!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]CanNm_TxMessageData[!ELSE!]((CanNm_TxMessageDataType *)NULL_PTR)[!ENDIF!]
#define CanNm_GetWaitBusSleepTimerOfPCConfig()                                                      [!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]CanNm_WaitBusSleepTimer.raw[!ELSE!]((CanNm_WaitBusSleepTimerType *)NULL_PTR)[!ENDIF!]

#define CanNm_GetSizeOfCommStateOfPCConfig()                                                        CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfCoordReadyToSleepStateOfPCConfig()                                           CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfMsgConfirmationFlagOfPCConfig()                                              CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfMsgIndicationFlagOfPCConfig()                                                CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfMsgRequestOfPCConfig()                                                       CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfMsgTimeoutTimerOfPCConfig()                                                  CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfMsgTimerOfPCConfig()                                                         CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfNetworkRestartFlagOfPCConfig()                                               CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfNmStateOfPCConfig()                                                          CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfRepeatMsgTimerOfPCConfig()                                                   CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfTimeoutTimerOfPCConfig()                                                     CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfTxControlStateOfPCConfig()                                                   CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfTxControlStateRequestOfPCConfig()                                            CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfWaitBusSleepTimerOfPCConfig()                                                CanNm_GetSizeOfChannelConfigOfPCConfig()

#define CanNm_GetChannelIdOfChannelConfig(Index)                                                    [!IF "contains($enabledData, '|CHANNELIDOFCHANNELCONFIG|')"!]((NetworkHandleType)CanNm_GetChannelConfigOfPCConfig()[(Index)].ChannelIdOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetMsgCycleTimeOfChannelConfig(Index)                                                 [!IF "contains($enabledData, '|MSGCYCLETIMEOFCHANNELCONFIG|')"!](CanNm_GetChannelConfigOfPCConfig()[(Index)].MsgCycleTimeOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetMsgTimeoutTimeOfChannelConfig(Index)                                               [!IF "contains($enabledData, '|MSGTIMEOUTTIMEOFCHANNELCONFIG|')"!](CanNm_GetChannelConfigOfPCConfig()[(Index)].MsgTimeoutTimeOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_IsNodeIdEnabledOfChannelConfig(Index)                                                 [!IF "contains($enabledData, '|NODEIDENABLEDOFCHANNELCONFIG|')"!]((CanNm_GetChannelConfigOfPCConfig()[(Index)].NodeIdEnabledOfChannelConfig) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_GetPduCbvPositionOfChannelConfig(Index)                                               [!IF "contains($enabledData, '|PDUCBVPOSITIONOFCHANNELCONFIG|')"!](CanNm_GetChannelConfigOfPCConfig()[(Index)].PduCbvPositionOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetPduNidPositionOfChannelConfig(Index)                                               [!IF "contains($enabledData, '|PDUNIDPOSITIONOFCHANNELCONFIG|')"!](CanNm_GetChannelConfigOfPCConfig()[(Index)].PduNidPositionOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetRemoteSleepIndTimeOfChannelConfig(Index)                                           [!IF "contains($enabledData, '|REMOTESLEEPINDTIMEOFCHANNELCONFIG|')"!](CanNm_GetChannelConfigOfPCConfig()[(Index)].RemoteSleepIndTimeOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetRepeatMessageTimeOfChannelConfig(Index)                                            [!IF "contains($enabledData, '|REPEATMESSAGETIMEOFCHANNELCONFIG|')"!](CanNm_GetChannelConfigOfPCConfig()[(Index)].RepeatMessageTimeOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetTimeoutTimeOfChannelConfig(Index)                                                  [!IF "contains($enabledData, '|TIMEOUTTIMEOFCHANNELCONFIG|')"!](CanNm_GetChannelConfigOfPCConfig()[(Index)].TimeoutTimeOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetWaitBusSleepTimeOfChannelConfig(Index)                                             [!IF "contains($enabledData, '|WAITBUSSLEEPTIMEOFCHANNELCONFIG|')"!](CanNm_GetChannelConfigOfPCConfig()[(Index)].WaitBusSleepTimeOfChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetCommState(Index)                                                                   (CanNm_GetCommStateOfPCConfig()[(Index)])
#define CanNm_GetCoordReadyToSleepState(Index)                                                      (CanNm_GetCoordReadyToSleepStateOfPCConfig()[(Index)])
#define CanNm_IsModuleInitialized()                                                                 (((*(CanNm_GetModuleInitializedOfPCConfig()))) != FALSE)
#define CanNm_IsMsgConfirmationFlag(Index)                                                          ((CanNm_GetMsgConfirmationFlagOfPCConfig()[(Index)]) != FALSE)
#define CanNm_IsMsgIndicationFlag(Index)                                                            ((CanNm_GetMsgIndicationFlagOfPCConfig()[(Index)]) != FALSE)
#define CanNm_GetMsgRequest(Index)                                                                  (CanNm_GetMsgRequestOfPCConfig()[(Index)])
#define CanNm_GetMsgTimeoutTimer(Index)                                                             (CanNm_GetMsgTimeoutTimerOfPCConfig()[(Index)])
#define CanNm_GetMsgTimer(Index)                                                                    (CanNm_GetMsgTimerOfPCConfig()[(Index)])
#define CanNm_GetNetworkRestartFlag(Index)                                                          (CanNm_GetNetworkRestartFlagOfPCConfig()[(Index)])
#define CanNm_GetNmState(Index)                                                                     (CanNm_GetNmStateOfPCConfig()[(Index)])
#define CanNm_GetMsgCycleOffsetOfPbChannelConfig(Index)                                             [!IF "contains($enabledData, '|MSGCYCLEOFFSETOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].MsgCycleOffsetOfPbChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetNodeIdOfPbChannelConfig(Index)                                                     [!IF "contains($enabledData, '|NODEIDOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].NodeIdOfPbChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetRxMessageDataEndIdxOfPbChannelConfig(Index)                                        [!IF "contains($enabledData, '|RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageDataEndIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetRxMessageDataLengthOfPbChannelConfig(Index)                                        [!IF "contains($enabledData, '|RXMESSAGEDATALENGTHOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageDataLengthOfPbChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetRxMessageDataStartIdxOfPbChannelConfig(Index)                                      [!IF "contains($enabledData, '|RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageDataStartIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetRxMessageData_CBVIdxOfPbChannelConfig(Index)                                       [!IF "contains($enabledData, '|RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_CBVIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetRxMessageData_NIDIdxOfPbChannelConfig(Index)                                       [!IF "contains($enabledData, '|RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_NIDIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetRxMessageData_UserDataEndIdxOfPbChannelConfig(Index)                               [!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_UserDataEndIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetRxMessageData_UserDataLengthOfPbChannelConfig(Index)                               [!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_UserDataLengthOfPbChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetRxMessageData_UserDataStartIdxOfPbChannelConfig(Index)                             [!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].RxMessageData_UserDataStartIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetTxMessageDataEndIdxOfPbChannelConfig(Index)                                        [!IF "contains($enabledData, '|TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageDataEndIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetTxMessageDataLengthOfPbChannelConfig(Index)                                        [!IF "contains($enabledData, '|TXMESSAGEDATALENGTHOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageDataLengthOfPbChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetTxMessageDataStartIdxOfPbChannelConfig(Index)                                      [!IF "contains($enabledData, '|TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageDataStartIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetTxMessageData_CBVIdxOfPbChannelConfig(Index)                                       [!IF "contains($enabledData, '|TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_CBVIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetTxMessageData_NIDIdxOfPbChannelConfig(Index)                                       [!IF "contains($enabledData, '|TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_NIDIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetTxMessageData_UserDataEndIdxOfPbChannelConfig(Index)                               [!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_UserDataEndIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetTxMessageData_UserDataLengthOfPbChannelConfig(Index)                               [!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_UserDataLengthOfPbChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetTxMessageData_UserDataStartIdxOfPbChannelConfig(Index)                             [!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxMessageData_UserDataStartIdxOfPbChannelConfig)[!ELSE!]CANNM_NO_TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG[!ENDIF!]
#define CanNm_GetTxPduIdOfPbChannelConfig(Index)                                                    [!IF "contains($enabledData, '|TXPDUIDOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxPduIdOfPbChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetTxUserDataPduIdOfPbChannelConfig(Index)                                            [!IF "contains($enabledData, '|TXUSERDATAPDUIDOFPBCHANNELCONFIG|')"!](CanNm_GetPbChannelConfigOfPCConfig()[(Index)].TxUserDataPduIdOfPbChannelConfig)[!ELSE!]0u[!ENDIF!]
#define CanNm_GetRepeatMsgTimer(Index)                                                              (CanNm_GetRepeatMsgTimerOfPCConfig()[(Index)])
#define CanNm_GetRxMessageData(Index)                                                               (CanNm_GetRxMessageDataOfPCConfig()[(Index)])
#define CanNm_GetSysToNmChInd(Index)                                                                (CanNm_GetSysToNmChIndOfPCConfig()[(Index)])
#define CanNm_GetTimeoutTimer(Index)                                                                (CanNm_GetTimeoutTimerOfPCConfig()[(Index)])
#define CanNm_GetTxControlState(Index)                                                              (CanNm_GetTxControlStateOfPCConfig()[(Index)])
#define CanNm_GetTxControlStateRequest(Index)                                                       (CanNm_GetTxControlStateRequestOfPCConfig()[(Index)])
#define CanNm_GetTxMessageData(Index)                                                               (CanNm_GetTxMessageDataOfPCConfig()[(Index)])
#define CanNm_GetWaitBusSleepTimer(Index)                                                           (CanNm_GetWaitBusSleepTimerOfPCConfig()[(Index)])

#define CanNm_IsRxMessageDataUsedOfPbChannelConfig(Index)                                           [!IF "contains($enabledData, '|RXMESSAGEDATAUSEDOFPBCHANNELCONFIG|')"!](((boolean)(CanNm_GetRxMessageDataLengthOfPbChannelConfig(Index) != 0u)) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_IsRxMessageData_CBVUsedOfPbChannelConfig(Index)                                       [!IF "contains($enabledData, '|RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG|')"!](((boolean)(CanNm_GetRxMessageData_CBVIdxOfPbChannelConfig(Index) != CANNM_NO_RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG)) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_IsRxMessageData_NIDUsedOfPbChannelConfig(Index)                                       [!IF "contains($enabledData, '|RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG|')"!](((boolean)(CanNm_GetRxMessageData_NIDIdxOfPbChannelConfig(Index) != CANNM_NO_RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG)) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_IsRxMessageData_UserDataUsedOfPbChannelConfig(Index)                                  [!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG|')"!](((boolean)(CanNm_GetRxMessageData_UserDataLengthOfPbChannelConfig(Index) != 0u)) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_IsTxMessageDataUsedOfPbChannelConfig(Index)                                           [!IF "contains($enabledData, '|TXMESSAGEDATAUSEDOFPBCHANNELCONFIG|')"!](((boolean)(CanNm_GetTxMessageDataLengthOfPbChannelConfig(Index) != 0u)) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_IsTxMessageData_CBVUsedOfPbChannelConfig(Index)                                       [!IF "contains($enabledData, '|TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG|')"!](((boolean)(CanNm_GetTxMessageData_CBVIdxOfPbChannelConfig(Index) != CANNM_NO_TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG)) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_IsTxMessageData_NIDUsedOfPbChannelConfig(Index)                                       [!IF "contains($enabledData, '|TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG|')"!](((boolean)(CanNm_GetTxMessageData_NIDIdxOfPbChannelConfig(Index) != CANNM_NO_TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG)) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_IsTxMessageData_UserDataUsedOfPbChannelConfig(Index)                                  [!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG|')"!](((boolean)(CanNm_GetTxMessageData_UserDataLengthOfPbChannelConfig(Index) != 0u)) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_GetSizeOfChannelConfig()                                                              CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOfCommState()                                                                  CanNm_GetSizeOfCommStateOfPCConfig()
#define CanNm_GetSizeOfCoordReadyToSleepState()                                                     CanNm_GetSizeOfCoordReadyToSleepStateOfPCConfig()
#define CanNm_GetSizeOfMsgConfirmationFlag()                                                        CanNm_GetSizeOfMsgConfirmationFlagOfPCConfig()
#define CanNm_GetSizeOfMsgIndicationFlag()                                                          CanNm_GetSizeOfMsgIndicationFlagOfPCConfig()
#define CanNm_GetSizeOfMsgRequest()                                                                 CanNm_GetSizeOfMsgRequestOfPCConfig()
#define CanNm_GetSizeOfMsgTimeoutTimer()                                                            CanNm_GetSizeOfMsgTimeoutTimerOfPCConfig()
#define CanNm_GetSizeOfMsgTimer()                                                                   CanNm_GetSizeOfMsgTimerOfPCConfig()
#define CanNm_GetSizeOfNetworkRestartFlag()                                                         CanNm_GetSizeOfNetworkRestartFlagOfPCConfig()
#define CanNm_GetSizeOfNmState()                                                                    CanNm_GetSizeOfNmStateOfPCConfig()
#define CanNm_GetSizeOfPbChannelConfig()                                                            CanNm_GetSizeOfPbChannelConfigOfPCConfig()
#define CanNm_GetSizeOfRepeatMsgTimer()                                                             CanNm_GetSizeOfRepeatMsgTimerOfPCConfig()
#define CanNm_GetSizeOfSysToNmChInd()                                                               CanNm_GetSizeOfSysToNmChIndOfPCConfig()
#define CanNm_GetSizeOfTimeoutTimer()                                                               CanNm_GetSizeOfTimeoutTimerOfPCConfig()
#define CanNm_GetSizeOfTxControlState()                                                             CanNm_GetSizeOfTxControlStateOfPCConfig()
#define CanNm_GetSizeOfTxControlStateRequest()                                                      CanNm_GetSizeOfTxControlStateRequestOfPCConfig()
#define CanNm_GetSizeOfTxMessageData()                                                              CanNm_GetSizeOfTxMessageDataOfPCConfig()
#define CanNm_GetSizeOfWaitBusSleepTimer()                                                          CanNm_GetSizeOfWaitBusSleepTimerOfPCConfig()

#define CanNm_SetCommState(Index, Value)                                                            CanNm_GetCommStateOfPCConfig()[(Index)] = (Value)
#define CanNm_SetCoordReadyToSleepState(Index, Value)                                               CanNm_GetCoordReadyToSleepStateOfPCConfig()[(Index)] = (Value)
#define CanNm_SetModuleInitialized(Value)                                                           (*(CanNm_GetModuleInitializedOfPCConfig())) = (Value)
#define CanNm_SetMsgConfirmationFlag(Index, Value)                                                  CanNm_GetMsgConfirmationFlagOfPCConfig()[(Index)] = (Value)
#define CanNm_SetMsgIndicationFlag(Index, Value)                                                    CanNm_GetMsgIndicationFlagOfPCConfig()[(Index)] = (Value)
#define CanNm_SetMsgRequest(Index, Value)                                                           CanNm_GetMsgRequestOfPCConfig()[(Index)] = (Value)
#define CanNm_SetMsgTimeoutTimer(Index, Value)                                                      CanNm_GetMsgTimeoutTimerOfPCConfig()[(Index)] = (Value)
#define CanNm_SetMsgTimer(Index, Value)                                                             CanNm_GetMsgTimerOfPCConfig()[(Index)] = (Value)
#define CanNm_SetNetworkRestartFlag(Index, Value)                                                   CanNm_GetNetworkRestartFlagOfPCConfig()[(Index)] = (Value)
#define CanNm_SetNmState(Index, Value)                                                              CanNm_GetNmStateOfPCConfig()[(Index)] = (Value)
#define CanNm_SetRepeatMsgTimer(Index, Value)                                                       CanNm_GetRepeatMsgTimerOfPCConfig()[(Index)] = (Value)
#define CanNm_SetRxMessageData(Index, Value)                                                        CanNm_GetRxMessageDataOfPCConfig()[(Index)] = (Value)
#define CanNm_SetTimeoutTimer(Index, Value)                                                         CanNm_GetTimeoutTimerOfPCConfig()[(Index)] = (Value)
#define CanNm_SetTxControlState(Index, Value)                                                       CanNm_GetTxControlStateOfPCConfig()[(Index)] = (Value)
#define CanNm_SetTxControlStateRequest(Index, Value)                                                CanNm_GetTxControlStateRequestOfPCConfig()[(Index)] = (Value)
#define CanNm_SetTxMessageData(Index, Value)                                                        CanNm_GetTxMessageDataOfPCConfig()[(Index)] = (Value)
#define CanNm_SetWaitBusSleepTimer(Index, Value)                                                    CanNm_GetWaitBusSleepTimerOfPCConfig()[(Index)] = (Value)

#define CanNm_GetAddrNmState(Index)                                                                 (&CanNm_GetNmState(Index))
#define CanNm_GetAddrRxMessageData(Index)                                                           (&CanNm_GetRxMessageData(Index))
#define CanNm_GetAddrTxMessageData(Index)                                                           (&CanNm_GetTxMessageData(Index))

#define CanNm_HasChannelConfig()                                                                   ([!IF "contains($enabledData, '|CHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasChannelIdOfChannelConfig()                                                        ([!IF "contains($enabledData, '|CHANNELIDOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgCycleTimeOfChannelConfig()                                                     ([!IF "contains($enabledData, '|MSGCYCLETIMEOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgTimeoutTimeOfChannelConfig()                                                   ([!IF "contains($enabledData, '|MSGTIMEOUTTIMEOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasNodeIdEnabledOfChannelConfig()                                                    ([!IF "contains($enabledData, '|NODEIDENABLEDOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasPduCbvPositionOfChannelConfig()                                                   ([!IF "contains($enabledData, '|PDUCBVPOSITIONOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasPduNidPositionOfChannelConfig()                                                   ([!IF "contains($enabledData, '|PDUNIDPOSITIONOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRemoteSleepIndTimeOfChannelConfig()                                               ([!IF "contains($enabledData, '|REMOTESLEEPINDTIMEOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRepeatMessageTimeOfChannelConfig()                                                ([!IF "contains($enabledData, '|REPEATMESSAGETIMEOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTimeoutTimeOfChannelConfig()                                                      ([!IF "contains($enabledData, '|TIMEOUTTIMEOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasWaitBusSleepTimeOfChannelConfig()                                                 ([!IF "contains($enabledData, '|WAITBUSSLEEPTIMEOFCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasCommState()                                                                       ([!IF "contains($enabledData, '|COMMSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasCoordReadyToSleepState()                                                          ([!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasModuleInitialized()                                                               ([!IF "contains($enabledData, '|MODULEINITIALIZED|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgConfirmationFlag()                                                             ([!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgIndicationFlag()                                                               ([!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgRequest()                                                                      ([!IF "contains($enabledData, '|MSGREQUEST|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgTimeoutTimer()                                                                 ([!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgTimer()                                                                        ([!IF "contains($enabledData, '|MSGTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasNetworkRestartFlag()                                                              ([!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasNmState()                                                                         ([!IF "contains($enabledData, '|NMSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasPbChannelConfig()                                                                 ([!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgCycleOffsetOfPbChannelConfig()                                                 ([!IF "contains($enabledData, '|MSGCYCLEOFFSETOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasNodeIdOfPbChannelConfig()                                                         ([!IF "contains($enabledData, '|NODEIDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageDataEndIdxOfPbChannelConfig()                                            ([!IF "contains($enabledData, '|RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageDataLengthOfPbChannelConfig()                                            ([!IF "contains($enabledData, '|RXMESSAGEDATALENGTHOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageDataStartIdxOfPbChannelConfig()                                          ([!IF "contains($enabledData, '|RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageDataUsedOfPbChannelConfig()                                              ([!IF "contains($enabledData, '|RXMESSAGEDATAUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData_CBVIdxOfPbChannelConfig()                                           ([!IF "contains($enabledData, '|RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData_CBVUsedOfPbChannelConfig()                                          ([!IF "contains($enabledData, '|RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData_NIDIdxOfPbChannelConfig()                                           ([!IF "contains($enabledData, '|RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData_NIDUsedOfPbChannelConfig()                                          ([!IF "contains($enabledData, '|RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData_UserDataEndIdxOfPbChannelConfig()                                   ([!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData_UserDataLengthOfPbChannelConfig()                                   ([!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData_UserDataStartIdxOfPbChannelConfig()                                 ([!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData_UserDataUsedOfPbChannelConfig()                                     ([!IF "contains($enabledData, '|RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageDataEndIdxOfPbChannelConfig()                                            ([!IF "contains($enabledData, '|TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageDataLengthOfPbChannelConfig()                                            ([!IF "contains($enabledData, '|TXMESSAGEDATALENGTHOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageDataStartIdxOfPbChannelConfig()                                          ([!IF "contains($enabledData, '|TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageDataUsedOfPbChannelConfig()                                              ([!IF "contains($enabledData, '|TXMESSAGEDATAUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData_CBVIdxOfPbChannelConfig()                                           ([!IF "contains($enabledData, '|TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData_CBVUsedOfPbChannelConfig()                                          ([!IF "contains($enabledData, '|TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData_NIDIdxOfPbChannelConfig()                                           ([!IF "contains($enabledData, '|TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData_NIDUsedOfPbChannelConfig()                                          ([!IF "contains($enabledData, '|TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData_UserDataEndIdxOfPbChannelConfig()                                   ([!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData_UserDataLengthOfPbChannelConfig()                                   ([!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData_UserDataStartIdxOfPbChannelConfig()                                 ([!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData_UserDataUsedOfPbChannelConfig()                                     ([!IF "contains($enabledData, '|TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxPduIdOfPbChannelConfig()                                                        ([!IF "contains($enabledData, '|TXPDUIDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxUserDataPduIdOfPbChannelConfig()                                                ([!IF "contains($enabledData, '|TXUSERDATAPDUIDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRepeatMsgTimer()                                                                  ([!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageData()                                                                   ([!IF "contains($enabledData, '|RXMESSAGEDATA|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfChannelConfig()                                                             ([!IF "contains($enabledData, '|CHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfCommState()                                                                 ([!IF "contains($enabledData, '|COMMSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfCoordReadyToSleepState()                                                    ([!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgConfirmationFlag()                                                       ([!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgIndicationFlag()                                                         ([!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgRequest()                                                                ([!IF "contains($enabledData, '|MSGREQUEST|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgTimeoutTimer()                                                           ([!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgTimer()                                                                  ([!IF "contains($enabledData, '|MSGTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfNetworkRestartFlag()                                                        ([!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfNmState()                                                                   ([!IF "contains($enabledData, '|NMSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfPbChannelConfig()                                                           ([!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfRepeatMsgTimer()                                                            ([!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfSysToNmChInd()                                                              ([!IF "contains($enabledData, '|SYSTONMCHIND|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfTimeoutTimer()                                                              ([!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfTxControlState()                                                            ([!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfTxControlStateRequest()                                                     ([!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfTxMessageData()                                                             ([!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfWaitBusSleepTimer()                                                         ([!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSysToNmChInd()                                                                    ([!IF "contains($enabledData, '|SYSTONMCHIND|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTimeoutTimer()                                                                    ([!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxControlState()                                                                  ([!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxControlStateRequest()                                                           ([!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageData()                                                                   ([!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasWaitBusSleepTimer()                                                               ([!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasPCConfig()                                                                         (TRUE != FALSE)
#define CanNm_HasChannelConfigOfPCConfig()                                                         ([!IF "contains($enabledData, '|CHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasCommStateOfPCConfig()                                                             ([!IF "contains($enabledData, '|COMMSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasCoordReadyToSleepStateOfPCConfig()                                                ([!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasModuleInitializedOfPCConfig()                                                     ([!IF "contains($enabledData, '|MODULEINITIALIZED|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgConfirmationFlagOfPCConfig()                                                   ([!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgIndicationFlagOfPCConfig()                                                     ([!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgRequestOfPCConfig()                                                            ([!IF "contains($enabledData, '|MSGREQUEST|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgTimeoutTimerOfPCConfig()                                                       ([!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasMsgTimerOfPCConfig()                                                              ([!IF "contains($enabledData, '|MSGTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasNetworkRestartFlagOfPCConfig()                                                    ([!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasNmStateOfPCConfig()                                                               ([!IF "contains($enabledData, '|NMSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasPbChannelConfigOfPCConfig()                                                       ([!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRepeatMsgTimerOfPCConfig()                                                        ([!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasRxMessageDataOfPCConfig()                                                         ([!IF "contains($enabledData, '|RXMESSAGEDATA|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfChannelConfigOfPCConfig()                                                   ([!IF "contains($enabledData, '|CHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfCommStateOfPCConfig()                                                       ([!IF "contains($enabledData, '|COMMSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfCoordReadyToSleepStateOfPCConfig()                                          ([!IF "contains($enabledData, '|COORDREADYTOSLEEPSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgConfirmationFlagOfPCConfig()                                             ([!IF "contains($enabledData, '|MSGCONFIRMATIONFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgIndicationFlagOfPCConfig()                                               ([!IF "contains($enabledData, '|MSGINDICATIONFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgRequestOfPCConfig()                                                      ([!IF "contains($enabledData, '|MSGREQUEST|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgTimeoutTimerOfPCConfig()                                                 ([!IF "contains($enabledData, '|MSGTIMEOUTTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfMsgTimerOfPCConfig()                                                        ([!IF "contains($enabledData, '|MSGTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfNetworkRestartFlagOfPCConfig()                                              ([!IF "contains($enabledData, '|NETWORKRESTARTFLAG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfNmStateOfPCConfig()                                                         ([!IF "contains($enabledData, '|NMSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfPbChannelConfigOfPCConfig()                                                 ([!IF "contains($enabledData, '|PBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfRepeatMsgTimerOfPCConfig()                                                  ([!IF "contains($enabledData, '|REPEATMSGTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfSysToNmChIndOfPCConfig()                                                    ([!IF "contains($enabledData, '|SYSTONMCHIND|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfTimeoutTimerOfPCConfig()                                                    ([!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfTxControlStateOfPCConfig()                                                  ([!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfTxControlStateRequestOfPCConfig()                                           ([!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfTxMessageDataOfPCConfig()                                                   ([!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSizeOfWaitBusSleepTimerOfPCConfig()                                               ([!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasSysToNmChIndOfPCConfig()                                                          ([!IF "contains($enabledData, '|SYSTONMCHIND|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTimeoutTimerOfPCConfig()                                                          ([!IF "contains($enabledData, '|TIMEOUTTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxControlStateOfPCConfig()                                                        ([!IF "contains($enabledData, '|TXCONTROLSTATE|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxControlStateRequestOfPCConfig()                                                 ([!IF "contains($enabledData, '|TXCONTROLSTATEREQUEST|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasTxMessageDataOfPCConfig()                                                         ([!IF "contains($enabledData, '|TXMESSAGEDATA|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
#define CanNm_HasWaitBusSleepTimerOfPCConfig()                                                     ([!IF "contains($enabledData, '|WAITBUSSLEEPTIMER|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)

#define CanNm_IncCommState(Index)                                                                   CanNm_GetCommState(Index)++
#define CanNm_IncCoordReadyToSleepState(Index)                                                      CanNm_GetCoordReadyToSleepState(Index)++
#define CanNm_IncMsgRequest(Index)                                                                  CanNm_GetMsgRequest(Index)++
#define CanNm_IncMsgTimeoutTimer(Index)                                                             CanNm_GetMsgTimeoutTimer(Index)++
#define CanNm_IncMsgTimer(Index)                                                                    CanNm_GetMsgTimer(Index)++
#define CanNm_IncNetworkRestartFlag(Index)                                                          CanNm_GetNetworkRestartFlag(Index)++
#define CanNm_IncNmState(Index)                                                                     CanNm_GetNmState(Index)++
#define CanNm_IncRepeatMsgTimer(Index)                                                              CanNm_GetRepeatMsgTimer(Index)++
#define CanNm_IncRxMessageData(Index)                                                               CanNm_GetRxMessageData(Index)++
#define CanNm_IncTimeoutTimer(Index)                                                                CanNm_GetTimeoutTimer(Index)++
#define CanNm_IncTxControlState(Index)                                                              CanNm_GetTxControlState(Index)++
#define CanNm_IncTxControlStateRequest(Index)                                                       CanNm_GetTxControlStateRequest(Index)++
#define CanNm_IncTxMessageData(Index)                                                               CanNm_GetTxMessageData(Index)++
#define CanNm_IncWaitBusSleepTimer(Index)                                                           CanNm_GetWaitBusSleepTimer(Index)++

#define CanNm_DecCommState(Index)                                                                   CanNm_GetCommState(Index)--
#define CanNm_DecCoordReadyToSleepState(Index)                                                      CanNm_GetCoordReadyToSleepState(Index)--
#define CanNm_DecMsgRequest(Index)                                                                  CanNm_GetMsgRequest(Index)--
#define CanNm_DecMsgTimeoutTimer(Index)                                                             CanNm_GetMsgTimeoutTimer(Index)--
#define CanNm_DecMsgTimer(Index)                                                                    CanNm_GetMsgTimer(Index)--
#define CanNm_DecNetworkRestartFlag(Index)                                                          CanNm_GetNetworkRestartFlag(Index)--
#define CanNm_DecNmState(Index)                                                                     CanNm_GetNmState(Index)--
#define CanNm_DecRepeatMsgTimer(Index)                                                              CanNm_GetRepeatMsgTimer(Index)--
#define CanNm_DecRxMessageData(Index)                                                               CanNm_GetRxMessageData(Index)--
#define CanNm_DecTimeoutTimer(Index)                                                                CanNm_GetTimeoutTimer(Index)--
#define CanNm_DecTxControlState(Index)                                                              CanNm_GetTxControlState(Index)--
#define CanNm_DecTxControlStateRequest(Index)                                                       CanNm_GetTxControlStateRequest(Index)--
#define CanNm_DecTxMessageData(Index)                                                               CanNm_GetTxMessageData(Index)--
#define CanNm_DecWaitBusSleepTimer(Index)                                                           CanNm_GetWaitBusSleepTimer(Index)--

#define CanNm_AddCommState(Index, Value)                                                            CanNm_SetCommState(Index, (CanNm_GetCommState(Index) + Value))
#define CanNm_AddCoordReadyToSleepState(Index, Value)                                               CanNm_SetCoordReadyToSleepState(Index, (CanNm_GetCoordReadyToSleepState(Index) + Value))
#define CanNm_AddMsgRequest(Index, Value)                                                           CanNm_SetMsgRequest(Index, (CanNm_GetMsgRequest(Index) + Value))
#define CanNm_AddMsgTimeoutTimer(Index, Value)                                                      CanNm_SetMsgTimeoutTimer(Index, (CanNm_GetMsgTimeoutTimer(Index) + Value))
#define CanNm_AddMsgTimer(Index, Value)                                                             CanNm_SetMsgTimer(Index, (CanNm_GetMsgTimer(Index) + Value))
#define CanNm_AddNetworkRestartFlag(Index, Value)                                                   CanNm_SetNetworkRestartFlag(Index, (CanNm_GetNetworkRestartFlag(Index) + Value))
#define CanNm_AddNmState(Index, Value)                                                              CanNm_SetNmState(Index, (CanNm_GetNmState(Index) + Value))
#define CanNm_AddRepeatMsgTimer(Index, Value)                                                       CanNm_SetRepeatMsgTimer(Index, (CanNm_GetRepeatMsgTimer(Index) + Value))
#define CanNm_AddRxMessageData(Index, Value)                                                        CanNm_SetRxMessageData(Index, (CanNm_GetRxMessageData(Index) + Value))
#define CanNm_AddTimeoutTimer(Index, Value)                                                         CanNm_SetTimeoutTimer(Index, (CanNm_GetTimeoutTimer(Index) + Value))
#define CanNm_AddTxControlState(Index, Value)                                                       CanNm_SetTxControlState(Index, (CanNm_GetTxControlState(Index) + Value))
#define CanNm_AddTxControlStateRequest(Index, Value)                                                CanNm_SetTxControlStateRequest(Index, (CanNm_GetTxControlStateRequest(Index) + Value))
#define CanNm_AddTxMessageData(Index, Value)                                                        CanNm_SetTxMessageData(Index, (CanNm_GetTxMessageData(Index) + Value))
#define CanNm_AddWaitBusSleepTimer(Index, Value)                                                    CanNm_SetWaitBusSleepTimer(Index, (CanNm_GetWaitBusSleepTimer(Index) + Value))

#define CanNm_SubCommState(Index, Value)                                                            CanNm_SetCommState(Index, (CanNm_GetCommState(Index) - Value))
#define CanNm_SubCoordReadyToSleepState(Index, Value)                                               CanNm_SetCoordReadyToSleepState(Index, (CanNm_GetCoordReadyToSleepState(Index) - Value))
#define CanNm_SubMsgRequest(Index, Value)                                                           CanNm_SetMsgRequest(Index, (CanNm_GetMsgRequest(Index) - Value))
#define CanNm_SubMsgTimeoutTimer(Index, Value)                                                      CanNm_SetMsgTimeoutTimer(Index, (CanNm_GetMsgTimeoutTimer(Index) - Value))
#define CanNm_SubMsgTimer(Index, Value)                                                             CanNm_SetMsgTimer(Index, (CanNm_GetMsgTimer(Index) - Value))
#define CanNm_SubNetworkRestartFlag(Index, Value)                                                   CanNm_SetNetworkRestartFlag(Index, (CanNm_GetNetworkRestartFlag(Index) - Value))
#define CanNm_SubNmState(Index, Value)                                                              CanNm_SetNmState(Index, (CanNm_GetNmState(Index) - Value))
#define CanNm_SubRepeatMsgTimer(Index, Value)                                                       CanNm_SetRepeatMsgTimer(Index, (CanNm_GetRepeatMsgTimer(Index) - Value))
#define CanNm_SubRxMessageData(Index, Value)                                                        CanNm_SetRxMessageData(Index, (CanNm_GetRxMessageData(Index) - Value))
#define CanNm_SubTimeoutTimer(Index, Value)                                                         CanNm_SetTimeoutTimer(Index, (CanNm_GetTimeoutTimer(Index) - Value))
#define CanNm_SubTxControlState(Index, Value)                                                       CanNm_SetTxControlState(Index, (CanNm_GetTxControlState(Index) - Value))
#define CanNm_SubTxControlStateRequest(Index, Value)                                                CanNm_SetTxControlStateRequest(Index, (CanNm_GetTxControlStateRequest(Index) - Value))
#define CanNm_SubTxMessageData(Index, Value)                                                        CanNm_SetTxMessageData(Index, (CanNm_GetTxMessageData(Index) - Value))
#define CanNm_SubWaitBusSleepTimer(Index, Value)                                                    CanNm_SetWaitBusSleepTimer(Index, (CanNm_GetWaitBusSleepTimer(Index) - Value))

#if ( CANNM_SYNCHRONIZEDPNCSHUTDOWNENABLEDOFCHANNELCONFIG == STD_ON )
# define CANNM_MAX_PN_INFO_LENGTH                          0u
#endif

/* CSL size, index and data types */
typedef uint8 CanNm_SizeOfChannelConfigType;

typedef uint8 CanNm_SizeOfCommStateType;

typedef uint8 CanNm_SizeOfCoordReadyToSleepStateType;

typedef uint8 CanNm_SizeOfMsgConfirmationFlagType;

typedef uint8 CanNm_SizeOfMsgIndicationFlagType;

typedef uint8 CanNm_SizeOfMsgRequestType;

typedef uint8 CanNm_SizeOfMsgTimeoutTimerType;

typedef uint8 CanNm_SizeOfMsgTimerType;

typedef uint8 CanNm_SizeOfNetworkRestartFlagType;

typedef uint8 CanNm_SizeOfNmStateType;

typedef uint8 CanNm_SizeOfPbChannelConfigType;

typedef uint8 CanNm_SizeOfRepeatMsgTimerType;

typedef [!IF "$systemCount > 255"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_SizeOfSysToNmChIndType;

typedef uint8 CanNm_SizeOfTimeoutTimerType;

typedef uint8 CanNm_SizeOfTxControlStateType;

typedef uint8 CanNm_SizeOfTxControlStateRequestType;

typedef uint[!"num:i($txIndexWidth)"!] CanNm_SizeOfTxMessageDataType;

typedef uint8 CanNm_SizeOfWaitBusSleepTimerType;

typedef uint8_least CanNm_ChannelConfigIterType;

typedef uint8_least CanNm_PbChannelConfigIterType;

typedef uint[!"num:i($rxIndexWidth)"!]_least CanNm_RxMessageDataIterType;

typedef [!IF "$systemCount > 255"!]uint16[!ELSE!]uint8[!ENDIF!]_least CanNm_SysToNmChIndIterType;

typedef uint[!"num:i($txIndexWidth)"!]_least CanNm_TxMessageDataIterType;

typedef CanNm_ChannelConfigIterType CanNm_CommStateIterType;

typedef CanNm_ChannelConfigIterType CanNm_CoordReadyToSleepStateIterType;

typedef CanNm_ChannelConfigIterType CanNm_MsgConfirmationFlagIterType;

typedef CanNm_ChannelConfigIterType CanNm_MsgIndicationFlagIterType;

typedef CanNm_ChannelConfigIterType CanNm_MsgRequestIterType;

typedef CanNm_ChannelConfigIterType CanNm_MsgTimeoutTimerIterType;

typedef CanNm_ChannelConfigIterType CanNm_MsgTimerIterType;

typedef CanNm_ChannelConfigIterType CanNm_NetworkRestartFlagIterType;

typedef CanNm_ChannelConfigIterType CanNm_NmStateIterType;

typedef CanNm_ChannelConfigIterType CanNm_RepeatMsgTimerIterType;

typedef CanNm_ChannelConfigIterType CanNm_TimeoutTimerIterType;

typedef CanNm_ChannelConfigIterType CanNm_TxControlStateIterType;

typedef CanNm_ChannelConfigIterType CanNm_TxControlStateRequestIterType;

typedef CanNm_ChannelConfigIterType CanNm_WaitBusSleepTimerIterType;

typedef [!IF "contains($wideFields, '|ChannelIdOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_ChannelIdOfChannelConfigType;

typedef [!IF "contains($wideFields, '|MsgCycleTimeOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_MsgCycleTimeOfChannelConfigType;

typedef [!IF "contains($wideFields, '|MsgTimeoutTimeOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_MsgTimeoutTimeOfChannelConfigType;

typedef boolean CanNm_NodeIdEnabledOfChannelConfigType;

typedef [!IF "contains($wideFields, '|PduCbvPositionOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_PduCbvPositionOfChannelConfigType;

typedef [!IF "contains($wideFields, '|PduNidPositionOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_PduNidPositionOfChannelConfigType;

typedef [!IF "contains($wideFields, '|RemoteSleepIndTimeOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_RemoteSleepIndTimeOfChannelConfigType;

typedef [!IF "contains($wideFields, '|RepeatMessageTimeOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_RepeatMessageTimeOfChannelConfigType;

typedef [!IF "contains($wideFields, '|TimeoutTimeOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_TimeoutTimeOfChannelConfigType;

typedef [!IF "contains($wideFields, '|WaitBusSleepTimeOfChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_WaitBusSleepTimeOfChannelConfigType;

typedef uint8 CanNm_CommStateType;

typedef uint8 CanNm_CoordReadyToSleepStateType;

typedef boolean CanNm_ModuleInitializedType;

typedef boolean CanNm_MsgConfirmationFlagType;

typedef boolean CanNm_MsgIndicationFlagType;

typedef uint8 CanNm_MsgRequestType;

typedef uint16 CanNm_MsgTimeoutTimerType;

typedef uint16 CanNm_MsgTimerType;

typedef uint8 CanNm_NetworkRestartFlagType;

typedef uint8 CanNm_NmStateType;

typedef [!IF "contains($wideFields, '|MsgCycleOffsetOfPbChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_MsgCycleOffsetOfPbChannelConfigType;

typedef [!IF "contains($wideFields, '|NodeIdOfPbChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_NodeIdOfPbChannelConfigType;

typedef uint[!"num:i($rxIndexWidth)"!] CanNm_RxMessageDataEndIdxOfPbChannelConfigType;

typedef [!IF "contains($wideFields, '|RxMessageDataLengthOfPbChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_RxMessageDataLengthOfPbChannelConfigType;

typedef uint[!"num:i($rxIndexWidth)"!] CanNm_RxMessageDataStartIdxOfPbChannelConfigType;

typedef boolean CanNm_RxMessageDataUsedOfPbChannelConfigType;

typedef uint[!"num:i($rxIndexWidth)"!] CanNm_RxMessageData_CBVIdxOfPbChannelConfigType;

typedef boolean CanNm_RxMessageData_CBVUsedOfPbChannelConfigType;

typedef uint[!"num:i($rxIndexWidth)"!] CanNm_RxMessageData_NIDIdxOfPbChannelConfigType;

typedef boolean CanNm_RxMessageData_NIDUsedOfPbChannelConfigType;

typedef uint[!"num:i($rxIndexWidth)"!] CanNm_RxMessageData_UserDataEndIdxOfPbChannelConfigType;

typedef [!IF "contains($wideFields, '|RxMessageData_UserDataLengthOfPbChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_RxMessageData_UserDataLengthOfPbChannelConfigType;

typedef uint[!"num:i($rxIndexWidth)"!] CanNm_RxMessageData_UserDataStartIdxOfPbChannelConfigType;

typedef boolean CanNm_RxMessageData_UserDataUsedOfPbChannelConfigType;

typedef uint[!"num:i($txIndexWidth)"!] CanNm_TxMessageDataEndIdxOfPbChannelConfigType;

typedef [!IF "contains($wideFields, '|TxMessageDataLengthOfPbChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_TxMessageDataLengthOfPbChannelConfigType;

typedef uint[!"num:i($txIndexWidth)"!] CanNm_TxMessageDataStartIdxOfPbChannelConfigType;

typedef boolean CanNm_TxMessageDataUsedOfPbChannelConfigType;

typedef uint[!"num:i($txIndexWidth)"!] CanNm_TxMessageData_CBVIdxOfPbChannelConfigType;

typedef boolean CanNm_TxMessageData_CBVUsedOfPbChannelConfigType;

typedef uint[!"num:i($txIndexWidth)"!] CanNm_TxMessageData_NIDIdxOfPbChannelConfigType;

typedef boolean CanNm_TxMessageData_NIDUsedOfPbChannelConfigType;

typedef uint[!"num:i($txIndexWidth)"!] CanNm_TxMessageData_UserDataEndIdxOfPbChannelConfigType;

typedef [!IF "contains($wideFields, '|TxMessageData_UserDataLengthOfPbChannelConfig|')"!]uint16[!ELSE!]uint8[!ENDIF!] CanNm_TxMessageData_UserDataLengthOfPbChannelConfigType;

typedef uint[!"num:i($txIndexWidth)"!] CanNm_TxMessageData_UserDataStartIdxOfPbChannelConfigType;

typedef boolean CanNm_TxMessageData_UserDataUsedOfPbChannelConfigType;

typedef uint[!"num:i($pduIdWidth)"!] CanNm_TxPduIdOfPbChannelConfigType;

typedef uint[!"num:i($pduIdWidth)"!] CanNm_TxUserDataPduIdOfPbChannelConfigType;

typedef uint16 CanNm_RepeatMsgTimerType;

typedef uint8 CanNm_RxMessageDataType;

typedef uint8 CanNm_SysToNmChIndType;

typedef uint16 CanNm_TimeoutTimerType;

typedef uint8 CanNm_TxControlStateType;

typedef uint8 CanNm_TxControlStateRequestType;

typedef uint8 CanNm_TxMessageDataType;

typedef uint16 CanNm_WaitBusSleepTimerType;

[!CALL "CanNm_OptionalColumn", "member" = "'ActiveWakeUpBitEnabled'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'BusLoadReductionActive'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'CarWakeUpFilterEnabled'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'CarWakeUpRxEnabled'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'ComControlEnabled'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'CriBitAlwaysEnabled'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'ImmediateRestartEnabled'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'NodeDetectionEnabled'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'RepeatMsgIndEnabled'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'RetryFirstMessageRequest'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'CarWakeUpBitMask'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'CarWakeUpBytePosition'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'CarWakeUpFilterNodeId'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'ImmediateNmCycleTime'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'ImmediateNmTransmissions'", "table" = "'ChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'AllowTriggeredMsgTransmission'", "table" = "'PbChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'MsgReducedTime'", "table" = "'PbChannelConfig'"!][!//
[!CALL "CanNm_OptionalColumn", "member" = "'RxMessageData_CarWakeUpByteIdx'", "table" = "'PbChannelConfig'"!][!//
[!CALL "CanNm_OptionalState", "state" = "'ImmediateNmMsgCount'", "type" = "'uint8'"!][!//
[!CALL "CanNm_OptionalState", "state" = "'ImmediateRestartFailed'", "type" = "'boolean'"!][!//
[!CALL "CanNm_OptionalState", "state" = "'RemoteSleepIndState'", "type" = "'boolean'"!][!//
[!CALL "CanNm_OptionalState", "state" = "'RemoteSleepTimer'", "type" = "'uint16'"!][!//
[!CALL "CanNm_OptionalState", "state" = "'RepeatMsgBitIndFlag'", "type" = "'boolean'"!][!//
[!CALL "CanNm_OptionalState", "state" = "'RepeatMsgReqFlag'", "type" = "'boolean'"!][!//
[!CALL "CanNm_OptionalState", "state" = "'RetryFirstMessageRequestFlag'", "type" = "'boolean'"!][!//
[!IF "contains($enabledData, '|RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG|')"!][!//
#define CANNM_NO_RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG                                   [!"$rxIdxLimit"!]
#define CanNm_IsRxMessageData_CarWakeUpByteUsedOfPbChannelConfig(Index) [!IF "contains($enabledData, '|RXMESSAGEDATA_CARWAKEUPBYTEUSEDOFPBCHANNELCONFIG|')"!]((CanNm_GetRxMessageData_CarWakeUpByteIdxOfPbChannelConfig(Index) != CANNM_NO_RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG) != FALSE)[!ELSE!](FALSE != FALSE)[!ENDIF!]
#define CanNm_HasRxMessageData_CarWakeUpByteUsedOfPbChannelConfig()                                ([!IF "contains($enabledData, '|RXMESSAGEDATA_CARWAKEUPBYTEUSEDOFPBCHANNELCONFIG|')"!]TRUE[!ELSE!]FALSE[!ENDIF!] != FALSE)
[!ENDIF!][!//
[!IF "contains($enabledData, '|REMOTESLEEPTIMER|')"!][!//
#define CANNM_MIN_REMOTESLEEPTIMER 0u
#define CANNM_MAX_REMOTESLEEPTIMER 65535u
[!ENDIF!][!//

[!CALL "CanNm_Struct", "table" = "'ChannelConfig'", "fields" = "$channelFields"!][!//

[!CALL "CanNm_Struct", "table" = "'PbChannelConfig'", "fields" = "$pbFields"!][!//

[!CALL "CanNm_StateTypes"!][!//

typedef P2CONST(CanNm_ChannelConfigType, TYPEDEF, CANNM_CONST) CanNm_ChannelConfigPtrType;

typedef P2VAR(CanNm_CommStateType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_CommStatePtrType;

typedef P2VAR(CanNm_CoordReadyToSleepStateType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_CoordReadyToSleepStatePtrType;

typedef P2VAR(CanNm_ModuleInitializedType, TYPEDEF, CANNM_VAR_CLEARED) CanNm_ModuleInitializedPtrType;

typedef P2VAR(CanNm_MsgConfirmationFlagType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_MsgConfirmationFlagPtrType;

typedef P2VAR(CanNm_MsgIndicationFlagType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_MsgIndicationFlagPtrType;

typedef P2VAR(CanNm_MsgRequestType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_MsgRequestPtrType;

typedef P2VAR(CanNm_MsgTimeoutTimerType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_MsgTimeoutTimerPtrType;

typedef P2VAR(CanNm_MsgTimerType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_MsgTimerPtrType;

typedef P2VAR(CanNm_NetworkRestartFlagType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_NetworkRestartFlagPtrType;

typedef P2VAR(CanNm_NmStateType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_NmStatePtrType;

typedef P2CONST(CanNm_PbChannelConfigType, TYPEDEF, CANNM_CONST) CanNm_PbChannelConfigPtrType;

typedef P2VAR(CanNm_RepeatMsgTimerType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_RepeatMsgTimerPtrType;

typedef P2VAR(CanNm_RxMessageDataType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_RxMessageDataPtrType;

typedef P2CONST(CanNm_SysToNmChIndType, TYPEDEF, CANNM_CONST) CanNm_SysToNmChIndPtrType;

typedef P2VAR(CanNm_TimeoutTimerType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_TimeoutTimerPtrType;

typedef P2VAR(CanNm_TxControlStateType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_TxControlStatePtrType;

typedef P2VAR(CanNm_TxControlStateRequestType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_TxControlStateRequestPtrType;

typedef P2VAR(CanNm_TxMessageDataType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_TxMessageDataPtrType;

typedef P2VAR(CanNm_WaitBusSleepTimerType, TYPEDEF, CANNM_VAR_NO_INIT) CanNm_WaitBusSleepTimerPtrType;

typedef struct sCanNm_PCConfigType
{
  uint8 CanNm_PCConfigNeverUsed;
} CanNm_PCConfigType;

typedef CanNm_PCConfigType CanNm_ConfigType;

[!CALL "CanNm_DataObjects", "declaration" = "'extern'"!][!//


[!SELECT "as:modconf('CanNm')[1]/CanNmGlobalConfig"!][!//
[!IF "node:exists(CanNmUserConfigFile)"!][!//
#include "[!"string:trim(node:value(CanNmUserConfigFile))"!]"
[!ENDIF!][!//
[!ENDSELECT!][!//
#endif
