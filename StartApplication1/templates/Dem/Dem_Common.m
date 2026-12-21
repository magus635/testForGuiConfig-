[!/* Dem_Common.m - Pure EB helper macros for Dem code generation */!][!//
[!IF "not(var:defined('DEM_COMMON_M'))"!][!//
[!VAR "DEM_COMMON_M" = "'1'"!][!//
[!//
[!/* Convert boolean condition/string to STD_ON or STD_OFF */!][!//
[!MACRO "Dem_StdOnOff", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1' or $cond = 'STD_ON'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Convert boolean condition/string to TRUE or FALSE */!][!//
[!MACRO "Dem_TrueFalse", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1' or $cond = 'STD_ON'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Check boolean truthiness as XPath string 'true'/'false' */!][!//
[!MACRO "Dem_IsTrue", "val"!][!//
[!IF "$val = 'true' or $val = 'TRUE' or $val = '1' or $val = 'STD_ON'"!]true[!ELSE!]false[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!VAR "_spaces120" = "'                                                                                                                        '"!][!//
[!/* Pad identifier right to column width (default 95 for 96-col alignment after #define ) */!][!//
[!MACRO "Dem_Pad", "name", "width" = "95"!][!//
[!VAR "_pLen" = "string-length($name)"!][!//
[!IF "$_pLen < num:i($width)"!][!//
[!"$name"!][!"substring($_spaces120, 1, num:i($width) - $_pLen)"!][!//
[!ELSE!][!//
[!"$name"!] [!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Emit a #define line aligned at column 96 */!][!//
[!MACRO "Dem_Define", "name", "value", "comment" = "''"!][!//
#define [!CALL "Dem_Pad", "name"="$name", "width"="95"!][!"$value"!][!IF "$comment != ''"!]  /**< [!"$comment"!] */[!ENDIF!]
[!ENDMACRO!][!//
[!//
[!/* Evaluate XPath condition/variable reliably as STD_ON/STD_OFF even if stored as string */!][!//
[!MACRO "Dem_DefineBool", "name", "cond"!][!//
[!VAR "_dbVal" = "'STD_OFF'"!][!//
[!IF "string($cond) = 'true' or string($cond) = 'True' or string($cond) = 'TRUE' or string($cond) = '1' or string($cond) = 'STD_ON'"!][!VAR "_dbVal" = "'STD_ON'"!][!ENDIF!][!//
[!CALL "Dem_Define", "name"="$name", "value"="$_dbVal"!][!//
[!ENDMACRO!][!//
[!//
[!/* Format non-negative integer as uppercase 0x... hex with minimum digit width */!][!//
[!MACRO "Dem_ToHexUpper", "val", "digits" = "2", "suffix" = "''"!][!//
[!VAR "_hexRaw" = "num:inttohex(num:i($val), num:i($digits))"!][!//
0x[!"text:toupper(substring-after($_hexRaw, '0x'))"!][!"$suffix"!][!//
[!ENDMACRO!][!//
[!//
[!/* Calculate CSL base integer type matching DemUtil.calcCslDatatype(minVal, maxVal) */!][!//
[!MACRO "Dem_CalcCslType", "minVal" = "0", "maxVal" = "0"!][!//
[!VAR "_mn" = "num:i($minVal)"!][!//
[!VAR "_mx" = "num:i($maxVal)"!][!//
[!IF "$_mx < $_mn"!][!VAR "_mx" = "$_mn"!][!ENDIF!][!//
[!IF "$_mn < 0"!][!//
[!IF "$_mn >= -128 and $_mx <= 127"!]sint8[!ELSEIF "$_mn >= -32768 and $_mx <= 32767"!]sint16[!ELSE!]sint32[!ENDIF!][!//
[!ELSE!][!//
[!IF "$_mx <= 255"!]uint8[!ELSEIF "$_mx <= 65535"!]uint16[!ELSE!]uint32[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Calculate CSL iterable least type */!][!//
[!MACRO "Dem_CalcIterType", "maxVal" = "0"!][!//
[!VAR "_mx" = "num:i($maxVal)"!][!//
[!IF "$_mx <= 255"!]uint8_least[!ELSEIF "$_mx <= 65535"!]uint16_least[!ELSE!]uint32_least[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Integer ceiling division: ceil(n / d) for n > 0 else 0 */!][!//
[!MACRO "Dem_CeilDiv", "n", "d"!][!//
[!VAR "_nn" = "num:i($n)"!][!//
[!VAR "_dd" = "num:i($d)"!][!//
[!IF "$_nn <= 0"!]0[!ELSE!][!"num:i(($_nn + $_dd - 1) div $_dd)"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Exact pure-EB equivalent of DemUtil.concentrateToMaxType(UINT16, v1, v2) for uint32 inputs */!][!//
[!MACRO "Dem_ConcentrateU16", "v1", "v2"!][!//
[!VAR "_a" = "num:i($v1)"!][!//
[!VAR "_b" = "num:i($v2)"!][!//
[!VAR "_aLo" = "bit:and($_a, 65535)"!][!//
[!VAR "_aHi" = "bit:and(bit:shr($_a, 16), 65535)"!][!//
[!VAR "_bLo" = "bit:and($_b, 65535)"!][!//
[!VAR "_bHi" = "bit:and(bit:shr($_b, 16), 65535)"!][!//
[!"bit:xor(bit:xor($_aLo, $_aHi), bit:xor($_bLo, $_bHi))"!][!//
[!ENDMACRO!][!//
[!//
[!/* Fast map lookup on ~key::=val~ encoded string (outputting text) */!][!//
[!MACRO "Dem_MapGet", "map", "key", "default" = "''"!][!//
[!VAR "_tag" = "concat('~', $key, '::=')"!][!//
[!IF "contains($map, $_tag)"!][!//
[!"substring-before(substring-after($map, $_tag), '~')"!][!//
[!ELSE!][!//
[!"$default"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Safe map lookup inside NOCODE blocks via $g_Ret variable */!][!//
[!MACRO "Dem_MapGetVar", "map", "key", "default" = "''"!][!//
[!VAR "_tag" = "concat('~', $key, '::=')"!][!//
[!IF "contains($map, $_tag)"!][!//
[!VAR "g_Ret" = "substring-before(substring-after($map, $_tag), '~')"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "$default"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Standard file header comment block */!][!//
[!MACRO "Dem_FileHeader", "fileName", "generatorVersion" = "'27.6.2'", "withBeta" = "'true'"!][!//
/**********************************************************************************************************************
 *  COPYRIGHT
 *  -------------------------------------------------------------------------------------------------------------------
 *  \verbatim
 *
 *                 This software is copyright protected and proprietary to Vector Informatik GmbH.
 *                 Vector Informatik GmbH grants to you only those rights as set out in the license conditions.
 *                 All other rights remain with Vector Informatik GmbH.
 *  \endverbatim
 *  -------------------------------------------------------------------------------------------------------------------
 *  LICENSE
 *  -------------------------------------------------------------------------------------------------------------------
 *            Module: Dem
 *           Program: VVV
 *          Customer: MMMM
 *       Expiry Date: 2028-10-10
 *  Ordered Derivat.: CCC
 *    License Scope : The usage is restricted to AAAAAAAA
 *
 *  -------------------------------------------------------------------------------------------------------------------
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: [!"$fileName"!]
 *   Generation Time: 2026-12-07 18:39:06
 *           Project: StartApplication - Version 1.0
 *          Delivery: AAAAAAAA
 *      Tool Version: DaVinci Configurator Classic (beta) 5.30.35 SP2
 *
 *
 *********************************************************************************************************************/
[!IF "$withBeta = 'true'"!]

/**********************************************************************************************************************
 ! BETA VERSION                                                                                                       !
 !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 ! This version of DaVinci Configurator Classic and/or the related Basic Software Package is BETA software.               !
 ! BETA Software is basically operable, but not sufficiently tested, verified and/or qualified for use in series      !
 ! production and/or in vehicles operating on public or non-public roads.                                             !
 ! In particular, without limitation, BETA Software may cause unpredictable ECU behavior, may not provide all         !
 ! functions necessary for use in series production and/or may not comply with quality requirements which are         !
 ! necessary according to the state of the art. BETA Software must not be used in series production.                  !
 !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
**********************************************************************************************************************/
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!ENDIF!][!//
