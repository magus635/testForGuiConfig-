[!NOCODE!][!//
[!/* The PduR handle identifies the route, while TxConfirmationPduId
     identifies the connection in the Dcm confirmation table. */!]
[!VAR "bufferRows" = "''"!][!//
[!VAR "bufferMap" = "'|'"!][!//
[!VAR "bufferCount" = "0"!][!//
[!VAR "bufferMax" = "0"!][!//
[!LOOP "DcmConfigSet/DcmDsl/DcmDslBuffer/*"!][!//
[!VAR "bufferId" = "substring(concat('000',num:i($bufferCount)),string-length(string(num:i($bufferCount)))+1)"!][!//
[!IF "DcmDslBufferSize>$bufferMax"!][!VAR "bufferMax" = "num:i(DcmDslBufferSize)"!][!ENDIF!][!//
[!VAR "bufferMap" = "concat($bufferMap,as:name(.),':',num:i($bufferCount),'|')"!][!//
[!VAR "bufferRows" = "concat($bufferRows,'{ Dcm_CfgNetBuffer_',$bufferId,', ',num:i(DcmDslBufferSize),'u };')"!][!//
[!VAR "bufferCount" = "$bufferCount+1"!][!//
[!ENDLOOP!][!//
[!VAR "protocolRows" = "''"!][!//
[!VAR "protocolMap" = "'|'"!][!//
[!VAR "protocolCount" = "0"!][!//
[!VAR "protoDefines" = "''"!][!//
[!VAR "defaultDem" = "'255'"!][!//
[!VAR "protoVals" = "'DCM_OBD_ON_CAN DCM_OBD_ON_FLEXRAY DCM_OBD_ON_IP DCM_UDS_ON_CAN DCM_UDS_ON_FLEXRAY DCM_UDS_ON_IP'"!][!//
[!LOOP "node:order(DcmConfigSet/DcmDsl/DcmDslProtocol/DcmDslProtocolRow/*,'DcmDslProtocolPriority')"!][!//
[!VAR "proto" = "DcmDslProtocolID"!][!//
[!VAR "pid" = "0"!][!//
[!LOOP "text:split($protoVals,' ')"!][!//
[!IF ".=$proto"!][!BREAK!][!ENDIF!][!VAR "pid" = "$pid+1"!][!//
[!ENDLOOP!][!//
[!IF "starts-with($proto,'DCM_SUPPLIER_')"!][!VAR "pid" = "num:i(substring-after($proto,'DCM_SUPPLIER_'))+239"!][!//
[!ELSEIF "$pid>=6"!][!ERROR!]Unknown Dcm_ProtocolType [!"$proto"!].[!ENDERROR!][!ENDIF!]
[!VAR "protocolMap" = "concat($protocolMap,as:name(.),':',num:i($protocolCount),'|')"!][!//
[!VAR "protoDefines" = "concat($protoDefines,'DcmDslProtocolRow_',as:name(.),' ',num:i($pid),'u;')"!][!//
[!VAR "demClient" = "'255u'"!][!//
[!IF "node:refexists(DcmDemClientRef)"!][!//
[!VAR "demClient" = "concat('DemConf_DemClient_',as:name(node:ref(DcmDemClientRef)))"!][!//
[!IF "$defaultDem='255'"!][!VAR "defaultDem" = "$demClient"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "pend" = "text:toupper(DcmSendRespPendOnTransToBoot)"!][!//
[!VAR "buffer" = "as:name(node:ref(DcmDslProtocolRxBufferID))"!][!//
[!VAR "bRef" = "substring-before(substring-after($bufferMap,concat('|',$buffer,':')),'|')"!][!//
[!IF "string-length($bRef)=0"!][!ERROR!]Unresolved Dcm buffer on [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!CALL "Ticks", "seconds"="DcmTimStrP2ServerAdjust", "roundUp"="'no'"!][!//
[!VAR "adj" = "$ticks"!][!//
[!CALL "Ticks", "seconds"="DcmTimStrP2StarServerAdjust", "roundUp"="'no'"!][!//
[!VAR "adjStar" = "$ticks"!][!//
[!VAR "protocolRows" = "concat($protocolRows,'{ { ',$adj,'u, ',$adjStar,'u }, ',num:i(DcmDslProtocolMaximumResponseSize),'u, ',num:i($pid),'u, ',num:i(DcmDslProtocolPriority),'u, ',$pend,', ',$bRef,'u, ',$demClient,', 0u };')"!][!//
[!VAR "protocolCount" = "$protocolCount+1"!][!//
[!ENDLOOP!][!//

[!VAR "netMap" = "'|'"!][!//
[!VAR "networkRows" = "''"!][!//
[!VAR "primaryChannel" = "''"!][!//
[!VAR "channelCount" = "0"!][!//
[!VAR "connRows" = "''"!][!//
[!VAR "connMap" = "'|'"!][!//
[!VAR "connHandles" = "''"!][!//
[!VAR "connCount" = "0"!][!//
[!VAR "txOwners" = "'|'"!][!//
[!VAR "txCount" = "0"!][!//
[!VAR "txDefines" = "''"!][!//
[!VAR "periodicDefines" = "''"!][!//
[!VAR "periodicCount" = "0"!][!//
[!VAR "periodicSize" = "0"!][!//
[!LOOP "node:order(DcmConfigSet/DcmDsl/DcmDslProtocol/DcmDslProtocolRow/*/DcmDslConnection/*/DcmDslMainConnection/*,'DcmDslProtocolRxConnectionId')"!][!//
[!VAR "cid" = "num:i(DcmDslProtocolRxConnectionId)"!][!//
[!IF "contains($connMap,concat('|',$cid,':'))"!][!ERROR!]Duplicate connection ID [!"$cid"!].[!ENDERROR!][!ENDIF!]
[!VAR "connMap" = "concat($connMap,$cid,':',num:i($connCount),'|')"!][!//
[!VAR "protIndex" = "substring-before(substring-after($protocolMap,concat('|',as:name(../../../..),':')),'|')"!][!//
[!VAR "channel" = "''"!][!//
[!LOOP "DcmDslProtocolRx/*"!][!//
[!VAR "refName" = "as:name(node:ref(DcmDslProtocolRxComMChannelRef))"!][!//
[!IF "string-length($channel)>0 and $channel!=$refName"!][!ERROR!]Inconsistent ComM channel on connection [!"$cid"!].[!ENDERROR!][!ENDIF!]
[!VAR "channel" = "$refName"!][!//
[!ENDLOOP!][!//
[!IF "string-length($channel)=0"!][!ERROR!]No ComM channel for Dcm connection [!"$cid"!].[!ENDERROR!][!ENDIF!]
[!IF "not(contains($netMap,concat('|',$channel,':')))"!][!//
[!IF "$channelCount=0"!][!VAR "primaryChannel" = "concat('ComMConf_ComMChannel_',$channel)"!][!ENDIF!][!//
[!VAR "netMap" = "concat($netMap,$channel,':',num:i($channelCount),'|')"!][!//
[!VAR "networkRows" = "concat($networkRows,'ComMConf_ComMChannel_',$channel,';')"!][!//
[!VAR "channelCount" = "$channelCount+1"!][!//
[!ENDIF!][!//
[!VAR "netIndex" = "substring-before(substring-after($netMap,concat('|',$channel,':')),'|')"!][!//
[!VAR "connHandles" = "concat($connHandles,$netIndex,'u;')"!][!//
[!VAR "flags" = "0"!][!//
[!VAR "route" = "'0u'"!][!//
[!IF "count(DcmDslProtocolTx/*)=0"!][!VAR "flags" = "2"!][!ENDIF!][!//
[!IF "DcmDslChannelReadyIndicationEnabled='true'"!][!VAR "flags" = "$flags+4"!][!ENDIF!][!//
[!LOOP "DcmDslProtocolTx/*"!][!//
[!VAR "txRef" = "DcmDslProtocolTxPduRef"!][!//
[!VAR "txId" = "num:i(DcmDslTxConfirmationPduId)"!][!//
[!VAR "txDefines" = "concat($txDefines,'DcmDslProtocolTx_',as:name(.),' ',$txId,'u;')"!][!//
[!VAR "txOwners" = "concat($txOwners,$txId,':',num:i($connCount),'|')"!][!//
[!VAR "txCount" = "$txCount+1"!][!//
[!VAR "hits" = "0"!][!//
[!LOOP "as:modconf('PduR')/PduRRoutingTables/PduRRoutingTable/*/PduRRoutingPath/*/PduRSrcPdu/*[PduRSrcPduRef=$txRef]"!][!//
[!VAR "route" = "concat('PduRConf_PduRSrcPdu_',as:name(.))"!][!//
[!VAR "hits" = "$hits+1"!][!//
[!ENDLOOP!][!//
[!IF "$hits!=1"!][!ERROR!]Expected one PduR source for [!"$txRef"!], got [!"num:i($hits)"!].[!ENDERROR!][!ENDIF!]
[!ENDLOOP!][!//
[!VAR "source" = "text:toupper(substring-after(num:inttohex(DcmDslProtocolRxTesterSourceAddr,4),'0x'))"!][!//
[!VAR "target" = "text:toupper(substring-after(num:inttohex(DcmDslPhysicalEcuAddress,4),'0x'))"!][!//
[!VAR "flagByte" = "text:toupper(substring-after(num:inttohex($flags,2),'0x'))"!][!//
[!VAR "connRows" = "concat($connRows,'{ ',$cid,'u, 0x',$source,'u, ',$route,', ',$netIndex,'u, ',$protIndex,'u, 0x',$target,'u, 0x',$flagByte,'u, 0u };')"!][!//
[!IF "node:refexists(DcmDslPeriodicTranmissionConRef)"!][!//
[!LOOP "node:ref(DcmDslPeriodicTranmissionConRef)/DcmDslPeriodicConnection/*"!][!//
[!VAR "txId" = "num:i(DcmDslPeriodicTxConfirmationPduId)"!][!//
[!VAR "periodicDefines" = "concat($periodicDefines,'DcmDslPeriodicConnection_',as:name(.),' ',$txId,'u;')"!][!//
[!VAR "periodicCount" = "$periodicCount+1"!][!//
[!VAR "txOwners" = "concat($txOwners,$txId,':',num:i($connCount),'|')"!][!//
[!VAR "txCount" = "$txCount+1"!][!//
[!VAR "pSize" = "node:ref(DcmDslPeriodicTxPduRef)/PduLength"!][!//
[!IF "$pSize>$periodicSize"!][!VAR "periodicSize" = "num:i($pSize)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "connCount" = "$connCount+1"!][!//
[!ENDLOOP!][!//
[!VAR "rxCount" = "0"!][!//
[!VAR "rxRows" = "''"!][!//
[!VAR "rxDefines" = "''"!][!//
[!LOOP "node:order(DcmConfigSet/DcmDsl/DcmDslProtocol/DcmDslProtocolRow/*/DcmDslConnection/*/DcmDslMainConnection/*/DcmDslProtocolRx/*,'DcmDslProtocolRxPduId')"!][!//
[!IF "num:i(DcmDslProtocolRxPduId)!=$rxCount"!][!ERROR "DcmDslProtocolRxPduId must be consecutive from zero"!][!ENDIF!][!//
[!VAR "rxDefines" = "concat($rxDefines,'DcmDslProtocolRx_',as:name(.),' ',num:i($rxCount),'u;')"!][!//
[!VAR "owner" = "substring-before(substring-after($connMap,concat('|',num:i(../../DcmDslProtocolRxConnectionId),':')),'|')"!][!//
[!VAR "functional" = "'FALSE'"!][!//
[!IF "DcmDslProtocolRxAddrType='DCM_FUNCTIONAL_TYPE'"!][!VAR "functional" = "'TRUE'"!][!ENDIF!][!//
[!VAR "rxRows" = "concat($rxRows,'{ ',$functional,', ',$owner,'u };')"!][!//
[!VAR "rxCount" = "$rxCount+1"!][!//
[!ENDLOOP!][!//
[!VAR "txRows" = "''"!][!//
[!IF "$txCount>0"!][!//
[!FOR "id" = "0" TO "$txCount - 1"!][!//
[!VAR "owner" = "substring-before(substring-after($txOwners,concat('|',num:i($id),':')),'|')"!][!//
[!IF "string-length($owner)=0"!][!ERROR "Dcm Tx confirmation IDs must be unique and consecutive from zero"!][!ENDIF!][!//
[!VAR "txRows" = "concat($txRows,$owner,'u;')"!][!//
[!ENDFOR!][!//
[!ENDIF!][!//
[!VAR "networkLookup" = "concat(num:i($channelCount),'u;',$networkRows)"!][!//
[!VAR "allMap" = "''"!][!//
[!IF "$svc28='true'"!][!//
[!LOOP "DcmConfigSet/DcmDsp/DcmDspComControl/DcmDspComControlAllChannel/*"!][!//
[!VAR "name" = "as:name(node:ref(DcmDspAllComMChannelRef))"!][!//
[!VAR "index" = "substring-before(substring-after($netMap,concat('|',$name,':')),'|')"!][!//
[!IF "string-length($index)>0"!][!VAR "allMap" = "concat($allMap,$index,'u;')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "string-length($allMap)>0"!][!VAR "allMap" = "concat(num:i(count(text:split($allMap,';'))),'u;',$allMap)"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
