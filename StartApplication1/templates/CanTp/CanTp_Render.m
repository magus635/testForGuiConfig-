[!NOCODE!]
[!INCLUDE "CanTp_Model.m"!]

[!MACRO "CanTp_Struct", "table"="", "fields"=""!]
typedef struct sCanTp_[!"$table"!]Type
{
[!IF "contains($canTpVariableFields, concat('Of', $table, '|'))"!][!//
[!FOR "fieldNo" = "1" TO "count(text:split($fields, '|'))"!][!//
  [!VAR "member" = "concat(text:split($fields, '|')[num:i($fieldNo)], 'Of', $table)"!][!//
  [!IF "contains($canTpVariableFields, concat('|', $member, '|'))"!][!//
  CanTp_[!"$member"!]Type [!"$member"!];
  [!ENDIF!][!//
[!ENDFOR!][!//
[!ELSE!][!//
  uint8 CanTp_[!"$table"!]NeverUsed;
[!ENDIF!][!//
} CanTp_[!"$table"!]Type;
[!ENDMACRO!]

[!MACRO "CanTp_ConstTable", "table"="", "fields"="", "rows"=""!]
[!IF "contains($canTpVariableFields, concat('Of', $table, '|'))"!][!//
#define CANTP_START_SEC_CONST_UNSPECIFIED
#include "CanTp_MemMap.h"
CONST(CanTp_[!"$table"!]Type, CANTP_CONST) CanTp_[!"$table"!][[!"num:i($rows)"!]] = {
[!FOR "record" = "0" TO "$rows - 1"!][!//
  [!VAR "initializer" = "''"!][!//
  [!FOR "fieldNo" = "1" TO "count(text:split($fields, '|'))"!][!//
    [!VAR "member" = "concat(text:split($fields, '|')[num:i($fieldNo)], 'Of', $table)"!][!//
    [!CALL "CanTp_ReadField", "valueKey" = "$member", "row" = "$record"!][!//
    [!IF "$canTpFieldVaries"!][!//
      [!IF "$initializer != ''"!][!VAR "initializer" = "concat($initializer, ', ')"!][!ENDIF!][!//
      [!VAR "initializer" = "concat($initializer, $canTpFieldValue)"!][!//
    [!ENDIF!][!//
  [!ENDFOR!][!//
  { [!"$initializer"!] }[!IF "$record + 1 < $rows"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define CANTP_STOP_SEC_CONST_UNSPECIFIED
#include "CanTp_MemMap.h"

[!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "CanTp_IndirectionArray", "name"="", "indices"="", "rows"=""!]
[!IF "$rows > 1"!][!//
#define CANTP_START_SEC_CONST_8
#include "CanTp_MemMap.h"
CONST(CanTp_[!"$name"!]Type, CANTP_CONST) CanTp_[!"$name"!][[!"num:i($rows)"!]] = {
[!FOR "entry" = "1" TO "$rows"!][!//
  [!"text:split($indices, '|')[num:i($entry)]"!][!IF "$entry < $rows"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define CANTP_STOP_SEC_CONST_8
#include "CanTp_MemMap.h"

[!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "CanTp_GetterArgs", "table"=""!][!NOCODE!]
  [!VAR "getterArgs" = "'Index'"!]
  [!VAR "partitionArg" = "''"!]
  [!IF "$table = 'RxSduCfg' or $table = 'TxSduCfg'"!]
    [!VAR "getterArgs" = "'Index, partitionIndex'"!]
    [!VAR "partitionArg" = "'partitionIndex'"!]
  [!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!MACRO "CanTp_FieldGetter", "table"="", "field"="", "phase"="'both'"!]
[!VAR "member" = "concat($field, 'Of', $table)"!][!//
[!CALL "CanTp_ReadField", "valueKey" = "$member"!][!//
[!IF "$phase = 'both' or ($phase = 'stored' and $canTpFieldVaries = 'true') or ($phase = 'constant' and $canTpFieldVaries = 'false')"!][!//
  [!CALL "CanTp_GetterArgs", "table" = "$table"!][!//
  [!VAR "getterPrefix" = "'Get'"!][!//
  [!VAR "value" = "$canTpFieldValue"!][!//
  [!IF "$value = ''"!][!VAR "value" = "'0u'"!][!ENDIF!][!//
  [!IF "$canTpFieldVaries"!][!//
    [!VAR "value" = "concat('(CanTp_Get', $table, 'OfPCPartitionConfig(', $partitionArg, ')[(Index)].', $member, ')')"!][!//
  [!ENDIF!][!//
  [!IF "$field = 'RxPaddingActivation' or $field = 'TxPaddingActivation' or $field = 'TransmitCancellation'"!][!//
    [!VAR "getterPrefix" = "'Is'"!][!//
    [!IF "$canTpFieldVaries = 'false'"!][!VAR "value" = "concat('((', $value, '))')"!][!ENDIF!][!//
    [!VAR "value" = "concat('(', $value, ' != FALSE)')"!][!//
  [!ENDIF!][!//
#define CanTp_[!"$getterPrefix"!][!"$member"!]([!"$getterArgs"!]) [!"$value"!]
[!ENDIF!][!//
[!ENDMACRO!]

[!MACRO "CanTp_UsedGetter", "table"="", "field"="", "indexField"=""!]
[!VAR "member" = "concat($field, 'Of', $table)"!][!//
[!VAR "indexMember" = "concat($indexField, 'Of', $table)"!][!//
[!CALL "CanTp_GetterArgs", "table" = "$table"!][!//
[!CALL "CanTp_ReadField", "valueKey" = "$member"!][!//
[!VAR "value" = "concat('((', $canTpFieldValue, '))')"!][!//
[!IF "$canTpFieldValue = ''"!][!VAR "value" = "'((FALSE))'"!][!ENDIF!][!//
[!IF "$canTpFieldVaries"!][!//
  [!VAR "indexArg" = "'Index'"!][!//
  [!IF "$partitionArg != ''"!][!VAR "indexArg" = "'((Index)), (partitionIndex)'"!][!ENDIF!][!//
  [!VAR "value" = "concat('((boolean)(CanTp_Get', $indexMember, '(', $indexArg, ') != CANTP_NO_', text:toupper($indexMember), '))')"!][!//
[!ENDIF!][!//
#define CanTp_Is[!"$member"!]([!"$getterArgs"!]) ([!"$value"!] != FALSE)
[!ENDMACRO!]
[!ENDNOCODE!]
