[!NOCODE!][!//
[!/* Resolve both endpoints by EcuC PDU reference, never by matching
     Xcp and CanIf short names or by pairing two unordered lists. */!]
[!MACRO "CanPair"!][!NOCODE!][!//
[!VAR "rxGlobal" = "string(XcpRxPduRef)"!][!//
[!VAR "busRx" = "as:modconf('CanIf')/CanIfInitCfg/CanIfRxPduCfg/*[CanIfRxPduRef=$rxGlobal]"!][!//
[!VAR "canPair" = "count($busRx)=1"!][!//
[!IF "$canPair='true'"!][!//
[!IF "not(node:refexists(XcpRxPduRef)) or not(node:refexists(XcpTxPduContRef))"!][!//
[!ERROR!]Missing Xcp receive PDU or XcpTxPduContRef on [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!VAR "peer" = "node:ref(XcpTxPduContRef)"!][!//
[!VAR "txGlobal" = "string($peer/XcpTxPduRef)"!][!//
[!VAR "busTx" = "as:modconf('CanIf')/CanIfInitCfg/CanIfTxPduCfg/*[CanIfTxPduRef=$txGlobal]"!][!//
[!IF "count($busTx)!=1 or not(node:refexists($peer/XcpTxPduRef))"!][!//
[!ERROR!]Expected one CanIf Tx PDU for [!"$txGlobal"!].[!ENDERROR!]
[!ENDIF!][!//
[!VAR "rxSize" = "num:i(node:ref(XcpRxPduRef)/PduLength)"!][!//
[!VAR "txSize" = "num:i(node:ref($peer/XcpTxPduRef)/PduLength)"!][!//
[!VAR "limit" = "$rxSize"!][!//
[!IF "$txSize<$limit"!][!VAR "limit" = "$txSize"!][!ENDIF!][!//
[!VAR "channelCto" = "$canCto"!][!//
[!VAR "channelDto" = "$canDto"!][!//
[!IF "$channelCto>$limit"!][!VAR "channelCto" = "$limit"!][!ENDIF!][!//
[!IF "$channelDto>$limit"!][!VAR "channelDto" = "$limit"!][!ENDIF!][!//
[!IF "$limit<8 or $rxSize>64 or $txSize>64"!][!//
[!ERROR!]Invalid CAN PDU length for [!"as:name(.)"!]. XCP on CAN needs 8 to 64 bytes.[!ENDERROR!]
[!ENDIF!][!//
[!ELSEIF "count($busRx)>1 or $layerCount=1"!][!//
[!ERROR!]Expected one CanIf Rx PDU for [!"$rxGlobal"!].[!ENDERROR!]
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!VAR "channelCount" = "0"!][!//
[!VAR "canPduSize" = "0"!][!//
[!VAR "paired" = "'|'"!][!//
[!IF "$canIndex>=0"!][!//
[!LOOP "$rx"!][!//
[!CALL "CanPair"!][!//
[!IF "$canPair='true'"!][!//
[!IF "num:i(XcpRxPduId)!=$channelCount"!][!ERROR "CAN XcpRxPduId must be contiguous from 0"!][!ENDIF!][!//
[!IF "contains($paired,concat('|',$txGlobal,'|'))"!][!ERROR!]Duplicate CAN XCP Tx association [!"$txGlobal"!].[!ENDERROR!][!ENDIF!]
[!VAR "paired" = "concat($paired,$txGlobal,'|')"!][!//
[!IF "$canPduSize<$txSize"!][!VAR "canPduSize" = "$txSize"!][!ENDIF!][!//
[!IF "$canPduSize<$rxSize"!][!VAR "canPduSize" = "$rxSize"!][!ENDIF!][!//
[!VAR "channelCount" = "$channelCount+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$channelCount=0"!][!ERROR "XcpOnCan needs at least one CAN channel"!][!ENDIF!][!//
[!/* XcpIdCalculator assigns Tx handles in ECUC order, independently
     of the stored ID. Preserve the mapping for symbol-name ordering. */!]
[!VAR "txHandles" = "'|'"!][!//
[!VAR "txNo" = "0"!][!//
[!LOOP "$tx"!][!//
[!VAR "globalPdu" = "string(XcpTxPduRef)"!][!//
[!IF "count(as:modconf('CanIf')/CanIfInitCfg/CanIfTxPduCfg/*[CanIfTxPduRef=$globalPdu])>0"!][!//
[!IF "not(contains($paired,concat('|',$globalPdu,'|')))"!][!ERROR!]Check CAN transmit handle or mapping on [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!VAR "txHandles" = "concat($txHandles,$globalPdu,'=',num:i($txNo),'|')"!][!//
[!VAR "txNo" = "$txNo+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
