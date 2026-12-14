[!NOCODE!]
[!INCLUDE "CanNm_Model.m"!]
[!/* Use the same enabled-data set for CSL switches, types, storage and accessors. */!]
[!VAR "enabledData" = "'|'"!]
[!IF "$channelCount > 0"!]
  [!VAR "enabledData" = "concat($enabledData, 'CHANNELCONFIG|PBCHANNELCONFIG|COORDREADYTOSLEEPSTATE|MSGINDICATIONFLAG|NETWORKRESTARTFLAG|NMSTATE|REPEATMSGTIMER|TIMEOUTTIMER|TXCONTROLSTATE|TXCONTROLSTATEREQUEST|WAITBUSSLEEPTIMER|')"!]
  [!VAR "enabledData" = "concat($enabledData, 'CHANNELIDOFCHANNELCONFIG|MSGCYCLETIMEOFCHANNELCONFIG|MSGTIMEOUTTIMEOFCHANNELCONFIG|REMOTESLEEPINDTIMEOFCHANNELCONFIG|REPEATMESSAGETIMEOFCHANNELCONFIG|TIMEOUTTIMEOFCHANNELCONFIG|WAITBUSSLEEPTIMEOFCHANNELCONFIG|MSGCYCLEOFFSETOFPBCHANNELCONFIG|')"!]
  [!IF "$nmCfg/CanNmComUserDataSupport = 'true' or $nmCfg/CanNmCoordinatorSyncSupport = 'true'"!]
    [!VAR "enabledData" = "concat($enabledData, 'MSGREQUEST|')"!]
  [!ENDIF!]
  [!IF "$activeMode = 'true'"!]
    [!VAR "enabledData" = "concat($enabledData, 'COMMSTATE|MSGCONFIRMATIONFLAG|MSGTIMER|TXPDUIDOFPBCHANNELCONFIG|')"!]
    [!IF "$nmCfg/CanNmImmediateTxconfEnabled != 'true'"!][!VAR "enabledData" = "concat($enabledData, 'MSGTIMEOUTTIMER|')"!][!ENDIF!]
    [!IF "$nmCfg/CanNmRemoteSleepIndEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'REMOTESLEEPINDSTATE|REMOTESLEEPTIMER|')"!][!ENDIF!]
    [!IF "$nodeDetectionEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'NODEDETECTIONENABLEDOFCHANNELCONFIG|')"!][!ENDIF!]
  [!ENDIF!]
  [!IF "$nodeDetectionEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'REPEATMSGBITINDFLAG|REPEATMSGREQFLAG|')"!][!ENDIF!]
  [!IF "$nodeIdEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'NODEIDENABLEDOFCHANNELCONFIG|NODEIDOFPBCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$hasCbv = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'PDUCBVPOSITIONOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$hasNid = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'PDUNIDPOSITIONOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$repeatIndEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'REPEATMSGINDENABLEDOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$comControlEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'COMCONTROLENABLEDOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$criEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'CRIBITALWAYSENABLEDOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$immediateTx = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'IMMEDIATENMCYCLETIMEOFCHANNELCONFIG|IMMEDIATENMTRANSMISSIONSOFCHANNELCONFIG|IMMEDIATENMMSGCOUNT|')"!][!ENDIF!]
  [!IF "$activeWakeup = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'ACTIVEWAKEUPBITENABLEDOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$restartEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'IMMEDIATERESTARTENABLEDOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$retryEnabled = 'true'"!]
    [!VAR "enabledData" = "concat($enabledData, 'RETRYFIRSTMESSAGEREQUESTOFCHANNELCONFIG|RETRYFIRSTMESSAGEREQUESTFLAG|')"!]
    [!IF "$restartEnabled = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'IMMEDIATERESTARTFAILED|')"!][!ENDIF!]
  [!ENDIF!]
  [!IF "$busLoadReduced = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'BUSLOADREDUCTIONACTIVEOFCHANNELCONFIG|MSGREDUCEDTIMEOFPBCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$carWakeup = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'CARWAKEUPRXENABLEDOFCHANNELCONFIG|CARWAKEUPBITMASKOFCHANNELCONFIG|CARWAKEUPBYTEPOSITIONOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$carFilter = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'CARWAKEUPFILTERENABLEDOFCHANNELCONFIG|CARWAKEUPFILTERNODEIDOFCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$hasTriggeredPdu = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'ALLOWTRIGGEREDMSGTRANSMISSIONOFPBCHANNELCONFIG|')"!][!ENDIF!]
  [!IF "$hasTxUserIf = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'TXUSERDATAPDUIDOFPBCHANNELCONFIG|')"!][!ENDIF!]
