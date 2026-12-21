[!NOCODE!][!//
[!/* Derive the width and lifetime of each table from its own contents.
     A disabled traffic limit is represented by Java Long.MAX_VALUE. */!]
[!VAR "unlimited" = "$traffic!='true' or count(DltConfigSet/DltLogOutput/DltLogChannel/*/DltLogChannelTrafficShapingBandwidth)<$channelCount"!][!//
[!VAR "maxLocalChannels" = "$channelCount"!][!//
[!VAR "maxLocalSwcs" = "$swcCount"!][!//
[!VAR "osRows" = "$externalCores"!][!//
[!IF "$multi='true'"!][!//
[!VAR "osRows" = "$osCount"!][!//
[!VAR "maxLocalChannels" = "0"!][!//
[!VAR "maxLocalSwcs" = "0"!][!//
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
[!VAR "partRef" = "string(OsAppEcucPartitionRef)"!][!//
[!VAR "localChannels" = "count(as:modconf('Dlt')/DltConfigSet/DltLogOutput/DltLogChannel/*[DltTxPdu/DltEcucPartitionRef=$partRef])"!][!//
[!VAR "localSwcs" = "count(as:modconf('Dlt')/DltSwc/*[DltEcucPartitionRef=$partRef])"!][!//
[!IF "$localChannels>$maxLocalChannels"!][!VAR "maxLocalChannels" = "$localChannels"!][!ENDIF!][!//
[!IF "$localSwcs>$maxLocalSwcs"!][!VAR "maxLocalSwcs" = "$localSwcs"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

[!MACRO "ChannelRamFields"!][!//
[!LOOP "$txPdus"!][!//
[!IF "$multi!='true' or string(DltEcucPartitionRef)=$partRef"!][!//
[!VAR "handle" = "num:i(DltTxPduId)"!][!//
[!LOOP "$channels"!][!//
[!IF "num:i(DltTxPdu/DltTxPduId)=$handle"!][!//
  Dlt_LogChanInfoRamType [!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "PartitionRamTypes"!][!//
[!FOR "pass"="1" TO "3"!][!//
[!IF "$pass=1"!][!VAR "kind" = "'ContextRam'"!][!//
[!ELSEIF "$pass=2"!][!VAR "kind" = "'Initialized'"!][!//
[!ELSE!][!VAR "kind" = "'LogChanInfoRam'"!][!ENDIF!][!//
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
[!VAR "partRef" = "string(OsAppEcucPartitionRef)"!][!//
[!VAR "suffix" = "concat($kind,as:name(.),'StructS')"!][!//
typedef struct Dlt_[!"$suffix"!]Tag
{
[!IF "$pass=1"!][!//
  Dlt_ContextRamType [!"as:name(.)"!];
[!ELSEIF "$pass=2"!][!//
  Dlt_InitializedType Dlt_Initialized[!"as:name(.)"!];
[!ELSE!][!//
[!CALL "ChannelRamFields"!][!//
[!ENDIF!][!//
} Dlt_[!"$suffix"!]Type;
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDFOR!][!//
[!FOR "pass"="1" TO "3"!][!//
[!IF "$pass=1"!][!VAR "kind" = "'ContextRam'"!][!//
[!ELSEIF "$pass=2"!][!VAR "kind" = "'Initialized'"!][!//
[!ELSE!][!VAR "kind" = "'LogChanInfoRam'"!][!ENDIF!][!//
typedef union Dlt_[!"$kind"!]UTag
{
  Dlt_[!"$kind"!]Type raw[[!IF "$pass=3"!][!"num:i($maxLocalChannels)"!][!ELSE!]1[!ENDIF!]];
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
  Dlt_[!"$kind"!][!"as:name(.)"!]StructSType str[!"as:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
} Dlt_[!"$kind"!]UType;
[!ENDFOR!][!//
[!ENDMACRO!][!//

[!/* Use one member order for both the C type and every initializer.
     The provider groups fields by decreasing storage width. */!]
[!VAR "wide" = "''"!][!//
[!VAR "words" = "''"!][!//
[!VAR "bytes" = "''"!][!//
[!IF "$unlimited='true'"!][!VAR "wide" = "'MaxBytesPerMainFunctionToTransmit|'"!][!ENDIF!][!//
[!IF "$maxBuffer>65535"!][!VAR "wide" = "concat($wide,'LogChannelBufferSize|')"!][!//
[!ELSE!][!VAR "words" = "'LogChannelBufferSize|'"!][!ENDIF!][!//
[!VAR "wide" = "concat($wide,'LogChannelId|')"!][!//
[!IF "$maxTimer>65535"!][!VAR "wide" = "concat('LogChannelBufferOverflowTimer|',$wide)"!][!//
[!ELSEIF "$maxTimer>255"!][!VAR "words" = "concat('LogChannelBufferOverflowTimer|',$words)"!][!ENDIF!][!//
[!IF "$maxMessage>255"!][!VAR "words" = "concat($words,'LogChannelMaxMessageLength|')"!][!ENDIF!][!//
[!IF "$maxTx>255"!][!VAR "words" = "concat($words,'LowerLayerBufferSize|')"!][!ENDIF!][!//
[!IF "$unlimited='false'"!][!//
[!IF "$maxBudget>65535"!][!VAR "wide" = "concat($wide,'MaxBytesPerMainFunctionToTransmit|')"!][!//
[!ELSEIF "$maxBudget>255"!][!VAR "words" = "concat($words,'MaxBytesPerMainFunctionToTransmit|')"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "bytes" = "'LogChannelTraceStatus|DebugMode|InitialDebugEventState|LogChanInfoRomIdx|LogChanInfoRomPartitionIdx|'"!][!//
[!IF "$maxTimer<=255"!][!VAR "bytes" = "concat($bytes,'LogChannelBufferOverflowTimer|')"!][!ENDIF!][!//
[!IF "$maxMessage<=255"!][!VAR "bytes" = "concat($bytes,'LogChannelMaxMessageLength|')"!][!ENDIF!][!//
[!VAR "bytes" = "concat($bytes,'LogChannelMaxNumberOfRetries|LogChannelThreshold|LogChannelTxPduSNVOfDlt|LogChannelTxPduSNVOfPduR|')"!][!//
[!IF "$maxTx<=255"!][!VAR "bytes" = "concat($bytes,'LowerLayerBufferSize|')"!][!ENDIF!][!//
[!IF "$unlimited='false' and $maxBudget<=255"!][!VAR "bytes" = "concat($bytes,'MaxBytesPerMainFunctionToTransmit|')"!][!ENDIF!][!//
[!VAR "memberCount" = "15"!][!//
[!IF "$multi='true'"!][!VAR "bytes" = "concat($bytes,'OsAppId2PartIdxIdx|OsApplicationIdx|')"!][!VAR "memberCount" = "17"!][!ENDIF!][!//
[!VAR "memberList" = "concat($wide,$words,$bytes)"!][!//
[!MACRO "LogMembers"!][!//
[!FOR "fieldNo" = "1" TO "$memberCount"!][!//
[!VAR "field" = "text:split($memberList,'|')[num:i($fieldNo)]"!][!//
  Dlt_[!"$field"!]OfLogChannelType [!"$field"!]OfLogChannel;
[!ENDFOR!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
