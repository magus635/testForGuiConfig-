[!/* ============================================================================
 *  LinTp_Common.m — Shared utilities, cross-module resolvers & custom model
 *  Matches Vector Tp_Asr4TpLin (Generator version 10.00.01)
 * ============================================================================ */!][!//
[!//
[!/* Convert boolean string to STD_ON / STD_OFF */!][!//
[!MACRO "LinTp_StdOnOff", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Convert boolean string to TRUE / FALSE */!][!//
[!MACRO "LinTp_TrueFalse", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Safe boolean parser returning 'true' / 'false' in $g_Ret */!][!//
[!MACRO "LinTp_BoolVal", "val", "default" = "'false'"!][!//
[!IF "$val = 'true' or $val = 'TRUE' or $val = 'True' or $val = '1'"!][!VAR "g_Ret" = "'true'"!][!//
[!ELSEIF "$val = 'false' or $val = 'FALSE' or $val = 'False' or $val = '0'"!][!VAR "g_Ret" = "'false'"!][!//
[!ELSE!][!VAR "g_Ret" = "$default"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Right-pad name with spaces to width */!][!//
[!MACRO "LinTp_Pad", "name", "width" = "100"!][!//
[!VAR "_p" = "string($name)"!][!//
[!VAR "_len" = "string-length($_p)"!][!//
[!VAR "_rem" = "num:i($width - $_len)"!][!//
[!"$_p"!][!IF "$_rem > 0"!][!FOR "_pi" = "1" TO "$_rem"!] [!ENDFOR!][!ELSE!] [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Emit #define NAME VALUE with alignment */!][!//
[!MACRO "LinTp_Define", "name", "value", "comment" = "''", "width" = "100"!][!//
#define [!CALL "LinTp_Pad", "name"="$name", "width"="$width"!][!"$value"!][!IF "$comment != ''"!][!IF "$value != ''"!]  [!ENDIF!]/**< [!"$comment"!] */[!ENDIF!]
[!ENDMACRO!][!//
[!//
[!/* Emit #define NAME STD_ON/STD_OFF with optional deactivation reason */!][!//
[!MACRO "LinTp_CslSw", "name", "on", "reason" = "''"!][!//
[!IF "$on = 'true' or $on = 'TRUE' or $on = '1'"!][!//
[!CALL "LinTp_Define", "name"="$name", "value"="'STD_ON'", "width"="100"!][!//
[!ELSE!][!//
[!CALL "LinTp_Define", "name"="$name", "value"="'STD_OFF'", "comment"="$reason", "width"="100"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Extract last segment of an AUTOSAR path (loop-safe in bsw-main) */!][!//
[!MACRO "LinTp_ShortNameOfPath", "path"!][!//
[!VAR "_lsp" = "string($path)"!][!//
[!IF "contains($_lsp, '/')"!][!//
[!VAR "g_Ret" = "''"!][!//
[!LOOP "text:split($_lsp, '/')"!][!//
[!IF "string(.) != ''"!][!VAR "g_Ret" = "string(.)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "$_lsp"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Format integer as uppercase hex literal with 'u' suffix -> $g_Ret */!][!//
[!MACRO "LinTp_HexVar", "val" = "0", "width" = "2"!][!//
[!VAR "_hv" = "num:i($val)"!][!//
[!VAR "_hw" = "num:i($width)"!][!//
[!VAR "_hs" = "num:inttohex($_hv, $_hw)"!][!//
[!IF "starts-with($_hs, '0x') or starts-with($_hs, '0X')"!][!VAR "_hs" = "substring($_hs, 3)"!][!ENDIF!][!//
[!VAR "g_Ret" = "concat('0x', text:toupper($_hs), 'u')"!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinTp_Hex", "val" = "0", "width" = "2"!][!//
[!CALL "LinTp_HexVar", "val"="$val", "width"="$width"!][!"$g_Ret"!][!//
[!ENDMACRO!][!//
[!//
[!/* Compute minimal unsigned C type for maxVal -> $g_Ret */!][!//
[!MACRO "LinTp_UnsignedTypeVar", "maxVal" = "0"!][!//
[!VAR "_mv" = "num:i($maxVal)"!][!//
[!IF "$_mv <= 255"!][!VAR "g_Ret" = "'uint8'"!][!//
[!ELSEIF "$_mv <= 65535"!][!VAR "g_Ret" = "'uint16'"!][!//
[!ELSE!][!VAR "g_Ret" = "'uint32'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Convert seconds (float string) to rounded integer ms -> $g_Ret */!][!//
[!MACRO "LinTp_RoundMsVar", "sec" = "0"!][!//
[!VAR "g_Ret" = "num:i(floor(number($sec) * 1000.0 + 0.5))"!][!//
[!ENDMACRO!][!//
[!//
[!/* ceil(ms / tb) + 1 (matches LinTpComStackLib.java:365) -> $g_Ret */!][!//
[!MACRO "LinTp_CeiledTickPlusOneVar", "ms" = "0", "tb" = "1"!][!//
[!VAR "_msv" = "num:i($ms)"!][!//
[!VAR "_tbv" = "num:i($tb)"!][!//
[!IF "$_tbv <= 0"!][!VAR "_tbv" = "num:i(1)"!][!ENDIF!][!//
[!IF "$_msv <= 0"!][!VAR "g_Ret" = "num:i(1)"!][!//
[!ELSE!][!VAR "g_Ret" = "num:i(floor(($_msv + $_tbv - 1) div $_tbv) + 1)"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Standard file header matching Vector DaVinci format */!][!//
[!MACRO "LinTp_FileHeader", "fileName"!][!//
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
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: [!"$fileName"!]
 *            Module: LinTp
 *         Generator: AUTOSAR BSW Configurator (EB Template)
 *
 *********************************************************************************************************************/
[!ENDMACRO!][!//
[!//
[!/* Emit LinIf_MemMap.h open/close wrapper for extern const array */!][!//
[!MACRO "LinTp_EmitExternConst", "cType", "sym", "size"!][!//
/**********************************************************************************************************************
  [!"$sym"!]
**********************************************************************************************************************/
#define LINTP_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST([!"$cType"!], LINTP_CONST) [!"$sym"!][[!"num:i($size)"!]];
#define LINTP_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDMACRO!][!//
[!//
[!/* Resolve vSet and EcuC platform defines (defaults match StartApplication_org2) */!][!//
[!MACRO "LinTp_ResolvePlatformDefines"!][!//
[!VAR "g_UseDummyStmt" = "'STD_ON'"!][!//
[!VAR "g_DummyStmtKind" = "'ASSIGN_TO_ITSELF'"!][!//
[!VAR "g_BitOrder" = "'LSB2MSB'"!][!//
[!VAR "g_AtomicBitAccess" = "'STD_OFF'"!][!//
[!VAR "g_AtomicVarAccess" = "'32u'"!][!//
[!VAR "g_ProcMacro" = "'LINTP_PROCESSOR_TONGXIN_THA6206'"!][!//
[!VAR "g_CompMacro" = "'LINTP_COMP_LLVMHIGHTEC'"!][!//
[!IF "node:exists(as:modconf('vSet')[1])"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)"!][!//
[!VAR "_dsk" = "string(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)"!][!//
[!IF "$_dsk = 'None'"!][!VAR "g_UseDummyStmt" = "'STD_OFF'"!][!VAR "g_DummyStmtKind" = "'NONE'"!][!//
[!ELSEIF "$_dsk = 'VoidCast'"!][!VAR "g_DummyStmtKind" = "'VOID_CAST'"!][!//
[!ELSE!][!VAR "g_DummyStmtKind" = "'ASSIGN_TO_ITSELF'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder)"!][!//
[!VAR "_bo" = "string(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder)"!][!//
[!IF "$_bo = 'MSB_FIRST' or $_bo = 'MSB2LSB'"!][!VAR "g_BitOrder" = "'MSB2LSB'"!][!ELSE!][!VAR "g_BitOrder" = "'LSB2MSB'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')[1])"!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "g_AtomicBitAccess" = "'STD_ON'"!][!ELSE!][!VAR "g_AtomicBitAccess" = "'STD_OFF'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)"!][!//
[!VAR "_ava" = "string(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)"!][!//
[!IF "contains($_ava, '8')"!][!VAR "g_AtomicVarAccess" = "'8u'"!][!//
[!ELSEIF "contains($_ava, '16')"!][!VAR "g_AtomicVarAccess" = "'16u'"!][!//
[!ELSE!][!VAR "g_AtomicVarAccess" = "'32u'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve PduR UL API activation flags (matches LinTpULApiActivationModelCreator.java) */!][!//
[!MACRO "LinTp_ResolvePduRULApis"!][!//
[!VAR "g_CancelRxSup" = "'true'"!][!//
[!VAR "g_CancelTxSup" = "'true'"!][!//
[!VAR "g_ChangeParamSup" = "'true'"!][!//
[!VAR "_foundBsw" = "'false'"!][!//
[!IF "node:exists(as:modconf('PduR')[1])"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRBswModules/*"!][!//
[!IF "$_foundBsw = 'false'"!][!//
[!VAR "_isLinTpBsw" = "'false'"!][!//
[!IF "node:exists(PduRBswModuleRef) and string(PduRBswModuleRef) != ''"!][!//
[!CALL "LinTp_ShortNameOfPath", "path"="string(PduRBswModuleRef)"!][!//
[!IF "$g_Ret = 'LinTp'"!][!VAR "_isLinTpBsw" = "'true'"!][!ENDIF!][!//
[!ELSEIF "node:name(.) = 'LinTp'"!][!//
[!VAR "_isLinTpBsw" = "'true'"!][!//
[!ENDIF!][!//
[!IF "$_isLinTpBsw = 'true'"!][!//
[!VAR "_foundBsw" = "'true'"!][!//
[!IF "node:exists(PduRCancelReceive)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(PduRCancelReceive)"!][!VAR "g_CancelRxSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(PduRCancelTransmit)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(PduRCancelTransmit)"!][!VAR "g_CancelTxSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(PduRChangeParameterRequestApi)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(PduRChangeParameterRequestApi)"!][!VAR "g_ChangeParamSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve PduR symbolic name for RxNSdu (PduRSrcPdu) or TxNSdu (PduRDestPdu) */!][!//
[!MACRO "LinTp_ResolvePduRSymName", "pduRefPath", "dir"!][!//
[!CALL "LinTp_ShortNameOfPath", "path"="$pduRefPath"!][!//
[!VAR "_rpsPduSn" = "$g_Ret"!][!//
[!VAR "_rpsFound" = "'false'"!][!//
[!IF "node:exists(as:modconf('PduR')[1])"!][!//
[!IF "$dir = 'TX'"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRRoutingPath/*"!][!//
[!IF "$_rpsFound = 'false'"!][!//
[!LOOP "PduRDestPdu/*"!][!//
[!IF "$_rpsFound = 'false' and node:exists(PduRDestPduRef)"!][!//
[!CALL "LinTp_ShortNameOfPath", "path"="string(PduRDestPduRef)"!][!//
[!IF "string(PduRDestPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('PduRConf_PduRDestPdu_', node:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_rpsFound = 'false'"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRDestPdu/*"!][!//
[!IF "$_rpsFound = 'false' and node:exists(PduRDestPduRef)"!][!//
[!CALL "LinTp_ShortNameOfPath", "path"="string(PduRDestPduRef)"!][!//
[!IF "string(PduRDestPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('PduRConf_PduRDestPdu_', node:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRRoutingPath/*/PduRSrcPdu"!][!//
[!IF "$_rpsFound = 'false' and node:exists(PduRSrcPduRef)"!][!//
[!CALL "LinTp_ShortNameOfPath", "path"="string(PduRSrcPduRef)"!][!//
[!IF "string(PduRSrcPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('PduRConf_PduRSrcPdu_', as:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_rpsFound = 'false'"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRSrcPdu"!][!//
[!IF "$_rpsFound = 'false' and node:exists(PduRSrcPduRef)"!][!//
[!CALL "LinTp_ShortNameOfPath", "path"="string(PduRSrcPduRef)"!][!//
[!IF "string(PduRSrcPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('PduRConf_PduRSrcPdu_', as:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$_rpsFound = 'false'"!][!VAR "g_Ret" = "$_rpsPduSn"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Check if referenced EcuC Pdu has a valid MetaDataTypeRef -> $g_Ret ('true'/'false') */!][!//
[!MACRO "LinTp_CheckPduMetaData", "pduRefPath"!][!//
[!VAR "_mdFound" = "'false'"!][!//
[!CALL "LinTp_ShortNameOfPath", "path"="$pduRefPath"!][!//
[!VAR "_mdSn" = "$g_Ret"!][!//
[!IF "node:exists(as:modconf('EcuC')[1])"!][!//
[!LOOP "as:modconf('EcuC')[1]/EcucPduCollection/Pdu/*"!][!//
[!IF "node:name(.) = $_mdSn or node:path(.) = string($pduRefPath)"!][!//
[!IF "node:exists(MetaDataTypeRef) and string(MetaDataTypeRef) != ''"!][!//
[!VAR "_mdFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "g_Ret" = "$_mdFound"!][!//
[!ENDMACRO!][!//
[!//
[!/* ============================================================================
 *  LinTp_InitModel — Build complete in-memory model for LinTp C/H emission
 * ============================================================================ */!][!//
[!MACRO "LinTp_InitModel"!][!//
[!CALL "LinTp_ResolvePlatformDefines"!][!//
[!CALL "LinTp_ResolvePduRULApis"!][!//
[!//
[!VAR "g_VersionInfoApi" = "'false'"!][!//
[!VAR "g_FuncReqSup" = "'true'"!][!//
[!VAR "g_FwdRespPend" = "'true'"!][!//
[!VAR "g_RtmSup" = "'false'"!][!//
[!VAR "g_BcastHandling" = "'false'"!][!//
[!VAR "g_MetaDataSup" = "'false'"!][!//
[!VAR "g_UserConfigFile" = "''"!][!//
[!VAR "g_MaxRespPending" = "num:i(3)"!][!//
[!//
[!SELECT "as:modconf('LinTp')[1]"!][!//
[!IF "node:exists(LinTpGeneral/LinTpVersionInfoApi)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpGeneral/LinTpVersionInfoApi)"!][!VAR "g_VersionInfoApi" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinTpGeneral/LinTpFunctionalRequestsSupported)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpGeneral/LinTpFunctionalRequestsSupported)"!][!VAR "g_FuncReqSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinTpGeneral/LinTpForwardRespPendingFrames)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpGeneral/LinTpForwardRespPendingFrames)"!][!VAR "g_FwdRespPend" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinTpGeneral/LinTpRuntimeMeasurementSupport)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpGeneral/LinTpRuntimeMeasurementSupport)"!][!VAR "g_RtmSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinTpGeneral/LinTpBroadcastRequestHandling)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpGeneral/LinTpBroadcastRequestHandling)"!][!VAR "g_BcastHandling" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinTpGeneral/LinTpMetaDataSupport)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpGeneral/LinTpMetaDataSupport)"!][!VAR "g_MetaDataSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinTpGeneral/LinTpUserConfigFile) and string(LinTpGeneral/LinTpUserConfigFile) != ''"!][!//
[!VAR "g_UserConfigFile" = "string(LinTpGeneral/LinTpUserConfigFile)"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinTpGlobalConfig/LinTpMaxNumberOfRespPendingFrames)"!][!//
[!VAR "g_MaxRespPending" = "num:i(LinTpGlobalConfig/LinTpMaxNumberOfRespPendingFrames)"!][!//
[!ENDIF!][!//
[!CALL "LinTp_UnsignedTypeVar", "maxVal"="$g_MaxRespPending"!][!VAR "g_MaxRespPendingType" = "$g_Ret"!][!//
[!//
[!/* Scan LinIf channels sorted by LinIfChannelId and pair with LinTpChannelConfig */!][!//
[!VAR "g_LinIfChRecords" = "''"!][!//
[!VAR "g_TpChRecords" = "''"!][!//
[!VAR "g_NumLinIfCh" = "num:i(0)"!][!//
[!VAR "g_NumTpCh" = "num:i(0)"!][!//
[!VAR "g_HasMasterTp" = "'false'"!][!//
[!VAR "g_HasSlaveTp" = "'false'"!][!//
[!VAR "g_MaxP2Time" = "num:i(0)"!][!//
[!VAR "g_MaxP2MaxTime" = "num:i(0)"!][!//
[!//
[!IF "node:exists(as:modconf('LinIf')[1])"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_ifIdx" = "num:i($g_NumLinIfCh)"!][!//
[!VAR "_ifSn" = "node:name(.)"!][!//
[!VAR "_tbMs" = "num:i(1)"!][!//
[!IF "node:exists(LinIfClusterTimeBase)"!][!//
[!CALL "LinTp_RoundMsVar", "sec"="string(LinIfClusterTimeBase)"!][!VAR "_tbMs" = "num:i($g_Ret)"!][!//
[!ELSEIF "node:exists(LinIfTimeBase)"!][!//
[!CALL "LinTp_RoundMsVar", "sec"="string(LinIfTimeBase)"!][!VAR "_tbMs" = "num:i($g_Ret)"!][!//
[!ENDIF!][!//
[!IF "$_tbMs <= 0"!][!VAR "_tbMs" = "num:i(1)"!][!ENDIF!][!//
[!VAR "_isSlv" = "'false'"!][!//
[!IF "node:exists(LinIfNodeType/LinIfSlave)"!][!VAR "_isSlv" = "'true'"!][!ENDIF!][!//
[!//
[!/* Find matching LinTpChannelConfig */!][!//
[!VAR "_tpChIdx" = "'NO'"!][!//
[!VAR "_tpChSn" = "''"!][!//
[!VAR "_tpChPath" = "''"!][!//
[!VAR "_dropNad" = "'FALSE'"!][!//
[!VAR "_schedDiag" = "'FALSE'"!][!//
[!VAR "_p2Ticks" = "num:i(0)"!][!//
[!VAR "_p2MaxTicks" = "num:i(0)"!][!//
[!LOOP "as:modconf('LinTp')[1]/LinTpGlobalConfig/LinTpChannelConfig/*"!][!//
[!IF "$_tpChIdx = 'NO' and node:exists(LinTpChannelRef) and string(LinTpChannelRef) != ''"!][!//
[!CALL "LinTp_ShortNameOfPath", "path"="string(LinTpChannelRef)"!][!//
[!IF "$g_Ret = $_ifSn"!][!//
[!VAR "_tpChIdx" = "string(num:i($g_NumTpCh))"!][!//
[!VAR "_tpChSn" = "node:name(.)"!][!//
[!VAR "_tpChPath" = "concat('/ActiveEcuC/LinTp/LinTpGlobalConfig/', $_tpChSn)"!][!//
[!IF "$_isSlv = 'true'"!][!VAR "g_HasSlaveTp" = "'true'"!][!ELSE!][!VAR "g_HasMasterTp" = "'true'"!][!ENDIF!][!//
[!IF "node:exists(LinTpDropNotRequestedNad)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpDropNotRequestedNad)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "_dropNad" = "'TRUE'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(LinTpScheduleChangeDiag)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpScheduleChangeDiag)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "_schedDiag" = "'TRUE'"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_p2Sec" = "'0.1'"!][!IF "node:exists(LinTpP2Timing)"!][!VAR "_p2Sec" = "string(LinTpP2Timing)"!][!ENDIF!][!//
[!CALL "LinTp_RoundMsVar", "sec"="$_p2Sec"!][!//
[!CALL "LinTp_CeiledTickPlusOneVar", "ms"="$g_Ret", "tb"="$_tbMs"!][!//
[!VAR "_p2Ticks" = "num:i($g_Ret)"!][!//
[!VAR "_p2MaxSec" = "'1.5'"!][!IF "node:exists(LinTpP2Max)"!][!VAR "_p2MaxSec" = "string(LinTpP2Max)"!][!ENDIF!][!//
[!CALL "LinTp_RoundMsVar", "sec"="$_p2MaxSec"!][!//
[!CALL "LinTp_CeiledTickPlusOneVar", "ms"="$g_Ret", "tb"="$_tbMs"!][!//
[!VAR "_p2MaxTicks" = "num:i($g_Ret)"!][!//
[!IF "$_isSlv = 'false'"!][!//
[!IF "$_p2Ticks > $g_MaxP2Time"!][!VAR "g_MaxP2Time" = "num:i($_p2Ticks)"!][!ENDIF!][!//
[!IF "$_p2MaxTicks > $g_MaxP2MaxTime"!][!VAR "g_MaxP2MaxTime" = "num:i($_p2MaxTicks)"!][!ENDIF!][!//
[!ENDIF!][!//
[!/* TpChRecord: 1=tpChIdx, 2=ifIdx, 3=ifSn, 4=tpChSn, 5=tpChPath, 6=dropNad, 7=schedDiag, 8=p2Ticks, 9=p2MaxTicks, 10=isSlv */!][!//
[!VAR "g_TpChRecords" = "concat($g_TpChRecords, $_tpChIdx, '~', $_ifIdx, '~', $_ifSn, '~', $_tpChSn, '~', $_tpChPath, '~', $_dropNad, '~', $_schedDiag, '~', $_p2Ticks, '~', $_p2MaxTicks, '~', $_isSlv, ';')"!][!//
[!VAR "g_NumTpCh" = "num:i($g_NumTpCh + 1)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!//
[!/* LinIfChRecord: 1=ifIdx, 2=ifSn, 3=tbMs, 4=isSlv, 5=tpChIdx */!][!//
[!VAR "g_LinIfChRecords" = "concat($g_LinIfChRecords, $_ifIdx, '~', $_ifSn, '~', $_tbMs, '~', $_isSlv, '~', $_tpChIdx, ';')"!][!//
[!VAR "g_NumLinIfCh" = "num:i($g_NumLinIfCh + 1)"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* NodeType flags (matches LinTpNodeTypeInfo.java) */!][!//
[!IF "$g_HasMasterTp = 'true'"!][!VAR "g_SlaveOnly" = "'false'"!][!ELSE!][!VAR "g_SlaveOnly" = "'true'"!][!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!VAR "g_MasterOnly" = "'false'"!][!ELSE!][!VAR "g_MasterOnly" = "'true'"!][!ENDIF!][!//
[!CALL "LinTp_UnsignedTypeVar", "maxVal"="$g_MaxP2Time"!][!VAR "g_P2TimeType" = "$g_Ret"!][!//
[!CALL "LinTp_UnsignedTypeVar", "maxVal"="$g_MaxP2MaxTime"!][!VAR "g_P2MaxTimeType" = "$g_Ret"!][!//
[!//
[!/* ========================================================================
 *  Scan LinTpRxNSdu sorted by LinTpRxNSduId (inserting invalid gap rows)
 * ======================================================================== */!][!//
[!VAR "g_RxSnvRecords" = "''"!][!//
[!VAR "g_RxNSduRecords" = "''"!][!//
[!VAR "g_NumRxNSdu" = "num:i(0)"!][!//
[!VAR "g_RxHasInvalidHnd" = "'false'"!][!//
[!VAR "g_MaxNcr" = "num:i(0)"!][!//
[!//
[!LOOP "node:order(LinTpGlobalConfig/LinTpRxNSdu/*, 'LinTpRxNSduId')"!][!//
[!VAR "_rId" = "num:i(LinTpRxNSduId)"!][!//
[!VAR "_rSn" = "node:name(.)"!][!//
[!VAR "_rPath" = "concat('/ActiveEcuC/LinTp/LinTpGlobalConfig/', $_rSn)"!][!//
[!VAR "g_RxSnvRecords" = "concat($g_RxSnvRecords, $_rSn, '~', $_rId, ';')"!][!//
[!/* Insert invalid gap rows while g_NumRxNSdu < _rId */!][!//
[!FOR "_gap" = "num:i($g_NumRxNSdu)" TO "num:i($_rId - 1)"!][!//
[!VAR "g_RxHasInvalidHnd" = "'true'"!][!//
[!/* RxRecord: 1=rowIdx, 2=valid, 3=rSn, 4=rPath, 5=ifIdx, 6=ifSn, 7=ifPath, 8=ulSym, 9=nad, 10=ncr, 11=cfgNad, 12=metaData, 13=isSlv */!][!//
[!VAR "g_RxNSduRecords" = "concat($g_RxNSduRecords, $g_NumRxNSdu, '~false~INVALID~~0~~~0U~0~0~FALSE~FALSE~false;')"!][!//
[!VAR "g_NumRxNSdu" = "num:i($g_NumRxNSdu + 1)"!][!//
[!ENDFOR!][!//
[!//
[!CALL "LinTp_ShortNameOfPath", "path"="string(LinTpRxNSduChannelRef)"!][!//
[!VAR "_rIfSn" = "$g_Ret"!][!//
[!VAR "_rIfIdx" = "num:i(0)"!][!VAR "_rTbMs" = "num:i(1)"!][!VAR "_rIsSlv" = "'false'"!][!//
[!LOOP "text:split($g_LinIfChRecords, ';')"!][!//
[!IF ". != '' and text:split(., '~')[2] = $_rIfSn"!][!//
[!VAR "_rIfIdx" = "num:i(text:split(., '~')[1])"!][!//
[!VAR "_rTbMs" = "num:i(text:split(., '~')[3])"!][!//
[!VAR "_rIsSlv" = "text:split(., '~')[4]"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_rCfgNad" = "'FALSE'"!][!VAR "_rNad" = "num:i(0)"!][!//
[!IF "node:exists(LinTpRxNSduConfigurableNADSupported)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpRxNSduConfigurableNADSupported)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "_rCfgNad" = "'TRUE'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$_rCfgNad = 'FALSE' and node:exists(LinTpRxNSduNad)"!][!VAR "_rNad" = "num:i(LinTpRxNSduNad)"!][!ENDIF!][!//
[!VAR "_rNcrSec" = "'0.15'"!][!IF "node:exists(LinTpNcr)"!][!VAR "_rNcrSec" = "string(LinTpNcr)"!][!ENDIF!][!//
[!CALL "LinTp_RoundMsVar", "sec"="$_rNcrSec"!][!//
[!CALL "LinTp_CeiledTickPlusOneVar", "ms"="$g_Ret", "tb"="$_rTbMs"!][!//
[!VAR "_rNcr" = "num:i($g_Ret)"!][!//
[!IF "$_rNcr > $g_MaxNcr"!][!VAR "g_MaxNcr" = "num:i($_rNcr)"!][!ENDIF!][!//
[!CALL "LinTp_ResolvePduRSymName", "pduRefPath"="string(LinTpRxNSduPduRef)", "dir"="'RX'"!][!//
[!VAR "_rUlSym" = "$g_Ret"!][!//
[!CALL "LinTp_CheckPduMetaData", "pduRefPath"="string(LinTpRxNSduPduRef)"!][!//
[!VAR "_rMd" = "'FALSE'"!][!IF "$g_Ret = 'true'"!][!VAR "_rMd" = "'TRUE'"!][!ENDIF!][!//
[!VAR "_rIfPath" = "concat('/ActiveEcuC/LinIf/LinIfGlobalConfig/', $_rIfSn)"!][!//
[!VAR "g_RxNSduRecords" = "concat($g_RxNSduRecords, $g_NumRxNSdu, '~true~', $_rSn, '~', $_rPath, '~', $_rIfIdx, '~', $_rIfSn, '~', $_rIfPath, '~', $_rUlSym, '~', $_rNad, '~', $_rNcr, '~', $_rCfgNad, '~', $_rMd, '~', $_rIsSlv, ';')"!][!//
[!VAR "g_NumRxNSdu" = "num:i($g_NumRxNSdu + 1)"!][!//
[!ENDLOOP!][!//
[!CALL "LinTp_UnsignedTypeVar", "maxVal"="$g_MaxNcr"!][!VAR "g_NcrType" = "$g_Ret"!][!//
[!//
[!/* ========================================================================
 *  Build Slave RxNSduInd table (only when HasSlaveTp == true)
 * ======================================================================== */!][!//
[!VAR "g_RxNSduIndRecords" = "''"!][!//
[!VAR "g_RxNSduIndCount" = "num:i(0)"!][!//
[!VAR "g_TpChIndRanges" = "''"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!LOOP "text:split($g_TpChRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_tiIdx" = "text:split(., '~')[1]"!][!//
[!VAR "_tiIfIdx" = "text:split(., '~')[2]"!][!//
[!VAR "_tiStart" = "num:i($g_RxNSduIndCount)"!][!//
[!LOOP "text:split($g_RxNSduRecords, ';')"!][!//
[!IF ". != '' and text:split(., '~')[2] = 'true' and text:split(., '~')[5] = $_tiIfIdx"!][!//
[!VAR "g_RxNSduIndRecords" = "concat($g_RxNSduIndRecords, $g_RxNSduIndCount, '~', text:split(., '~')[1], '~', text:split(., '~')[4], ';')"!][!//
[!VAR "g_RxNSduIndCount" = "num:i($g_RxNSduIndCount + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_tiEnd" = "num:i($g_RxNSduIndCount)"!][!//
[!VAR "g_TpChIndRanges" = "concat($g_TpChIndRanges, $_tiIdx, '~', $_tiStart, '~', $_tiEnd, ';')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* ========================================================================
 *  Scan LinTpTxNSdu sorted by LinTpTxNSduId (inserting invalid gap rows)
 * ======================================================================== */!][!//
[!VAR "g_TxSnvRecords" = "''"!][!//
[!VAR "g_TxNSduRecords" = "''"!][!//
[!VAR "g_NumTxNSdu" = "num:i(0)"!][!//
[!VAR "g_TxHasInvalidHnd" = "'false'"!][!//
[!VAR "g_MaxNas" = "num:i(0)"!][!//
[!VAR "g_MaxNcs" = "num:i(0)"!][!//
[!//
[!LOOP "node:order(LinTpGlobalConfig/LinTpTxNSdu/*, 'LinTpTxNSduId')"!][!//
[!VAR "_tId" = "num:i(LinTpTxNSduId)"!][!//
[!VAR "_tSn" = "node:name(.)"!][!//
[!VAR "_tPath" = "concat('/ActiveEcuC/LinTp/LinTpGlobalConfig/', $_tSn)"!][!//
[!VAR "g_TxSnvRecords" = "concat($g_TxSnvRecords, $_tSn, '~', $_tId, ';')"!][!//
[!/* Insert invalid gap rows while g_NumTxNSdu < _tId */!][!//
[!FOR "_gap" = "num:i($g_NumTxNSdu)" TO "num:i($_tId - 1)"!][!//
[!VAR "g_TxHasInvalidHnd" = "'true'"!][!//
[!/* TxRecord: 1=rowIdx, 2=valid, 3=tSn, 4=tPath, 5=ifIdx, 6=ulSym, 7=assocRxId, 8=assocComment, 9=nad, 10=nas, 11=ncs, 12=cfgNad, 13=metaData */!][!//
[!VAR "g_TxNSduRecords" = "concat($g_TxNSduRecords, $g_NumTxNSdu, '~false~INVALID~~0~0U~255~Invalid row~0~0~0~FALSE~FALSE;')"!][!//
[!VAR "g_NumTxNSdu" = "num:i($g_NumTxNSdu + 1)"!][!//
[!ENDFOR!][!//
[!//
[!CALL "LinTp_ShortNameOfPath", "path"="string(LinTpTxNSduChannelRef)"!][!//
[!VAR "_tIfSn" = "$g_Ret"!][!//
[!VAR "_tIfIdx" = "num:i(0)"!][!VAR "_tTbMs" = "num:i(1)"!][!VAR "_tIsSlv" = "'false'"!][!//
[!LOOP "text:split($g_LinIfChRecords, ';')"!][!//
[!IF ". != '' and text:split(., '~')[2] = $_tIfSn"!][!//
[!VAR "_tIfIdx" = "num:i(text:split(., '~')[1])"!][!//
[!VAR "_tTbMs" = "num:i(text:split(., '~')[3])"!][!//
[!VAR "_tIsSlv" = "text:split(., '~')[4]"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_tCfgNad" = "'FALSE'"!][!VAR "_tNad" = "num:i(0)"!][!//
[!IF "node:exists(LinTpTxNSduConfigurableNADSupported)"!][!//
[!CALL "LinTp_BoolVal", "val"="string(LinTpTxNSduConfigurableNADSupported)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "_tCfgNad" = "'TRUE'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$_tCfgNad = 'FALSE' and node:exists(LinTpTxNSduNad)"!][!VAR "_tNad" = "num:i(LinTpTxNSduNad)"!][!ENDIF!][!//
[!VAR "_tNasSec" = "'0.1'"!][!IF "node:exists(LinTpNas)"!][!VAR "_tNasSec" = "string(LinTpNas)"!][!ENDIF!][!//
[!CALL "LinTp_RoundMsVar", "sec"="$_tNasSec"!][!//
[!CALL "LinTp_CeiledTickPlusOneVar", "ms"="$g_Ret", "tb"="$_tTbMs"!][!//
[!VAR "_tNas" = "num:i($g_Ret)"!][!//
[!IF "$_tNas > $g_MaxNas"!][!VAR "g_MaxNas" = "num:i($_tNas)"!][!ENDIF!][!//
[!VAR "_tNcsSec" = "'0.15'"!][!IF "node:exists(LinTpNcs)"!][!VAR "_tNcsSec" = "string(LinTpNcs)"!][!ENDIF!][!//
[!CALL "LinTp_RoundMsVar", "sec"="$_tNcsSec"!][!//
[!CALL "LinTp_CeiledTickPlusOneVar", "ms"="$g_Ret", "tb"="$_tTbMs"!][!//
[!VAR "_tNcs" = "num:i($g_Ret)"!][!//
[!IF "$_tNcs > $g_MaxNcs"!][!VAR "g_MaxNcs" = "num:i($_tNcs)"!][!ENDIF!][!//
[!CALL "LinTp_ResolvePduRSymName", "pduRefPath"="string(LinTpTxNSduPduRef)", "dir"="'TX'"!][!//
[!VAR "_tUlSym" = "$g_Ret"!][!//
[!CALL "LinTp_CheckPduMetaData", "pduRefPath"="string(LinTpTxNSduPduRef)"!][!//
[!VAR "_tMd" = "'FALSE'"!][!IF "$g_Ret = 'true'"!][!VAR "_tMd" = "'TRUE'"!][!ENDIF!][!//
[!//
[!/* Associated RxNSduId resolution (matches LinTpNSduRelationsCreator.java) */!][!//
[!VAR "_assocId" = "num:i(255)"!][!//
[!VAR "_assocCmt" = "'No referenced RxNSdu'"!][!//
[!IF "$_tIsSlv = 'false' and $_tNad != 126 and $_tNad != 127"!][!//
[!VAR "_assocExact" = "'false'"!][!//
[!LOOP "text:split($g_RxNSduRecords, ';')"!][!//
[!IF "$_assocExact = 'false' and . != '' and text:split(., '~')[2] = 'true' and num:i(text:split(., '~')[5]) = num:i($_tIfIdx) and num:i(text:split(., '~')[9]) = num:i($_tNad) and text:split(., '~')[12] = $_tMd"!][!//
[!VAR "_assocId" = "num:i(text:split(., '~')[1])"!][!//
[!VAR "_assocCmt" = "concat('LinTpConf_LinTpRxNSdu_', text:split(., '~')[3])"!][!//
[!VAR "_assocExact" = "'true'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!VAR "g_TxNSduRecords" = "concat($g_TxNSduRecords, $g_NumTxNSdu, '~true~', $_tSn, '~', $_tPath, '~', $_tIfIdx, '~', $_tUlSym, '~', $_assocId, '~', $_assocCmt, '~', $_tNad, '~', $_tNas, '~', $_tNcs, '~', $_tCfgNad, '~', $_tMd, ';')"!][!//
[!VAR "g_NumTxNSdu" = "num:i($g_NumTxNSdu + 1)"!][!//
[!ENDLOOP!][!//
[!CALL "LinTp_UnsignedTypeVar", "maxVal"="$g_MaxNas"!][!VAR "g_NasType" = "$g_Ret"!][!//
[!CALL "LinTp_UnsignedTypeVar", "maxVal"="$g_MaxNcs"!][!VAR "g_NcsType" = "$g_Ret"!][!//
[!ENDSELECT!][!//
[!ENDMACRO!][!//