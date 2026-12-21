[!NOCODE!][!//
[!INCLUDE "Dlt_Values.m"!][!//
[!/* Always distinguish configuration order, handle order and the
     deterministic ROM order used by the Vector ComStackLib. */!]
[!VAR "linkTime" = "false()"!][!//
[!IF "var:defined('implementation_config_variant')"!][!//
[!VAR "linkTime" = "string($implementation_config_variant)='VARIANT-LINK-TIME'"!][!//
[!ENDIF!][!//
[!VAR "pdur" = "DltGeneral/DltComLayer='PduR'"!][!//
[!VAR "report" = "DltGeneral/DltGeneralDevErrorDetect='true'"!][!//
[!VAR "detect" = "$report='true' or DltGeneral/DltSafeBswChecks='true'"!][!//
[!VAR "injection" = "$pdur='true' and DltGeneral/DltGeneralInjectionSupport='true'"!][!//
[!VAR "traffic" = "$pdur='true' and DltGeneral/DltGeneralTrafficShapingSupport='true'"!][!//
[!VAR "nv" = "$pdur='true' and DltGeneral/DltGeneralNvRAMSupport='true'"!][!//
[!VAR "multi" = "DltGeneral/DltSupportMultiPartition='true'"!][!//
[!VAR "timestamp" = "$pdur='true' and DltGeneral/DltGeneralTimeStampSupport='true'"!][!//
[!VAR "gpt" = "node:refexists(DltGeneral/DltGeneralGptChannelRef)"!][!//
[!VAR "stbm" = "$timestamp='true' and node:refexists(DltGeneral/DltGeneralStbMTimeBaseRef)"!][!//
[!VAR "measurement" = "node:exists(DltGeneral/DltGetMeasurementTimestampFct)"!][!//
[!VAR "rxEnabled" = "DltGeneral/DltGeneralRxDataPathSupport='true'"!][!//
[!VAR "proto" = "DltConfigSet/DltProtocol"!][!//
[!VAR "level" = "string(DltConfigSet/DltLogLevelSetting/DltDefaultLogLevel)"!][!//
[!VAR "trace" = "DltConfigSet/DltTraceStatusSetting/DltDefaultTraceStatus='true'"!][!//
[!VAR "cycle" = "num:i(DltGeneral/DltMainFunctionCycleTime*1000)"!][!//
[!VAR "maxApps" = "num:i(DltGeneral/DltMaxNumberOfApplications)"!][!//
[!VAR "maxContexts" = "num:i(DltGeneral/DltMaxNumberOfContextsPerApplication)"!][!//
[!VAR "messages" = "node:order(DltNonVerboseMessage/*,'DltMessageId')"!][!//
[!VAR "messageCount" = "num:i(count($messages))"!][!//
[!VAR "demCount" = "num:i(count(as:modconf('Dem')/DemConfigSet/DemEventParameter/*))"!][!//
[!VAR "swcs" = "node:order(DltSwc/*,'DltSwcSessionId')"!][!//
[!VAR "swcCount" = "num:i(count($swcs))"!][!//
[!VAR "contextCount" = "num:i(count(DltSwc/*/DltSwcContext/*))"!][!//
[!VAR "hasContexts" = "$contextCount>0"!][!//
[!VAR "thresholds" = "DltConfigSet/DltLogLevelSetting/DltLogLevelThreshold/*"!][!//
[!VAR "traces" = "DltConfigSet/DltTraceStatusSetting/DltTraceStatusAssignment/*"!][!//
[!VAR "assignments" = "DltConfigSet/DltLogOutput/DltLogChannelAssignment/*"!][!//
[!VAR "channels" = "node:order(DltConfigSet/DltLogOutput/DltLogChannel/*,'DltLogChannelId')"!][!//
[!VAR "channelCount" = "num:i(count($channels))"!][!//
[!VAR "defaultName" = "as:name(node:ref(DltConfigSet/DltLogOutput/DltDefaultLogChannelRef))"!][!//
[!VAR "defaultIndex" = "-1"!][!//
[!VAR "rxPdus" = "node:order(DltConfigSet/DltRxPdu/*,'DltRxPduId')"!][!//
[!VAR "rxCount" = "num:i(count($rxPdus))"!][!//
[!VAR "rxLength" = "0"!][!//
[!VAR "txPdus" = "node:order(DltConfigSet/DltLogOutput/DltLogChannel/*/DltTxPdu/*,'DltTxPduId')"!][!//
[!VAR "osApps" = "node:order(as:modconf('Os')/OsApplication/*,'SHORT-NAME')"!][!//
[!VAR "osCount" = "num:i(count($osApps))"!][!//
[!VAR "osCores" = "num:i(count(as:modconf('Os')/OsCore/*))"!][!//
[!IF "$osCores=0"!][!VAR "osCores" = "1"!][!ENDIF!][!//
[!VAR "partitions" = "'|'"!][!//
[!VAR "usedCores" = "'|'"!][!//
[!VAR "partitionCount" = "0"!][!//
[!VAR "internalCores" = "0"!][!//
[!VAR "externalCores" = "0"!][!//
[!VAR "maxBuffer" = "0"!][!//
[!VAR "maxMessage" = "0"!][!//
[!VAR "maxTx" = "0"!][!//
[!VAR "maxBudget" = "0"!][!//
[!VAR "maxTimer" = "0"!][!//
[!VAR "maxSession" = "0"!][!//
[!VAR "mapSize" = "0"!][!//
[!VAR "notify" = "false()"!][!//
[!VAR "debugMode" = "''"!][!//
[!VAR "debugInit" = "''"!][!//

[!MACRO "ChannelValues"!][!NOCODE!][!//
[!/* Java truncates both intervals to milliseconds before division. */!][!//
[!VAR "timeout" = "num:i(num:i(DltLogChannelBufferOverflowTimer*1000) div $cycle)+1"!][!//
[!IF "$timeout mod $cycle>0"!][!VAR "timeout" = "$timeout+1"!][!ENDIF!][!//
[!VAR "budget" = "0"!][!//
[!IF "$traffic='true' and node:exists(DltLogChannelTrafficShapingBandwidth)"!][!//
[!VAR "budget" = "num:i(num:i(DltLogChannelTrafficShapingBandwidth div 8) div $frequency)"!][!//
[!ENDIF!][!//
[!VAR "txLength" = "num:i(node:ref(DltTxPdu/DltTxPduIdRef)/PduLength)"!][!//
[!VAR "globalTx" = "string(DltTxPdu/DltTxPduIdRef)"!][!//
[!VAR "pduR" = "as:modconf('PduR')/PduRRoutingTables/PduRRoutingTable/*/PduRRoutingPath/*/PduRSrcPdu/*[PduRSrcPduRef=$globalTx]"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "ContextChannels"!][!NOCODE!][!//
[!/* Resolve all routes for one SWC context. If none was configured,
     the default channel contributes exactly one element. */!]
[!VAR "ctxPath" = "node:path(.)"!][!//
[!VAR "channelNames" = "'|'"!][!//
[!VAR "routeCount" = "0"!][!//
[!LOOP "$assignments"!][!//
[!IF "node:path(node:ref(DltLogChannelAssignmentSwcContextRef))=$ctxPath"!][!//
[!VAR "chKey" = "as:name(node:ref(DltLogChannelRef))"!][!//
[!IF "not(contains($channelNames,concat('|',$chKey,'|')))"!][!//
[!VAR "channelNames" = "concat($channelNames,$chKey,'|')"!][!//
[!VAR "routeCount" = "$routeCount+1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$routeCount=0"!][!VAR "channelNames" = "concat('|',$defaultName,'|')"!][!VAR "routeCount" = "1"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!IF "$cycle<1 or $cycle>1000"!][!ERROR "DltMainFunctionCycleTime must give a nonzero millisecond cycle and frequency"!][!ENDIF!][!//
[!VAR "frequency" = "num:i(1 div DltGeneral/DltMainFunctionCycleTime)"!][!//
[!IF "$channelCount=0"!][!ERROR "At least one DltLogChannel is required"!][!ENDIF!][!//
[!IF "$pdur='true' and $swcCount<1"!][!ERROR "Dlt over PduR requires at least one DltSwc"!][!ENDIF!][!//
[!IF "$pdur='false' and ($rxEnabled='true' or $rxCount>0 or count($txPdus)>0 or $multi='true')"!][!//
[!ERROR "Dlt over XCP does not use DltRxPdu, DltTxPdu or multiple partitions"!][!//
[!ENDIF!][!//
[!IF "$pdur='true' and (($rxEnabled='true' and $rxCount!=1) or ($rxEnabled='false' and $rxCount>0))"!][!ERROR "Dlt Rx support requires exactly one receive PDU when enabled"!][!ENDIF!][!//
[!IF "$nv='true' and not(node:refexists(DltGeneral/DltGeneralNvRamRef))"!][!ERROR "Dlt NvRAM support requires a valid NvM block"!][!ENDIF!][!//
[!IF "node:exists(DltConfigSet/DltProtocol/DltEcuId/DltEcuIdCalloutChoice)"!][!ERROR "This SIP requires DltEcuIdValueChoice instead of an ECU ID callout"!][!ENDIF!][!//
[!VAR "i" = "0"!][!//
[!VAR "ids" = "'|'"!][!//
[!VAR "txRefs" = "'|'"!][!//
[!LOOP "DltConfigSet/DltLogOutput/DltLogChannel/*"!][!//
[!IF "as:name(.)=$defaultName"!][!VAR "defaultIndex" = "$i"!][!ENDIF!][!//
[!IF "string-length(DltLogChannelId)!=4 or contains($ids,concat('|',DltLogChannelId,'|'))"!][!ERROR!]DltLogChannelId on [!"as:name(.)"!] must be unique and four bytes long.[!ENDERROR!][!ENDIF!]
[!VAR "ids" = "concat($ids,DltLogChannelId,'|')"!][!//
[!IF "num:i(DltLogChannelBufferSize)<256 or num:i(DltLogChannelMaxMessageLength)>=num:i(DltLogChannelBufferSize)"!][!//
[!ERROR!]Insufficient Dlt log buffer on [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!IF "num:i(DltLogChannelBufferSize)>$maxBuffer"!][!VAR "maxBuffer" = "num:i(DltLogChannelBufferSize)"!][!ENDIF!][!//
[!IF "num:i(DltLogChannelMaxMessageLength)>$maxMessage"!][!VAR "maxMessage" = "num:i(DltLogChannelMaxMessageLength)"!][!ENDIF!][!//
[!VAR "mode" = "text:toupper(DltLogChannelDebugMode)"!][!//
[!VAR "initial" = "text:toupper(string(DltLogChannelInitialDebugEvent))"!][!//
[!IF "$i=0"!][!VAR "debugMode" = "concat('ALL_',$mode)"!][!VAR "debugInit" = "concat('ALL_',$initial)"!][!ENDIF!][!//
[!IF "$debugMode!=concat('ALL_',$mode)"!][!VAR "debugMode" = "'MIXED'"!][!ENDIF!][!//
[!IF "$debugInit!=concat('ALL_',$initial)"!][!VAR "debugInit" = "'MIXED'"!][!ENDIF!][!//
[!IF "$pdur='true'"!][!//
[!CALL "ChannelValues"!][!//
[!IF "not(node:exists(DltTxPdu/DltTxPduId)) or DltTxPdu/DltTxPduUsesTp!='true' or $txLength<1 or count($pduR)!=1 or contains($txRefs,concat('|',$globalTx,'|'))"!][!//
[!ERROR!]Check DltTxPdu ID, TP and unique PduRSrcPdu reference for [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!VAR "txRefs" = "concat($txRefs,$globalTx,'|')"!][!//
[!IF "$traffic='true' and node:exists(DltLogChannelTrafficShapingBandwidth) and $budget<num:i(DltLogChannelMaxMessageLength)"!][!ERROR!]Dlt traffic shaping cannot send one complete message on [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!IF "$budget>$maxBudget"!][!VAR "maxBudget" = "$budget"!][!ENDIF!][!//
[!IF "$txLength>$maxTx"!][!VAR "maxTx" = "$txLength"!][!ENDIF!][!//
[!IF "$timeout>$maxTimer"!][!VAR "maxTimer" = "$timeout"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "i" = "$i+1"!][!//
[!ENDLOOP!][!//
[!IF "$defaultIndex<0"!][!ERROR "DltDefaultLogChannelRef must resolve to a configured channel"!][!ENDIF!][!//
[!LOOP "$rxPdus"!][!//
[!VAR "rxLength" = "num:i(node:ref(DltRxPduIdRef)/PduLength)"!][!//
[!IF "$rxLength<1 or DltRxPduUsesTp!='true' or not(node:exists(DltRxPduId))"!][!ERROR "DltRxPdu needs TP, an ID and an EcuC PDU"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "nextSession" = "4096"!][!//
[!VAR "uniqueApps" = "0"!][!//
[!VAR "appIds" = "'|'"!][!//
[!VAR "ctxIds" = "'|'"!][!//
[!VAR "dupApp" = "false()"!][!//
[!VAR "dupCtx" = "false()"!][!//
[!VAR "pairs" = "'|'"!][!//
[!LOOP "$assignments"!][!//
[!IF "not(node:refexists(DltLogChannelAssignmentSwcContextRef)) or not(node:refexists(DltLogChannelRef))"!][!ERROR "Unresolved Dlt log channel assignment"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "$swcs"!][!//
[!IF "num:i(DltSwcSessionId)!=$nextSession"!][!ERROR!]DltSwcSessionId must be contiguous from 4096. Check [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!VAR "maxSession" = "$nextSession"!][!//
[!VAR "nextSession" = "$nextSession+1"!][!//
[!IF "DltSwcSupportLogLevelAndTraceStatusChangeNotification='true'"!][!VAR "notify" = "true()"!][!ENDIF!][!//
[!LOOP "DltSwcContext/*"!][!//
[!VAR "appCode" = "string(DltSwcApplicationId)"!][!//
[!VAR "ctxCode" = "string(DltSwcContextId)"!][!//
[!VAR "pair" = "concat($appCode,':',$ctxCode)"!][!//
[!IF "contains($pairs,concat('|',$pair,'|'))"!][!ERROR!]Duplicate Dlt ID pair [!"$pair"!].[!ENDERROR!][!ENDIF!]
[!IF "$appCode='DEM' or $appCode='DET' or string-length($appCode)>4 or string-length($ctxCode)>4"!][!ERROR!]Invalid or reserved Dlt code [!"$pair"!].[!ENDERROR!][!ENDIF!]
[!IF "contains($appIds,concat('|',$appCode,'|'))"!][!VAR "dupApp" = "true()"!][!ELSE!][!VAR "uniqueApps" = "$uniqueApps+1"!][!ENDIF!][!//
[!IF "contains($ctxIds,concat('|',$ctxCode,'|'))"!][!VAR "dupCtx" = "true()"!][!ENDIF!][!//
[!VAR "appIds" = "concat($appIds,$appCode,'|')"!][!//
[!VAR "ctxIds" = "concat($ctxIds,$ctxCode,'|')"!][!//
[!VAR "pairs" = "concat($pairs,$pair,'|')"!][!//
[!CALL "ContextChannels"!][!//
[!VAR "mapSize" = "$mapSize+$routeCount"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!VAR "couples" = "'EACH_ID_COUPLE_UNIQUE'"!][!//
[!IF "$contextCount=0"!][!VAR "couples" = "'ZERO'"!][!//
[!ELSEIF "$dupApp='true' and $dupCtx='true'"!][!VAR "couples" = "'BOTH_ID_TYPES_HAVE_DUPLICATES'"!][!//
[!ELSEIF "$dupApp='true'"!][!VAR "couples" = "'SOME_APP_IDS_DUPLICATE'"!][!//
[!ELSEIF "$dupCtx='true'"!][!VAR "couples" = "'SOME_CONTEXT_IDS_DUPLICATE'"!][!ENDIF!][!//
[!IF "$multi='true'"!][!//
[!LOOP "$osApps"!][!//
[!VAR "owner" = "string(OsAppEcucPartitionRef)"!][!//
[!IF "string-length($owner)>0 and count(as:modconf('Dlt')/DltSwc/*[DltEcucPartitionRef=$owner])>0"!][!//
[!VAR "partitions" = "concat($partitions,as:name(.),'|')"!][!//
[!VAR "partitionCount" = "$partitionCount+1"!][!//
[!VAR "core" = "num:i(node:ref(OsApplicationCoreRef)/EcucCoreId)"!][!//
[!IF "not(contains($usedCores,concat('|',$core,'|')))"!][!//
[!VAR "usedCores" = "concat($usedCores,$core,'|')"!][!//
[!VAR "internalCores" = "$internalCores+1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$partitionCount<1"!][!ERROR "Dlt multi-partition mode requires SWCs mapped to OS applications"!][!ENDIF!][!//
[!ELSE!][!//
[!VAR "partitionCount" = "1"!][!VAR "internalCores" = "1"!][!//
[!ENDIF!][!//
[!VAR "externalCores" = "num:i(count(as:modconf('EcuC')/EcucHardware/EcucCoreDefinition/*))"!][!//
[!IF "$externalCores=0"!][!VAR "externalCores" = "1"!][!ENDIF!][!//
[!INCLUDE "Dlt_Validate.m"!][!//
[!ENDNOCODE!][!//
