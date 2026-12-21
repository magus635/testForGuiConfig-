[!/* FiM_Common.m - Pure EB helper macros for FiM code generation */!][!//
[!IF "not(var:defined('FIM_COMMON_M'))"!][!//
[!VAR "FIM_COMMON_M" = "'1'"!][!//
[!//
[!/* Convert boolean string/value to STD_ON / STD_OFF */!][!//
[!MACRO "FiM_StdOnOff", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1' or $cond = 'STD_ON'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Convert boolean string/value to TRUE / FALSE */!][!//
[!MACRO "FiM_TrueFalse", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1' or $cond = 'STD_ON'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!VAR "_fimSpaces120" = "'                                                                                                                        '"!][!//
[!/* Pad identifier right to column width (default 72) */!][!//
[!MACRO "FiM_Pad", "name", "width" = "72"!][!//
[!VAR "_fpLen" = "string-length($name)"!][!//
[!IF "$_fpLen < num:i($width)"!][!//
[!"$name"!][!"substring($_fimSpaces120, 1, num:i($width) - $_fpLen)"!][!//
[!ELSE!][!//
[!"$name"!] [!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Emit an aligned #define line */!][!//
[!MACRO "FiM_Define", "name", "value", "comment" = "''", "width" = "72"!][!//
#define [!CALL "FiM_Pad", "name"="$name", "width"="$width"!][!"$value"!][!IF "$comment != ''"!]  /* [!"$comment"!] */[!ENDIF!]
[!ENDMACRO!][!//
[!//
[!/* Emit an aligned # define line (indented) */!][!//
[!MACRO "FiM_DefineInd", "name", "value", "comment" = "''", "width" = "72"!][!//
# define [!CALL "FiM_Pad", "name"="$name", "width"="$width"!][!"$value"!][!IF "$comment != ''"!]  /* [!"$comment"!] */[!ENDIF!]
[!ENDMACRO!][!//
[!//
[!/* Emit boolean #define STD_ON / STD_OFF */!][!//
[!MACRO "FiM_DefineBool", "name", "cond", "width" = "72"!][!//
[!VAR "_fdbVal" = "'STD_OFF'"!][!//
[!IF "string($cond) = 'true' or string($cond) = 'True' or string($cond) = 'TRUE' or string($cond) = '1' or string($cond) = 'STD_ON'"!][!VAR "_fdbVal" = "'STD_ON'"!][!ENDIF!][!//
[!CALL "FiM_Define", "name"="$name", "value"="$_fdbVal", "width"="$width"!][!//
[!ENDMACRO!][!//
[!//
[!/* Standard Vector file header */!][!//
[!MACRO "FiM_FileHeader", "fileName"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: [!"$fileName"!]
 *            Module: FiM
 *         Generator: AUTOSAR BSW Configurator (EB Template - SysService_Asr4FiM 11.01.01)
 *********************************************************************************************************************/
[!ENDMACRO!][!//
[!//
[!/* Calculate minimal unsigned integer type for max value */!][!//
[!MACRO "FiM_CalcUnsignedType", "maxVal" = "0"!][!//
[!VAR "_futMx" = "num:i($maxVal)"!][!//
[!IF "$_futMx <= 255"!]uint8[!ELSEIF "$_futMx <= 65535"!]uint16[!ELSE!]uint32[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Store minimal unsigned integer type into $g_Ret */!][!//
[!MACRO "FiM_CalcUnsignedTypeVar", "maxVal" = "0"!][!//
[!VAR "_futvMx" = "num:i($maxVal)"!][!//
[!IF "$_futvMx <= 255"!][!VAR "g_Ret" = "'uint8'"!][!ELSEIF "$_futvMx <= 65535"!][!VAR "g_Ret" = "'uint16'"!][!ELSE!][!VAR "g_Ret" = "'uint32'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Store CSL NO-value sentinel (e.g. 255u / 65535u / 4294967295u) for an unsigned type into $g_Ret */!][!//
[!MACRO "FiM_NoSentinelVar", "cType" = "'uint8'"!][!//
[!IF "$cType = 'uint8'"!][!VAR "g_Ret" = "'255u'"!][!ELSEIF "$cType = 'uint16'"!][!VAR "g_Ret" = "'65535u'"!][!ELSE!][!VAR "g_Ret" = "'4294967295u'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Calculate minimal least iterator type for max value */!][!//
[!MACRO "FiM_CalcIterType", "maxVal" = "0"!][!//
[!VAR "_fitMx" = "num:i($maxVal)"!][!//
[!IF "$_fitMx <= 255"!]uint8_least[!ELSEIF "$_fitMx <= 65535"!]uint16_least[!ELSE!]uint32_least[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Store integer ceil(n / 32) into $g_Ret */!][!//
[!MACRO "FiM_CeilDiv32Var", "n" = "0"!][!//
[!VAR "_fcdN" = "num:i($n)"!][!//
[!IF "$_fcdN <= 0"!][!VAR "g_Ret" = "num:i(0)"!][!ELSE!][!VAR "g_Ret" = "num:i(($_fcdN + 31) div 32)"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Safe map lookup on ~key::=val~ encoded string into $g_Ret */!][!//
[!MACRO "FiM_MapGetVar", "map", "key", "default" = "''"!][!//
[!VAR "_mgTag" = "concat('~', $key, '::=')"!][!//
[!IF "contains($map, $_mgTag)"!][!//
  [!VAR "_mgAfter" = "substring-after($map, $_mgTag)"!][!//
  [!VAR "g_Ret" = "substring-before($_mgAfter, '~')"!][!//
[!ELSE!][!//
  [!VAR "g_Ret" = "$default"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Output map value directly */!][!//
[!MACRO "FiM_MapGet", "map", "key", "default" = "''"!][!//
[!NOCODE!][!CALL "FiM_MapGetVar", "map"="$map", "key"="$key", "default"="$default"!][!ENDNOCODE!][!//
[!"$g_Ret"!][!//
[!ENDMACRO!][!//
[!//
[!/* Map update/insert into $g_MapRet (safe when updating existing ~key::=val~ entry) */!][!//
[!MACRO "FiM_MapSetVar", "map", "key", "val"!][!//
[!VAR "_msTag" = "concat('~', $key, '::=')"!][!//
[!IF "contains($map, $_msTag)"!][!//
  [!VAR "_msBefore" = "substring-before($map, $_msTag)"!][!//
  [!VAR "_msAfterTag" = "substring-after($map, $_msTag)"!][!//
  [!VAR "_msRest" = "substring-after($_msAfterTag, '~')"!][!//
  [!VAR "g_MapRet" = "concat($_msBefore, $_msTag, $val, '~', $_msRest)"!][!//
[!ELSE!][!//
  [!VAR "g_MapRet" = "concat($map, $_msTag, $val, '~')"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!ENDIF!][!//
