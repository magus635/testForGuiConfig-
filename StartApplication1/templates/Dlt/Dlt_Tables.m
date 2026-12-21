[!NOCODE!][!//
[!/* OS application ID and DLT partition index are separate namespaces. */!][!//
[!MACRO "OwnerIndex", "path"=""!][!NOCODE!][!//
[!VAR "osIndex" = "0"!][!//
[!VAR "partIndex" = "0"!][!//
[!VAR "coreId" = "0"!][!//
[!IF "$multi='true'"!][!//
[!VAR "scanApp" = "0"!][!//
[!VAR "scanPart" = "0"!][!//
[!VAR "partIndex" = "-1"!][!//
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
[!IF "string(OsAppEcucPartitionRef)=$path"!][!//
[!VAR "osIndex" = "$scanApp"!][!VAR "partIndex" = "$scanPart"!][!//
[!VAR "coreId" = "num:i(node:ref(OsApplicationCoreRef)/EcucCoreId)"!][!//
[!ENDIF!][!//
[!VAR "scanPart" = "$scanPart+1"!][!//
[!ENDIF!][!//
[!VAR "scanApp" = "$scanApp+1"!][!//
[!ENDLOOP!][!//
[!IF "$partIndex<0"!][!ERROR!]No Dlt OS application for partition [!"$path"!].[!ENDERROR!][!ENDIF!]
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "ChannelRow"!][!NOCODE!][!//
[!CALL "ChannelValues"!][!//
[!VAR "pRef" = "string(DltTxPdu/DltEcucPartitionRef)"!][!//
[!CALL "OwnerIndex", "path"="$pRef"!][!//
[!VAR "handle" = "num:i(DltTxPdu/DltTxPduId)"!][!//
[!VAR "localIndex" = "0"!][!//
[!LOOP "$txPdus"!][!//
[!IF "num:i(DltTxPduId)<$handle and ($multi='false' or string(DltEcucPartitionRef)=$pRef)"!][!//
[!VAR "localIndex" = "$localIndex+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
  { [!FOR "fieldNo"="1" TO "$memberCount"!][!VAR "field" = "text:split($memberList,'|')[num:i($fieldNo)]"!][!IF "$fieldNo>1"!], [!ENDIF!][!//
[!IF "$field='LogChannelId'"!][!CALL "Id","id"="string(DltLogChannelId)"!][!//
[!ELSEIF "$field='LogChannelBufferSize'"!][!CALL "SizedHex","v"="DltLogChannelBufferSize","max"="$maxBuffer"!][!//
[!ELSEIF "$field='LogChannelMaxMessageLength'"!][!CALL "SizedHex","v"="DltLogChannelMaxMessageLength","max"="$maxMessage"!][!//
[!ELSEIF "$field='MaxBytesPerMainFunctionToTransmit'"!][!IF "$traffic='false' or not(node:exists(DltLogChannelTrafficShapingBandwidth))"!]0x7FFFFFFFFFFFFFFFuLL[!ELSE!][!CALL "SizedHex","v"="$budget","max"="$maxBudget"!][!ENDIF!][!//
[!ELSEIF "$field='LogChannelTraceStatus'"!][!CALL "Bool","value"="DltLogTraceStatusFlag='true'"!][!//
[!ELSEIF "$field='DebugMode'"!]DLT_DLT_DEBUGMODE_[!"text:toupper(DltLogChannelDebugMode)"!]_DEBUGMODEOFLOGCHANNEL[!//
[!ELSEIF "$field='InitialDebugEventState'"!]DLT_[!IF "DltLogChannelInitialDebugEvent='true'"!]BUFFERING_ACTIVE[!ELSE!]IDLE[!ENDIF!]_INITIALDEBUGEVENTSTATEOFLOGCHANNEL[!//
[!ELSEIF "$field='LogChanInfoRomIdx'"!][!"num:i($localIndex)"!]u[!//
[!ELSEIF "$field='LogChanInfoRomPartitionIdx'"!][!"num:i($partIndex)"!]u[!//
[!ELSEIF "$field='LogChannelBufferOverflowTimer'"!][!CALL "SizedHex","v"="$timeout","max"="$maxTimer"!][!//
[!ELSEIF "$field='LogChannelMaxNumberOfRetries'"!][!CALL "Hex","v"="DltLogChannelMaxNumOfRetries","w"="2"!][!//
[!ELSEIF "$field='LogChannelThreshold'"!][!CALL "Level","level"="string(DltLogChannelThreshold)"!][!//
[!ELSEIF "$field='LogChannelTxPduSNVOfDlt'"!]DltConf_DltTxPdu_[!"as:name(DltTxPdu)"!][!//
[!ELSEIF "$field='LogChannelTxPduSNVOfPduR'"!]PduRConf_PduRSrcPdu_[!"as:name($pduR)"!][!//
[!ELSEIF "$field='LowerLayerBufferSize'"!][!"num:i($txLength)"!]u[!//
[!ELSEIF "$field='OsAppId2PartIdxIdx'"!][!"num:i($partIndex)"!]u[!//
[!ELSEIF "$field='OsApplicationIdx'"!][!"num:i($osIndex)"!]u[!//
[!ELSE!][!ERROR!]Unknown Dlt channel field [!"$field"!].[!ENDERROR!][!ENDIF!][!ENDFOR!] }[!//
[!ENDMACRO!][!//

[!MACRO "LogInfoRows"!][!//
[!VAR "localRow" = "0"!][!//
[!LOOP "$txPdus"!][!//
[!IF "$multi='false' or string(DltEcucPartitionRef)=$partRef"!][!//
[!VAR "handle" = "num:i(DltTxPduId)"!][!//
[!VAR "globalIndex" = "0"!][!//
[!LOOP "$channels"!][!//
[!IF "num:i(DltTxPdu/DltTxPduId)=$handle"!][!//
  { [!"num:i($globalIndex)"!]u[!IF "$multi='true'"!], [!"num:i($partIndex)"!]u[!ENDIF!] }[!IF "$localRow+1<$localChannels"!],[!ENDIF!]
[!ENDIF!][!//
[!VAR "globalIndex" = "$globalIndex+1"!][!//
[!ENDLOOP!][!//
[!VAR "localRow" = "$localRow+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "ContextRows", "indices"=""!][!//
[!VAR "mapIndex" = "0"!][!//
[!VAR "contextIndex" = "0"!][!//
[!VAR "swcIndex" = "0"!][!//
[!LOOP "$swcs"!][!//
[!LOOP "node:order(DltSwcContext/*,'concat(DltSwcApplicationId,DltSwcContextId)')"!][!//
[!CALL "ContextChannels"!][!//
[!IF "$indices='true'"!][!//
[!VAR "channelIdx" = "0"!][!//
[!LOOP "$channels"!][!//
[!IF "contains($channelNames,concat('|',as:name(.),'|'))"!][!//
  [!"num:i($channelIdx)"!]u[!IF "$mapIndex+1<$mapSize"!],[!ENDIF!]
[!VAR "mapIndex" = "$mapIndex+1"!][!//
[!ENDIF!][!//
[!VAR "channelIdx" = "$channelIdx+1"!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
[!VAR "ctxTrace" = "$trace"!][!//
[!VAR "ctxLevel" = "$defaultLevel"!][!//
[!LOOP "$thresholds"!][!//
[!IF "node:path(node:ref(DltLogLevelThresholdSwcContextRef))=$ctxPath"!][!VAR "ctxLevel" = "string(DltThreshold)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "$traces"!][!//
[!IF "node:path(node:ref(DltTraceStatusAssignmentSwcContextRef))=$ctxPath"!][!VAR "ctxTrace" = "DltTraceStatus='true'"!][!ENDIF!][!//
[!ENDLOOP!][!//
  { [!CALL "Id","id"="string(DltSwcApplicationId)"!], [!CALL "Id","id"="string(DltSwcContextId)"!], [!CALL "Bool","value"="$ctxTrace"!], [!"num:i($mapIndex+$routeCount)"!]u, [!"num:i($mapIndex)"!]u, [!"num:i($swcIndex)"!]u, [!CALL "Level","level"="$ctxLevel"!] }[!IF "$contextIndex+1<$contextCount"!],[!ENDIF!]
[!VAR "mapIndex" = "$mapIndex+$routeCount"!][!//
[!ENDIF!][!//
[!VAR "contextIndex" = "$contextIndex+1"!][!//
[!ENDLOOP!][!//
[!VAR "swcIndex" = "$swcIndex+1"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "SwcRows", "which"=""!][!//
[!VAR "swcIndex" = "0"!][!//
[!VAR "ctxStart" = "0"!][!//
[!VAR "localRow" = "0"!][!//
[!LOOP "$swcs"!][!//
[!VAR "ctxN" = "num:i(count(DltSwcContext/*))"!][!//
[!VAR "swcName" = "as:name(.)"!][!//
[!VAR "sid" = "num:i(DltSwcSessionId)"!][!//
[!VAR "home" = "string(DltEcucPartitionRef)"!][!//
[!VAR "notifier" = "DltSwcSupportLogLevelAndTraceStatusChangeNotification='true'"!][!//
[!IF "$which='swc'"!][!//
[!CALL "OwnerIndex","path"="$home"!][!//
[!VAR "sessionIndex" = "0"!][!//
[!LOOP "$swcs"!][!//
[!IF "num:i(DltSwcSessionId)<$sid and ($multi='false' or string(DltEcucPartitionRef)=$home)"!][!VAR "sessionIndex" = "$sessionIndex+1"!][!ENDIF!][!//
[!ENDLOOP!][!//
  { [!CALL "Bool","value"="$notifier"!], [!"num:i($ctxN)"!]u, [!IF "$multi='true'"!][!"num:i($partIndex)"!]u, [!"num:i($osIndex)"!]u, [!ENDIF!][!"num:i($sessionIndex)"!]u, [!"num:i($partIndex)"!]u[!IF "$hasContexts='true'"!], [!"num:i($ctxStart+$ctxN)"!]u, [!"num:i($ctxN)"!]u, [!"num:i($ctxStart)"!]u[!ENDIF!] }[!IF "$swcIndex+1<$swcCount"!],[!ENDIF!]
[!ELSEIF "$multi='false' or $home=$partRef"!][!//
[!IF "$which='session'"!][!//
  { [!CALL "SizedHex","v"="$sid","max"="$maxSession"!], [!"num:i($localRow)"!]u, [!"num:i($swcIndex)"!]u }[!IF "$localRow+1<$localSwcs"!],[!ENDIF!]
[!ELSE!][!//
  { [!"num:i($swcIndex)"!]u, [!IF "$injection='true'"!]Rte_Call_InjectCallback_[!"$swcName"!]_InjectCall[!ELSE!]NULL_PTR[!ENDIF!], [!IF "$notifier='true'"!]Rte_Call_SessionControlCallback_[!"$swcName"!]_LogLevelChangedNotification, Rte_Call_SessionControlCallback_[!"$swcName"!]_TraceStatusChangedNotification[!ELSE!]NULL_PTR, NULL_PTR[!ENDIF!] }[!IF "$localRow+1<$localSwcs"!],[!ENDIF!]
[!ENDIF!][!//
[!VAR "localRow" = "$localRow+1"!][!//
[!ENDIF!][!//
[!VAR "ctxStart" = "$ctxStart+$ctxN"!][!//
[!VAR "swcIndex" = "$swcIndex+1"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "PartInfo"!][!NOCODE!][!//
[!VAR "partRef" = "string(OsAppEcucPartitionRef)"!][!//
[!VAR "app" = "as:name(.)"!][!//
[!VAR "localChannels" = "count(as:modconf('Dlt')/DltConfigSet/DltLogOutput/DltLogChannel/*[DltTxPdu/DltEcucPartitionRef=$partRef])"!][!//
[!VAR "localSwcs" = "count(as:modconf('Dlt')/DltSwc/*[DltEcucPartitionRef=$partRef])"!][!//
[!VAR "localRx" = "count(as:modconf('Dlt')/DltConfigSet/DltRxPdu/*[DltEcucPartitionRef=$partRef])"!][!//
[!VAR "suffix" = "''"!][!//
[!IF "$partitionCount>1"!][!VAR "suffix" = "$app"!][!ENDIF!][!//
[!CALL "OwnerIndex","path"="$partRef"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "InternalCore", "ext"=""!][!NOCODE!][!//
[!VAR "internal" = "$externalCores"!][!//
[!VAR "internalIndex" = "0"!][!//
[!FOR "candidate"="0" TO "$externalCores - 1"!][!//
[!IF "contains($usedCores,concat('|',num:i($candidate),'|'))"!][!//
[!IF "num:i($candidate)=num:i($ext)"!][!VAR "internal" = "$internalIndex"!][!ENDIF!][!//
[!VAR "internalIndex" = "$internalIndex+1"!][!//
[!ENDIF!][!//
[!ENDFOR!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "InjectionFunctions"!][!//
[!IF "$injection='true'"!][!//
[!LOOP "$swcs"!][!//
[!IF "$multi='false' or string(DltEcucPartitionRef)=$partRef"!][!//
FUNC(void, DLT_CODE) Dlt_InjectCall_[!"num:i(DltSwcSessionId)"!](
  Dlt_ApplicationIDType AppId,
  Dlt_ContextIDType ContextId,
  uint32 ServiceId,
  uint32 DataLength,
  P2CONST(uint8, AUTOMATIC, DLT_CONST) Data)
{
  Dlt_InjectCall(
    (Dlt_SessionIDType)[!"num:i(DltSwcSessionId)"!]u,
    AppId,
    ContextId,
    ServiceId,
    DataLength,
    Data);
}
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