[!ENDIF!]
[!IF "$nmCfg/CanNmDevErrorDetect = 'true' or $nmCfg/CanNmSafeBswChecks = 'true'"!]
  [!VAR "enabledData" = "concat($enabledData, 'MODULEINITIALIZED|')"!]
[!ENDIF!]
[!IF "$systemCount > 0 and $nmCfg/CanNmApiOptimization != 'true'"!]
  [!VAR "enabledData" = "concat($enabledData, 'SYSTONMCHIND|')"!]
[!ENDIF!]
[!IF "$rxHasBytes = 'true'"!]
  [!VAR "enabledData" = "concat($enabledData, 'RXMESSAGEDATA|RXMESSAGEDATAENDIDXOFPBCHANNELCONFIG|RXMESSAGEDATALENGTHOFPBCHANNELCONFIG|RXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG|RXMESSAGEDATAUSEDOFPBCHANNELCONFIG|')"!]
[!ENDIF!]
[!IF "$rxHasCbv = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'RXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG|RXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG|')"!][!ENDIF!]
[!IF "$rxHasNid = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'RXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG|RXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG|')"!][!ENDIF!]
[!IF "$rxHasCarByte = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'RXMESSAGEDATA_CARWAKEUPBYTEIDXOFPBCHANNELCONFIG|RXMESSAGEDATA_CARWAKEUPBYTEUSEDOFPBCHANNELCONFIG|')"!][!ENDIF!]
[!IF "$rxHasUser = 'true'"!]
  [!VAR "enabledData" = "concat($enabledData, 'RXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG|RXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG|RXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG|RXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG|')"!]
[!ENDIF!]
[!IF "$txHasBytes = 'true'"!]
  [!VAR "enabledData" = "concat($enabledData, 'TXMESSAGEDATA|TXMESSAGEDATAENDIDXOFPBCHANNELCONFIG|TXMESSAGEDATALENGTHOFPBCHANNELCONFIG|TXMESSAGEDATASTARTIDXOFPBCHANNELCONFIG|TXMESSAGEDATAUSEDOFPBCHANNELCONFIG|')"!]
[!ENDIF!]
[!IF "$txHasCbv = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'TXMESSAGEDATA_CBVIDXOFPBCHANNELCONFIG|TXMESSAGEDATA_CBVUSEDOFPBCHANNELCONFIG|')"!][!ENDIF!]
[!IF "$txHasNid = 'true'"!][!VAR "enabledData" = "concat($enabledData, 'TXMESSAGEDATA_NIDIDXOFPBCHANNELCONFIG|TXMESSAGEDATA_NIDUSEDOFPBCHANNELCONFIG|')"!][!ENDIF!]
[!IF "$txHasUser = 'true'"!]
  [!VAR "enabledData" = "concat($enabledData, 'TXMESSAGEDATA_USERDATAENDIDXOFPBCHANNELCONFIG|TXMESSAGEDATA_USERDATALENGTHOFPBCHANNELCONFIG|TXMESSAGEDATA_USERDATASTARTIDXOFPBCHANNELCONFIG|TXMESSAGEDATA_USERDATAUSEDOFPBCHANNELCONFIG|')"!]
[!ENDIF!]
[!VAR "rxIdxLimit" = "'255u'"!][!VAR "txIdxLimit" = "'255u'"!][!VAR "pduIdLimit" = "'255u'"!]
[!IF "$rxIndexWidth = 16"!][!VAR "rxIdxLimit" = "'65535u'"!][!ENDIF!]
[!IF "$txIndexWidth = 16"!][!VAR "txIdxLimit" = "'65535u'"!][!ENDIF!]
[!IF "$pduIdWidth = 16"!][!VAR "pduIdLimit" = "'65535u'"!][!ENDIF!]

[!VAR "ramState" = "'CommState:uint8:8|CoordReadyToSleepState:uint8:8|ImmediateNmMsgCount:uint8:8|ImmediateRestartFailed:boolean:8|MsgConfirmationFlag:boolean:8|MsgIndicationFlag:boolean:8|MsgRequest:uint8:8|MsgTimeoutTimer:uint16:16|MsgTimer:uint16:16|NetworkRestartFlag:uint8:8|NmState:uint8:8|RemoteSleepIndState:boolean:8|RemoteSleepTimer:uint16:16|RepeatMsgBitIndFlag:boolean:8|RepeatMsgReqFlag:boolean:8|RepeatMsgTimer:uint16:16|RetryFirstMessageRequestFlag:boolean:8|TimeoutTimer:uint16:16|TxControlState:uint8:8|TxControlStateRequest:uint8:8|WaitBusSleepTimer:uint16:16'"!]

