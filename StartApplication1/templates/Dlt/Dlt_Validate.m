[!NOCODE!][!//
[!/* Cross-container checks from the protocol, timestamp, SWC and
     assignment validators. Fail before committing any output. */!]
[!VAR "protocolVersion" = "num:i(DltGeneral/DltProtocolVersion)"!][!//
[!IF "$protocolVersion!=1 and $protocolVersion!=2"!][!//
[!ERROR "DltProtocolVersion must be 1 or 2"!][!//
[!ENDIF!][!//
[!IF "$protocolVersion=2 and (DltGeneral/DltGeneralTimeStampSupport!='true' or DltGeneral/DltOsSoftwareTracing='true')"!][!//
[!ERROR "DLT protocol 2 requires timestamp support and does not allow OS software tracing"!][!//
[!ENDIF!][!//
[!IF "$proto/DltHeaderUseTimestamp='true' and DltGeneral/DltGeneralTimeStampSupport!='true'"!][!//
[!ERROR "A Dlt header timestamp requires global timestamp support"!][!//
[!ENDIF!][!//
[!IF "$timestamp='true' and $protocolVersion=1 and string($gpt)=string($measurement)"!][!//
[!ERROR "Choose one Dlt timestamp source: GPT or measurement callout"!][!//
[!ENDIF!][!//
[!IF "$pdur='true' and $rxEnabled='true'"!][!//
[!LOOP "$rxPdus"!][!//
[!VAR "globalRx" = "string(DltRxPduIdRef)"!][!//
[!IF "count(as:modconf('PduR')/PduRRoutingTables/PduRRoutingTable/*/PduRRoutingPath/*/PduRDestPdu/*[PduRDestPduRef=$globalRx])=0"!][!//
[!ERROR!]DltRxPdu [!"as:name(.)"!] has no matching PduR destination.[!ENDERROR!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "levelOwners" = "'|'"!][!//
[!LOOP "$thresholds"!][!//
[!VAR "key" = "node:path(node:ref(DltLogLevelThresholdSwcContextRef))"!][!//
[!IF "not(node:refexists(DltLogLevelThresholdSwcContextRef)) or contains($levelOwners,concat('|',$key,'|'))"!][!//
[!ERROR "Dlt log thresholds must point to distinct SWC contexts"!][!//
[!ENDIF!][!//
[!VAR "levelOwners" = "concat($levelOwners,$key,'|')"!][!//
[!ENDLOOP!][!//
[!VAR "traceOwners" = "'|'"!][!//
[!LOOP "$traces"!][!//
[!VAR "key" = "node:path(node:ref(DltTraceStatusAssignmentSwcContextRef))"!][!//
[!IF "not(node:refexists(DltTraceStatusAssignmentSwcContextRef)) or contains($traceOwners,concat('|',$key,'|'))"!][!//
[!ERROR "Dlt trace assignments must point to distinct SWC contexts"!][!//
[!ENDIF!][!//
[!VAR "traceOwners" = "concat($traceOwners,$key,'|')"!][!//
[!ENDLOOP!][!//
[!IF "$uniqueApps+2>$maxApps"!][!ERROR "DltMaxNumberOfApplications must include DEM and DET"!][!ENDIF!][!//
[!IF "$multi='true'"!][!//
[!LOOP "DltSwc/* | DltConfigSet/DltRxPdu/* | DltConfigSet/DltLogOutput/DltLogChannel/*/DltTxPdu/*"!][!//
[!VAR "ownerRef" = "string(DltEcucPartitionRef)"!][!//
[!IF "not(node:refexists(DltEcucPartitionRef)) or count(as:modconf('Os')/OsApplication/*[OsAppEcucPartitionRef=$ownerRef])!=1"!][!//
[!ERROR!]Dlt partition on [!"as:name(.)"!] must select one OS application.[!ENDERROR!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
