[!INCLUDE "../Nm_Common.m"!][!CALL "Nm_InitModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: Nm_Cfg.h
 *   Generation Time: [!"$g_GenTime"!]
 *            Module: Nm
 *         Generator: AUTOSAR Configurator EB Template Engine
 *********************************************************************************************************************/

/* \trace SPEC-19592 */
#if !defined(NM_CFG_H)
#define NM_CFG_H

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "ComStack_Types.h"
#include "NmStack_Types.h"
[!IF "$g_MacroLayerEnabled = 'true'"!][!//
[!IF "$g_CanNmEnabled = 'true'"!]#include "CanNm.h"
[!ENDIF!][!//
[!IF "$g_FrNmEnabled = 'true'"!]#include "FrNm.h"
[!ENDIF!][!//
[!IF "$g_LinNmEnabled = 'true'"!]#include "LinNm.h"
[!ENDIF!][!//
[!IF "$g_UdpNmEnabled = 'true'"!]#include "UdpNm.h"
[!ENDIF!][!//
[!IF "$g_J1939NmEnabled = 'true'"!]#include "J1939Nm.h"
[!ENDIF!][!//
[!IF "$g_GenericNmEnabled = 'true'"!][!//
[!LOOP "text:split($g_GenericPrefixes, '~')"!][!//
#include "[!"."!].h"
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//

[!IF "$g_StateReportingEnabled = 'true'"!][!//
#include "Com.h"
[!ENDIF!][!//
#include "Os.h"
[!IF "$g_UserPrototypeHeaderEnabled = 'true'"!][!//
[!LOOP "text:split($g_CallbackHeaders, '~')"!][!//
#include "[!"."!]"
[!ENDLOOP!][!//
[!ENDIF!][!//

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
/* Global Properties */
#ifndef NM_DEV_ERROR_DETECT
#define NM_DEV_ERROR_DETECT [!"$g_DevErrorDetect"!]
#endif
#ifndef NM_DEV_ERROR_REPORT
#define NM_DEV_ERROR_REPORT [!"$g_DevErrorReport"!]
#endif
#define NM_VERSION_INFO_API                            [!"$g_VersionInfoApi"!]

/* ------ Global Features ----------*/
/* Macro Layer Optimization */ 
#define NM_MACRO_LAYER_ENABLED                         [!IF "$g_MacroLayerEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!IF "$g_MacroLayerEnabled = 'true' and $g_MacroLayerFirstBus != ''"!][!//
#define NM_BUSNM_TYPE_PREFIX                           [!"$g_MacroLayerFirstBus"!]
[!ENDIF!][!//

#define NM_PASSIVE_MODE_ENABLED                        [!IF "$g_NmPassiveModeEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_STATE_CHANGE_REPORT_ENABLED                 [!IF "$g_StateReportingEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define NM_COM_CONTROL_ENABLED                         [!IF "$g_ComControlEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_COM_USER_DATA_SUPPORT                       [!IF "$g_ComUserDataSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_NODE_DETECTION_ENABLED                      [!IF "$g_NodeDetectionEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define NM_NODE_ID_ENABLED                             [!IF "$g_NodeIdEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_USER_DATA_ENABLED                           [!IF "$g_UserDataEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define NM_RUNTIME_MEASUREMENT_SUPPORT                 [!IF "$g_RuntimeMeasurementSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define NM_SYNCHRONIZED_PNC_SHUTDOWN_ENABLED           [!IF "$g_SynchronizedPncShutdownEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

/* Coordinator */
#define NM_COORDINATOR_SUPPORT_ENABLED                 [!IF "$g_CoordinatorSupportEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_BUS_SYNCHRONIZATION_ENABLED                 [!IF "$g_BusSynchronizationEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_COORDINATOR_SYNC_SUPPORT                    [!IF "$g_CoordinatorSyncSupport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_SYNCHRONIZATION_TIMEOUT_TIME                [!"$g_SyncTimeoutTicks"!]u
#define NM_COORDINATOR_REQUEST_CHANNELS_IN_BUS_SLEEP   [!IF "$g_CoordReqChInBusSleep = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_PASSIVE_STARTUP_FORWARDING_ENABLED          [!IF "$g_CoordPassiveStartUpFwd = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

/* Indications */
#define NM_PDU_RX_INDICATION_ENABLED                   [!IF "$g_PduRxIndEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_BUSNM_SPECIFIC_PDU_RX_INDICATION_ENABLED    [!IF "$g_BusNmSpecificPduRxIndEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_REMOTE_SLEEP_IND_ENABLED                    [!IF "$g_RemoteSleepIndEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_REPEAT_MSG_IND_ENABLED                      [!IF "$g_RepeatMsgIndEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define NM_STATE_CHANGE_IND_ENABLED                    [!IF "$g_StateChangeIndEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define NM_CAR_WAKE_UP_RX_ENABLED                      [!IF "$g_IsLinkTime = 'true' or $g_CarWakeUpRxEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define NM_ENABLE_CHANNELTYPE_COORDINATED_NMFIATC      [!IF "$g_EnableCoordNmFiatC = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]


#define NM_BUSNM_FRNM_ENABLED                          [!IF "$g_FrNmEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

#define NM_WAIT_BUS_SLEEP_EXTENSIONS                   STD_OFF


/* Callbacks to Upper Layer */
[!IF "$g_StateChangeIndEnabled = 'true' and $g_CbStateChangeInd != ''"!][!//
/* Indication that the Nm State has changed */
#define UL_Nm_StateChangeNotification                  [!"$g_CbStateChangeInd"!]
[!ENDIF!][!//
[!IF "$g_RemoteSleepIndEnabled = 'true'"!][!//
[!IF "$g_CbRemoteSleepInd != ''"!][!//
/* Indication that all other nodes in the Network are ready to sleep */
#define UL_Nm_RemoteSleepIndication                    [!"$g_CbRemoteSleepInd"!]
[!ENDIF!][!//
[!IF "$g_CbRemoteSleepCancel != ''"!][!//
/* Indication that at least one other node in the Network is no longer ready to sleep */
#define UL_Nm_RemoteSleepCancellation                  [!"$g_CbRemoteSleepCancel"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_PduRxIndEnabled = 'true' and $g_CbPduReceiveInd != ''"!][!//
/* Indication that a Pdu has been received */
#define UL_Nm_PduRxIndication                          [!"$g_CbPduReceiveInd"!]
[!ENDIF!][!//
[!IF "$g_NodeDetectionEnabled = 'true' and $g_CbRepeatMsgInd != ''"!][!//
/* Notify the generic NM that a NM message has been received where a Repeat Message Bit is set */
#define UL_Nm_RepeatMessageIndication                  [!"$g_CbRepeatMsgInd"!]
[!ENDIF!][!//
[!IF "$g_NmPassiveModeEnabled = 'false' and $g_CbTxTimeoutError != ''"!][!//
/* Notification that a NM timeout error occurred */
#define UL_Nm_TxTimeoutException                       [!"$g_CbTxTimeoutError"!]
[!ENDIF!][!//

[!IF "$g_MacroLayerEnabled = 'true' and $g_CbCarWakeUp != ''"!][!//
/* Indication that a Car Wake Up request has been received */
#define UL_Nm_CarWakeUpIndication                      [!"$g_CbCarWakeUp"!]
[!ENDIF!][!//

/* Optimizations */

/*! Optimization that is turned ON if and only if there is at most one coordinator cluster */
#define NM_OPTIMIZE_ONLY_ONE_COORD                     [!"$g_OptOnlyOneCoord"!]

/*! Optimization that is turned ON if and only if every channel equipped with Nm is coordinated */
#define NM_OPTIMIZE_ALL_CHANNEL_COORD                  [!"$g_OptAllChannelCoord"!]

/*! Optimization that is turned ON if and only if no channel is passively coordinated */
#define NM_OPTIMIZE_NO_PASSIVE_COORD                   [!"$g_OptNoPassiveCoord"!]

/*! Optimization that is turned ON if and only if there is no coordinated channel configured as 'Synchronizing Network' */
#define NM_OPTIMIZE_NO_SYNC_CHANNEL                    [!"$g_OptNoSyncChannel"!]

/*! Optimization that is turned ON if and only if every coordinated channel configured as 'Synchronizing Network' */
#define NM_OPTIMIZE_ALL_SYNC_CHANNEL                   [!"$g_OptAllSyncChannel"!]

/*! Optimization that is turned ON if and only if no channel has 'Passive Mode Enabled' turned ON */
#define NM_OPTIMIZE_NO_PASSIVE_CHANNEL                 [!"$g_OptNoPassiveChannelSw"!]

/*! Optimization that is turned ON if and only if no coordinated channel is completely configured as
 *  'Channel Sleep Master', i.e.
 *  - 'Channel Sleep Master' is turned OFF for every coordinated channel,
 *    if NM_OPTIMIZE_ONE_BUSNM_ON_A_CHANNEL is defined to STD_ON
 *  - 'Channel Sleep Master' is either turned OFF for a coordinated channel or
 *    not every BusNm on a coordinated channel is a 'Channel Sleep Master', otherwise.
 */
#define NM_OPTIMIZE_NO_SLEEP_MASTER                    [!"$g_OptNoSleepMaster"!]

/*! Optimization that is turned ON if and only if every coordinated channel is configured as 'Channel Sleep Master' */
#define NM_OPTIMIZE_ALL_SLEEP_MASTER                   [!"$g_OptAllSleepMaster"!]

/*! Optimization that is turned ON if and only if every channel does not have the Prepare Bus Sleep Mode (i.e. neither
 * CanNm, UdpNm nor a GenericBusNm on a CAN/Ethernet channel is configured)
 */
#define NM_OPTIMIZE_NO_PREPARE_BUS_SLEEP_MODE          [!"$g_OptNoPrepBusSleepMode"!]

/*! Optimization that is turned ON if and only if exactly one underlying BusNm is configured for each channel */
#define NM_OPTIMIZE_ONE_BUSNM_ON_A_CHANNEL             [!"$g_OptOneBusNmSw"!]

/*! Optimization that is turned ON if and only if in each variant every channel completely belongs to Coordinator
 *  Cluster 0 or every channel does not belong to any Coordinator Cluster
 */
#define NM_OPTIMIZE_ALL_OR_NONE_COORD_IN_VARIANT       [!"$g_OptAllOrNoneCoord"!]

/*! Optimization that is turned ON if and only if every shutdown delay timer start value is equal to one (1). */
#define NM_OPTIMIZE_ALL_SHUTDOWN_DELAY_TIMER_ARE_ONE   [!"$g_OptAllTimerOne"!]

/*! Optimization that is turned ON if and only if the Nm exists in every configuration variant. */
#define NM_OPTIMIZE_NM_EXISTS_IN_ALL_VARIANTS          [!"$g_OptNmExistsAllVar"!]

/*! Optimization that is turned ON if and only if no passively coordinated channel exists on a satellite partition. */
#define NM_OPTIMIZE_NO_PASSIVE_COORD_ON_SATELLITE_PARTITION   STD_ON

#define NM_SYS_CHANNELS_PC                             [!"$g_SysChannelsPc"!]u
#define NM_NM_CHANNELS_PC                              [!"$g_NmChannelsPc"!]u
#define NM_COORD_PC                                    [!"$g_CoordPc"!]u
#define NM_BUSNMS_PC                                   [!"$g_TotalBusNms"!]u

/* NmChannelId symbolic name defines */
[!IF "num:i($g_NmChannelsPc) > 0"!][!//
[!VAR "_chIdx" = "num:i(0)"!][!//
[!LOOP "text:split($g_ChPaths, '~')"!][!//
[!VAR "_idxKey" = "string($_chIdx)"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChNames", "key" = "$_idxKey"!][!VAR "_cName" = "$g_Ret"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChIds", "key" = "$_idxKey"!][!VAR "_cId" = "$g_Ret"!][!//
[!CALL "Nm_PadRight", "str" = "concat('#define NmConf_NmChannelConfig_', $_cName)", "width" = "50"!][!//
[!"$g_Ret"!][!"$_cId"!]u 
[!VAR "_chIdx" = "num:i($_chIdx + 1)"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//



/* General Module Defines */
#ifndef NM_USE_DUMMY_STATEMENT
#define NM_USE_DUMMY_STATEMENT [!IF "$g_DummyKind = 'None'"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef NM_DUMMY_STATEMENT
[!IF "$g_DummyKind = 'VoidCast'"!][!//
#define NM_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSEIF "$g_DummyKind = 'None'"!][!//
#define NM_DUMMY_STATEMENT(v) /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSE!][!//
#define NM_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ENDIF!][!//
#endif
#ifndef NM_DUMMY_STATEMENT_CONST
[!IF "$g_DummyKind = 'None'"!][!//
#define NM_DUMMY_STATEMENT_CONST(v) /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSE!][!//
#define NM_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ENDIF!][!//
#endif
#ifndef NM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define NM_ATOMIC_BIT_ACCESS_IN_BITFIELD [!"$g_AtomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef NM_ATOMIC_VARIABLE_ACCESS
#define NM_ATOMIC_VARIABLE_ACCESS [!"$g_AtomicVarAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef [!"$g_ProcessorDefine"!]
#define [!"$g_ProcessorDefine"!]
#endif
#ifndef [!"$g_CompilerDefine"!]
#define [!"$g_CompilerDefine"!]
#endif
#ifndef NM_GEN_GENERATOR_MSR
#define NM_GEN_GENERATOR_MSR
#endif
#ifndef NM_CPUTYPE_BITORDER_[!IF "$g_BitOrder = 'MSB_to_LSB'"!]MSB2LSB[!ELSE!]LSB2MSB[!ENDIF!]
#define NM_CPUTYPE_BITORDER_[!IF "$g_BitOrder = 'MSB_to_LSB'"!]MSB2LSB[!ELSE!]LSB2MSB[!ENDIF!] /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef NM_CONFIGURATION_VARIANT_PRECOMPILE
#define NM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef NM_CONFIGURATION_VARIANT_LINKTIME
#define NM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef NM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define NM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef NM_CONFIGURATION_VARIANT
#define NM_CONFIGURATION_VARIANT [!"$g_ConfigVariantDefine"!]
#endif
#ifndef NM_POSTBUILD_VARIANT_SUPPORT
#define NM_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif


#if ( NM_CONFIGURATION_VARIANT == NM_CONFIGURATION_VARIANT_PRECOMPILE )
# define NM_CHANNEL_SYS_ARRAY_SIZE                     NM_SYS_CHANNELS_PC
# define NM_CHANNEL_NM_ARRAY_SIZE                      NM_NM_CHANNELS_PC
# define NM_COORDINATOR_ARRAY_SIZE                     NM_COORD_PC
# define NM_BUSNM_ARRAY_SIZE                           NM_BUSNMS_PC
#else
# define NM_CHANNEL_SYS_ARRAY_SIZE
# define NM_CHANNEL_NM_ARRAY_SIZE
# define NM_COORDINATOR_ARRAY_SIZE
# define NM_BUSNM_ARRAY_SIZE
#endif

#define NM_NUMBER_OF_CHANNEL_MODES                            3u

/* Multi-Partition */
#define NM_MULTIPARTITION                                     STD_OFF
#define NM_EXISTS_CHANNEL_ON_MASTER_PARTITION                 STD_ON
#define NM_MASTER_PARTITION_IDX                               0u
#define NM_SINGLE_PARTITION                                   0u
#define NM_MAIN_FUNCTION_SATELLITE_ENABLED                    STD_OFF

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  NmPCDataSwitches  Nm Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_BUSNMCHIDXTOBUSNMIDXINDS'", "swVal" = "'STD_OFF'", "reason" = "'There is no BusNmAssociationTable available if NM_OPTIMIZE_ONE_BUSNM_ON_A_CHANNEL == STD_ON'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CARWAKEUPCALLBACKFCTPTR'", "swVal" = "$g_Sw_CarWakeUp", "reason" = "'Macro Layer Enabled is ON'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHPREVBUSNMSTATE'", "swVal" = "'STD_OFF'", "reason" = "'Only one BusNm can be found on each channel or State Change Ind Enabled is OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHREMSLEEPSTATE'", "swVal" = "'STD_OFF'", "reason" = "'Only one BusNm can be found on each channel or (Remote Sleep Ind Enabled is OFF and Coordinator Sync Support is OFF)'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELACTIVETIMER'", "swVal" = "$g_Sw_ChActiveTimer", "reason" = "'Coordinator Support Enabled is OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELBUSNMSTATE'", "swVal" = "'STD_OFF'", "reason" = "'Only one BusNm can be found on each channel or State Change Ind Enabled is OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELCONFIG'", "swVal" = "$g_Sw_ChannelConfig", "reason" = "'Macro Layer Enabled is ON or no NmChannelConfig configured'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_APPLICATIONIDOFCHANNELCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'Only Single Partition use case configured'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_COORDINATORSTATECLUSTERIDXOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_CoordClusterIdx", "reason" = "'Coordinator Support Enabled is OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_COORDINATORSTATECLUSTERUSEDOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_CoordClusterIdx", "reason" = "'Coordinator Support Enabled is OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMACTIVECOORDINATOROFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_ActiveCoord", "reason" = "'Coordinator Support is not enabled'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMCHANNELIDOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_ChannelId", "reason" = "'ChannelConfig is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMCHANNELSLEEPMASTEROFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_SleepMaster", "reason" = "'Coordinator Support Enabled is turned OFF or Channel Sleep Master is turned ON for all BusNms on every coordinated channel'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMCONTAINSNMOSEKOFCHANNELCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'Wait bus sleep extension is not enabled or Coordinator Support is not enabled'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMFUNCTIONTABLEIDXOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_FtIdx", "reason" = "'ChannelConfig is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMPASSIVEMODEENABLEDOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_PassiveMode", "reason" = "'Passive Mode Enabled is OFF on all channels'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMSHUTDOWNDELAYTIMEROFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_ShutdownDelayTimer", "reason" = "'Coordinator Support is not enabled'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMSHUTDOWNLIMPHOMETIMEROFCHANNELCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'Wait bus sleep extension is not enabled or Coordinator Support is not enabled'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMSHUTDOWNNORMALDELAYTIMEROFCHANNELCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'Wait bus sleep extension is not enabled or Coordinator Support is not enabled'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMSTATEREPORTENABLEDOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_StateRepEn", "reason" = "'StateReporting is not enabled'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMSTATEREPORTSIGNALREFOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_StateRepSigRef", "reason" = "'StateReporting is not enabled'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMSYNCHRONIZINGNETWORKOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_SyncNet", "reason" = "'Coordinator Support Enabled is turned OFF or Synchronizing Network is turned ON on every coordinated channel'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PARTITIONCONFIGIDXOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_PartIdx", "reason" = "'ChannelConfig is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PDURXINDICATIONOFCHANNELCONFIG'", "swVal" = "$g_Sw_Ch_PduRxInd", "reason" = "'ChannelConfig is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELMODE'", "swVal" = "'STD_OFF'", "reason" = "'Only one BusNm can be found on each channel'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELREQUESTED'", "swVal" = "$g_Sw_ChRequested", "reason" = "'Coordinator Support Enabled is OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELSTATE'", "swVal" = "$g_Sw_ChState", "reason" = "'Coordinator Support Enabled is OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_COORDCLUSTER'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELACTIVETIMERIDXOFCOORDCLUSTER'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMPARTECUMAPPINGENDIDXOFCOORDCLUSTER'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMPARTECUMAPPINGSTARTIDXOFCOORDCLUSTER'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMPARTECUMAPPINGUSEDOFCOORDCLUSTER'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_COORDINATORSTATE'", "swVal" = "$g_Sw_CoordState", "reason" = "'Coordinator Support Enabled is OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_EXTERNALWAKEUPPROCESSED'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_FINALMAGICNUMBER'", "swVal" = "'STD_OFF'", "reason" = "'the module configuration does not support flashing of data.'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_INITDATAHASHCODE'", "swVal" = "'STD_OFF'", "reason" = "'the module configuration does not support flashing of data.'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_INITIALIZED'", "swVal" = "$g_Sw_Initialized", "reason" = "'Macro Layer Enabled is ON'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMCOORDINATORWITHNMFIATC'", "swVal" = "'STD_OFF'", "reason" = "'Coordinator Support Enabled is OFF or there is no coordinated channel with NmFiatC'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMFUNCTIONTABLE'", "swVal" = "$g_Sw_NmFunctionTable", "reason" = "'Macro Layer Enabled is ON or no NmChannelConfig configured'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtCheckRemoteSleep = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHECKREMOTESLEEPINDICATIONOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtDisableCom = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_DISABLECOMMUNICATIONOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtEnableCom = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_ENABLECOMMUNICATIONOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtGetLocalNodeId = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_GETLOCALNODEIDENTIFIEROFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtGetNodeId = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_GETNODEIDENTIFIEROFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtGetPduData = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_GETPDUDATAOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_GETSTATEOFNMFUNCTIONTABLE'", "swVal" = "$g_Sw_NmFunctionTable", "reason" = "'NmFunctionTable is deactivated'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtGetUserData = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_GETUSERDATAOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtNetworkRelease = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NETWORKRELEASEOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtNetworkRequest = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NETWORKREQUESTOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PASSIVESTARTUPOFNMFUNCTIONTABLE'", "swVal" = "$g_Sw_NmFunctionTable", "reason" = "'NmFunctionTable is deactivated'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtRepeatMsgReq = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_REPEATMESSAGEREQUESTOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtReqBusSync = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_REQUESTBUSSYNCHRONIZATIONOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtReqSyncPnc = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_REQUESTSYNCHRONIZEDPNCSHUTDOWNOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtSetSleepReady = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SETSLEEPREADYBITOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!IF "$g_Sw_NmFunctionTable = 'STD_ON' and $g_FtSetUserData = 'true'"!][!VAR "_fSw" = "'STD_ON'"!][!ELSE!][!VAR "_fSw" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SETUSERDATAOFNMFUNCTIONTABLE'", "swVal" = "$_fSw", "reason" = "'Function is not available due to pre-compile settings'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMPARTECUMAPPING'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_MAPPARTECUTOACTCHOFNMPARTECUMAPPING'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_OSEKNORMAL'", "swVal" = "'STD_OFF'", "reason" = "'Wait bus sleep extension is not enabled or Coordinator Support is not enabled'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PARTECUACTIVECHANNELS'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PARTECUTOACTTONODEID'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PARTITIONIDENTIFIERS'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PCPARTITIONCONFIGIDXOFPARTITIONIDENTIFIERS'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PARTITIONSNVOFPARTITIONIDENTIFIERS'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_POSTINITIALIZED'", "swVal" = "$g_Sw_PostInitialized", "reason" = "'Macro Layer Enabled is ON'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_REMOTESLEEPFILTER'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_REMOTEWAKEUPFILTER'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFBUSNMCHIDXTOBUSNMIDXINDS'", "swVal" = "'STD_OFF'", "reason" = "'BusNmChIdxToBusNmIdxInds is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHPREVBUSNMSTATE'", "swVal" = "'STD_OFF'", "reason" = "'ChPrevBusNmState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHREMSLEEPSTATE'", "swVal" = "'STD_OFF'", "reason" = "'ChRemSleepState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELACTIVETIMER'", "swVal" = "'STD_OFF'", "reason" = "'ChannelActiveTimer is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELBUSNMSTATE'", "swVal" = "'STD_OFF'", "reason" = "'ChannelBusNmState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELCONFIG'", "swVal" = "$g_Sw_ChannelConfig", "reason" = "'ChannelConfig is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELMODE'", "swVal" = "'STD_OFF'", "reason" = "'ChannelMode is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELREQUESTED'", "swVal" = "'STD_OFF'", "reason" = "'ChannelRequested is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELSTATE'", "swVal" = "$g_Sw_ChState", "reason" = "'ChannelState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCOORDCLUSTER'", "swVal" = "'STD_OFF'", "reason" = "'CoordCluster is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCOORDINATORSTATE'", "swVal" = "$g_Sw_CoordState", "reason" = "'CoordinatorState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFEXTERNALWAKEUPPROCESSED'", "swVal" = "'STD_OFF'", "reason" = "'ExternalWakeupProcessed is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFNMFUNCTIONTABLE'", "swVal" = "$g_Sw_NmFunctionTable", "reason" = "'NmFunctionTable is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFNMPARTECUMAPPING'", "swVal" = "'STD_OFF'", "reason" = "'NmPartEcuMapping is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFOSEKNORMAL'", "swVal" = "'STD_OFF'", "reason" = "'OsekNormal is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFPARTECUACTIVECHANNELS'", "swVal" = "'STD_OFF'", "reason" = "'PartEcuActiveChannels is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFPARTECUTOACTTONODEID'", "swVal" = "'STD_OFF'", "reason" = "'PartEcuToActToNodeId is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFPARTITIONIDENTIFIERS'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFPOSTINITIALIZED'", "swVal" = "$g_Sw_PostInitialized", "reason" = "'PostInitialized is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFREMOTESLEEPFILTER'", "swVal" = "'STD_OFF'", "reason" = "'RemoteSleepFilter is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFREMOTEWAKEUPFILTER'", "swVal" = "'STD_OFF'", "reason" = "'RemoteWakeupFilter is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFSYSTONMCHIND'", "swVal" = "$g_Sw_SysToNmChInd", "reason" = "'SysToNmChInd is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFWAKEUPDETECTED'", "swVal" = "'STD_OFF'", "reason" = "'WakeupDetected is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SYSTONMCHIND'", "swVal" = "$g_Sw_SysToNmChInd", "reason" = "'Channel Indirection is not needed'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_WAKEUPDETECTED'", "swVal" = "'STD_OFF'", "reason" = "'Nm Gw Ext Enabled is turned OFF'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PCCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_FINALMAGICNUMBEROFPCCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'the module configuration does not support flashing of data.'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_INITDATAHASHCODEOFPCCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'the module configuration does not support flashing of data.'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PCPARTITIONCONFIGOFPCCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PARTITIONIDENTIFIERSOFPCCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFPARTITIONIDENTIFIERSOFPCCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_PCPARTITIONCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CARWAKEUPCALLBACKFCTPTROFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_CarWakeUp", "reason" = "'the array is deactivated because all elements should be deactivated in all variants.'"!]
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELACTIVETIMEROFPCPARTITIONCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELCONFIGOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_ChannelConfig", "reason" = "'ChannelConfig is deactivated'"!]
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELREQUESTEDOFPCPARTITIONCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_CHANNELSTATEOFPCPARTITIONCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_COORDINATORSTATEOFPCPARTITIONCONFIG'", "swVal" = "'STD_ON'", "reason" = "''"!]
[!ENDIF!][!//
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_INITIALIZEDOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_Initialized", "reason" = "'Initialized is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMCOORDINATORWITHNMFIATCOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'Coordinator Support Enabled is OFF or there is no coordinated channel with NmFiatC'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_NMFUNCTIONTABLEOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_NmFunctionTable", "reason" = "'NmFunctionTable is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_POSTINITIALIZEDOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_PostInitialized", "reason" = "'PostInitialized is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFBUSNMCHIDXTOBUSNMIDXINDSOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'BusNmChIdxToBusNmIdxInds is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHPREVBUSNMSTATEOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'ChPrevBusNmState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHREMSLEEPSTATEOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'ChRemSleepState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELACTIVETIMEROFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'ChannelActiveTimer is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELBUSNMSTATEOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'ChannelBusNmState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELCONFIGOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_ChannelConfig", "reason" = "'ChannelConfig is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELMODEOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'ChannelMode is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELREQUESTEDOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'ChannelRequested is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCHANNELSTATEOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_ChState", "reason" = "'ChannelState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCOORDCLUSTEROFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'CoordCluster is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFCOORDINATORSTATEOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_CoordState", "reason" = "'CoordinatorState is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFEXTERNALWAKEUPPROCESSEDOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'ExternalWakeupProcessed is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFNMFUNCTIONTABLEOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_NmFunctionTable", "reason" = "'NmFunctionTable is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFNMPARTECUMAPPINGOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'NmPartEcuMapping is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFOSEKNORMALOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'OsekNormal is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFPARTECUACTIVECHANNELSOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'PartEcuActiveChannels is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFPARTECUTOACTTONODEIDOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'PartEcuToActToNodeId is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFPOSTINITIALIZEDOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_PostInitialized", "reason" = "'PostInitialized is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFREMOTESLEEPFILTEROFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'RemoteSleepFilter is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFREMOTEWAKEUPFILTEROFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'RemoteWakeupFilter is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFSYSTONMCHINDOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_SysToNmChInd", "reason" = "'SysToNmChInd is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SIZEOFWAKEUPDETECTEDOFPCPARTITIONCONFIG'", "swVal" = "'STD_OFF'", "reason" = "'WakeupDetected is deactivated'"!]
[!CALL "Nm_EmitSwitchLine", "macroName" = "'NM_SYSTONMCHINDOFPCPARTITIONCONFIG'", "swVal" = "$g_Sw_SysToNmChInd", "reason" = "'SysToNmChInd is deactivated'"!]
/** 
  \}
*/ 

/** 
  \defgroup  NmPCNoReferenceDefines  Nm No Reference Defines (PRE_COMPILE)
  \brief  These defines are used to indicate unused indexes in data relations.
  \{
*/ 
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!][!//
#define NM_NO_COORDINATORSTATECLUSTERIDXOFCHANNELCONFIG                                             255u
[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
#define NM_NO_SYSTONMCHIND                                                                          255u
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  NmPCIsReducedToDefineDefines  Nm Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
[!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!]#define NM_ISDEF_NMSHUTDOWNDELAYTIMEROFCHANNELCONFIG                                                STD_OFF
[!ENDIF!][!//
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!]#define NM_ISDEF_COORDINATORSTATECLUSTERIDXOFCHANNELCONFIG                                          STD_OFF
#define NM_ISDEF_COORDINATORSTATECLUSTERUSEDOFCHANNELCONFIG                                         STD_OFF
[!ENDIF!][!//
[!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!]#define NM_ISDEF_NMACTIVECOORDINATOROFCHANNELCONFIG                                                 STD_OFF
[!ENDIF!][!//
#define NM_ISDEF_NMCHANNELIDOFCHANNELCONFIG                                                         STD_OFF
[!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!]#define NM_ISDEF_NMCHANNELSLEEPMASTEROFCHANNELCONFIG                                                STD_OFF
[!ENDIF!][!//
#define NM_ISDEF_NMFUNCTIONTABLEIDXOFCHANNELCONFIG                                                  STD_OFF
[!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!]#define NM_ISDEF_NMPASSIVEMODEENABLEDOFCHANNELCONFIG                                                STD_OFF
[!ENDIF!][!//
[!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!]#define NM_ISDEF_NMSTATEREPORTENABLEDOFCHANNELCONFIG                                                STD_OFF
[!ENDIF!][!//
[!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!]#define NM_ISDEF_NMSYNCHRONIZINGNETWORKOFCHANNELCONFIG                                              STD_OFF
[!ENDIF!][!//
#define NM_ISDEF_PARTITIONCONFIGIDXOFCHANNELCONFIG                                                  STD_OFF
[!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!]#define NM_ISDEF_NMSTATEREPORTSIGNALREFOFCHANNELCONFIG                                              STD_OFF
[!ENDIF!][!//
#define NM_ISDEF_PDURXINDICATIONOFCHANNELCONFIG                                                     STD_OFF
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
[!IF "$g_FtCheckRemoteSleep = 'true'"!]#define NM_ISDEF_CHECKREMOTESLEEPINDICATIONOFNMFUNCTIONTABLE                                        STD_OFF
[!ENDIF!][!//
[!IF "$g_FtGetLocalNodeId = 'true'"!]#define NM_ISDEF_GETLOCALNODEIDENTIFIEROFNMFUNCTIONTABLE                                            STD_OFF
[!ENDIF!][!//
[!IF "$g_FtGetNodeId = 'true'"!]#define NM_ISDEF_GETNODEIDENTIFIEROFNMFUNCTIONTABLE                                                 STD_OFF
[!ENDIF!][!//
[!IF "$g_FtGetPduData = 'true'"!]#define NM_ISDEF_GETPDUDATAOFNMFUNCTIONTABLE                                                        STD_OFF
[!ENDIF!][!//
#define NM_ISDEF_GETSTATEOFNMFUNCTIONTABLE                                                          STD_OFF
[!IF "$g_FtGetUserData = 'true'"!]#define NM_ISDEF_GETUSERDATAOFNMFUNCTIONTABLE                                                       STD_OFF
[!ENDIF!][!//
[!IF "$g_FtReqSyncPnc = 'true'"!]#define NM_ISDEF_REQUESTSYNCHRONIZEDPNCSHUTDOWNOFNMFUNCTIONTABLE                                    STD_OFF
[!ENDIF!][!//
[!IF "$g_FtSetSleepReady = 'true'"!]#define NM_ISDEF_SETSLEEPREADYBITOFNMFUNCTIONTABLE                                                  STD_OFF
[!ENDIF!][!//
[!IF "$g_FtSetUserData = 'true'"!]#define NM_ISDEF_SETUSERDATAOFNMFUNCTIONTABLE                                                       STD_OFF
[!ENDIF!][!//
[!IF "$g_FtDisableCom = 'true'"!]#define NM_ISDEF_DISABLECOMMUNICATIONOFNMFUNCTIONTABLE                                              STD_OFF
[!ENDIF!][!//
[!IF "$g_FtEnableCom = 'true'"!]#define NM_ISDEF_ENABLECOMMUNICATIONOFNMFUNCTIONTABLE                                               STD_OFF
[!ENDIF!][!//
[!IF "$g_FtNetworkRelease = 'true'"!]#define NM_ISDEF_NETWORKRELEASEOFNMFUNCTIONTABLE                                                    STD_OFF
[!ENDIF!][!//
[!IF "$g_FtNetworkRequest = 'true'"!]#define NM_ISDEF_NETWORKREQUESTOFNMFUNCTIONTABLE                                                    STD_OFF
[!ENDIF!][!//
#define NM_ISDEF_PASSIVESTARTUPOFNMFUNCTIONTABLE                                                    STD_OFF
[!IF "$g_FtRepeatMsgReq = 'true'"!]#define NM_ISDEF_REPEATMESSAGEREQUESTOFNMFUNCTIONTABLE                                              STD_OFF
[!ENDIF!][!//
[!IF "$g_FtReqBusSync = 'true'"!]#define NM_ISDEF_REQUESTBUSSYNCHRONIZATIONOFNMFUNCTIONTABLE                                         STD_OFF
[!ENDIF!][!//
[!ENDIF!][!//
#define NM_ISDEF_PCPARTITIONCONFIGIDXOFPARTITIONIDENTIFIERS                                         STD_OFF
#define NM_ISDEF_PARTITIONSNVOFPARTITIONIDENTIFIERS                                                 STD_OFF
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
#define NM_ISDEF_SYSTONMCHIND                                                                       STD_OFF
[!ENDIF!][!//
#define NM_ISDEF_PCPARTITIONCONFIGOFPCCONFIG                                                        STD_ON
#define NM_ISDEF_PARTITIONIDENTIFIERSOFPCCONFIG                                                     STD_ON
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!]#define NM_ISDEF_CARWAKEUPCALLBACKFCTPTROFPCPARTITIONCONFIG                                         STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!]#define NM_ISDEF_CHANNELACTIVETIMEROFPCPARTITIONCONFIG                                              STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!]#define NM_ISDEF_CHANNELCONFIGOFPCPARTITIONCONFIG                                                   STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!]#define NM_ISDEF_CHANNELREQUESTEDOFPCPARTITIONCONFIG                                                STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!]#define NM_ISDEF_CHANNELSTATEOFPCPARTITIONCONFIG                                                    STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!]#define NM_ISDEF_COORDINATORSTATEOFPCPARTITIONCONFIG                                                STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!]#define NM_ISDEF_INITIALIZEDOFPCPARTITIONCONFIG                                                     STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!]#define NM_ISDEF_NMFUNCTIONTABLEOFPCPARTITIONCONFIG                                                 STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!]#define NM_ISDEF_POSTINITIALIZEDOFPCPARTITIONCONFIG                                                 STD_ON
[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!]#define NM_ISDEF_SYSTONMCHINDOFPCPARTITIONCONFIG                                                    STD_ON
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  NmPCEqualsAlwaysToDefines  Nm Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/ 
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
[!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!]#define NM_EQ2_NMSHUTDOWNDELAYTIMEROFCHANNELCONFIG                                                  
[!ENDIF!][!//
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!]#define NM_EQ2_COORDINATORSTATECLUSTERIDXOFCHANNELCONFIG                                            
#define NM_EQ2_COORDINATORSTATECLUSTERUSEDOFCHANNELCONFIG                                           
[!ENDIF!][!//
[!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!]#define NM_EQ2_NMACTIVECOORDINATOROFCHANNELCONFIG                                                   
[!ENDIF!][!//
#define NM_EQ2_NMCHANNELIDOFCHANNELCONFIG                                                           
[!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!]#define NM_EQ2_NMCHANNELSLEEPMASTEROFCHANNELCONFIG                                                  
[!ENDIF!][!//
#define NM_EQ2_NMFUNCTIONTABLEIDXOFCHANNELCONFIG                                                    
[!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!]#define NM_EQ2_NMPASSIVEMODEENABLEDOFCHANNELCONFIG                                                  
[!ENDIF!][!//
[!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!]#define NM_EQ2_NMSTATEREPORTENABLEDOFCHANNELCONFIG                                                  
[!ENDIF!][!//
[!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!]#define NM_EQ2_NMSYNCHRONIZINGNETWORKOFCHANNELCONFIG                                                
[!ENDIF!][!//
#define NM_EQ2_PARTITIONCONFIGIDXOFCHANNELCONFIG                                                    
[!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!]#define NM_EQ2_NMSTATEREPORTSIGNALREFOFCHANNELCONFIG                                                
[!ENDIF!][!//
#define NM_EQ2_PDURXINDICATIONOFCHANNELCONFIG                                                       
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
[!IF "$g_FtCheckRemoteSleep = 'true'"!]#define NM_EQ2_CHECKREMOTESLEEPINDICATIONOFNMFUNCTIONTABLE                                          
[!ENDIF!][!//
[!IF "$g_FtGetLocalNodeId = 'true'"!]#define NM_EQ2_GETLOCALNODEIDENTIFIEROFNMFUNCTIONTABLE                                              
[!ENDIF!][!//
[!IF "$g_FtGetNodeId = 'true'"!]#define NM_EQ2_GETNODEIDENTIFIEROFNMFUNCTIONTABLE                                                   
[!ENDIF!][!//
[!IF "$g_FtGetPduData = 'true'"!]#define NM_EQ2_GETPDUDATAOFNMFUNCTIONTABLE                                                          
[!ENDIF!][!//
#define NM_EQ2_GETSTATEOFNMFUNCTIONTABLE                                                            
[!IF "$g_FtGetUserData = 'true'"!]#define NM_EQ2_GETUSERDATAOFNMFUNCTIONTABLE                                                         
[!ENDIF!][!//
[!IF "$g_FtReqSyncPnc = 'true'"!]#define NM_EQ2_REQUESTSYNCHRONIZEDPNCSHUTDOWNOFNMFUNCTIONTABLE                                      
[!ENDIF!][!//
[!IF "$g_FtSetSleepReady = 'true'"!]#define NM_EQ2_SETSLEEPREADYBITOFNMFUNCTIONTABLE                                                    
[!ENDIF!][!//
[!IF "$g_FtSetUserData = 'true'"!]#define NM_EQ2_SETUSERDATAOFNMFUNCTIONTABLE                                                         
[!ENDIF!][!//
[!IF "$g_FtDisableCom = 'true'"!]#define NM_EQ2_DISABLECOMMUNICATIONOFNMFUNCTIONTABLE                                                
[!ENDIF!][!//
[!IF "$g_FtEnableCom = 'true'"!]#define NM_EQ2_ENABLECOMMUNICATIONOFNMFUNCTIONTABLE                                                 
[!ENDIF!][!//
[!IF "$g_FtNetworkRelease = 'true'"!]#define NM_EQ2_NETWORKRELEASEOFNMFUNCTIONTABLE                                                      
[!ENDIF!][!//
[!IF "$g_FtNetworkRequest = 'true'"!]#define NM_EQ2_NETWORKREQUESTOFNMFUNCTIONTABLE                                                      
[!ENDIF!][!//
#define NM_EQ2_PASSIVESTARTUPOFNMFUNCTIONTABLE                                                      
[!IF "$g_FtRepeatMsgReq = 'true'"!]#define NM_EQ2_REPEATMESSAGEREQUESTOFNMFUNCTIONTABLE                                                
[!ENDIF!][!//
[!IF "$g_FtReqBusSync = 'true'"!]#define NM_EQ2_REQUESTBUSSYNCHRONIZATIONOFNMFUNCTIONTABLE                                           
[!ENDIF!][!//
[!ENDIF!][!//
#define NM_EQ2_PCPARTITIONCONFIGIDXOFPARTITIONIDENTIFIERS                                           
#define NM_EQ2_PARTITIONSNVOFPARTITIONIDENTIFIERS                                                   
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
#define NM_EQ2_SYSTONMCHIND                                                                         
[!ENDIF!][!//
#define NM_EQ2_PCPARTITIONCONFIGOFPCCONFIG                                                          Nm_PCPartitionConfig
#define NM_EQ2_PARTITIONIDENTIFIERSOFPCCONFIG                                                       Nm_PartitionIdentifiers
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_CARWAKEUPCALLBACKFCTPTROFPCPARTITIONCONFIG'", "val" = "'(&(Nm_CarWakeUpCallbackFctPtr))'"!]
[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_CHANNELACTIVETIMEROFPCPARTITIONCONFIG'", "val" = "'Nm_ChannelActiveTimer'"!]
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_CHANNELCONFIGOFPCPARTITIONCONFIG'", "val" = "'Nm_ChannelConfig'"!]
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_CHANNELREQUESTEDOFPCPARTITIONCONFIG'", "val" = "'Nm_ChannelRequested'"!]
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_CHANNELSTATEOFPCPARTITIONCONFIG'", "val" = "'Nm_ChannelState'"!]
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_COORDINATORSTATEOFPCPARTITIONCONFIG'", "val" = "'Nm_CoordinatorState'"!]
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_INITIALIZEDOFPCPARTITIONCONFIG'", "val" = "'(&(Nm_Initialized))'"!]
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_NMFUNCTIONTABLEOFPCPARTITIONCONFIG'", "val" = "'Nm_NmFunctionTable'"!]
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_POSTINITIALIZEDOFPCPARTITIONCONFIG'", "val" = "'Nm_PostInitialized'"!]
[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
[!CALL "Nm_EmitEq2Line", "macroName" = "'NM_EQ2_SYSTONMCHINDOFPCPARTITIONCONFIG'", "val" = "'Nm_SysToNmChInd'"!]
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  NmPCSymbolicInitializationPointers  Nm Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
#define Nm_Config_Ptr                                                                               NULL_PTR  /**< symbolic identifier which shall be used to initialize 'Nm' */
/** 
  \}
*/ 

/** 
  \defgroup  NmPCInitializationSymbols  Nm Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
#define Nm_Config                                                                                   NULL_PTR  /**< symbolic identifier which could be used to initialize 'Nm */
/** 
  \}
*/ 

/** 
  \defgroup  NmPCGeneral  Nm General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
#define NM_CHECK_INIT_POINTER                                                                       STD_OFF  /**< STD_ON if the init pointer shall not be used as NULL_PTR and a check shall validate this. */
#define NM_FINAL_MAGIC_NUMBER                                                                       [!"$g_MagicNumber"!]  /**< the precompile constant to validate the size of the initialization structure at initialization time of Nm */
#define NM_INDIVIDUAL_POSTBUILD                                                                     STD_OFF  /**< the precompile constant to check, that the module is individual postbuildable. The module 'Nm' is not configured to be postbuild capable. */
#define NM_INIT_DATA                                                                                NM_CONST  /**< CompilerMemClassDefine for the initialization data. */
#define NM_INIT_DATA_HASH_CODE                                                                      [!"$g_InitHashCode"!]  /**< the precompile constant to validate the initialization structure at initialization time of Nm with a hashcode. The seed value is '0x201Eu' */
#define NM_USE_ECUM_BSW_ERROR_HOOK                                                                  STD_OFF  /**< STD_ON if the EcuM_BswErrorHook shall be called in the ConfigPtr check. */
#define NM_USE_INIT_POINTER                                                                         STD_OFF  /**< STD_ON if the init pointer Nm shall be used. */
/** 
  \}
*/ 


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  NmLTDataSwitches  Nm Data Switches  (LINK)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!IF "$g_IsLinkTime = 'true'"!][!//
#define NM_LTCONFIG                                                                                 STD_ON
#define NM_LTPARTITIONCONFIGOFLTCONFIG                                                              STD_ON
#define NM_LTPARTITIONCONFIG                                                                        STD_ON
[!ELSE!][!//
#define NM_LTCONFIG                                                                                 STD_OFF  /**< Deactivateable: 'Nm_LTConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define NM_LTPARTITIONCONFIGOFLTCONFIG                                                              STD_OFF  /**< Deactivateable: 'Nm_LTConfig.LTPartitionConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define NM_LTPARTITIONCONFIG                                                                        STD_OFF  /**< Deactivateable: 'Nm_LTPartitionConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
[!ENDIF!][!//
/** 
  \}
*/ 


/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  NmPBDataSwitches  Nm Data Switches  (POST_BUILD)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
#define NM_PBCONFIG                                                                                 STD_OFF  /**< Deactivateable: 'Nm_PBConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define NM_LTCONFIGIDXOFPBCONFIG                                                                    STD_OFF  /**< Deactivateable: 'Nm_PBConfig.LTConfigIdx' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define NM_PBPARTITIONCONFIGOFPBCONFIG                                                              STD_OFF  /**< Deactivateable: 'Nm_PBConfig.PBPartitionConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define NM_PCCONFIGIDXOFPBCONFIG                                                                    STD_OFF  /**< Deactivateable: 'Nm_PBConfig.PCConfigIdx' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define NM_PBPARTITIONCONFIG                                                                        STD_OFF  /**< Deactivateable: 'Nm_PBPartitionConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
/** 
  \}
*/ 



/**********************************************************************************************************************
 *  GLOBAL FUNCTION MACROS
 *********************************************************************************************************************/
/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  NmPCGetConstantDuplicatedRootDataMacros  Nm Get Constant Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated by constance root data elements.
  \{
*/ 
#define Nm_GetPartitionIdentifiersOfPCConfig()                                                      Nm_PartitionIdentifiers  /**< the pointer to Nm_PartitionIdentifiers */
#define Nm_GetSizeOfPartitionIdentifiersOfPCConfig()                                                1u  /**< the number of accomplishable value elements in Nm_PartitionIdentifiers */
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!][!//
#define Nm_GetCarWakeUpCallbackFctPtrOfPCPartitionConfig(partitionIndex)                            (&(Nm_CarWakeUpCallbackFctPtr))  /**< the pointer to Nm_CarWakeUpCallbackFctPtr */
[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
#define Nm_GetChannelActiveTimerOfPCPartitionConfig()                                               Nm_ChannelActiveTimer  /**< the pointer to Nm_ChannelActiveTimer */
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
#define Nm_GetChannelConfigOfPCPartitionConfig()                                                    Nm_ChannelConfig  /**< the pointer to Nm_ChannelConfig */
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
#define Nm_GetChannelRequestedOfPCPartitionConfig()                                                 Nm_ChannelRequested  /**< the pointer to Nm_ChannelRequested */
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_GetChannelStateOfPCPartitionConfig()                                                     Nm_ChannelState  /**< the pointer to Nm_ChannelState */
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_GetCoordinatorStateOfPCPartitionConfig()                                                 Nm_CoordinatorState  /**< the pointer to Nm_CoordinatorState */
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//
#define Nm_GetInitializedOfPCPartitionConfig(partitionIndex)                                        (&(Nm_Initialized))  /**< the pointer to Nm_Initialized */
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
#define Nm_GetNmFunctionTableOfPCPartitionConfig()                                                  Nm_NmFunctionTable  /**< the pointer to Nm_NmFunctionTable */
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_GetPostInitializedOfPCPartitionConfig(partitionIndex)                                    Nm_PostInitialized  /**< the pointer to Nm_PostInitialized */
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
#define Nm_GetSizeOfChannelConfigOfPCPartitionConfig()                                              [!"$g_NmChannelsPc"!]u  /**< the number of accomplishable value elements in Nm_ChannelConfig */
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_GetSizeOfChannelStateOfPCPartitionConfig()                                               [!"$g_NmChannelsPc"!]u  /**< the number of accomplishable value elements in Nm_ChannelState */
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_GetSizeOfCoordinatorStateOfPCPartitionConfig()                                           [!"$g_CoordPc"!]u  /**< the number of accomplishable value elements in Nm_CoordinatorState */
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
#define Nm_GetSizeOfNmFunctionTableOfPCPartitionConfig()                                            [!"$g_FuncTableSize"!]u  /**< the number of accomplishable value elements in Nm_NmFunctionTable */
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_GetSizeOfPostInitializedOfPCPartitionConfig(partitionIndex)                              1u  /**< the number of accomplishable value elements in Nm_PostInitialized */
[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
#define Nm_GetSizeOfSysToNmChIndOfPCPartitionConfig()                                               [!"$g_SysChannelsPc"!]u  /**< the number of accomplishable value elements in Nm_SysToNmChInd */
#define Nm_GetSysToNmChIndOfPCPartitionConfig()                                                     Nm_SysToNmChInd  /**< the pointer to Nm_SysToNmChInd */
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  NmPCGetDataMacros  Nm Get Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/ 
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!][!//
#define Nm_GetCarWakeUpCallbackFctPtr(partitionIndex)                                               ((*(Nm_GetCarWakeUpCallbackFctPtrOfPCPartitionConfig(partitionIndex))))
[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
#define Nm_GetChannelActiveTimer(Index)                                                             (Nm_GetChannelActiveTimerOfPCPartitionConfig()[(Index)])
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
[!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!][!//
#define Nm_GetNmShutdownDelayTimerOfChannelConfig(Index)                                            (Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmShutdownDelayTimerOfChannelConfig)
[!ENDIF!][!//
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!][!//
#define Nm_GetCoordinatorStateClusterIdxOfChannelConfig(Index)                                      (Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].CoordinatorStateClusterIdxOfChannelConfig)
[!ENDIF!][!//
[!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!][!//
#define Nm_IsNmActiveCoordinatorOfChannelConfig(Index)                                              ((Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmActiveCoordinatorOfChannelConfig) != FALSE)
[!ENDIF!][!//
#define Nm_GetNmChannelIdOfChannelConfig(Index)                                                     (Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmChannelIdOfChannelConfig)
[!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!][!//
#define Nm_IsNmChannelSleepMasterOfChannelConfig(Index)                                             ((Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmChannelSleepMasterOfChannelConfig) != FALSE)
[!ENDIF!][!//
#define Nm_GetNmFunctionTableIdxOfChannelConfig(Index)                                              (Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmFunctionTableIdxOfChannelConfig)
[!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!][!//
#define Nm_IsNmPassiveModeEnabledOfChannelConfig(Index)                                             ((Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmPassiveModeEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!][!//
#define Nm_IsNmStateReportEnabledOfChannelConfig(Index)                                             ((Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmStateReportEnabledOfChannelConfig) != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!][!//
#define Nm_IsNmSynchronizingNetworkOfChannelConfig(Index)                                           ((Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmSynchronizingNetworkOfChannelConfig) != FALSE)
[!ENDIF!][!//
#define Nm_GetPartitionConfigIdxOfChannelConfig(Index)                                              (Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].PartitionConfigIdxOfChannelConfig)
[!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!][!//
#define Nm_GetNmStateReportSignalRefOfChannelConfig(Index)                                          (Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].NmStateReportSignalRefOfChannelConfig)
[!ENDIF!][!//
#define Nm_GetPduRxIndicationOfChannelConfig(Index)                                                 (Nm_GetChannelConfigOfPCPartitionConfig()[(Index)].PduRxIndicationOfChannelConfig)
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
#define Nm_GetChannelRequested(Index)                                                               (Nm_GetChannelRequestedOfPCPartitionConfig()[(Index)])
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_GetChannelState(Index)                                                                   (Nm_GetChannelStateOfPCPartitionConfig()[(Index)])
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_GetCoordinatorState(Index)                                                               (Nm_GetCoordinatorStateOfPCPartitionConfig()[(Index)])
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//
#define Nm_IsInitialized(partitionIndex)                                                            (((*(Nm_GetInitializedOfPCPartitionConfig(partitionIndex)))) != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
[!IF "$g_FtCheckRemoteSleep = 'true'"!][!//
#define Nm_GetCheckRemoteSleepIndicationOfNmFunctionTable(Index)                                    (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].CheckRemoteSleepIndicationOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtGetLocalNodeId = 'true'"!][!//
#define Nm_GetGetLocalNodeIdentifierOfNmFunctionTable(Index)                                        (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].GetLocalNodeIdentifierOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtGetNodeId = 'true'"!][!//
#define Nm_GetGetNodeIdentifierOfNmFunctionTable(Index)                                             (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].GetNodeIdentifierOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtGetPduData = 'true'"!][!//
#define Nm_GetGetPduDataOfNmFunctionTable(Index)                                                    (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].GetPduDataOfNmFunctionTable)
[!ENDIF!][!//
#define Nm_GetGetStateOfNmFunctionTable(Index)                                                      (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].GetStateOfNmFunctionTable)
[!IF "$g_FtGetUserData = 'true'"!][!//
#define Nm_GetGetUserDataOfNmFunctionTable(Index)                                                   (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].GetUserDataOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtReqSyncPnc = 'true'"!][!//
#define Nm_GetRequestSynchronizedPncShutdownOfNmFunctionTable(Index)                                (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].RequestSynchronizedPncShutdownOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtSetSleepReady = 'true'"!][!//
#define Nm_GetSetSleepReadyBitOfNmFunctionTable(Index)                                              (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].SetSleepReadyBitOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtSetUserData = 'true'"!][!//
#define Nm_GetSetUserDataOfNmFunctionTable(Index)                                                   (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].SetUserDataOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtDisableCom = 'true'"!][!//
#define Nm_GetDisableCommunicationOfNmFunctionTable(Index)                                          (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].DisableCommunicationOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtEnableCom = 'true'"!][!//
#define Nm_GetEnableCommunicationOfNmFunctionTable(Index)                                           (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].EnableCommunicationOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtNetworkRelease = 'true'"!][!//
#define Nm_GetNetworkReleaseOfNmFunctionTable(Index)                                                (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].NetworkReleaseOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtNetworkRequest = 'true'"!][!//
#define Nm_GetNetworkRequestOfNmFunctionTable(Index)                                                (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].NetworkRequestOfNmFunctionTable)
[!ENDIF!][!//
#define Nm_GetPassiveStartUpOfNmFunctionTable(Index)                                                (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].PassiveStartUpOfNmFunctionTable)
[!IF "$g_FtRepeatMsgReq = 'true'"!][!//
#define Nm_GetRepeatMessageRequestOfNmFunctionTable(Index)                                          (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].RepeatMessageRequestOfNmFunctionTable)
[!ENDIF!][!//
[!IF "$g_FtReqBusSync = 'true'"!][!//
#define Nm_GetRequestBusSynchronizationOfNmFunctionTable(Index)                                     (Nm_GetNmFunctionTableOfPCPartitionConfig()[(Index)].RequestBusSynchronizationOfNmFunctionTable)
[!ENDIF!][!//
[!ENDIF!][!//
#define Nm_GetPCPartitionConfigIdxOfPartitionIdentifiers(Index)                                     (Nm_GetPartitionIdentifiersOfPCConfig()[(Index)].PCPartitionConfigIdxOfPartitionIdentifiers)
#define Nm_GetPartitionSNVOfPartitionIdentifiers(Index)                                             (Nm_GetPartitionIdentifiersOfPCConfig()[(Index)].PartitionSNVOfPartitionIdentifiers)
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_IsPostInitialized(Index, partitionIndex)                                                 ((Nm_GetPostInitializedOfPCPartitionConfig(partitionIndex)[(Index)]) != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
#define Nm_GetSysToNmChInd(Index)                                                                   (Nm_GetSysToNmChIndOfPCPartitionConfig()[(Index)])
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  NmPCGetDeduplicatedDataMacros  Nm Get Deduplicated Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated data elements.
  \{
*/ 
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!][!//
#define Nm_IsCoordinatorStateClusterUsedOfChannelConfig(Index)                                      (((boolean)(Nm_GetCoordinatorStateClusterIdxOfChannelConfig(Index) != NM_NO_COORDINATORSTATECLUSTERIDXOFCHANNELCONFIG)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to Nm_CoordinatorState */
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
#define Nm_GetSizeOfChannelConfig()                                                                 Nm_GetSizeOfChannelConfigOfPCPartitionConfig()
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_GetSizeOfChannelState()                                                                  Nm_GetSizeOfChannelStateOfPCPartitionConfig()
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_GetSizeOfCoordinatorState()                                                              Nm_GetSizeOfCoordinatorStateOfPCPartitionConfig()
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
#define Nm_GetSizeOfNmFunctionTable()                                                               Nm_GetSizeOfNmFunctionTableOfPCPartitionConfig()
[!ENDIF!][!//
#define Nm_GetSizeOfPartitionIdentifiers()                                                          Nm_GetSizeOfPartitionIdentifiersOfPCConfig()
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_GetSizeOfPostInitialized(partitionIndex)                                                 Nm_GetSizeOfPostInitializedOfPCPartitionConfig(partitionIndex)
[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
#define Nm_GetSizeOfSysToNmChInd()                                                                  Nm_GetSizeOfSysToNmChIndOfPCPartitionConfig()
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  NmPCSetDataMacros  Nm Set Data Macros (PRE_COMPILE)
  \brief  These macros can be used to write data.
  \{
*/ 
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
#define Nm_SetChannelActiveTimer(Index, Value)                                                      Nm_GetChannelActiveTimerOfPCPartitionConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
#define Nm_SetChannelRequested(Index, Value)                                                        Nm_GetChannelRequestedOfPCPartitionConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_SetChannelState(Index, Value)                                                            Nm_GetChannelStateOfPCPartitionConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_SetCoordinatorState(Index, Value)                                                        Nm_GetCoordinatorStateOfPCPartitionConfig()[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//
#define Nm_SetInitialized(Value, partitionIndex)                                                    (*(Nm_GetInitializedOfPCPartitionConfig(partitionIndex))) = (Value)
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_SetPostInitialized(Index, Value, partitionIndex)                                         Nm_GetPostInitializedOfPCPartitionConfig(partitionIndex)[(Index)] = (Value)
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  NmPCHasMacros  Nm Has Macros (PRE_COMPILE)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the CONFIGURATION_VARIANT PRE-COMPILE, TRUE or FALSE in the CONFIGURATION_VARIANT POST-BUILD.
  \{
*/ 
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!][!//
#define Nm_HasCarWakeUpCallbackFctPtr(partitionIndex)                                               (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
#define Nm_HasChannelActiveTimer()                                                                  (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
#define Nm_HasChannelConfig()                                                                       (TRUE != FALSE)
[!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!][!//
#define Nm_HasNmShutdownDelayTimerOfChannelConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!][!//
#define Nm_HasCoordinatorStateClusterIdxOfChannelConfig()                                           (TRUE != FALSE)
#define Nm_HasCoordinatorStateClusterUsedOfChannelConfig()                                          (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!][!//
#define Nm_HasNmActiveCoordinatorOfChannelConfig()                                                  (TRUE != FALSE)
[!ENDIF!][!//
#define Nm_HasNmChannelIdOfChannelConfig()                                                          (TRUE != FALSE)
[!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!][!//
#define Nm_HasNmChannelSleepMasterOfChannelConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
#define Nm_HasNmFunctionTableIdxOfChannelConfig()                                                   (TRUE != FALSE)
[!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!][!//
#define Nm_HasNmPassiveModeEnabledOfChannelConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!][!//
#define Nm_HasNmStateReportEnabledOfChannelConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!][!//
#define Nm_HasNmSynchronizingNetworkOfChannelConfig()                                               (TRUE != FALSE)
[!ENDIF!][!//
#define Nm_HasPartitionConfigIdxOfChannelConfig()                                                   (TRUE != FALSE)
[!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!][!//
#define Nm_HasNmStateReportSignalRefOfChannelConfig()                                               (TRUE != FALSE)
[!ENDIF!][!//
#define Nm_HasPduRxIndicationOfChannelConfig()                                                      (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
#define Nm_HasChannelRequested()                                                                    (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_HasChannelState()                                                                        (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_HasCoordinatorState()                                                                    (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//
#define Nm_HasInitialized(partitionIndex)                                                           (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
#define Nm_HasNmFunctionTable()                                                                     (TRUE != FALSE)
[!IF "$g_FtCheckRemoteSleep = 'true'"!]#define Nm_HasCheckRemoteSleepIndicationOfNmFunctionTable()                                         (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtGetLocalNodeId = 'true'"!]#define Nm_HasGetLocalNodeIdentifierOfNmFunctionTable()                                             (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtGetNodeId = 'true'"!]#define Nm_HasGetNodeIdentifierOfNmFunctionTable()                                                  (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtGetPduData = 'true'"!]#define Nm_HasGetPduDataOfNmFunctionTable()                                                         (TRUE != FALSE)
[!ENDIF!][!//
#define Nm_HasGetStateOfNmFunctionTable()                                                           (TRUE != FALSE)
[!IF "$g_FtGetUserData = 'true'"!]#define Nm_HasGetUserDataOfNmFunctionTable()                                                        (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtReqSyncPnc = 'true'"!]#define Nm_HasRequestSynchronizedPncShutdownOfNmFunctionTable()                                     (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtSetSleepReady = 'true'"!]#define Nm_HasSetSleepReadyBitOfNmFunctionTable()                                                   (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtSetUserData = 'true'"!]#define Nm_HasSetUserDataOfNmFunctionTable()                                                        (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtDisableCom = 'true'"!]#define Nm_HasDisableCommunicationOfNmFunctionTable()                                               (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtEnableCom = 'true'"!]#define Nm_HasEnableCommunicationOfNmFunctionTable()                                                (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtNetworkRelease = 'true'"!]#define Nm_HasNetworkReleaseOfNmFunctionTable()                                                     (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtNetworkRequest = 'true'"!]#define Nm_HasNetworkRequestOfNmFunctionTable()                                                     (TRUE != FALSE)
[!ENDIF!][!//
#define Nm_HasPassiveStartUpOfNmFunctionTable()                                                     (TRUE != FALSE)
[!IF "$g_FtRepeatMsgReq = 'true'"!]#define Nm_HasRepeatMessageRequestOfNmFunctionTable()                                               (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_FtReqBusSync = 'true'"!]#define Nm_HasRequestBusSynchronizationOfNmFunctionTable()                                          (TRUE != FALSE)
[!ENDIF!][!//
[!ENDIF!][!//
#define Nm_HasPartitionIdentifiers()                                                                (TRUE != FALSE)
#define Nm_HasPCPartitionConfigIdxOfPartitionIdentifiers()                                          (TRUE != FALSE)
#define Nm_HasPartitionSNVOfPartitionIdentifiers()                                                  (TRUE != FALSE)
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_HasPostInitialized(partitionIndex)                                                       (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
#define Nm_HasSizeOfChannelConfig()                                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_HasSizeOfChannelState()                                                                  (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_HasSizeOfCoordinatorState()                                                              (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
#define Nm_HasSizeOfNmFunctionTable()                                                               (TRUE != FALSE)
[!ENDIF!][!//
#define Nm_HasSizeOfPartitionIdentifiers()                                                          (TRUE != FALSE)
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_HasSizeOfPostInitialized(partitionIndex)                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
#define Nm_HasSizeOfSysToNmChInd()                                                                  (TRUE != FALSE)
#define Nm_HasSysToNmChInd()                                                                        (TRUE != FALSE)
[!ENDIF!][!//
#define Nm_HasPCConfig()                                                                            (TRUE != FALSE)
#define Nm_HasPCPartitionConfigOfPCConfig()                                                         (TRUE != FALSE)
#define Nm_HasPartitionIdentifiersOfPCConfig()                                                      (TRUE != FALSE)
#define Nm_HasSizeOfPartitionIdentifiersOfPCConfig()                                                (TRUE != FALSE)
#define Nm_HasPCPartitionConfig()                                                                   (TRUE != FALSE)
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!][!//
#define Nm_HasCarWakeUpCallbackFctPtrOfPCPartitionConfig(partitionIndex)                            (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
#define Nm_HasChannelActiveTimerOfPCPartitionConfig()                                               (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
#define Nm_HasChannelConfigOfPCPartitionConfig()                                                    (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
#define Nm_HasChannelRequestedOfPCPartitionConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_HasChannelStateOfPCPartitionConfig()                                                     (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_HasCoordinatorStateOfPCPartitionConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//
#define Nm_HasInitializedOfPCPartitionConfig(partitionIndex)                                        (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
#define Nm_HasNmFunctionTableOfPCPartitionConfig()                                                  (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_HasPostInitializedOfPCPartitionConfig(partitionIndex)                                    (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
#define Nm_HasSizeOfChannelConfigOfPCPartitionConfig()                                              (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
#define Nm_HasSizeOfChannelStateOfPCPartitionConfig()                                               (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
#define Nm_HasSizeOfCoordinatorStateOfPCPartitionConfig()                                           (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
#define Nm_HasSizeOfNmFunctionTableOfPCPartitionConfig()                                            (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
#define Nm_HasSizeOfPostInitializedOfPCPartitionConfig(partitionIndex)                              (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
#define Nm_HasSizeOfSysToNmChIndOfPCPartitionConfig()                                               (TRUE != FALSE)
#define Nm_HasSysToNmChIndOfPCPartitionConfig()                                                     (TRUE != FALSE)
[!ENDIF!][!//
/** 
  \}
*/ 

  /* PRQA L:Macros_3453 */
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL ACCESS FUNCTION MACROS
**********************************************************************************************************************/

/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
  /* PRQA L:Macros_3453 */
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL ACCESS FUNCTION MACROS
**********************************************************************************************************************/

/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
  /* PRQA L:Macros_3453 */
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL ACCESS FUNCTION MACROS
**********************************************************************************************************************/
[!IF "$g_PduRxIndPrefixes != '' and $g_OptOneBusNmOnAChannel = 'true'"!][!//
[!VAR "_pduRxCnt" = "num:i(count(text:split($g_PduRxIndPrefixes, '~')))"!][!//
/* PRQA S 3453 [!"$_pduRxCnt"!] */ /* MD_MSR_FctLikeMacro */
[!LOOP "text:split($g_PduRxIndPrefixes, '~')"!][!//
[!IF "$g_MacroLayerEnabled = 'false'"!][!//
#define Nm_[!"."!]_PduRxIndication( nmNetworkHandle, pduInfo ) Nm_BusNmSpecificPduRxIndication( (nmNetworkHandle), (pduInfo) )
[!ELSE!][!//
#define Nm_[!"."!]_PduRxIndication( nmNetworkHandle, pduInfo ) [!"$g_MacroLayerPduRxIndCb"!]( (nmNetworkHandle), (pduInfo) )
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//


/**********************************************************************************************************************
 *  GLOBAL DATA TYPES AND STRUCTURES
 *********************************************************************************************************************/
typedef uint8 Nm_ChannelModeType[NM_NUMBER_OF_CHANNEL_MODES];
typedef uint8 Nm_ChannelBusNmStateType[NM_STATE_NUMBER_OF_STATES];

/* Function Table Types */
typedef P2FUNC ( Std_ReturnType, NM_CODE, Nm_CallBusFuncTypeStandard )( CONST( NetworkHandleType, AUTOMATIC ) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( Std_ReturnType, NM_CODE, Nm_CallBusFuncTypeSetUserData )( CONST( NetworkHandleType, AUTOMATIC ), CONSTP2CONST( uint8, AUTOMATIC, NM_APPL_VAR ) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( Std_ReturnType, NM_CODE, Nm_CallBusFuncTypeGetData )( CONST( NetworkHandleType, AUTOMATIC ), CONSTP2VAR( uint8, AUTOMATIC, NM_APPL_VAR ) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( Std_ReturnType, NM_CODE, Nm_CallBusFuncTypeGetState )( CONST( NetworkHandleType, AUTOMATIC ), CONSTP2VAR( Nm_StateType, AUTOMATIC, NM_APPL_VAR ), CONSTP2VAR( Nm_ModeType, AUTOMATIC, NM_APPL_VAR ) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( Std_ReturnType, NM_CODE, Nm_CallBusFuncTypeSetSleepReady )( CONST( NetworkHandleType, AUTOMATIC ), CONST( uint8, AUTOMATIC) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( Std_ReturnType, NM_CODE, Nm_CallBusFuncTypeRequestSyncPncShutdown )( CONST( NetworkHandleType, AUTOMATIC ), CONST( PNCHandleType, AUTOMATIC) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( void, NM_APPL_CODE, Nm_CallbackFunction )( CONST( NetworkHandleType, AUTOMATIC ) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( void, NM_APPL_CODE, Nm_CallbackFunctionWithPduInfoType )( CONST( NetworkHandleType, AUTOMATIC ), CONSTP2CONST( PduInfoType, AUTOMATIC, AUTOMATIC ) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( void, NM_CODE, Nm_ForwardingFunctionPtrType ) (CONST( NetworkHandleType, AUTOMATIC ) ); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */
typedef P2FUNC ( void, NM_CODE, Nm_ForwardingFunctionPtrBusNmType ) (CONST( NetworkHandleType, AUTOMATIC ), CONST( uint8_least, AUTOMATIC )); /* PRQA S 1336 */ /* MD_NM_Rule8.2 */


/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
/** 
  \defgroup  NmPCSizeOfTypes  Nm SizeOf Types (PRE_COMPILE)
  \brief  These type definitions are used for the SizeOf information.
  \{
*/ 
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_SizeOfChannelConfig */
typedef uint8 Nm_SizeOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_SizeOfChannelState */
typedef uint8 Nm_SizeOfChannelStateType;

[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_SizeOfCoordinatorState */
typedef uint8 Nm_SizeOfCoordinatorStateType;

[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_SizeOfNmFunctionTable */
typedef uint8 Nm_SizeOfNmFunctionTableType;

[!ENDIF!][!//
/**   \brief  value based type definition for Nm_SizeOfPartitionIdentifiers */
typedef uint8 Nm_SizeOfPartitionIdentifiersType;

[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_SizeOfPostInitialized */
typedef uint8 Nm_SizeOfPostInitializedType;

[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_SizeOfSysToNmChInd */
typedef uint8 Nm_SizeOfSysToNmChIndType;

[!ENDIF!][!//
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  NmPCIterableTypes  Nm Iterable Types (PRE_COMPILE)
  \brief  These type definitions are used to iterate over an array with least processor cycles for variable access as possible.
  \{
*/ 
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
/**   \brief  type used to iterate Nm_ChannelConfig */
typedef uint8_least Nm_ChannelConfigIterType;

[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
/**   \brief  type used to iterate Nm_NmFunctionTable */
typedef uint8_least Nm_NmFunctionTableIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate Nm_PartitionIdentifiers */
typedef uint8_least Nm_PartitionIdentifiersIterType;

[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
/**   \brief  type used to iterate Nm_PostInitialized */
typedef uint8_least Nm_PostInitializedIterType;

[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
/**   \brief  type used to iterate Nm_SysToNmChInd */
typedef uint8_least Nm_SysToNmChIndIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate Nm_PCPartitionConfig */
typedef uint8_least Nm_PCPartitionConfigIterType;

/** 
  \}
*/ 

/** 
  \defgroup  NmPCValueTypes  Nm Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_ChannelActiveTimer */
typedef uint32 Nm_ChannelActiveTimerType;

[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
[!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_NmShutdownDelayTimerOfChannelConfig */
typedef uint32 Nm_NmShutdownDelayTimerOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_CoordinatorStateClusterIdxOfChannelConfig */
typedef uint8 Nm_CoordinatorStateClusterIdxOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_NmActiveCoordinatorOfChannelConfig */
typedef boolean Nm_NmActiveCoordinatorOfChannelConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for Nm_NmChannelIdOfChannelConfig */
typedef uint8 Nm_NmChannelIdOfChannelConfigType;

[!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_NmChannelSleepMasterOfChannelConfig */
typedef boolean Nm_NmChannelSleepMasterOfChannelConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for Nm_NmFunctionTableIdxOfChannelConfig */
typedef uint8 Nm_NmFunctionTableIdxOfChannelConfigType;

[!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_NmPassiveModeEnabledOfChannelConfig */
typedef boolean Nm_NmPassiveModeEnabledOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_NmStateReportEnabledOfChannelConfig */
typedef boolean Nm_NmStateReportEnabledOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_NmSynchronizingNetworkOfChannelConfig */
typedef boolean Nm_NmSynchronizingNetworkOfChannelConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for Nm_PartitionConfigIdxOfChannelConfig */
typedef uint8 Nm_PartitionConfigIdxOfChannelConfigType;

[!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_NmStateReportSignalRefOfChannelConfig */
typedef Com_SignalIdType Nm_NmStateReportSignalRefOfChannelConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_ChannelRequested */
typedef uint8 Nm_ChannelRequestedType;

[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_ChannelState */
typedef uint8 Nm_ChannelStateType;

[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_CoordinatorState */
typedef uint8 Nm_CoordinatorStateType;

[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_Initialized */
typedef boolean Nm_InitializedType;

[!ENDIF!][!//
/**   \brief  value based type definition for Nm_PCPartitionConfigIdxOfPartitionIdentifiers */
typedef uint8 Nm_PCPartitionConfigIdxOfPartitionIdentifiersType;

/**   \brief  value based type definition for Nm_PartitionSNVOfPartitionIdentifiers */
typedef uint32 Nm_PartitionSNVOfPartitionIdentifiersType;

[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_PostInitialized */
typedef boolean Nm_PostInitializedType;

[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
/**   \brief  value based type definition for Nm_SysToNmChInd */
typedef uint8 Nm_SysToNmChIndType;

[!ENDIF!][!//
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  NmPCStructTypes  Nm Struct Types (PRE_COMPILE)
  \brief  These type definitions are used for structured data representations.
  \{
*/ 
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
/**   \brief  type used in Nm_ChannelConfig */
typedef struct sNm_ChannelConfigType
{
[!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!][!//
  Nm_NmShutdownDelayTimerOfChannelConfigType NmShutdownDelayTimerOfChannelConfig;
[!ENDIF!][!//
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!][!//
  Nm_CoordinatorStateClusterIdxOfChannelConfigType CoordinatorStateClusterIdxOfChannelConfig;  /**< the index of the 0:1 relation pointing to Nm_CoordinatorState */
[!ENDIF!][!//
[!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!][!//
  Nm_NmActiveCoordinatorOfChannelConfigType NmActiveCoordinatorOfChannelConfig;
[!ENDIF!][!//
  Nm_NmChannelIdOfChannelConfigType NmChannelIdOfChannelConfig;
[!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!][!//
  Nm_NmChannelSleepMasterOfChannelConfigType NmChannelSleepMasterOfChannelConfig;
[!ENDIF!][!//
  Nm_NmFunctionTableIdxOfChannelConfigType NmFunctionTableIdxOfChannelConfig;  /**< the index of the 1:1 relation pointing to Nm_NmFunctionTable */
[!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!][!//
  Nm_NmPassiveModeEnabledOfChannelConfigType NmPassiveModeEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!][!//
  Nm_NmStateReportEnabledOfChannelConfigType NmStateReportEnabledOfChannelConfig;
[!ENDIF!][!//
[!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!][!//
  Nm_NmSynchronizingNetworkOfChannelConfigType NmSynchronizingNetworkOfChannelConfig;
[!ENDIF!][!//
  Nm_PartitionConfigIdxOfChannelConfigType PartitionConfigIdxOfChannelConfig;  /**< the index of the 1:1 relation pointing to Nm_PCPartitionConfig */
[!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!][!//
  Nm_NmStateReportSignalRefOfChannelConfigType NmStateReportSignalRefOfChannelConfig;
[!ENDIF!][!//
  Nm_CallbackFunctionWithPduInfoType PduRxIndicationOfChannelConfig;
} Nm_ChannelConfigType;

[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
/**   \brief  type used in Nm_NmFunctionTable */
typedef struct sNm_NmFunctionTableType
{
[!IF "$g_FtCheckRemoteSleep = 'true'"!][!//
  Nm_CallBusFuncTypeGetData CheckRemoteSleepIndicationOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtGetLocalNodeId = 'true'"!][!//
  Nm_CallBusFuncTypeGetData GetLocalNodeIdentifierOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtGetNodeId = 'true'"!][!//
  Nm_CallBusFuncTypeGetData GetNodeIdentifierOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtGetPduData = 'true'"!][!//
  Nm_CallBusFuncTypeGetData GetPduDataOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtGetUserData = 'true'"!][!//
  Nm_CallBusFuncTypeGetData GetUserDataOfNmFunctionTable;
[!ENDIF!][!//
  Nm_CallBusFuncTypeGetState GetStateOfNmFunctionTable;
[!IF "$g_FtReqSyncPnc = 'true'"!][!//
  Nm_CallBusFuncTypeRequestSyncPncShutdown RequestSynchronizedPncShutdownOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtSetSleepReady = 'true'"!][!//
  Nm_CallBusFuncTypeSetSleepReady SetSleepReadyBitOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtSetUserData = 'true'"!][!//
  Nm_CallBusFuncTypeSetUserData SetUserDataOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtDisableCom = 'true'"!][!//
  Nm_CallBusFuncTypeStandard DisableCommunicationOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtEnableCom = 'true'"!][!//
  Nm_CallBusFuncTypeStandard EnableCommunicationOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtNetworkRelease = 'true'"!][!//
  Nm_CallBusFuncTypeStandard NetworkReleaseOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtNetworkRequest = 'true'"!][!//
  Nm_CallBusFuncTypeStandard NetworkRequestOfNmFunctionTable;
[!ENDIF!][!//
  Nm_CallBusFuncTypeStandard PassiveStartUpOfNmFunctionTable;
[!IF "$g_FtRepeatMsgReq = 'true'"!][!//
  Nm_CallBusFuncTypeStandard RepeatMessageRequestOfNmFunctionTable;
[!ENDIF!][!//
[!IF "$g_FtReqBusSync = 'true'"!][!//
  Nm_CallBusFuncTypeStandard RequestBusSynchronizationOfNmFunctionTable;
[!ENDIF!][!//
} Nm_NmFunctionTableType;

[!ENDIF!][!//
/**   \brief  type used in Nm_PartitionIdentifiers */
typedef struct sNm_PartitionIdentifiersType
{
  Nm_PartitionSNVOfPartitionIdentifiersType PartitionSNVOfPartitionIdentifiers;
  Nm_PCPartitionConfigIdxOfPartitionIdentifiersType PCPartitionConfigIdxOfPartitionIdentifiers;  /**< the index of the 1:1 relation pointing to Nm_PCPartitionConfig */
} Nm_PartitionIdentifiersType;

/** 
  \}
*/ 

/** 
  \defgroup  NmPCRootPointerTypes  Nm Root Pointer Types (PRE_COMPILE)
  \brief  These type definitions are used to point from the config root to symbol instances.
  \{
*/ 
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_CarWakeUpCallbackFctPtr */
typedef P2CONST(Nm_CallbackFunction, TYPEDEF, NM_CONST) Nm_CarWakeUpCallbackFctPtrPtrType;

[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_ChannelActiveTimer */
typedef P2VAR(Nm_ChannelActiveTimerType, TYPEDEF, NM_VAR_NO_INIT) Nm_ChannelActiveTimerPtrType;

[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_ChannelConfig */
typedef P2CONST(Nm_ChannelConfigType, TYPEDEF, NM_CONST) Nm_ChannelConfigPtrType;

[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_ChannelRequested */
typedef P2VAR(Nm_ChannelRequestedType, TYPEDEF, NM_VAR_NO_INIT) Nm_ChannelRequestedPtrType;

[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_ChannelState */
typedef P2VAR(Nm_ChannelStateType, TYPEDEF, NM_VAR_NO_INIT) Nm_ChannelStatePtrType;

[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_CoordinatorState */
typedef P2VAR(Nm_CoordinatorStateType, TYPEDEF, NM_VAR_NO_INIT) Nm_CoordinatorStatePtrType;

[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_Initialized */
typedef P2VAR(Nm_InitializedType, TYPEDEF, NM_VAR_NO_INIT) Nm_InitializedPtrType;

[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_NmFunctionTable */
typedef P2CONST(Nm_NmFunctionTableType, TYPEDEF, NM_CONST) Nm_NmFunctionTablePtrType;

[!ENDIF!][!//
/**   \brief  type used to point to Nm_PartitionIdentifiers */
typedef P2CONST(Nm_PartitionIdentifiersType, TYPEDEF, NM_CONST) Nm_PartitionIdentifiersPtrType;

[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_PostInitialized */
typedef P2VAR(Nm_PostInitializedType, TYPEDEF, NM_VAR_NO_INIT) Nm_PostInitializedPtrType;

[!ENDIF!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//
/**   \brief  type used to point to Nm_SysToNmChInd */
typedef P2CONST(Nm_SysToNmChIndType, TYPEDEF, NM_CONST) Nm_SysToNmChIndPtrType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  NmPCPartitionRootPointer  Nm Partition Root Pointer (PRE_COMPILE)
  \brief  This type definitions are used for partition specific instance.
  \{
*/ 
/**   \brief  type used in Nm_PCPartitionConfig */
typedef struct sNm_PCPartitionConfigType
{
  uint8 Nm_PCPartitionConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
} Nm_PCPartitionConfigType;

/**   \brief  type used to point to Nm_PCPartitionConfig */
typedef P2CONST(Nm_PCPartitionConfigType, TYPEDEF, NM_CONST) Nm_PCPartitionConfigPtrType;

/** 
  \}
*/ 

/** 
  \defgroup  NmPCRootValueTypes  Nm Root Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value representations in root arrays.
  \{
*/ 
/**   \brief  type used in Nm_PCConfig */
typedef struct sNm_PCConfigType
{
  uint8 Nm_PCConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
} Nm_PCConfigType;

typedef Nm_PCConfigType Nm_ConfigType;  /**< A structure type is present for data in each configuration class. This typedef redefines the probably different name to the specified one. */

/** 
  \}
*/ 


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/


/**********************************************************************************************************************
 *  GLOBAL DATA PROTOTYPES
 *********************************************************************************************************************/
/* \trace SPEC-4203, SPEC-4204, SPEC-4205, SPEC-4208 */
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!][!//
/**********************************************************************************************************************
  Nm_CarWakeUpCallbackFctPtr
**********************************************************************************************************************/
/** 
  \var    Nm_CarWakeUpCallbackFctPtr
  \brief  Car Wake Up Callback
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_UNSPECIFIED'"!][!//
extern CONST(Nm_CallbackFunction, NM_CONST) Nm_CarWakeUpCallbackFctPtr;
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_UNSPECIFIED'"!][!//

[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
/**********************************************************************************************************************
  Nm_ChannelConfig
**********************************************************************************************************************/
/** 
  \var    Nm_ChannelConfig
  \brief  Structure for channel specific configuration parameters
  \details
  Element               Description
[!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!]  NmShutdownDelayTimer        
[!ENDIF!][!//
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!]  CoordinatorStateClusterIdx  the index of the 0:1 relation pointing to Nm_CoordinatorState
[!ENDIF!][!//
[!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!]  NmActiveCoordinator         
[!ENDIF!][!//
  NmChannelId       
[!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!]  NmChannelSleepMaster        
[!ENDIF!][!//
  NmFunctionTableIdx    the index of the 1:1 relation pointing to Nm_NmFunctionTable
[!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!]  NmPassiveModeEnabled        
[!ENDIF!][!//
[!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!]  NmStateReportEnabled        
[!ENDIF!][!//
[!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!]  NmSynchronizingNetwork      
[!ENDIF!][!//
  PartitionConfigIdx    the index of the 1:1 relation pointing to Nm_PCPartitionConfig
[!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!]  NmStateReportSignalRef      
[!ENDIF!][!//
  PduRxIndication   
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_UNSPECIFIED'"!][!//
extern CONST(Nm_ChannelConfigType, NM_CONST) Nm_ChannelConfig[[!"$g_NmChannelsPc"!]];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_UNSPECIFIED'"!][!//

[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
/**********************************************************************************************************************
  Nm_NmFunctionTable
**********************************************************************************************************************/
/** 
  \var    Nm_NmFunctionTable
  \details
  Element                   Description
[!IF "$g_FtCheckRemoteSleep = 'true'"!]  CheckRemoteSleepIndication
[!ENDIF!][!//
[!IF "$g_FtGetLocalNodeId = 'true'"!]  GetLocalNodeIdentifier    
[!ENDIF!][!//
[!IF "$g_FtGetNodeId = 'true'"!]  GetNodeIdentifier         
[!ENDIF!][!//
[!IF "$g_FtGetPduData = 'true'"!]  GetPduData                
[!ENDIF!][!//
[!IF "$g_FtGetUserData = 'true'"!]  GetUserData               
[!ENDIF!][!//
  GetState                  
[!IF "$g_FtReqSyncPnc = 'true'"!]  RequestSynchronizedPncShutdown
[!ENDIF!][!//
[!IF "$g_FtSetSleepReady = 'true'"!]  SetSleepReadyBit          
[!ENDIF!][!//
[!IF "$g_FtSetUserData = 'true'"!]  SetUserData               
[!ENDIF!][!//
[!IF "$g_FtDisableCom = 'true'"!]  DisableCommunication      
[!ENDIF!][!//
[!IF "$g_FtEnableCom = 'true'"!]  EnableCommunication       
[!ENDIF!][!//
[!IF "$g_FtNetworkRelease = 'true'"!]  NetworkRelease            
[!ENDIF!][!//
[!IF "$g_FtNetworkRequest = 'true'"!]  NetworkRequest            
[!ENDIF!][!//
  PassiveStartUp            
[!IF "$g_FtRepeatMsgReq = 'true'"!]  RepeatMessageRequest      
[!ENDIF!][!//
[!IF "$g_FtReqBusSync = 'true'"!]  RequestBusSynchronization 
[!ENDIF!][!//
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_UNSPECIFIED'"!][!//
extern CONST(Nm_NmFunctionTableType, NM_CONST) Nm_NmFunctionTable[[!"$g_FuncTableSize"!]];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_UNSPECIFIED'"!][!//

[!ENDIF!][!//
/**********************************************************************************************************************
  Nm_PartitionIdentifiers
**********************************************************************************************************************/
/** 
  \var    Nm_PartitionIdentifiers
  \brief  the partition context in Config
  \details
  Element                 Description
  PartitionSNV        
  PCPartitionConfigIdx    the index of the 1:1 relation pointing to Nm_PCPartitionConfig
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_UNSPECIFIED'"!][!//
extern CONST(Nm_PartitionIdentifiersType, NM_CONST) Nm_PartitionIdentifiers[1];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_UNSPECIFIED'"!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_SysToNmChInd
**********************************************************************************************************************/
/** 
  \var    Nm_SysToNmChInd
  \brief  Channel indirection: System Channel handle to NM channel handle
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_8'"!][!//
extern CONST(Nm_SysToNmChIndType, NM_CONST) Nm_SysToNmChInd[[!"$g_SysChannelsPc"!]];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_ChannelActiveTimer
**********************************************************************************************************************/
/** 
  \var    Nm_ChannelActiveTimer
  \brief  Shutdown Delay Timer for BusNm on channel / Synchronization Point timeout timer
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_32'"!][!//
extern VAR(Nm_ChannelActiveTimerType, NM_VAR_NO_INIT) Nm_ChannelActiveTimer[[!"$g_NmChannelsPc"!]];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_32'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_ChannelRequested
**********************************************************************************************************************/
/** 
  \var    Nm_ChannelRequested
  \brief  Channel Requested State
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
extern VAR(Nm_ChannelRequestedType, NM_VAR_NO_INIT) Nm_ChannelRequested[[!"$g_NmChannelsPc"!]];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_ChannelState
**********************************************************************************************************************/
/** 
  \var    Nm_ChannelState
  \brief  The current channel state
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
extern VAR(Nm_ChannelStateType, NM_VAR_NO_INIT) Nm_ChannelState[[!"$g_NmChannelsPc"!]];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_CoordinatorState
**********************************************************************************************************************/
/** 
  \var    Nm_CoordinatorState
  \brief  Coordinator State
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
extern VAR(Nm_CoordinatorStateType, NM_VAR_NO_INIT) Nm_CoordinatorState[[!"$g_CoordPc"!]];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_Initialized
**********************************************************************************************************************/
/** 
  \var    Nm_Initialized
  \brief  Initialized state
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
extern VAR(Nm_InitializedType, NM_VAR_NO_INIT) Nm_Initialized;
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_PostInitialized
**********************************************************************************************************************/
/** 
  \var    Nm_PostInitialized
  \brief  Post-Initialized state
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
extern VAR(Nm_PostInitializedType, NM_VAR_NO_INIT) Nm_PostInitialized[1];
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/


/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/



#if ( NM_USE_INIT_POINTER == STD_ON )
# define NM_START_SEC_VAR_INIT_UNSPECIFIED
# include "Nm_MemMap.h"    /* PRQA S 5087 */ /* MD_MSR_MemMap */

/* Pointer to Postbuild configuration */
extern P2CONST(Nm_ConfigType, NM_VAR_INIT, NM_CONST) Nm_ConfigPtr;

# define NM_STOP_SEC_VAR_INIT_UNSPECIFIED
# include "Nm_MemMap.h"    /* PRQA S 5087 */ /* MD_MSR_MemMap */
#endif

/**********************************************************************************************************************
 *  GLOBAL FUNCTION PROTOTYPES
 *********************************************************************************************************************/





#endif /* NM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: Nm_Cfg.h
 *********************************************************************************************************************/
