[!INCLUDE "Dlt_Model.m"!][!//
[!INCLUDE "Dlt_Layout.m"!][!//
/* Public declarations and the generated ComStackLib access interface. */
#if !defined (DLT_LCFG_H)
# define DLT_LCFG_H
# include "Dlt_Types.h"
[!IF "$pdur='true'"!][!//
# include "PduR_Cfg.h"
# include "Rte_Type.h"
[!ENDIF!][!//
# include "Os.h"
[!IF "$linkTime='true'"!][!//
#define DLT_FINALMAGICNUMBER STD_OFF
#define DLT_INITDATAHASHCODE STD_OFF
[!ENDIF!][!//
#define DLT_LTCONFIG STD_OFF
[!IF "$linkTime='true'"!][!//
#define DLT_FINALMAGICNUMBEROFLTCONFIG STD_OFF
#define DLT_INITDATAHASHCODEOFLTCONFIG STD_OFF
[!ENDIF!][!//
#define DLT_LTPARTITIONCONFIGOFLTCONFIG STD_OFF
#define DLT_LTPARTITIONCONFIG STD_OFF
[!IF "$linkTime='true'"!][!//
#define Dlt_Config_Ptr NULL_PTR
#define Dlt_Config NULL_PTR
#define DLT_CHECK_INIT_POINTER STD_ON
#define DLT_FINAL_MAGIC_NUMBER 0x001Eu
#define DLT_INDIVIDUAL_POSTBUILD STD_OFF
#define DLT_INIT_DATA DLT_CONST
#define DLT_INIT_DATA_HASH_CODE -1749951130
#define DLT_USE_ECUM_BSW_ERROR_HOOK STD_OFF
#define DLT_USE_INIT_POINTER STD_OFF
[!ENDIF!][!//
#define DLT_LENGTH_OF_LOG_CHANNEL_NAMES [!IF "$pdur='true'"!]([!"num:i(4*$channelCount)"!]u)[!ELSE!]0u[!ENDIF!]
#define DLT_DEM_APPLID_DESC_LENGTH 0x0Au
#define DLT_DEM_CONTEXTID_DESC_LENGTH 0x05u
#define DLT_DET_APPLID_DESC_LENGTH 0x0Au
#define DLT_DET_CONTEXTID_DESC_LENGTH 0x04u
[!IF "$multi='true'"!][!//
#define Dlt_GetContextRamOfPCPartitionConfig(partitionIndex) Dlt_GetPCPartitionConfigOfPCConfig()[(partitionIndex)].ContextRamOfPCPartitionConfig
#define Dlt_GetInitializedOfPCPartitionConfig(partitionIndex) Dlt_GetPCPartitionConfigOfPCConfig()[(partitionIndex)].InitializedOfPCPartitionConfig
#define Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex) Dlt_GetPCPartitionConfigOfPCConfig()[(partitionIndex)].LogChanInfoRamOfPCPartitionConfig
#define Dlt_GetLogChanInfoRomOfPCPartitionConfig(partitionIndex) Dlt_GetPCPartitionConfigOfPCConfig()[(partitionIndex)].LogChanInfoRomOfPCPartitionConfig
#define Dlt_GetRxPduOfPCPartitionConfig(partitionIndex) Dlt_GetPCPartitionConfigOfPCConfig()[(partitionIndex)].RxPduOfPCPartitionConfig
#define Dlt_GetSessionOfPCPartitionConfig(partitionIndex) Dlt_GetPCPartitionConfigOfPCConfig()[(partitionIndex)].SessionOfPCPartitionConfig
[!IF "$partitionCount>1"!][!//
#define Dlt_GetSizeOfRxPduOfPCPartitionConfig(partitionIndex) Dlt_GetPCPartitionConfigOfPCConfig()[(partitionIndex)].SizeOfRxPduOfPCPartitionConfig
[!ENDIF!][!//
#define Dlt_GetSwcCallbackOfPCPartitionConfig(partitionIndex) Dlt_GetPCPartitionConfigOfPCConfig()[(partitionIndex)].SwcCallbackOfPCPartitionConfig
#define Dlt_GetPCPartitionConfigOfPCConfig() Dlt_PCPartitionConfig
[!ENDIF!][!//
#define Dlt_GetPartitionIdentifiersOfPCConfig() Dlt_PartitionIdentifiers
#define Dlt_GetSizeOfPartitionIdentifiersOfPCConfig() [!"num:i($partitionCount)"!]u
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_GetContextRamOfPCPartitionConfig(partitionIndex) Dlt_ContextRam.raw
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetBufOvflwHdlgOfPCPartitionConfig() Dlt_BufOvflwHdlg
[!ENDIF!][!//
#define Dlt_GetDefaultMaxLogLevelOfPCPartitionConfig(partitionIndex) [!CALL "Level","level"="$level"!]
#define Dlt_IsDefaultTraceStatusOfPCPartitionConfig(partitionIndex) ((([!CALL "Bool","value"="$trace"!])) != FALSE)
[!IF "$multi='true'"!][!//
#define Dlt_GetDemOfPCPartitionConfig() Dlt_Dem
[!ENDIF!][!//
#define Dlt_GetDltMainFunctionCycleTimeOfPCPartitionConfig(partitionIndex) [!"num:i($cycle)"!]u
[!IF "$multi='true'"!][!//
#define Dlt_GetExtCoreIdOfPCPartitionConfig() Dlt_ExtCoreId
[!ENDIF!][!//
#define Dlt_IsHeaderUseEcuIdOfPCPartitionConfig(partitionIndex) ((([!CALL "Bool","value"="$proto/DltHeaderUseEcuId='true'"!])) != FALSE)
#define Dlt_IsHeaderUseSessionIdOfPCPartitionConfig(partitionIndex) ((([!CALL "Bool","value"="$proto/DltHeaderUseSessionID='true'"!])) != FALSE)
#define Dlt_IsHeaderUseTimestampOfPCPartitionConfig(partitionIndex) ((([!CALL "Bool","value"="$proto/DltHeaderUseTimestamp='true'"!])) != FALSE)
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex) Dlt_LogChanInfoRam.raw
#define Dlt_GetLogChanInfoRomOfPCPartitionConfig(partitionIndex) Dlt_LogChanInfoRom
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetLogChannelIndOfPCPartitionConfig() Dlt_LogChannelInd
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetLogChannelOfPCPartitionConfig() Dlt_LogChannel
[!ENDIF!][!//
#define Dlt_GetMaxBufferSizeOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$maxBuffer","max"="$maxBuffer"!]
#define Dlt_GetMaxNumberOfApplicationsOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$maxApps","max"="$maxApps"!]
#define Dlt_GetMaxNumberOfContextsPerApplicationOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$maxContexts","max"="$maxContexts"!]
#define Dlt_GetNumberOfAllValidAndInvalidLogChannelsOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$channelCount","max"="$channelCount"!]
#define Dlt_GetNumberOfAllValidAndInvalidSwcContextsOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$contextCount","max"="$contextCount"!]
#define Dlt_GetNumberOfAllValidAndInvalidSwcsOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$swcCount","max"="$swcCount"!]
#define Dlt_GetNumberOfAllValidLogChannelsOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$channelCount","max"="$channelCount"!]
#define Dlt_GetNumberOfAllValidSwcContextsOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$contextCount","max"="$contextCount"!]
#define Dlt_GetNumberOfAllValidSwcsOfPCPartitionConfig(partitionIndex) [!CALL "SizedHex","v"="$swcCount","max"="$swcCount"!]
[!IF "$nv='true'"!][!//
#define Dlt_GetNvDataSnvOfPCPartitionConfig(partitionIndex) NvMConf_NvMBlockDescriptor_[!"as:name(node:ref(DltGeneral/DltGeneralNvRamRef))"!]
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetOsAppId2PartIdxOfPCPartitionConfig() Dlt_OsAppId2PartIdx
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetOsApplicationOfPCPartitionConfig() Dlt_OsApplication
[!ENDIF!][!//
[!IF "$rxEnabled='true' and $multi='false'"!][!//
#define Dlt_GetRxPduOfPCPartitionConfig(partitionIndex) Dlt_RxPdu
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_GetRxSnv2RxPduOfPCPartitionConfig() Dlt_RxSnv2RxPdu
[!ENDIF!][!//
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_GetSessionOfPCPartitionConfig(partitionIndex) Dlt_Session
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetSizeOfBufOvflwHdlgOfPCPartitionConfig() 1u
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfContextRamOfPCPartitionConfig(partitionIndex) 1u
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetSizeOfDemOfPCPartitionConfig() 1u
#define Dlt_GetSizeOfExtCoreIdOfPCPartitionConfig() [!"num:i($externalCores)"!]u
#define Dlt_GetSizeOfInitializedOfPCPartitionConfig(partitionIndex) 1u
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfLogChanInfoRamOfPCPartitionConfig(partitionIndex) [!"num:i($maxLocalChannels)"!]u
#define Dlt_GetSizeOfLogChanInfoRomOfPCPartitionConfig(partitionIndex) [!"num:i($maxLocalChannels)"!]u
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetSizeOfLogChannelIndOfPCPartitionConfig() [!"num:i($mapSize)"!]u
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfLogChannelOfPCPartitionConfig() [!"num:i($channelCount)"!]u
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetSizeOfOsAppId2PartIdxOfPCPartitionConfig() [!"num:i($partitionCount)"!]u
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfOsApplicationOfPCPartitionConfig() [!"num:i($osRows)"!]u
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
[!IF "$partitionCount=1"!][!//
#define Dlt_GetSizeOfRxPduOfPCPartitionConfig(partitionIndex) [!"num:i($rxCount)"!]u
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_GetSizeOfRxSnv2RxPduOfPCPartitionConfig() [!"num:i($rxCount)"!]u
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfSessionOfPCPartitionConfig(partitionIndex) [!"num:i($maxLocalSwcs)"!]u
#define Dlt_GetSizeOfSwcCallbackOfPCPartitionConfig(partitionIndex) [!"num:i($maxLocalSwcs)"!]u
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetSizeOfSwcContextOfPCPartitionConfig() [!"num:i($contextCount)"!]u
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfSwcOfPCPartitionConfig() [!"num:i($swcCount)"!]u
[!ENDIF!][!//
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_GetSwcCallbackOfPCPartitionConfig(partitionIndex) Dlt_SwcCallback
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetSwcContextOfPCPartitionConfig() Dlt_SwcContext
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSwcOfPCPartitionConfig() Dlt_Swc
[!ENDIF!][!//
#define Dlt_IsUseExtendedHeaderInNonVerboseModeOfPCPartitionConfig(partitionIndex) ((([!CALL "Bool","value"="$proto/DltUseExtHeaderInNonVerbMode='true'"!])) != FALSE)
#define Dlt_IsUseVerboseModeOfPCPartitionConfig(partitionIndex) ((([!CALL "Bool","value"="$proto/DltUseVerboseMode='true'"!])) != FALSE)
[!IF "$multi='true'"!][!//
#define Dlt_GetOsAppId2PartIdxIdxOfBufOvflwHdlg(Index) (Dlt_GetBufOvflwHdlgOfPCPartitionConfig()[(Index)].OsAppId2PartIdxIdxOfBufOvflwHdlg)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetLogInfoOfContextRam(Index, partitionIndex) (Dlt_GetContextRamOfPCPartitionConfig(partitionIndex)[(Index)].LogInfoOfContextRam)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetOsAppId2PartIdxIdxOfDem(Index) (Dlt_GetDemOfPCPartitionConfig()[(Index)].OsAppId2PartIdxIdxOfDem)
#define Dlt_GetOsApplicationIdxOfExtCoreId(Index) (Dlt_GetExtCoreIdOfPCPartitionConfig()[(Index)].OsApplicationIdxOfExtCoreId)
#define Dlt_IsInitialized(Index, partitionIndex) ((Dlt_GetInitializedOfPCPartitionConfig(partitionIndex)[(Index)]) != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetIdOfLogChanInfoRam(Index, partitionIndex) (Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex)[(Index)].IdOfLogChanInfoRam)
#define Dlt_GetThresholdOfLogChanInfoRam(Index, partitionIndex) (Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex)[(Index)].ThresholdOfLogChanInfoRam)
#define Dlt_IsTraceStatusOfLogChanInfoRam(Index, partitionIndex) ((Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex)[(Index)].TraceStatusOfLogChanInfoRam) != FALSE)
#define Dlt_GetLogChannelIdxOfLogChanInfoRom(Index, partitionIndex) (Dlt_GetLogChanInfoRomOfPCPartitionConfig(partitionIndex)[(Index)].LogChannelIdxOfLogChanInfoRom)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetOsApplicationIdxOfLogChanInfoRom(Index, partitionIndex) (Dlt_GetLogChanInfoRomOfPCPartitionConfig(partitionIndex)[(Index)].OsApplicationIdxOfLogChanInfoRom)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetDebugModeOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].DebugModeOfLogChannel)
#define Dlt_GetInitialDebugEventStateOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].InitialDebugEventStateOfLogChannel)
#define Dlt_GetLogChanInfoRomIdxOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChanInfoRomIdxOfLogChannel)
#define Dlt_GetLogChanInfoRomPartitionIdxOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChanInfoRomPartitionIdxOfLogChannel)
#define Dlt_GetLogChannelBufferOverflowTimerOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelBufferOverflowTimerOfLogChannel)
#define Dlt_GetLogChannelBufferSizeOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelBufferSizeOfLogChannel)
#define Dlt_GetLogChannelIdOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelIdOfLogChannel)
#define Dlt_GetLogChannelMaxMessageLengthOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelMaxMessageLengthOfLogChannel)
#define Dlt_GetLogChannelMaxNumberOfRetriesOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelMaxNumberOfRetriesOfLogChannel)
#define Dlt_GetLogChannelThresholdOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelThresholdOfLogChannel)
#define Dlt_IsLogChannelTraceStatusOfLogChannel(Index) ((Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelTraceStatusOfLogChannel) != FALSE)
#define Dlt_GetLogChannelTxPduSNVOfDltOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelTxPduSNVOfDltOfLogChannel)
#define Dlt_GetLogChannelTxPduSNVOfPduROfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LogChannelTxPduSNVOfPduROfLogChannel)
#define Dlt_GetLowerLayerBufferSizeOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].LowerLayerBufferSizeOfLogChannel)
#define Dlt_GetMaxBytesPerMainFunctionToTransmitOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].MaxBytesPerMainFunctionToTransmitOfLogChannel)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetOsAppId2PartIdxIdxOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].OsAppId2PartIdxIdxOfLogChannel)
#define Dlt_GetOsApplicationIdxOfLogChannel(Index) (Dlt_GetLogChannelOfPCPartitionConfig()[(Index)].OsApplicationIdxOfLogChannel)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetLogChannelInd(Index) (Dlt_GetLogChannelIndOfPCPartitionConfig()[(Index)])
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetInitializedIdxOfOsAppId2PartIdx(Index) (Dlt_GetOsAppId2PartIdxOfPCPartitionConfig()[(Index)].InitializedIdxOfOsAppId2PartIdx)
#define Dlt_GetInitializedPartitionIdxOfOsAppId2PartIdx(Index) (Dlt_GetOsAppId2PartIdxOfPCPartitionConfig()[(Index)].InitializedPartitionIdxOfOsAppId2PartIdx)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetExternalCoreIdOfOsApplication(Index) (Dlt_GetOsApplicationOfPCPartitionConfig()[(Index)].ExternalCoreIdOfOsApplication)
#define Dlt_GetInternalCoreIdOfOsApplication(Index) (Dlt_GetOsApplicationOfPCPartitionConfig()[(Index)].InternalCoreIdOfOsApplication)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetOsAppId2PartIdxIdxOfOsApplication(Index) (Dlt_GetOsApplicationOfPCPartitionConfig()[(Index)].OsAppId2PartIdxIdxOfOsApplication)
[!ENDIF!][!//
#define Dlt_GetPCPartitionConfigIdxOfPartitionIdentifiers(Index) (Dlt_GetPartitionIdentifiersOfPCConfig()[(Index)].PCPartitionConfigIdxOfPartitionIdentifiers)
#define Dlt_GetPartitionSNVOfPartitionIdentifiers(Index) (Dlt_GetPartitionIdentifiersOfPCConfig()[(Index)].PartitionSNVOfPartitionIdentifiers)
[!IF "$multi='true'"!][!//
#define Dlt_GetExternalCoreOfRxPdu(Index, partitionIndex) (Dlt_GetRxPduOfPCPartitionConfig(partitionIndex)[(Index)].ExternalCoreOfRxPdu)
#define Dlt_GetInternalCoreOfRxPdu(Index, partitionIndex) (Dlt_GetRxPduOfPCPartitionConfig(partitionIndex)[(Index)].InternalCoreOfRxPdu)
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_GetLowerLayerRxBufferSizeOfRxPdu(Index, partitionIndex) (Dlt_GetRxPduOfPCPartitionConfig(partitionIndex)[(Index)].LowerLayerRxBufferSizeOfRxPdu)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetOsAppId2PartIdxIdxOfRxPdu(Index, partitionIndex) (Dlt_GetRxPduOfPCPartitionConfig(partitionIndex)[(Index)].OsAppId2PartIdxIdxOfRxPdu)
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_GetRxPduSNVOfDltOfRxPdu(Index, partitionIndex) (Dlt_GetRxPduOfPCPartitionConfig(partitionIndex)[(Index)].RxPduSNVOfDltOfRxPdu)
#define Dlt_GetRxSnvHdlIdxOfRxSnv2RxPdu(Index) (Dlt_GetRxSnv2RxPduOfPCPartitionConfig()[(Index)].RxSnvHdlIdxOfRxSnv2RxPdu)
#define Dlt_GetRxSnvHdlPartitionIdxOfRxSnv2RxPdu(Index) (Dlt_GetRxSnv2RxPduOfPCPartitionConfig()[(Index)].RxSnvHdlPartitionIdxOfRxSnv2RxPdu)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetIdOfSession(Index, partitionIndex) (Dlt_GetSessionOfPCPartitionConfig(partitionIndex)[(Index)].IdOfSession)
#define Dlt_GetSwcCallbackIdxOfSession(Index, partitionIndex) (Dlt_GetSessionOfPCPartitionConfig(partitionIndex)[(Index)].SwcCallbackIdxOfSession)
#define Dlt_GetSwcIdxOfSession(Index, partitionIndex) (Dlt_GetSessionOfPCPartitionConfig(partitionIndex)[(Index)].SwcIdxOfSession)
#define Dlt_GetNumberOfSwcContextsOfSwc(Index) (Dlt_GetSwcOfPCPartitionConfig()[(Index)].NumberOfSwcContextsOfSwc)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetOsAppId2PartIdxIdxOfSwc(Index) (Dlt_GetSwcOfPCPartitionConfig()[(Index)].OsAppId2PartIdxIdxOfSwc)
#define Dlt_GetOsApplicationIdxOfSwc(Index) (Dlt_GetSwcOfPCPartitionConfig()[(Index)].OsApplicationIdxOfSwc)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSessionIdxOfSwc(Index) (Dlt_GetSwcOfPCPartitionConfig()[(Index)].SessionIdxOfSwc)
#define Dlt_GetSessionPartitionIdxOfSwc(Index) (Dlt_GetSwcOfPCPartitionConfig()[(Index)].SessionPartitionIdxOfSwc)
#define Dlt_IsSupportLogLevelAndTraceStatusChangeNotificationOfSwc(Index) ((Dlt_GetSwcOfPCPartitionConfig()[(Index)].SupportLogLevelAndTraceStatusChangeNotificationOfSwc) != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetSwcContextEndIdxOfSwc(Index) (Dlt_GetSwcOfPCPartitionConfig()[(Index)].SwcContextEndIdxOfSwc)
#define Dlt_GetSwcContextLengthOfSwc(Index) (Dlt_GetSwcOfPCPartitionConfig()[(Index)].SwcContextLengthOfSwc)
#define Dlt_GetSwcContextStartIdxOfSwc(Index) (Dlt_GetSwcOfPCPartitionConfig()[(Index)].SwcContextStartIdxOfSwc)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetChangedLogLevelOfSwcCallback(Index, partitionIndex) (Dlt_GetSwcCallbackOfPCPartitionConfig(partitionIndex)[(Index)].ChangedLogLevelOfSwcCallback)
#define Dlt_GetChangedTraceStatusOfSwcCallback(Index, partitionIndex) (Dlt_GetSwcCallbackOfPCPartitionConfig(partitionIndex)[(Index)].ChangedTraceStatusOfSwcCallback)
#define Dlt_GetInjectionCallOfSwcCallback(Index, partitionIndex) (Dlt_GetSwcCallbackOfPCPartitionConfig(partitionIndex)[(Index)].InjectionCallOfSwcCallback)
#define Dlt_GetSwcIdxOfSwcCallback(Index, partitionIndex) (Dlt_GetSwcCallbackOfPCPartitionConfig(partitionIndex)[(Index)].SwcIdxOfSwcCallback)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetApplicationIdOfSwcContext(Index) (Dlt_GetSwcContextOfPCPartitionConfig()[(Index)].ApplicationIdOfSwcContext)
#define Dlt_GetContextIdOfSwcContext(Index) (Dlt_GetSwcContextOfPCPartitionConfig()[(Index)].ContextIdOfSwcContext)
#define Dlt_GetLogChannelIndEndIdxOfSwcContext(Index) (Dlt_GetSwcContextOfPCPartitionConfig()[(Index)].LogChannelIndEndIdxOfSwcContext)
#define Dlt_GetLogChannelIndStartIdxOfSwcContext(Index) (Dlt_GetSwcContextOfPCPartitionConfig()[(Index)].LogChannelIndStartIdxOfSwcContext)
#define Dlt_GetSwcIdxOfSwcContext(Index) (Dlt_GetSwcContextOfPCPartitionConfig()[(Index)].SwcIdxOfSwcContext)
#define Dlt_GetThresholdOfSwcContext(Index) (Dlt_GetSwcContextOfPCPartitionConfig()[(Index)].ThresholdOfSwcContext)
#define Dlt_IsTraceStatusOfSwcContext(Index) ((Dlt_GetSwcContextOfPCPartitionConfig()[(Index)].TraceStatusOfSwcContext) != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_IsOsAppId2PartIdxUsedOfBufOvflwHdlg(Index) (((boolean)(Dlt_GetOsAppId2PartIdxIdxOfBufOvflwHdlg(Index) != DLT_NO_OSAPPID2PARTIDXIDXOFBUFOVFLWHDLG)) != FALSE)
[!ENDIF!][!//
#define Dlt_GetDefaultMaxLogLevel(partitionIndex) Dlt_GetDefaultMaxLogLevelOfPCPartitionConfig(partitionIndex)
#define Dlt_IsDefaultTraceStatus(partitionIndex) Dlt_IsDefaultTraceStatusOfPCPartitionConfig(partitionIndex)
[!IF "$multi='true'"!][!//
#define Dlt_IsOsAppId2PartIdxUsedOfDem(Index) (((boolean)(Dlt_GetOsAppId2PartIdxIdxOfDem(Index) != DLT_NO_OSAPPID2PARTIDXIDXOFDEM)) != FALSE)
[!ENDIF!][!//
#define Dlt_GetDltMainFunctionCycleTime(partitionIndex) Dlt_GetDltMainFunctionCycleTimeOfPCPartitionConfig(partitionIndex)
[!IF "$multi='true'"!][!//
#define Dlt_IsOsApplicationUsedOfExtCoreId(Index) (((boolean)(Dlt_GetOsApplicationIdxOfExtCoreId(Index) != DLT_NO_OSAPPLICATIONIDXOFEXTCOREID)) != FALSE)
[!ENDIF!][!//
#define Dlt_IsHeaderUseEcuId(partitionIndex) Dlt_IsHeaderUseEcuIdOfPCPartitionConfig(partitionIndex)
#define Dlt_IsHeaderUseSessionId(partitionIndex) Dlt_IsHeaderUseSessionIdOfPCPartitionConfig(partitionIndex)
#define Dlt_IsHeaderUseTimestamp(partitionIndex) Dlt_IsHeaderUseTimestampOfPCPartitionConfig(partitionIndex)
#define Dlt_GetMaxBufferSize(partitionIndex) Dlt_GetMaxBufferSizeOfPCPartitionConfig(partitionIndex)
#define Dlt_GetMaxNumberOfApplications(partitionIndex) Dlt_GetMaxNumberOfApplicationsOfPCPartitionConfig(partitionIndex)
#define Dlt_GetMaxNumberOfContextsPerApplication(partitionIndex) Dlt_GetMaxNumberOfContextsPerApplicationOfPCPartitionConfig(partitionIndex)
#define Dlt_GetNumberOfAllValidAndInvalidLogChannels(partitionIndex) Dlt_GetNumberOfAllValidAndInvalidLogChannelsOfPCPartitionConfig(partitionIndex)
#define Dlt_GetNumberOfAllValidAndInvalidSwcContexts(partitionIndex) Dlt_GetNumberOfAllValidAndInvalidSwcContextsOfPCPartitionConfig(partitionIndex)
#define Dlt_GetNumberOfAllValidAndInvalidSwcs(partitionIndex) Dlt_GetNumberOfAllValidAndInvalidSwcsOfPCPartitionConfig(partitionIndex)
#define Dlt_GetNumberOfAllValidLogChannels(partitionIndex) Dlt_GetNumberOfAllValidLogChannelsOfPCPartitionConfig(partitionIndex)
#define Dlt_GetNumberOfAllValidSwcContexts(partitionIndex) Dlt_GetNumberOfAllValidSwcContextsOfPCPartitionConfig(partitionIndex)
#define Dlt_GetNumberOfAllValidSwcs(partitionIndex) Dlt_GetNumberOfAllValidSwcsOfPCPartitionConfig(partitionIndex)
[!IF "$nv='true'"!][!//
#define Dlt_GetNvDataSnv(partitionIndex) Dlt_GetNvDataSnvOfPCPartitionConfig(partitionIndex)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_IsOsAppId2PartIdxUsedOfOsApplication(Index) (((boolean)(Dlt_GetOsAppId2PartIdxIdxOfOsApplication(Index) != DLT_NO_OSAPPID2PARTIDXIDXOFOSAPPLICATION)) != FALSE)
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_IsRxSnvHdlUsedOfRxSnv2RxPdu(Index) (((boolean)(Dlt_GetRxSnvHdlIdxOfRxSnv2RxPdu(Index) != DLT_NO_RXSNVHDLIDXOFRXSNV2RXPDU)) != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetSizeOfBufOvflwHdlg() Dlt_GetSizeOfBufOvflwHdlgOfPCPartitionConfig()
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfContextRam(partitionIndex) Dlt_GetSizeOfContextRamOfPCPartitionConfig(partitionIndex)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetSizeOfDem() Dlt_GetSizeOfDemOfPCPartitionConfig()
#define Dlt_GetSizeOfExtCoreId() Dlt_GetSizeOfExtCoreIdOfPCPartitionConfig()
#define Dlt_GetSizeOfInitialized(partitionIndex) Dlt_GetSizeOfInitializedOfPCPartitionConfig(partitionIndex)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfLogChanInfoRam(partitionIndex) Dlt_GetSizeOfLogChanInfoRamOfPCPartitionConfig(partitionIndex)
#define Dlt_GetSizeOfLogChanInfoRom(partitionIndex) Dlt_GetSizeOfLogChanInfoRomOfPCPartitionConfig(partitionIndex)
#define Dlt_GetSizeOfLogChannel() Dlt_GetSizeOfLogChannelOfPCPartitionConfig()
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetSizeOfLogChannelInd() Dlt_GetSizeOfLogChannelIndOfPCPartitionConfig()
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetSizeOfOsAppId2PartIdx() Dlt_GetSizeOfOsAppId2PartIdxOfPCPartitionConfig()
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfOsApplication() Dlt_GetSizeOfOsApplicationOfPCPartitionConfig()
[!ENDIF!][!//
#define Dlt_GetSizeOfPartitionIdentifiers() Dlt_GetSizeOfPartitionIdentifiersOfPCConfig()
[!IF "$rxEnabled='true'"!][!//
#define Dlt_GetSizeOfRxPdu(partitionIndex) Dlt_GetSizeOfRxPduOfPCPartitionConfig(partitionIndex)
#define Dlt_GetSizeOfRxSnv2RxPdu() Dlt_GetSizeOfRxSnv2RxPduOfPCPartitionConfig()
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_GetSizeOfSession(partitionIndex) Dlt_GetSizeOfSessionOfPCPartitionConfig(partitionIndex)
#define Dlt_GetSizeOfSwc() Dlt_GetSizeOfSwcOfPCPartitionConfig()
#define Dlt_GetSizeOfSwcCallback(partitionIndex) Dlt_GetSizeOfSwcCallbackOfPCPartitionConfig(partitionIndex)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_GetSizeOfSwcContext() Dlt_GetSizeOfSwcContextOfPCPartitionConfig()
#define Dlt_IsSwcContextUsedOfSwc(Index) (((boolean)(Dlt_GetSwcContextLengthOfSwc(Index) != 0u)) != FALSE)
[!ENDIF!][!//
#define Dlt_IsUseExtendedHeaderInNonVerboseMode(partitionIndex) Dlt_IsUseExtendedHeaderInNonVerboseModeOfPCPartitionConfig(partitionIndex)
#define Dlt_IsUseVerboseMode(partitionIndex) Dlt_IsUseVerboseModeOfPCPartitionConfig(partitionIndex)
[!IF "$pdur='true'"!][!//
#define Dlt_SetLogInfoOfContextRam(Index, Value, partitionIndex) Dlt_GetContextRamOfPCPartitionConfig(partitionIndex)[(Index)].LogInfoOfContextRam = (Value)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_SetInitialized(Index, Value, partitionIndex) Dlt_GetInitializedOfPCPartitionConfig(partitionIndex)[(Index)] = (Value)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_SetIdOfLogChanInfoRam(Index, Value, partitionIndex) Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex)[(Index)].IdOfLogChanInfoRam = (Value)
#define Dlt_SetThresholdOfLogChanInfoRam(Index, Value, partitionIndex) Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex)[(Index)].ThresholdOfLogChanInfoRam = (Value)
#define Dlt_SetTraceStatusOfLogChanInfoRam(Index, Value, partitionIndex) Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex)[(Index)].TraceStatusOfLogChanInfoRam = (Value)
[!ENDIF!][!//
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_HasContextRam(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_GetAddrInitialized(Index, partitionIndex) (&(Dlt_GetInitializedOfPCPartitionConfig(partitionIndex)[(Index)]))
#define Dlt_HasBufOvflwHdlg() (TRUE != FALSE)
#define Dlt_HasOsAppId2PartIdxIdxOfBufOvflwHdlg() (TRUE != FALSE)
#define Dlt_HasOsAppId2PartIdxUsedOfBufOvflwHdlg() (TRUE != FALSE)
#define Dlt_HasContextRam(partitionIndex) (Dlt_GetContextRamOfPCPartitionConfig(partitionIndex) != NULL_PTR)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasLogInfoOfContextRam(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasDefaultMaxLogLevel(partitionIndex) (TRUE != FALSE)
#define Dlt_HasDefaultTraceStatus(partitionIndex) (TRUE != FALSE)
[!IF "$multi='true'"!][!//
#define Dlt_HasDem() (TRUE != FALSE)
#define Dlt_HasOsAppId2PartIdxIdxOfDem() (TRUE != FALSE)
#define Dlt_HasOsAppId2PartIdxUsedOfDem() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasDltMainFunctionCycleTime(partitionIndex) (TRUE != FALSE)
[!IF "$multi='true'"!][!//
#define Dlt_HasExtCoreId() (TRUE != FALSE)
#define Dlt_HasOsApplicationIdxOfExtCoreId() (TRUE != FALSE)
#define Dlt_HasOsApplicationUsedOfExtCoreId() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasHeaderUseEcuId(partitionIndex) (TRUE != FALSE)
#define Dlt_HasHeaderUseSessionId(partitionIndex) (TRUE != FALSE)
#define Dlt_HasHeaderUseTimestamp(partitionIndex) (TRUE != FALSE)
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_HasLogChanInfoRam(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasInitialized(partitionIndex) (Dlt_GetInitializedOfPCPartitionConfig(partitionIndex) != NULL_PTR)
#define Dlt_HasLogChanInfoRam(partitionIndex) (Dlt_GetLogChanInfoRamOfPCPartitionConfig(partitionIndex) != NULL_PTR)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasIdOfLogChanInfoRam(partitionIndex) (TRUE != FALSE)
#define Dlt_HasThresholdOfLogChanInfoRam(partitionIndex) (TRUE != FALSE)
#define Dlt_HasTraceStatusOfLogChanInfoRam(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_HasLogChanInfoRom(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasLogChanInfoRom(partitionIndex) (Dlt_GetLogChanInfoRomOfPCPartitionConfig(partitionIndex) != NULL_PTR)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasLogChannelIdxOfLogChanInfoRom(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasOsApplicationIdxOfLogChanInfoRom(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasLogChannel() (TRUE != FALSE)
#define Dlt_HasDebugModeOfLogChannel() (TRUE != FALSE)
#define Dlt_HasInitialDebugEventStateOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChanInfoRomIdxOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChanInfoRomPartitionIdxOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelBufferOverflowTimerOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelBufferSizeOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelIdOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelMaxMessageLengthOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelMaxNumberOfRetriesOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelThresholdOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelTraceStatusOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelTxPduSNVOfDltOfLogChannel() (TRUE != FALSE)
#define Dlt_HasLogChannelTxPduSNVOfPduROfLogChannel() (TRUE != FALSE)
#define Dlt_HasLowerLayerBufferSizeOfLogChannel() (TRUE != FALSE)
#define Dlt_HasMaxBytesPerMainFunctionToTransmitOfLogChannel() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasOsAppId2PartIdxIdxOfLogChannel() (TRUE != FALSE)
#define Dlt_HasOsApplicationIdxOfLogChannel() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasLogChannelInd() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasMaxBufferSize(partitionIndex) (TRUE != FALSE)
#define Dlt_HasMaxNumberOfApplications(partitionIndex) (TRUE != FALSE)
#define Dlt_HasMaxNumberOfContextsPerApplication(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidAndInvalidLogChannels(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidAndInvalidSwcContexts(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidAndInvalidSwcs(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidLogChannels(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidSwcContexts(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidSwcs(partitionIndex) (TRUE != FALSE)
[!IF "$nv='true'"!][!//
#define Dlt_HasNvDataSnv(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasOsAppId2PartIdx() (TRUE != FALSE)
#define Dlt_HasInitializedIdxOfOsAppId2PartIdx() (TRUE != FALSE)
#define Dlt_HasInitializedPartitionIdxOfOsAppId2PartIdx() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasOsApplication() (TRUE != FALSE)
#define Dlt_HasExternalCoreIdOfOsApplication() (TRUE != FALSE)
#define Dlt_HasInternalCoreIdOfOsApplication() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasOsAppId2PartIdxIdxOfOsApplication() (TRUE != FALSE)
#define Dlt_HasOsAppId2PartIdxUsedOfOsApplication() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasPartitionIdentifiers() (TRUE != FALSE)
#define Dlt_HasPCPartitionConfigIdxOfPartitionIdentifiers() (TRUE != FALSE)
#define Dlt_HasPartitionSNVOfPartitionIdentifiers() (TRUE != FALSE)
[!IF "$rxEnabled='true' and $multi='false'"!][!//
#define Dlt_HasRxPdu(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasRxPdu(partitionIndex) (Dlt_GetRxPduOfPCPartitionConfig(partitionIndex) != NULL_PTR)
#define Dlt_HasExternalCoreOfRxPdu(partitionIndex) (TRUE != FALSE)
#define Dlt_HasInternalCoreOfRxPdu(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_HasLowerLayerRxBufferSizeOfRxPdu(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasOsAppId2PartIdxIdxOfRxPdu(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_HasRxPduSNVOfDltOfRxPdu(partitionIndex) (TRUE != FALSE)
#define Dlt_HasRxSnv2RxPdu() (TRUE != FALSE)
#define Dlt_HasRxSnvHdlIdxOfRxSnv2RxPdu() (TRUE != FALSE)
#define Dlt_HasRxSnvHdlPartitionIdxOfRxSnv2RxPdu() (TRUE != FALSE)
#define Dlt_HasRxSnvHdlUsedOfRxSnv2RxPdu() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_HasSession(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasSession(partitionIndex) (Dlt_GetSessionOfPCPartitionConfig(partitionIndex) != NULL_PTR)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasIdOfSession(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSwcCallbackIdxOfSession(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSwcIdxOfSession(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasSizeOfBufOvflwHdlg() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfContextRam(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasSizeOfDem() (TRUE != FALSE)
#define Dlt_HasSizeOfExtCoreId() (TRUE != FALSE)
#define Dlt_HasSizeOfInitialized(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfLogChanInfoRam(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSizeOfLogChanInfoRom(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSizeOfLogChannel() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasSizeOfLogChannelInd() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasSizeOfOsAppId2PartIdx() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfOsApplication() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasSizeOfPartitionIdentifiers() (TRUE != FALSE)
[!IF "$rxEnabled='true'"!][!//
#define Dlt_HasSizeOfRxPdu(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSizeOfRxSnv2RxPdu() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfSession(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSizeOfSwc() (TRUE != FALSE)
#define Dlt_HasSizeOfSwcCallback(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasSizeOfSwcContext() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSwc() (TRUE != FALSE)
#define Dlt_HasNumberOfSwcContextsOfSwc() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasOsAppId2PartIdxIdxOfSwc() (TRUE != FALSE)
#define Dlt_HasOsApplicationIdxOfSwc() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSessionIdxOfSwc() (TRUE != FALSE)
#define Dlt_HasSessionPartitionIdxOfSwc() (TRUE != FALSE)
#define Dlt_HasSupportLogLevelAndTraceStatusChangeNotificationOfSwc() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasSwcContextEndIdxOfSwc() (TRUE != FALSE)
#define Dlt_HasSwcContextLengthOfSwc() (TRUE != FALSE)
#define Dlt_HasSwcContextStartIdxOfSwc() (TRUE != FALSE)
#define Dlt_HasSwcContextUsedOfSwc() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='false' and $pdur='true'"!][!//
#define Dlt_HasSwcCallback(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasSwcCallback(partitionIndex) (Dlt_GetSwcCallbackOfPCPartitionConfig(partitionIndex) != NULL_PTR)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasChangedLogLevelOfSwcCallback(partitionIndex) (TRUE != FALSE)
#define Dlt_HasChangedTraceStatusOfSwcCallback(partitionIndex) (TRUE != FALSE)
#define Dlt_HasInjectionCallOfSwcCallback(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSwcIdxOfSwcCallback(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasSwcContext() (TRUE != FALSE)
#define Dlt_HasApplicationIdOfSwcContext() (TRUE != FALSE)
#define Dlt_HasContextIdOfSwcContext() (TRUE != FALSE)
#define Dlt_HasLogChannelIndEndIdxOfSwcContext() (TRUE != FALSE)
#define Dlt_HasLogChannelIndStartIdxOfSwcContext() (TRUE != FALSE)
#define Dlt_HasSwcIdxOfSwcContext() (TRUE != FALSE)
#define Dlt_HasThresholdOfSwcContext() (TRUE != FALSE)
#define Dlt_HasTraceStatusOfSwcContext() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasUseExtendedHeaderInNonVerboseMode(partitionIndex) (TRUE != FALSE)
#define Dlt_HasUseVerboseMode(partitionIndex) (TRUE != FALSE)
#define Dlt_HasPCConfig() (TRUE != FALSE)
#define Dlt_HasPCPartitionConfigOfPCConfig() (TRUE != FALSE)
#define Dlt_HasPartitionIdentifiersOfPCConfig() (TRUE != FALSE)
#define Dlt_HasSizeOfPartitionIdentifiersOfPCConfig() (TRUE != FALSE)
#define Dlt_HasPCPartitionConfig() (TRUE != FALSE)
[!IF "$multi='true'"!][!//
#define Dlt_HasBufOvflwHdlgOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasContextRamOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasDefaultMaxLogLevelOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasDefaultTraceStatusOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!IF "$multi='true'"!][!//
#define Dlt_HasDemOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasDltMainFunctionCycleTimeOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!IF "$multi='true'"!][!//
#define Dlt_HasExtCoreIdOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasHeaderUseEcuIdOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasHeaderUseSessionIdOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasHeaderUseTimestampOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!IF "$multi='true'"!][!//
#define Dlt_HasInitializedOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasLogChanInfoRamOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasLogChanInfoRomOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasLogChannelIndOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasLogChannelOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasMaxBufferSizeOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasMaxNumberOfApplicationsOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasMaxNumberOfContextsPerApplicationOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidAndInvalidLogChannelsOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidAndInvalidSwcContextsOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidAndInvalidSwcsOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidLogChannelsOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidSwcContextsOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasNumberOfAllValidSwcsOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!IF "$nv='true'"!][!//
#define Dlt_HasNvDataSnvOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasOsAppId2PartIdxOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasOsApplicationOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_HasRxPduOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasRxSnv2RxPduOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSessionOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasSizeOfBufOvflwHdlgOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfContextRamOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasSizeOfDemOfPCPartitionConfig() (TRUE != FALSE)
#define Dlt_HasSizeOfExtCoreIdOfPCPartitionConfig() (TRUE != FALSE)
#define Dlt_HasSizeOfInitializedOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfLogChanInfoRamOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSizeOfLogChanInfoRomOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasSizeOfLogChannelIndOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfLogChannelOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
#define Dlt_HasSizeOfOsAppId2PartIdxOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfOsApplicationOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
#define Dlt_HasSizeOfRxPduOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSizeOfRxSnv2RxPduOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfSessionOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasSizeOfSwcCallbackOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasSizeOfSwcContextOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSizeOfSwcOfPCPartitionConfig() (TRUE != FALSE)
#define Dlt_HasSwcCallbackOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
#define Dlt_HasSwcContextOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
#define Dlt_HasSwcOfPCPartitionConfig() (TRUE != FALSE)
[!ENDIF!][!//
#define Dlt_HasUseExtendedHeaderInNonVerboseModeOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
#define Dlt_HasUseVerboseModeOfPCPartitionConfig(partitionIndex) (TRUE != FALSE)
[!IF "$pdur='true'"!][!//
#define Dlt_IncIdOfLogChanInfoRam(Index, partitionIndex) Dlt_GetIdOfLogChanInfoRam(((Index)), (partitionIndex))++
#define Dlt_IncThresholdOfLogChanInfoRam(Index, partitionIndex) Dlt_GetThresholdOfLogChanInfoRam(((Index)), (partitionIndex))++
#define Dlt_DecIdOfLogChanInfoRam(Index, partitionIndex) Dlt_GetIdOfLogChanInfoRam(((Index)), (partitionIndex))--
#define Dlt_DecThresholdOfLogChanInfoRam(Index, partitionIndex) Dlt_GetThresholdOfLogChanInfoRam(((Index)), (partitionIndex))--
#define Dlt_AddIdOfLogChanInfoRam(Index, Value, partitionIndex) Dlt_SetIdOfLogChanInfoRam(Index, (Dlt_GetIdOfLogChanInfoRam(((Index)), (partitionIndex)) + Value), partitionIndex)
#define Dlt_AddThresholdOfLogChanInfoRam(Index, Value, partitionIndex) Dlt_SetThresholdOfLogChanInfoRam(Index, (Dlt_GetThresholdOfLogChanInfoRam(((Index)), (partitionIndex)) + Value), partitionIndex)
#define Dlt_SubIdOfLogChanInfoRam(Index, Value, partitionIndex) Dlt_SetIdOfLogChanInfoRam(Index, (Dlt_GetIdOfLogChanInfoRam(((Index)), (partitionIndex)) - Value), partitionIndex)
#define Dlt_SubThresholdOfLogChanInfoRam(Index, Value, partitionIndex) Dlt_SetThresholdOfLogChanInfoRam(Index, (Dlt_GetThresholdOfLogChanInfoRam(((Index)), (partitionIndex)) - Value), partitionIndex)
[!ENDIF!][!//
#define Dlt_IsPreInitialized() (Dlt_PreInitialized != FALSE)
#define Dlt_SetPreInitialized(Value) Dlt_PreInitialized = (Value)
[!IF "$pdur='true'"!][!//
typedef struct
{
Dlt_SetLogLevelOpFuncType Dlt_SetLogLevel_;
Dlt_SetTraceStatusOpFuncType Dlt_SetTraceStatus_;
Dlt_InjectionCallOpFuncType Dlt_InjectCall_;
} Dlt_LocalCbkInfoType;
typedef struct
{
Dlt_ContextIDType contextId;
uint16 logChannelIndexes[[!"num:i($channelCount)"!]u];
sint8 logLevel;
sint8 traceStatus;
uint8 contextDescLen;
P2CONST(uint8, AUTOMATIC, DLT_APPL_VAR) contextDescription;
} Dlt_LocalContextIdInfoType;
typedef struct
{
Dlt_SessionIDType sessionId;
Dlt_ApplicationIDType appId;
uint16 contextIdCount;
Dlt_LocalContextIdInfoType contextInfoList[[!"num:i($maxContexts)"!]u];
uint16 swcCallbackIndex;
uint8 appDescLen;
P2CONST(uint8, AUTOMATIC, DLT_APPL_VAR) appDescription;
Dlt_LocalCbkInfoType cbkInfo;
} Dlt_LocalApplicationIdInfoType;
typedef struct
{
uint16 appIdCount;
uint8 internalCoreId;
Dlt_LocalApplicationIdInfoType appIds[[!"num:i($maxApps)"!]u];
} Dlt_LocalLogInfoType;
typedef uint32 Dlt_LocalLogChannelIdType;
typedef uint8 Dlt_LocalLogLevelType;
typedef boolean Dlt_LocalTraceStatusType;
[!ENDIF!][!//
[!IF "$nv='true'"!][!//
typedef struct
{
Dlt_LocalLogChannelIdType Id;
uint16 LogChanInfoIdx;
uint16 PartIdx;
Dlt_LocalLogLevelType Threshold;
Dlt_LocalTraceStatusType TraceStatus;
} Dlt_LocalNvLogChannelInfoType;
typedef struct
{
Dlt_ContextIDType contextId;
uint16 logChannelIndexes[[!"num:i($channelCount)"!]u];
sint8 logLevel;
sint8 traceStatus;
} Dlt_NvLocalContextIdInfoType;
typedef struct
{
Dlt_SessionIDType sessionId;
Dlt_ApplicationIDType appId;
uint16 contextIdCount;
Dlt_NvLocalContextIdInfoType contextInfoList[[!"num:i($maxContexts)"!]u];
} Dlt_NvLocalApplicationIdInfoType;
typedef struct
{
uint16 appIdCount;
Dlt_NvLocalApplicationIdInfoType appIds[[!"num:i($maxApps)"!]u];
} Dlt_NvLocalLogInfoType;
typedef struct
{
Dlt_NvLocalLogInfoType logInfo[Dlt_GetSizeOfPartitionIdentifiers()];
Dlt_LocalNvLogChannelInfoType logChannelInfo[[!"num:i($channelCount)"!]u];
uint16 numberOfPartitions;
uint16 numberOfLogChannel;
uint16 numberOfSwcs;
uint16 numberOfSwcContexts;
uint16 defaultLogChannelIndex;
uint8 defaultLogLevel;
boolean defaultTraceStatus;
} Dlt_NvDataType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_SizeOfBufOvflwHdlgType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8 Dlt_SizeOfContextRamType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_SizeOfDemType;
typedef [!CALL "Type","v"="$externalCores"!] Dlt_SizeOfExtCoreIdType;
typedef uint8 Dlt_SizeOfInitializedType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef [!CALL "Type","v"="$channelCount"!] Dlt_SizeOfLogChanInfoRamType;
typedef [!CALL "Type","v"="$channelCount"!] Dlt_SizeOfLogChanInfoRomType;
typedef [!CALL "Type","v"="$channelCount"!] Dlt_SizeOfLogChannelType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef [!CALL "Type","v"="$mapSize"!] Dlt_SizeOfLogChannelIndType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef [!CALL "Type","v"="$partitionCount"!] Dlt_SizeOfOsAppId2PartIdxType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef [!CALL "Type","v"="$osRows"!] Dlt_SizeOfOsApplicationType;
[!ENDIF!][!//
typedef [!CALL "Type","v"="$partitionCount"!] Dlt_SizeOfPartitionIdentifiersType;
[!IF "$rxEnabled='true'"!][!//
typedef [!CALL "Type","v"="$rxCount"!] Dlt_SizeOfRxPduType;
typedef [!CALL "Type","v"="$rxCount"!] Dlt_SizeOfRxSnv2RxPduType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef [!CALL "Type","v"="$swcCount"!] Dlt_SizeOfSessionType;
typedef [!CALL "Type","v"="$swcCount"!] Dlt_SizeOfSwcType;
typedef [!CALL "Type","v"="$swcCount"!] Dlt_SizeOfSwcCallbackType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef [!CALL "Type","v"="$contextCount"!] Dlt_SizeOfSwcContextType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8_least Dlt_BufOvflwHdlgIterType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8_least Dlt_ContextRamIterType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8_least Dlt_DemIterType;
typedef uint8_least Dlt_ExtCoreIdIterType;
typedef uint8_least Dlt_InitializedIterType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8_least Dlt_LogChanInfoRamIterType;
typedef uint8_least Dlt_LogChanInfoRomIterType;
typedef uint8_least Dlt_LogChannelIterType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef uint8_least Dlt_LogChannelIndIterType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8_least Dlt_OsAppId2PartIdxIterType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8_least Dlt_OsApplicationIterType;
[!ENDIF!][!//
typedef uint8_least Dlt_PartitionIdentifiersIterType;
[!IF "$rxEnabled='true'"!][!//
typedef uint8_least Dlt_RxPduIterType;
typedef uint8_least Dlt_RxSnv2RxPduIterType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8_least Dlt_SessionIterType;
typedef uint8_least Dlt_SwcIterType;
typedef uint8_least Dlt_SwcCallbackIterType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef uint8_least Dlt_SwcContextIterType;
[!ENDIF!][!//
typedef uint8_least Dlt_PCPartitionConfigIterType;
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_OsAppId2PartIdxIdxOfBufOvflwHdlgType;
typedef boolean Dlt_OsAppId2PartIdxUsedOfBufOvflwHdlgType;
[!ENDIF!][!//
typedef uint8 Dlt_DefaultMaxLogLevelType;
typedef boolean Dlt_DefaultTraceStatusType;
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_OsAppId2PartIdxIdxOfDemType;
typedef boolean Dlt_OsAppId2PartIdxUsedOfDemType;
[!ENDIF!][!//
typedef [!CALL "Type","v"="$cycle"!] Dlt_DltMainFunctionCycleTimeType;
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_OsApplicationIdxOfExtCoreIdType;
typedef boolean Dlt_OsApplicationUsedOfExtCoreIdType;
[!ENDIF!][!//
typedef boolean Dlt_HeaderUseEcuIdType;
typedef boolean Dlt_HeaderUseSessionIdType;
typedef boolean Dlt_HeaderUseTimestampType;
[!IF "$multi='true'"!][!//
typedef boolean Dlt_InitializedType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint32 Dlt_IdOfLogChanInfoRamType;
typedef uint8 Dlt_ThresholdOfLogChanInfoRamType;
typedef boolean Dlt_TraceStatusOfLogChanInfoRamType;
typedef uint8 Dlt_LogChannelIdxOfLogChanInfoRomType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_OsApplicationIdxOfLogChanInfoRomType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8 Dlt_DebugModeOfLogChannelType;
typedef uint8 Dlt_InitialDebugEventStateOfLogChannelType;
typedef uint8 Dlt_LogChanInfoRomIdxOfLogChannelType;
typedef uint8 Dlt_LogChanInfoRomPartitionIdxOfLogChannelType;
typedef [!CALL "Type","v"="$maxTimer"!] Dlt_LogChannelBufferOverflowTimerOfLogChannelType;
typedef [!CALL "Type","v"="$maxBuffer"!] Dlt_LogChannelBufferSizeOfLogChannelType;
typedef uint32 Dlt_LogChannelIdOfLogChannelType;
typedef [!CALL "Type","v"="$maxMessage"!] Dlt_LogChannelMaxMessageLengthOfLogChannelType;
typedef uint8 Dlt_LogChannelMaxNumberOfRetriesOfLogChannelType;
typedef uint8 Dlt_LogChannelThresholdOfLogChannelType;
typedef boolean Dlt_LogChannelTraceStatusOfLogChannelType;
typedef uint8 Dlt_LogChannelTxPduSNVOfDltOfLogChannelType;
typedef uint8 Dlt_LogChannelTxPduSNVOfPduROfLogChannelType;
typedef [!CALL "Type","v"="$maxTx"!] Dlt_LowerLayerBufferSizeOfLogChannelType;
typedef [!IF "$unlimited='true'"!]uint64[!ELSE!][!CALL "Type","v"="$maxBudget"!][!ENDIF!] Dlt_MaxBytesPerMainFunctionToTransmitOfLogChannelType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_OsAppId2PartIdxIdxOfLogChannelType;
typedef uint8 Dlt_OsApplicationIdxOfLogChannelType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef [!CALL "Type","v"="$channelCount - 1"!] Dlt_LogChannelIndType;
[!ENDIF!][!//
typedef [!CALL "Type","v"="$maxBuffer"!] Dlt_MaxBufferSizeType;
typedef [!CALL "Type","v"="$maxApps"!] Dlt_MaxNumberOfApplicationsType;
typedef [!CALL "Type","v"="$maxContexts"!] Dlt_MaxNumberOfContextsPerApplicationType;
typedef [!CALL "Type","v"="$channelCount"!] Dlt_NumberOfAllValidAndInvalidLogChannelsType;
typedef [!CALL "Type","v"="$contextCount"!] Dlt_NumberOfAllValidAndInvalidSwcContextsType;
typedef [!CALL "Type","v"="$swcCount"!] Dlt_NumberOfAllValidAndInvalidSwcsType;
typedef [!CALL "Type","v"="$channelCount"!] Dlt_NumberOfAllValidLogChannelsType;
typedef [!CALL "Type","v"="$contextCount"!] Dlt_NumberOfAllValidSwcContextsType;
typedef [!CALL "Type","v"="$swcCount"!] Dlt_NumberOfAllValidSwcsType;
[!IF "$nv='true'"!][!//
typedef [!CALL "Type","v"="node:ref(DltGeneral/DltGeneralNvRamRef)/NvMNvramBlockIdentifier"!] Dlt_NvDataSnvType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_InitializedIdxOfOsAppId2PartIdxType;
typedef uint8 Dlt_InitializedPartitionIdxOfOsAppId2PartIdxType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8 Dlt_ExternalCoreIdOfOsApplicationType;
typedef uint8 Dlt_InternalCoreIdOfOsApplicationType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_OsAppId2PartIdxIdxOfOsApplicationType;
typedef boolean Dlt_OsAppId2PartIdxUsedOfOsApplicationType;
[!ENDIF!][!//
typedef uint8 Dlt_PCPartitionConfigIdxOfPartitionIdentifiersType;
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_ExternalCoreOfRxPduType;
typedef uint8 Dlt_InternalCoreOfRxPduType;
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
typedef [!CALL "Type","v"="$rxLength"!] Dlt_LowerLayerRxBufferSizeOfRxPduType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_OsAppId2PartIdxIdxOfRxPduType;
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
typedef uint8 Dlt_RxPduSNVOfDltOfRxPduType;
typedef uint8 Dlt_RxSnvHdlIdxOfRxSnv2RxPduType;
typedef uint8 Dlt_RxSnvHdlPartitionIdxOfRxSnv2RxPduType;
typedef boolean Dlt_RxSnvHdlUsedOfRxSnv2RxPduType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef [!CALL "Type","v"="$maxSession"!] Dlt_IdOfSessionType;
typedef uint8 Dlt_SwcCallbackIdxOfSessionType;
typedef uint8 Dlt_SwcIdxOfSessionType;
typedef uint8 Dlt_NumberOfSwcContextsOfSwcType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef uint8 Dlt_OsAppId2PartIdxIdxOfSwcType;
typedef uint8 Dlt_OsApplicationIdxOfSwcType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8 Dlt_SessionIdxOfSwcType;
typedef uint8 Dlt_SessionPartitionIdxOfSwcType;
typedef boolean Dlt_SupportLogLevelAndTraceStatusChangeNotificationOfSwcType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef uint8 Dlt_SwcContextEndIdxOfSwcType;
typedef uint8 Dlt_SwcContextLengthOfSwcType;
typedef uint8 Dlt_SwcContextStartIdxOfSwcType;
typedef boolean Dlt_SwcContextUsedOfSwcType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef uint8 Dlt_SwcIdxOfSwcCallbackType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef uint32 Dlt_ApplicationIdOfSwcContextType;
typedef uint32 Dlt_ContextIdOfSwcContextType;
typedef uint8 Dlt_LogChannelIndEndIdxOfSwcContextType;
typedef uint8 Dlt_LogChannelIndStartIdxOfSwcContextType;
typedef uint8 Dlt_SwcIdxOfSwcContextType;
typedef uint8 Dlt_ThresholdOfSwcContextType;
typedef boolean Dlt_TraceStatusOfSwcContextType;
[!ENDIF!][!//
typedef boolean Dlt_UseExtendedHeaderInNonVerboseModeType;
typedef boolean Dlt_UseVerboseModeType;
[!IF "$multi='true'"!][!//
typedef struct sDlt_BufOvflwHdlgType
{
Dlt_OsAppId2PartIdxIdxOfBufOvflwHdlgType OsAppId2PartIdxIdxOfBufOvflwHdlg;
} Dlt_BufOvflwHdlgType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef struct sDlt_ContextRamType
{
Dlt_LocalLogInfoType LogInfoOfContextRam;
} Dlt_ContextRamType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef struct sDlt_DemType
{
Dlt_OsAppId2PartIdxIdxOfDemType OsAppId2PartIdxIdxOfDem;
} Dlt_DemType;
typedef struct sDlt_ExtCoreIdType
{
Dlt_OsApplicationIdxOfExtCoreIdType OsApplicationIdxOfExtCoreId;
} Dlt_ExtCoreIdType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef struct sDlt_LogChanInfoRamType
{
Dlt_IdOfLogChanInfoRamType IdOfLogChanInfoRam;
Dlt_ThresholdOfLogChanInfoRamType ThresholdOfLogChanInfoRam;
Dlt_TraceStatusOfLogChanInfoRamType TraceStatusOfLogChanInfoRam;
} Dlt_LogChanInfoRamType;
typedef struct sDlt_LogChanInfoRomType
{
Dlt_LogChannelIdxOfLogChanInfoRomType LogChannelIdxOfLogChanInfoRom;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
Dlt_OsApplicationIdxOfLogChanInfoRomType OsApplicationIdxOfLogChanInfoRom;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
} Dlt_LogChanInfoRomType;
typedef struct sDlt_LogChannelType
{
[!CALL "LogMembers"!][!//
} Dlt_LogChannelType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef struct sDlt_OsAppId2PartIdxType
{
Dlt_InitializedIdxOfOsAppId2PartIdxType InitializedIdxOfOsAppId2PartIdx;
Dlt_InitializedPartitionIdxOfOsAppId2PartIdxType InitializedPartitionIdxOfOsAppId2PartIdx;
} Dlt_OsAppId2PartIdxType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef struct sDlt_OsApplicationType
{
Dlt_ExternalCoreIdOfOsApplicationType ExternalCoreIdOfOsApplication;
Dlt_InternalCoreIdOfOsApplicationType InternalCoreIdOfOsApplication;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
Dlt_OsAppId2PartIdxIdxOfOsApplicationType OsAppId2PartIdxIdxOfOsApplication;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
} Dlt_OsApplicationType;
[!ENDIF!][!//
typedef struct sDlt_PartitionIdentifiersType
{
Dlt_PartitionSNVOfPartitionIdentifiersType PartitionSNVOfPartitionIdentifiers;
Dlt_PCPartitionConfigIdxOfPartitionIdentifiersType PCPartitionConfigIdxOfPartitionIdentifiers;
} Dlt_PartitionIdentifiersType;
[!IF "$rxEnabled='true'"!][!//
typedef struct sDlt_RxPduType
{
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
Dlt_ExternalCoreOfRxPduType ExternalCoreOfRxPdu;
Dlt_InternalCoreOfRxPduType InternalCoreOfRxPdu;
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
Dlt_LowerLayerRxBufferSizeOfRxPduType LowerLayerRxBufferSizeOfRxPdu;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
Dlt_OsAppId2PartIdxIdxOfRxPduType OsAppId2PartIdxIdxOfRxPdu;
[!ENDIF!][!//
[!IF "$rxEnabled='true'"!][!//
Dlt_RxPduSNVOfDltOfRxPduType RxPduSNVOfDltOfRxPdu;
} Dlt_RxPduType;
typedef struct sDlt_RxSnv2RxPduType
{
Dlt_RxSnvHdlIdxOfRxSnv2RxPduType RxSnvHdlIdxOfRxSnv2RxPdu;
Dlt_RxSnvHdlPartitionIdxOfRxSnv2RxPduType RxSnvHdlPartitionIdxOfRxSnv2RxPdu;
} Dlt_RxSnv2RxPduType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef struct sDlt_SessionType
{
Dlt_IdOfSessionType IdOfSession;
Dlt_SwcCallbackIdxOfSessionType SwcCallbackIdxOfSession;
Dlt_SwcIdxOfSessionType SwcIdxOfSession;
} Dlt_SessionType;
typedef struct sDlt_SwcType
{
Dlt_SupportLogLevelAndTraceStatusChangeNotificationOfSwcType SupportLogLevelAndTraceStatusChangeNotificationOfSwc;
Dlt_NumberOfSwcContextsOfSwcType NumberOfSwcContextsOfSwc;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
Dlt_OsAppId2PartIdxIdxOfSwcType OsAppId2PartIdxIdxOfSwc;
Dlt_OsApplicationIdxOfSwcType OsApplicationIdxOfSwc;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
Dlt_SessionIdxOfSwcType SessionIdxOfSwc;
Dlt_SessionPartitionIdxOfSwcType SessionPartitionIdxOfSwc;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
Dlt_SwcContextEndIdxOfSwcType SwcContextEndIdxOfSwc;
Dlt_SwcContextLengthOfSwcType SwcContextLengthOfSwc;
Dlt_SwcContextStartIdxOfSwcType SwcContextStartIdxOfSwc;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
} Dlt_SwcType;
typedef struct sDlt_SwcCallbackType
{
Dlt_SwcIdxOfSwcCallbackType SwcIdxOfSwcCallback;
Dlt_InjectionCallOpFuncType InjectionCallOfSwcCallback;
Dlt_SetLogLevelOpFuncType ChangedLogLevelOfSwcCallback;
Dlt_SetTraceStatusOpFuncType ChangedTraceStatusOfSwcCallback;
} Dlt_SwcCallbackType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef struct sDlt_SwcContextType
{
Dlt_ApplicationIdOfSwcContextType ApplicationIdOfSwcContext;
Dlt_ContextIdOfSwcContextType ContextIdOfSwcContext;
Dlt_TraceStatusOfSwcContextType TraceStatusOfSwcContext;
Dlt_LogChannelIndEndIdxOfSwcContextType LogChannelIndEndIdxOfSwcContext;
Dlt_LogChannelIndStartIdxOfSwcContextType LogChannelIndStartIdxOfSwcContext;
Dlt_SwcIdxOfSwcContextType SwcIdxOfSwcContext;
Dlt_ThresholdOfSwcContextType ThresholdOfSwcContext;
} Dlt_SwcContextType;
[!ENDIF!][!//
[!IF "$multi='false' and $pdur='true'"!][!//
typedef struct Dlt_ContextRamStructSTag
{
Dlt_ContextRamType DLT_COMMON_SHARED_MEMORY;
} Dlt_ContextRamStructSType;
typedef struct Dlt_LogChanInfoRamStructSTag
{
[!CALL "ChannelRamFields"!][!//
} Dlt_LogChanInfoRamStructSType;
typedef union Dlt_ContextRamUTag
{
Dlt_ContextRamType raw[1];
Dlt_ContextRamStructSType str;
} Dlt_ContextRamUType;
typedef union Dlt_LogChanInfoRamUTag
{
Dlt_LogChanInfoRamType raw[[!"num:i($maxLocalChannels)"!]];
Dlt_LogChanInfoRamStructSType str;
} Dlt_LogChanInfoRamUType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
[!CALL "PartitionRamTypes"!][!//
typedef P2CONST(Dlt_BufOvflwHdlgType, TYPEDEF, DLT_CONST) Dlt_BufOvflwHdlgPtrType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef P2VAR(Dlt_ContextRamType, TYPEDEF, DLT_VAR_NO_INIT) Dlt_ContextRamPtrType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef P2CONST(Dlt_DemType, TYPEDEF, DLT_CONST) Dlt_DemPtrType;
typedef P2CONST(Dlt_ExtCoreIdType, TYPEDEF, DLT_CONST) Dlt_ExtCoreIdPtrType;
typedef P2VAR(Dlt_InitializedType, TYPEDEF, DLT_VAR_NO_INIT) Dlt_InitializedPtrType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef P2VAR(Dlt_LogChanInfoRamType, TYPEDEF, DLT_VAR_NO_INIT) Dlt_LogChanInfoRamPtrType;
typedef P2CONST(Dlt_LogChanInfoRomType, TYPEDEF, DLT_CONST) Dlt_LogChanInfoRomPtrType;
typedef P2CONST(Dlt_LogChannelType, TYPEDEF, DLT_CONST) Dlt_LogChannelPtrType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef P2CONST(Dlt_LogChannelIndType, TYPEDEF, DLT_CONST) Dlt_LogChannelIndPtrType;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
typedef P2CONST(Dlt_OsAppId2PartIdxType, TYPEDEF, DLT_CONST) Dlt_OsAppId2PartIdxPtrType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef P2CONST(Dlt_OsApplicationType, TYPEDEF, DLT_CONST) Dlt_OsApplicationPtrType;
[!ENDIF!][!//
typedef P2CONST(Dlt_PartitionIdentifiersType, TYPEDEF, DLT_CONST) Dlt_PartitionIdentifiersPtrType;
[!IF "$rxEnabled='true'"!][!//
typedef P2CONST(Dlt_RxPduType, TYPEDEF, DLT_CONST) Dlt_RxPduPtrType;
typedef P2CONST(Dlt_RxSnv2RxPduType, TYPEDEF, DLT_CONST) Dlt_RxSnv2RxPduPtrType;
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
typedef P2CONST(Dlt_SessionType, TYPEDEF, DLT_CONST) Dlt_SessionPtrType;
typedef P2CONST(Dlt_SwcType, TYPEDEF, DLT_CONST) Dlt_SwcPtrType;
typedef P2CONST(Dlt_SwcCallbackType, TYPEDEF, DLT_CONST) Dlt_SwcCallbackPtrType;
[!ENDIF!][!//
[!IF "$pdur='true' and $hasContexts='true'"!][!//
typedef P2CONST(Dlt_SwcContextType, TYPEDEF, DLT_CONST) Dlt_SwcContextPtrType;
[!ENDIF!][!//
typedef struct sDlt_PCPartitionConfigType
{
[!IF "$multi='false'"!][!//
uint8 Dlt_PCPartitionConfigNeverUsed;
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
Dlt_ContextRamPtrType ContextRamOfPCPartitionConfig;
Dlt_InitializedPtrType InitializedOfPCPartitionConfig;
Dlt_LogChanInfoRamPtrType LogChanInfoRamOfPCPartitionConfig;
Dlt_LogChanInfoRomPtrType LogChanInfoRomOfPCPartitionConfig;
Dlt_RxPduPtrType RxPduOfPCPartitionConfig;
Dlt_SessionPtrType SessionOfPCPartitionConfig;
Dlt_SwcCallbackPtrType SwcCallbackOfPCPartitionConfig;
[!IF "$partitionCount>1"!][!//
Dlt_SizeOfRxPduType SizeOfRxPduOfPCPartitionConfig;
[!ENDIF!][!//
[!ENDIF!][!//
} Dlt_PCPartitionConfigType;
typedef P2CONST(Dlt_PCPartitionConfigType, TYPEDEF, DLT_CONST) Dlt_PCPartitionConfigPtrType;
[!IF "$linkTime='true'"!][!//
typedef void Dlt_ConfigType;
[!ELSE!][!//
typedef struct sDlt_PCConfigType
{
uint8 Dlt_PCConfigNeverUsed;
} Dlt_PCConfigType;
typedef Dlt_PCConfigType Dlt_ConfigType;
[!ENDIF!][!//
[!MACRO "DeclareDltTable", "name"="", "count"=""!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
extern CONST(Dlt_[!"$name"!]Type, DLT_CONST) Dlt_[!"$name"!][[!"num:i($count)"!]];
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDMACRO!][!//
[!IF "$multi='true'"!][!//
[!CALL "DeclareDltTable","name"="'BufOvflwHdlg'","count"="1"!][!//
[!CALL "DeclareDltTable","name"="'Dem'","count"="1"!][!//
[!CALL "DeclareDltTable","name"="'ExtCoreId'","count"="$externalCores"!][!//
[!ELSEIF "$pdur='true'"!][!//
[!CALL "DeclareDltTable","name"="'LogChanInfoRom'","count"="$channelCount"!][!//
[!ENDIF!][!//
[!IF "$pdur='true'"!][!//
[!CALL "DeclareDltTable","name"="'LogChannel'","count"="$channelCount"!][!//
[!IF "$hasContexts='true'"!][!//
#define DLT_START_SEC_CONST_8
#include "Dlt_MemMap.h"
extern CONST(Dlt_LogChannelIndType, DLT_CONST) Dlt_LogChannelInd[[!"num:i($mapSize)"!]];
#define DLT_STOP_SEC_CONST_8
#include "Dlt_MemMap.h"
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
[!CALL "DeclareDltTable","name"="'OsAppId2PartIdx'","count"="$partitionCount"!][!//
[!ENDIF!][!//
[!CALL "DeclareDltTable","name"="'OsApplication'","count"="$osRows"!][!//
[!ENDIF!][!//
[!CALL "DeclareDltTable","name"="'PartitionIdentifiers'","count"="$partitionCount"!][!//
[!IF "$pdur='true'"!][!//
[!IF "$rxEnabled='true'"!][!//
[!IF "$multi='false'"!][!//
[!CALL "DeclareDltTable","name"="'RxPdu'","count"="$rxCount"!][!//
[!ENDIF!][!//
[!CALL "DeclareDltTable","name"="'RxSnv2RxPdu'","count"="$rxCount"!][!//
[!ENDIF!][!//
[!IF "$multi='false'"!][!//
[!CALL "DeclareDltTable","name"="'Session'","count"="$swcCount"!][!//
[!ENDIF!][!//
[!CALL "DeclareDltTable","name"="'Swc'","count"="$swcCount"!][!//
[!IF "$multi='false'"!][!//
[!CALL "DeclareDltTable","name"="'SwcCallback'","count"="$swcCount"!][!//
[!ENDIF!][!//
[!IF "$hasContexts='true'"!][!//
[!CALL "DeclareDltTable","name"="'SwcContext'","count"="$contextCount"!][!//
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
[!CALL "DeclareDltTable","name"="'PCPartitionConfig'","count"="$partitionCount"!][!//
[!ELSE!][!//
#define DLT_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
extern VAR(Dlt_ContextRamUType, DLT_VAR_NO_INIT) Dlt_ContextRam;
#define DLT_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
extern VAR(Dlt_LogChanInfoRamUType, DLT_VAR_NO_INIT) Dlt_LogChanInfoRam;
#define DLT_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
extern CONST(uint8, DLT_CONST) Dlt_LogChannelNames[[!"num:i(4*$channelCount+1)"!]];
extern CONST(Dlt_LogChannelNameType, DLT_CONST) Dlt_LogChannelNamesArray[[!"num:i($channelCount)"!]];
extern CONST(uint32, DLT_CONST) Dlt_Dem_ApplId;
extern CONST(uint8, DLT_CONST) Dlt_Dem_ApplId_Desc[DLT_DEM_APPLID_DESC_LENGTH];
extern CONST(uint32, DLT_CONST) Dlt_Dem_ContextId;
extern CONST(uint8, DLT_CONST) Dlt_Dem_ContextId_Desc[DLT_DEM_CONTEXTID_DESC_LENGTH];
extern CONST(uint32, DLT_CONST) Dlt_Det_ApplId;
extern CONST(uint8, DLT_CONST) Dlt_Det_ApplId_Desc[DLT_DET_APPLID_DESC_LENGTH];
extern CONST(uint32, DLT_CONST) Dlt_Det_ContextId;
extern CONST(uint8, DLT_CONST) Dlt_Det_ContextId_Desc[DLT_DET_CONTEXTID_DESC_LENGTH];
extern CONST(uint8, DLT_CONST) Dlt_CoreMapping_ExtToInt[DLT_NUMBER_OF_EXTERNAL_CORES];
extern CONST(uint8, DLT_CONST) Dlt_CoreMapping_IntToExt[DLT_NUMBER_OF_INTERNAL_CORES];
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_VAR_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
#define DLT_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Dlt_MemMap.h"
extern VAR(boolean, DLT_VAR_CLEARED) Dlt_PreInitialized;
#define DLT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_CODE
#include "Dlt_MemMap.h"
[!IF "$injection='true' and $multi='false'"!][!//
[!LOOP "$swcs"!][!//
FUNC(void, DLT_CODE) Dlt_InjectCall_[!"num:i(DltSwcSessionId)"!](
Dlt_ApplicationIDType AppId,
Dlt_ContextIDType ContextId,
uint32 ServiceId,
uint32 DataLength,
P2CONST(uint8, AUTOMATIC, DLT_CONST) Data);
[!ENDLOOP!][!//
[!ENDIF!][!//
#define DLT_STOP_SEC_CODE
#include "Dlt_MemMap.h"
#endif
