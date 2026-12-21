[!INCLUDE "Dlt_Model.m"!][!//
[!INCLUDE "Dlt_Platform.m"!][!//
/* DLT protocol, feature switches and ComStackLib data layout. */
#if !defined (DLT_CFG_H)
# define DLT_CFG_H
#include "ComStack_Types.h"
[!IF "$timestamp='true' and $measurement='false'"!][!//
#include "Gpt.h"
[!ENDIF!][!//
[!CALL "PlatformDefines"!][!//
#define DLT_AUTOSARVERSION4
#define DLT_CFG_MAJOR_VERSION (10u)
#define DLT_CFG_MINOR_VERSION (1u)
#define DLT_CFG_PATCH_VERSION (0u)
#define DLT_DEV_ERROR_DETECT [!CALL "Std","value"="$detect"!]
#define DLT_DEV_ERROR_REPORT [!CALL "Std","value"="$report"!]
#define DLT_VERSION_INFO_API [!CALL "Std","value"="DltGeneral/DltGeneralVersionInfoApi='true'"!]
#define DLT_PDUR (0u)
#define DLT_XCP (1u)
#define DLT_COM_LAYER DLT_[!"text:toupper(DltGeneral/DltComLayer)"!]
#define DLT_PROTOCOL_VERSION [!CALL "Hex","v"="DltGeneral/DltProtocolVersion","w"="4"!]
#define DLT_DEM_EVENT_FILTERING_ENABLED [!CALL "Std","value"="DltGeneral/DltDemEventFiltering='true'"!]
#define DLT_NUM_NON_VERBOSE_MESSAGES [!"num:i($messageCount+3)"!]u
#define DLT_NUM_DEM_EVENTS [!"$demCount"!]u
#define DLT_DEFAULT_MAX_LOG_LEVEL [!"$level"!]
#define DLT_DEFAULT_TRACE_STATUS [!CALL "Bool","value"="$trace"!]
#define DLT_DEFAULT_LOG_CHANNEL_INDEX [!CALL "Hex","v"="$defaultIndex","w"="4"!]
#define DltNumLogLevelThresholds [!CALL "Coverage","n"="count($thresholds)"!]
#define DltNumTraceStatusAssignments [!CALL "Coverage","n"="count($traces)"!]
#define DltNumSwcs [!CALL "Class","n"="$swcCount"!]
#define DltNumSwcContexts [!CALL "Class","n"="$contextCount"!]
#define DltNumLogChannels [!IF "$pdur='true'"!][!CALL "Class","n"="$channelCount"!][!ELSE!]ZERO[!ENDIF!]
#define DltApplicationAndContextIdCouples [!"$couples"!]
#define DltNonVerboseMessages [!CALL "Class","n"="$messageCount"!]
#define DltTimestampGathering [!IF "$gpt='true'"!]GPT[!ELSEIF "$measurement='true'"!]Callout[!ELSE!]NA[!ENDIF!]
#define DltDebugModeOfLogChannels [!"$debugMode"!]
#define DltLogChannelInitialDebugEventConfig [!IF "$pdur='true'"!][!"$debugInit"!][!ELSE!]CanBeIgnoredForXcp[!ENDIF!]
[!IF "$pdur='true'"!][!//
#define DLT_DET_EVENT 1u
#define DLT_DEM_EVENT 2u
#define DLT_VERBOSE_MSG_EVENT 3u
#define DLT_NON_VERBOSE_MSG_EVENT 4u
#define DLT_RX_DATA_PATH_SUPPORT [!CALL "Std","value"="$rxEnabled"!]
#define DLT_INJECTION_CALL_SUPPORT [!CALL "Std","value"="$injection"!]
#define DLT_NVRAM_SUPPORT [!CALL "Std","value"="$nv"!]
#define DLT_TRAFFIC_SHAPING_SUPPORT [!CALL "Std","value"="$traffic"!]
#define DLT_USE_DEFAULT_API [!CALL "Std","value"="DltGeneral/DltSupportDefaultAPI='true'"!]
[!ELSE!][!//
#define DLT_DET_EVENT (XcpConf_XcpEventChannel_Dlt_EvtDet)
#define DLT_DEM_EVENT (XcpConf_XcpEventChannel_Dlt_EvtDem)
#define DLT_VERBOSE_MSG_EVENT (XcpConf_XcpEventChannel_Dlt_EvtVMsg)
#define DLT_NON_VERBOSE_MSG_EVENT (XcpConf_XcpEventChannel_Dlt_EvtMsg)
#define DLT_RX_DATA_PATH_SUPPORT STD_OFF
#define DLT_INJECTION_CALL_SUPPORT STD_OFF
#define DLT_NVRAM_SUPPORT STD_OFF
#define DLT_TRAFFIC_SHAPING_SUPPORT STD_OFF
#define DLT_USE_DEFAULT_API STD_ON
[!ENDIF!][!//
#define DLT_INITIAL_GLOBAL_STATE DLT_GLOBAL_STATE_[!"DltGeneral/DltInitialGlobalState"!]
#define DLT_IS_DEM_PRESENT [!CALL "Std","value"="count(as:modconf('Dem'))>0"!]
#define DLT_VERBOSE_MSG ((Dlt_MessageOptionsType)0x01u)
#define DLT_NON_VERBOSE_MSG ((Dlt_MessageOptionsType)0x00u)
[!IF "$pdur='true'"!][!//
#define DLT_NUMBER_OF_SWCS [!CALL "Hex","v"="$swcCount","w"="8"!]
#define DLT_DEM_MSG_ID (0x00000001u)
#define DLT_DET_MSG_ID (0x00000002u)
#define DLT_SEND_TRC_MSG_MSG_ID (0x00000003u)
#define DLT_SEND_LOG_MSG_MSG_ID(FilterInfo) (0x00000004u)
#define DLT_PAYLOAD_LENGTH_SCHEDULE 13u
#define DLT_PAYLOAD_LENGTH_ACTIVATE 10u
#define DLT_PAYLOAD_LENGTH_SETEVENT 10u
#define DLT_OS_TRACING_COMMON_INDEX_0_v 0u
#define DLT_OS_TRACING_COMMON_INDEX_1_S 1u
#define DLT_OS_TRACING_COMMON_INDEX_2_T 2u
#define DLT_OS_TRACING_COMMON_INDEX_3_VERSION 3u
#define DLT_OS_TRACING_COMMON_INDEX_4_CORE 4u
#define DLT_OS_TRACING_COMMON_INDEX_5_TYPE 5u
#define DLT_OS_TRACING_SCHEDULE_INDEX_6_FTI_HIGH 6u
#define DLT_OS_TRACING_SCHEDULE_INDEX_7_FTI_LOW 7u
#define DLT_OS_TRACING_SCHEDULE_INDEX_8_FTI_ARTI 8u
#define DLT_OS_TRACING_SCHEDULE_INDEX_9_TTI_HIGH 9u
#define DLT_OS_TRACING_SCHEDULE_INDEX_10_TTI_LOW 10u
#define DLT_OS_TRACING_SCHEDULE_INDEX_11_TTI_ARTI 11u
#define DLT_OS_TRACING_SCHEDULE_INDEX_12_EC 12u
#define DLT_OS_TRACING_ACT_AND_SE_INDEX_6_TI_HIGH 6u
#define DLT_OS_TRACING_ACT_AND_SE_INDEX_7_TI_LOW 7u
#define DLT_OS_TRACING_ACT_AND_SE_INDEX_8_TI_ARTI 8u
#define DLT_OS_TRACING_ACT_AND_SE_INDEX_9_EC 9u
#define DLT_OS_TRACING_MSG_ID_FIRST_BYTE (uint8)('v')
#define DLT_OS_TRACING_MSG_ID_SECOND_BYTE (uint8)('S')
#define DLT_OS_TRACING_MSG_ID_THIRD_BYTE (uint8)('T')
#define DLT_OS_TRACING_MSG_ID_VERSION (uint8)(0x01u)
#define DLT_OS_TRACING_MSG_ID (0x76535401u)
#define DLT_OS_TRACING_NUMBER_OF_TYPES 0x03u
#define DLT_OS_TRACING_TYPE_SCHEDULE 0x01u
#define DLT_OS_TRACING_TYPE_ACTIVATION 0x02u
#define DLT_OS_TRACING_TYPE_SETEVENT 0x03u
#define DLT_OS_TRACING_SESSION_ID (uint32)(0x00000001u)
#define DLT_NUMBER_OF_CORES [!"num:i($osCores)"!]u
#define DLT_ARTI_TASK_ACTIVATE 0x00u
#define DLT_ARTI_TASK_START 0x01u
#define DLT_ARTI_TASK_WAIT 0x02u
#define DLT_ARTI_TASK_RELEASE 0x03u
#define DLT_ARTI_TASK_PREEMPT 0x04u
#define DLT_ARTI_TASK_TERMINATE 0x05u
#define DLT_ARTI_TASK_RESUME 0x06u
#define DLT_ARTI_TASK_CONTINUE 0x07u
#define DLT_ARTI_CAT2ISR_START 0x10u
#define DLT_ARTI_CAT2ISR_STOP 0x11u
#define DLT_ARTI_CAT2ISR_ACTIVATE 0x12u
#define DLT_ARTI_CAT2ISR_PREEMPT 0x13u
#define DLT_ARTI_CAT2ISR_RESUME 0x14u
#define DLT_ARTI_INVALID 0xFFu
#define DLT_TIMESTAMP_SUPPORT [!CALL "Std","value"="$timestamp"!]
[!IF "$timestamp='true' and $gpt='true'"!][!//
#define DLT_GET_TIME_MEASUREMENT_FCT() Gpt_GetTimeElapsed(GptConf_GptChannelConfiguration_[!"as:name(node:ref(DltGeneral/DltGeneralGptChannelRef))"!])
[!ELSEIF "$timestamp='true' and $measurement='true'"!][!//
#define DLT_GET_TIME_MEASUREMENT_FCT() [!"DltGeneral/DltGetMeasurementTimestampFct"!]()
[!ELSE!][!//
#define DLT_GET_TIME_MEASUREMENT_FCT() 0u
[!ENDIF!][!//
#define DLT_SYNC_TIME_SUPPORT [!CALL "Std","value"="$stbm"!]
[!IF "$stbm='true'"!][!//
#define DLT_STBM_TIME_BASE_ID StbMConf_StbMSynchronizedTimeBase_[!"as:name(node:ref(DltGeneral/DltGeneralStbMTimeBaseRef))"!]
#define DLT_SYNC_TIME_COUNTER [!"num:i(ceiling(600000 div $cycle))"!]u
[!ELSE!][!//
#define DLT_STBM_TIME_BASE_ID 0u
[!ENDIF!][!//
#define DLT_OS_SOFTWARE_TRACING [!CALL "Std","value"="DltGeneral/DltOsSoftwareTracing='true'"!]
#define DLT_MESSAGE_BUFFER_SIZE [!"num:i($maxBuffer)"!]
#define DLT_CONTROL_BUFFER_SIZE 256u
#define DLT_CONTROL_MESSAGE_BUFFER_SIZE 6u
#define DLT_RX_BUFFER_SIZE [!CALL "Hex","v"="$rxLength","w"="8"!]
#define DLT_ECU_ID [!CALL "Id","id"="string(DltConfigSet/DltProtocol/DltEcuId/DltEcuIdValueChoice/DltEcuIdValue)"!]
#define DLT_LITTLEENDIAN LOW_BYTE_FIRST
#define DLT_BIGENDIAN HIGH_BYTE_FIRST
#define DLT_HEADER_PAYLOAD_BYTEORDER CPU_BYTE_ORDER
[!ELSE!][!//
#define DLT_DET_MSG_ID (0x00000002u)
#define DLT_SYNC_TIME_SUPPORT STD_OFF
#define DLT_TIMESTAMP_SUPPORT STD_OFF
#define DLT_OS_SOFTWARE_TRACING STD_OFF
[!ENDIF!][!//
#define DLT_HEADER_USE_ECU_ID [!CALL "Std","value"="$pdur='true' and $proto/DltHeaderUseEcuId='true'"!]
#define DLT_HEADER_USE_SESSION_ID [!CALL "Std","value"="$pdur='true' and $proto/DltHeaderUseSessionID='true'"!]
#define DLT_HEADER_USE_TIMESTAMP [!CALL "Std","value"="$pdur='true' and $proto/DltHeaderUseTimestamp='true'"!]
#define DLT_USE_EXT_HEADER_IN_NONVERBOSE_MODE [!CALL "Std","value"="$pdur='true' and $proto/DltUseExtHeaderInNonVerbMode='true'"!]
#define DLT_USE_VERBOSE_MODE [!CALL "Std","value"="$proto/DltUseVerboseMode='true'"!]
#define DLT_MAX_MESSAGE_LENGTH [!"num:i($maxMessage)"!]u
#define DLT_MAX_CTRL_MSG_LEN 256u
#define DLT_NUMBER_OF_EXTERNAL_CORES [!IF "$multi='true'"!][!CALL "Hex","v"="$externalCores","w"="2"!][!ELSE!]0x01u[!ENDIF!]
#define DLT_NUMBER_OF_INTERNAL_CORES [!CALL "Hex","v"="$internalCores","w"="2"!]
#define DLT_NUMBER_OF_OS_APPLICATIONS [!CALL "Hex","v"="$osCount","w"="4"!]
#define DLT_MULTI_PARTITION_SUPPORT [!CALL "Std","value"="$multi"!]
[!IF "$multi='true'"!][!//
#define DLT_COMMON_SHARED_MEMORY 0u
#define DLT_NUMBER_OF_PARTITIONS [!CALL "Hex","v"="$partitionCount","w"="4"!]
#define DLT_VOLATILE volatile
[!FOR "rev" = "0" TO "$partitionCount - 1"!][!//
[!VAR "partitionNo" = "num:i($partitionCount - $rev)"!][!//
[!VAR "partName" = "text:split($partitions,'|')[num:i($partitionNo)]"!][!//
[!LOOP "$osApps"!][!//
[!IF "as:name(.)=$partName"!][!//
[!VAR "owner" = "string(OsAppEcucPartitionRef)"!][!//
#define DLT_SWC_USED_ON_[!"text:toupper($partName)"!]
[!IF "count(as:modconf('Dlt')/DltConfigSet/DltLogOutput/DltLogChannel/*/DltTxPdu/*[DltEcucPartitionRef=$owner])>0"!][!//
#define DLT_LOG_CHANNEL_USED_ON_[!"text:toupper($partName)"!]
[!ENDIF!][!//
[!IF "count(as:modconf('Dlt')/DltConfigSet/DltRxPdu/*[DltEcucPartitionRef=$owner])>0"!][!//
#define DLT_RX_PDU_USED_ON_[!"text:toupper($partName)"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
[!LOOP "$osApps"!][!//
[!IF "node:exists(OsAppEcucPartitionRef) and string(OsAppEcucPartitionRef)=string(as:modconf('Dlt')/DltGeneral/DltDemMasterEcucPartitionRef)"!][!//
#define DLT_DEM_USED_ON_[!"text:toupper(as:name(.))"!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
#define DLT_COMMON_SHARED_MEMORY INVALID_OSAPPLICATION
#define DLT_NUMBER_OF_PARTITIONS 1u
#define DLT_VOLATILE
[!ENDIF!][!//

[!INCLUDE "Dlt_Features.m"!][!//
[!IF "$linkTime='false'"!][!//
#define Dlt_Config_Ptr NULL_PTR
#define Dlt_Config NULL_PTR
#define DLT_CHECK_INIT_POINTER STD_OFF
#define DLT_FINAL_MAGIC_NUMBER 0x001Eu
#define DLT_INDIVIDUAL_POSTBUILD STD_OFF
#define DLT_INIT_DATA DLT_CONST
#define DLT_INIT_DATA_HASH_CODE -1610648389
#define DLT_USE_ECUM_BSW_ERROR_HOOK STD_OFF
#define DLT_USE_INIT_POINTER STD_OFF
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
[!VAR "partNo" = "0"!][!//
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
#define Dlt_PartitionIndexOfCSLFor[!"as:name(.)"!] [!"num:i($partNo)"!]u
[!VAR "partNo" = "$partNo+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
#define Dlt_PartitionIndexOfCSLForDLT_COMMON_SHARED_MEMORY 0u
[!ENDIF!][!//

[!IF "$pdur='true' and $swcCount>0"!][!//
typedef P2FUNC(Std_ReturnType, DLT_CODE, Dlt_SetLogLevelOpFuncType) (
Dlt_ApplicationIDType AppId,
Dlt_ContextIDType ContextId,
Dlt_MessageLogLevelType LogLevel
);
typedef P2FUNC(Std_ReturnType, DLT_CODE, Dlt_SetTraceStatusOpFuncType) (
Dlt_ApplicationIDType AppId,
Dlt_ContextIDType ContextId,
boolean NewTraceInfo
);
typedef P2FUNC(Std_ReturnType, DLT_CODE, Dlt_InjectionCallOpFuncType) (
Dlt_ApplicationIDType AppId,
Dlt_ContextIDType ContextId,
uint32 ServiceId,
uint32 DataLength,
P2CONST(uint8, AUTOMATIC, DLT_CONST) Data);
[!ENDIF!][!//
[!LOOP "$messages"!][!//
#define DltConf_DltNonVerboseMessage_[!"as:name(.)"!] ([!"num:i(DltMessageId)"!]u)
[!ENDLOOP!][!//
[!LOOP "node:order(DltConfigSet/DltRxPdu/*,'SHORT-NAME')"!][!//
#define DltConf_DltRxPdu_[!"as:name(.)"!] [!"num:i(DltRxPduId)"!]u
[!ENDLOOP!][!//
[!LOOP "node:order(DltConfigSet/DltLogOutput/DltLogChannel/*/DltTxPdu/*,'SHORT-NAME')"!][!//
#define DltConf_DltTxPdu_[!"as:name(.)"!] [!"num:i(DltTxPduId)"!]u
[!ENDLOOP!][!//
[!IF "node:exists(DltGeneral/DltUserConfigFile)"!][!//
#include "[!"DltGeneral/DltUserConfigFile"!]"
[!ENDIF!][!//
#endif