[!MACRO "CanNm_FieldType", "memberKey"=""!][!NOCODE!]
  [!VAR "typeName" = "'uint8'"!]
  [!VAR "typeOrder" = "num:i(2)"!]
  [!VAR "firstValue" = "substring-before(substring-after($canNmCells, concat('|', $memberKey, ':0=')), '~')"!]
  [!IF "$firstValue = 'TRUE' or $firstValue = 'FALSE'"!]
    [!VAR "typeName" = "'boolean'"!][!VAR "typeOrder" = "num:i(0)"!]
  [!ELSEIF "contains($wideFields, concat('|', $memberKey, '|'))
     or ($rxIndexWidth = 16 and starts-with($memberKey, 'RxMessageData') and contains($memberKey, 'IdxOf'))
     or ($txIndexWidth = 16 and starts-with($memberKey, 'TxMessageData') and contains($memberKey, 'IdxOf'))
     or ($pduIdWidth = 16 and ($memberKey = 'TxPduIdOfPbChannelConfig' or $memberKey = 'TxUserDataPduIdOfPbChannelConfig'))"!]
    [!VAR "typeName" = "'uint16'"!][!VAR "typeOrder" = "num:i(1)"!]
  [!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!MACRO "CanNm_Symbols", "kind"="", "values"=""!]
[!FOR "snv" = "1" TO "count(text:split($values, '|'))"!][!//
  [!VAR "entry" = "text:split($values, '|')[num:i($snv)]"!][!//
#define CanNmConf_[!"$kind"!]_[!"substring-before($entry, ':')"!] [!"substring-after($entry, ':')"!]u
[!ENDFOR!][!//
[!ENDMACRO!]

[!MACRO "CanNm_Struct", "table"="", "fields"=""!]
typedef struct sCanNm_[!"$table"!]Type
{
[!IF "$channelCount > 0"!][!//
[!FOR "rank" = "0" TO "2"!][!//
  [!FOR "f" = "1" TO "count(text:split($fields, '|'))"!][!//
    [!VAR "member" = "concat(text:split($fields, '|')[num:i($f)], 'Of', $table)"!][!//
    [!IF "contains($enabledData, concat('|', text:toupper($member), '|'))"!][!//
      [!CALL "CanNm_FieldType", "memberKey" = "$member"!][!//
      [!IF "$rank = $typeOrder"!][!//
  CanNm_[!"$member"!]Type [!"$member"!];
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDFOR!][!//
[!ENDFOR!][!//
[!ELSE!][!//
  uint8 CanNm_[!"$table"!]NeverUsed;
[!ENDIF!][!//
} CanNm_[!"$table"!]Type;
[!ENDMACRO!]

[!MACRO "CanNm_TableRows", "table"="", "fields"=""!]
[!FOR "record" = "0" TO "$channelCount - 1"!][!//
  [!VAR "rowValues" = "''"!][!//
  [!FOR "rank" = "0" TO "2"!][!//
    [!FOR "f" = "1" TO "count(text:split($fields, '|'))"!][!//
      [!VAR "member" = "concat(text:split($fields, '|')[num:i($f)], 'Of', $table)"!][!//
      [!IF "contains($enabledData, concat('|', text:toupper($member), '|'))"!][!//
        [!CALL "CanNm_FieldType", "memberKey" = "$member"!][!//
        [!IF "$rank = $typeOrder"!][!//
          [!IF "$rowValues != ''"!][!VAR "rowValues" = "concat($rowValues, ', ')"!][!ENDIF!][!//
          [!VAR "cell" = "substring-before(substring-after($canNmCells, concat('|', $member, ':', num:i($record), '=')), '~')"!][!//
          [!VAR "rowValues" = "concat($rowValues, $cell)"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDFOR!][!//
  [!ENDFOR!][!//
  { [!"$rowValues"!] }[!IF "$record + 1 < $channelCount"!],[!ENDIF!]
[!ENDFOR!][!//
[!ENDMACRO!]

[!MACRO "CanNm_Section", "edge"="", "area"=""!]
#define CANNM_[!"$edge"!]_SEC_[!"$area"!]
#include "CanNm_MemMap.h"
[!ENDMACRO!]

[!MACRO "CanNm_StateTypes"!]
[!FOR "a" = "1" TO "count(text:split($ramState, '|'))"!][!//
  [!VAR "descriptor" = "text:split($ramState, '|')[num:i($a)]"!][!//
  [!VAR "state" = "substring-before($descriptor, ':')"!][!//
  [!IF "contains($enabledData, concat('|', text:toupper($state), '|'))"!][!//
typedef struct CanNm_[!"$state"!]StructSTag
{
    [!FOR "n" = "1" TO "$channelCount"!][!//
  CanNm_[!"$state"!]Type [!"text:split($nmChannelNames, '|')[num:i($n)]"!];
    [!ENDFOR!][!//
} CanNm_[!"$state"!]StructSType;
  [!ENDIF!][!//
[!ENDFOR!][!//
[!FOR "a" = "1" TO "count(text:split($ramState, '|'))"!][!//
  [!VAR "descriptor" = "text:split($ramState, '|')[num:i($a)]"!][!//
  [!VAR "state" = "substring-before($descriptor, ':')"!][!//
  [!IF "contains($enabledData, concat('|', text:toupper($state), '|'))"!][!//
typedef union CanNm_[!"$state"!]UTag
{
  CanNm_[!"$state"!]Type raw[[!"num:i($channelCount)"!]];
  CanNm_[!"$state"!]StructSType str;
} CanNm_[!"$state"!]UType;
  [!ENDIF!][!//
[!ENDFOR!][!//
[!ENDMACRO!]

[!MACRO "CanNm_OptionalColumn", "member"="", "table"=""!]
  [!VAR "key" = "concat($member, 'Of', $table)"!][!//
  [!IF "contains($enabledData, concat('|', text:toupper($key), '|'))"!][!//
    [!CALL "CanNm_FieldType", "memberKey" = "$key"!][!//
typedef [!"$typeName"!] CanNm_[!"$key"!]Type;
    [!IF "$typeName = 'boolean'"!][!//
#define CanNm_Is[!"$key"!](Index) ((CanNm_Get[!"$table"!]OfPCConfig()[(Index)].[!"$key"!]) != FALSE)
    [!ELSE!][!//
#define CanNm_Get[!"$key"!](Index) (CanNm_Get[!"$table"!]OfPCConfig()[(Index)].[!"$key"!])
    [!ENDIF!][!//
#define CanNm_Has[!"$key"!]() (TRUE != FALSE)
  [!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "CanNm_OptionalState", "state"="", "type"=""!]
  [!IF "contains($enabledData, concat('|', text:toupper($state), '|'))"!][!//
typedef [!"$type"!] CanNm_[!"$state"!]Type;
typedef uint8 CanNm_SizeOf[!"$state"!]Type;
typedef CanNm_ChannelConfigIterType CanNm_[!"$state"!]IterType;
#define CanNm_Get[!"$state"!]OfPCConfig() CanNm_[!"$state"!].raw
#define CanNm_GetSizeOf[!"$state"!]OfPCConfig() CanNm_GetSizeOfChannelConfigOfPCConfig()
#define CanNm_GetSizeOf[!"$state"!]() CanNm_GetSizeOf[!"$state"!]OfPCConfig()
    [!IF "$type = 'boolean'"!][!//
#define CanNm_Is[!"$state"!](Index) ((CanNm_Get[!"$state"!]OfPCConfig()[(Index)]) != FALSE)
    [!ELSE!][!//
#define CanNm_Get[!"$state"!](Index) (CanNm_Get[!"$state"!]OfPCConfig()[(Index)])
#define CanNm_Inc[!"$state"!](Index) CanNm_Get[!"$state"!]OfPCConfig()[(Index)]++
#define CanNm_Dec[!"$state"!](Index) CanNm_Get[!"$state"!]OfPCConfig()[(Index)]--
    [!ENDIF!][!//
#define CanNm_Set[!"$state"!](Index, Value) CanNm_Get[!"$state"!]OfPCConfig()[(Index)] = (Value)
#define CanNm_Has[!"$state"!]() (TRUE != FALSE)
  [!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "CanNm_ConfigTable", "table"="", "fields"="", "declaration"=""!]
  [!IF "contains($enabledData, concat('|', text:toupper($table), '|'))"!][!//
    [!CALL "CanNm_Section", "edge" = "'START'", "area" = "'CONST_UNSPECIFIED'"!][!//
[!IF "$declaration != ''"!]extern [!ENDIF!]CONST(CanNm_[!"$table"!]Type, CANNM_CONST) CanNm_[!"$table"!][[!"num:i($channelCount)"!]][!IF "$declaration != ''"!];[!ELSE!] = {
    [!CALL "CanNm_TableRows", "table" = "$table", "fields" = "$fields"!][!//
};
[!ENDIF!]
    [!CALL "CanNm_Section", "edge" = "'STOP'", "area" = "'CONST_UNSPECIFIED'"!][!//
  [!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "CanNm_RamObject", "objectName"="", "objectType"="", "section"="", "array"="", "initializer"="", "declaration"=""!]
  [!IF "contains($enabledData, concat('|', text:toupper($objectName), '|'))"!][!//
    [!CALL "CanNm_Section", "edge" = "'START'", "area" = "$section"!][!//
[!IF "$declaration != ''"!]extern [!ENDIF!]VAR(CanNm_[!"$objectType"!], CANNM_[!IF "$objectName = 'ModuleInitialized'"!]VAR_CLEARED[!ELSE!]VAR_NO_INIT[!ENDIF!]) CanNm_[!"$objectName"!][!"$array"!][!IF "$declaration = ''"!][!"$initializer"!][!ENDIF!];
    [!CALL "CanNm_Section", "edge" = "'STOP'", "area" = "$section"!][!//
  [!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "CanNm_DataObjects", "declaration"=""!]
[!CALL "CanNm_ConfigTable", "table" = "'ChannelConfig'", "fields" = "$channelFields", "declaration" = "$declaration"!][!//
[!CALL "CanNm_ConfigTable", "table" = "'PbChannelConfig'", "fields" = "$pbFields", "declaration" = "$declaration"!][!//
[!IF "contains($enabledData, '|SYSTONMCHIND|')"!][!//
  [!CALL "CanNm_Section", "edge" = "'START'", "area" = "'CONST_8'"!][!//
[!IF "$declaration != ''"!]extern [!ENDIF!]CONST(CanNm_SysToNmChIndType, CANNM_CONST) CanNm_SysToNmChInd[[!"num:i($systemCount)"!]][!IF "$declaration != ''"!];[!ELSE!] = {
  [!FOR "h" = "1" TO "$systemCount"!][!//
  [!"text:split($systemMap, '|')[num:i($h)]"!][!IF "$h < $systemCount"!],[!ENDIF!]
  [!ENDFOR!][!//
};
[!ENDIF!]
  [!CALL "CanNm_Section", "edge" = "'STOP'", "area" = "'CONST_8'"!][!//
[!ENDIF!][!//
[!FOR "a" = "1" TO "count(text:split($ramState, '|'))"!][!//
  [!VAR "descriptor" = "text:split($ramState, '|')[num:i($a)]"!][!//
  [!VAR "object" = "substring-before($descriptor, ':')"!][!//
  [!IF "$object = 'MsgConfirmationFlag'"!][!//
    [!CALL "CanNm_RamObject", "objectName" = "'ModuleInitialized'", "objectType" = "'ModuleInitializedType'", "section" = "'VAR_CLEARED_8'", "array" = "''", "initializer" = "' = FALSE'", "declaration" = "$declaration"!][!//
  [!ENDIF!][!//
  [!IF "$object = 'TimeoutTimer'"!][!//
    [!CALL "CanNm_RamObject", "objectName" = "'RxMessageData'", "objectType" = "'RxMessageDataType'", "section" = "'VAR_NO_INIT_8'", "array" = "concat('[', num:i($rxOffset), ']')", "initializer" = "''", "declaration" = "$declaration"!][!//
  [!ENDIF!][!//
  [!IF "$object = 'WaitBusSleepTimer'"!][!//
    [!CALL "CanNm_RamObject", "objectName" = "'TxMessageData'", "objectType" = "'TxMessageDataType'", "section" = "'VAR_NO_INIT_8'", "array" = "concat('[', num:i($txOffset), ']')", "initializer" = "''", "declaration" = "$declaration"!][!//
  [!ENDIF!][!//
  [!CALL "CanNm_RamObject", "objectName" = "$object", "objectType" = "concat($object, 'UType')", "section" = "concat('VAR_NO_INIT_', text:split($descriptor, ':')[3])", "array" = "''", "initializer" = "''", "declaration" = "$declaration"!][!//
[!ENDFOR!][!//
[!ENDMACRO!]
[!ENDNOCODE!]
