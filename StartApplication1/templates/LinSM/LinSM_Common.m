[!/* ============================================================================
 *  LinSM_Common.m — Shared utilities, cross-module resolvers & custom model
 *  Matches Vector Ccl_Asr4SmLin (LinSM 9.0.0)
 * ============================================================================ */!][!//
[!//
[!/* Convert boolean string to STD_ON / STD_OFF */!][!//
[!MACRO "LinSM_StdOnOff", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Convert boolean string to TRUE / FALSE */!][!//
[!MACRO "LinSM_TrueFalse", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Safe boolean parser returning 'true' / 'false' in $g_Ret */!][!//
[!MACRO "LinSM_BoolVal", "val", "default" = "'false'"!][!//
[!IF "$val = 'true' or $val = 'TRUE' or $val = 'True' or $val = '1'"!][!VAR "g_Ret" = "'true'"!][!//
[!ELSEIF "$val = 'false' or $val = 'FALSE' or $val = 'False' or $val = '0'"!][!VAR "g_Ret" = "'false'"!][!//
[!ELSE!][!VAR "g_Ret" = "$default"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Right-pad name with spaces to width */!][!//
[!MACRO "LinSM_Pad", "name", "width" = "100"!][!//
[!VAR "_p" = "string($name)"!][!//
[!VAR "_len" = "string-length($_p)"!][!//
[!VAR "_rem" = "num:i($width - $_len)"!][!//
[!"$_p"!][!IF "$_rem > 0"!][!FOR "_pi" = "1" TO "$_rem"!] [!ENDFOR!][!ELSE!] [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Emit #define NAME VALUE with alignment */!][!//
[!MACRO "LinSM_Define", "name", "value", "comment" = "''", "width" = "100"!][!//
#define [!CALL "LinSM_Pad", "name"="$name", "width"="$width"!][!"$value"!][!IF "$comment != ''"!][!IF "$value != ''"!]  [!ENDIF!]/**< [!"$comment"!] */[!ENDIF!]
[!ENDMACRO!][!//
[!//
[!/* Emit #define NAME STD_ON/STD_OFF with optional deactivation reason */!][!//
[!MACRO "LinSM_CslSw", "name", "on", "reason" = "''"!][!//
[!IF "$on = 'true' or $on = 'TRUE' or $on = '1'"!][!//
[!CALL "LinSM_Define", "name"="$name", "value"="'STD_ON'", "width"="100"!][!//
[!ELSE!][!//
[!CALL "LinSM_Define", "name"="$name", "value"="'STD_OFF'", "comment"="$reason", "width"="100"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Extract last segment of an AUTOSAR path (loop-safe in bsw-main) */!][!//
[!MACRO "LinSM_ShortNameOfPath", "path"!][!//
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
[!/* Compute minimal unsigned C type for maxVal -> $g_Ret */!][!//
[!MACRO "LinSM_UnsignedTypeVar", "maxVal" = "0"!][!//
[!VAR "_mv" = "num:i($maxVal)"!][!//
[!IF "$_mv <= 255"!][!VAR "g_Ret" = "'uint8'"!][!//
[!ELSEIF "$_mv <= 65535"!][!VAR "g_Ret" = "'uint16'"!][!//
[!ELSEIF "$_mv <= 4294967295"!][!VAR "g_Ret" = "'uint32'"!][!//
[!ELSE!][!VAR "g_Ret" = "'uint64'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Compute MemMap section suffix for C unsigned type -> $g_Ret */!][!//
[!MACRO "LinSM_MemMapWidthVar", "cType" = "'uint8'"!][!//
[!IF "$cType = 'uint8' or $cType = 'boolean'"!][!VAR "g_Ret" = "'8BIT'"!][!//
[!ELSEIF "$cType = 'uint16'"!][!VAR "g_Ret" = "'16BIT'"!][!//
[!ELSEIF "$cType = 'uint32'"!][!VAR "g_Ret" = "'32BIT'"!][!//
[!ELSE!][!VAR "g_Ret" = "'UNSPECIFIED'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Compute max numeric define literal for C unsigned type -> $g_Ret */!][!//
[!MACRO "LinSM_MaxValOfTypeVar", "cType" = "'uint8'"!][!//
[!IF "$cType = 'uint8'"!][!VAR "g_Ret" = "'255u'"!][!//
[!ELSEIF "$cType = 'uint16'"!][!VAR "g_Ret" = "'65535u'"!][!//
[!ELSEIF "$cType = 'uint32'"!][!VAR "g_Ret" = "'4294967295u'"!][!//
[!ELSE!][!VAR "g_Ret" = "'4294967295u'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Convert seconds (float string) to rounded integer ms -> $g_Ret */!][!//
[!MACRO "LinSM_RoundMsVar", "sec" = "0"!][!//
[!VAR "g_Ret" = "num:i(floor(number($sec) * 1000.0 + 0.5))"!][!//
[!ENDMACRO!][!//
[!//
[!/* Integer ceiling division (a + b - 1) div b -> $g_Ret */!][!//
[!MACRO "LinSM_CeilDivIntVar", "numVal" = "0", "denVal" = "1"!][!//
[!VAR "_nv" = "num:i($numVal)"!][!//
[!VAR "_dv" = "num:i($denVal)"!][!//
[!IF "$_nv <= 0"!][!VAR "g_Ret" = "num:i(0)"!][!//
[!ELSEIF "$_dv <= 0"!][!VAR "g_Ret" = "num:i($_nv)"!][!//
[!ELSE!][!VAR "g_Ret" = "num:i(floor(($_nv + $_dv - 1) div $_dv))"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Standard file header matching Vector DaVinci format */!][!//
[!MACRO "LinSM_FileHeader", "fileName"!][!//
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
 *            Module: LinSM
 *         Generator: AUTOSAR BSW Configurator (EB Template)
 *
 *********************************************************************************************************************/
[!ENDMACRO!][!//
[!//
[!/* Emit MemMap open/close wrapper for extern prototype */!][!//
[!MACRO "LinSM_EmitExternConst", "sec", "cType", "sym", "size"!][!//
/**********************************************************************************************************************
  [!"$sym"!]
**********************************************************************************************************************/
#define LINSM_START_SEC_CONST_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST([!"$cType"!], LINSM_CONST) [!"$sym"!][[!"num:i($size)"!]];
#define LINSM_STOP_SEC_CONST_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDMACRO!][!//
[!//
[!/* Emit MemMap open/close wrapper for extern union RAM array */!][!//
[!MACRO "LinSM_EmitExternVarUnion", "sec", "cType", "sym"!][!//
/**********************************************************************************************************************
  [!"$sym"!]
**********************************************************************************************************************/
#define LINSM_START_SEC_VAR_NOINIT_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR([!"$cType"!], LINSM_VAR_NOINIT) [!"$sym"!];  /* PRQA S 0759 */  /* MD_CSL_Union */
#define LINSM_STOP_SEC_VAR_NOINIT_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDMACRO!][!//
[!//
[!/* Emit MemMap open/close wrapper for union RAM array definition in LinSM_Cfg.c */!][!//
[!MACRO "LinSM_EmitDefVarUnion", "sec", "cType", "sym"!][!//
/**********************************************************************************************************************
  [!"$sym"!]
**********************************************************************************************************************/
#define LINSM_START_SEC_VAR_NOINIT_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR([!"$cType"!], LINSM_VAR_NOINIT) [!"$sym"!];  /* PRQA S 0759, 1514, 1533 */  /* MD_CSL_Union, MD_CSL_ObjectOnlyAccessedOnce, MD_CSL_ObjectOnlyAccessedOnce */
  /* Index        Referable Keys */
[!VAR "_ri" = "num:i(0)"!][!//
[!LOOP "text:split($g_ChRecords, ';')"!][!//
[!IF ". != ''"!][!//
  /*     [!"$_ri"!] */  /* [[!"text:split(., '~')[3]"!]] */
[!VAR "_ri" = "num:i($_ri + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

#define LINSM_STOP_SEC_VAR_NOINIT_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDMACRO!][!//
[!//
[!/* Resolve ComMChannel shortName, ComMChannelId, symbolic name & ref path */!][!//
[!MACRO "LinSM_ResolveComMChannel", "refPath"!][!//
[!VAR "g_ComMChId" = "num:i(0)"!][!//
[!VAR "g_ComMChSn" = "''"!][!//
[!VAR "g_ComMChSym" = "'0u'"!][!//
[!VAR "g_ComMChRefPath" = "string($refPath)"!][!//
[!VAR "_rcmTarget" = "string($refPath)"!][!//
[!IF "$_rcmTarget != ''"!][!//
[!CALL "LinSM_ShortNameOfPath", "path"="$_rcmTarget"!][!//
[!VAR "_rcmSn" = "$g_Ret"!][!//
[!VAR "g_ComMChSn" = "$_rcmSn"!][!//
[!VAR "g_ComMChSym" = "concat('ComMConf_ComMChannel_', $_rcmSn)"!][!//
[!IF "node:exists(as:modconf('ComM')[1])"!][!//
[!LOOP "as:modconf('ComM')[1]/ComMConfigSet/ComMChannel/*"!][!//
[!IF "node:name(.) = $_rcmSn or node:path(.) = $_rcmTarget"!][!//
[!VAR "g_ComMChId" = "num:i(ComMChannelId)"!][!//
[!VAR "g_ComMChSn" = "node:name(.)"!][!//
[!VAR "g_ComMChSym" = "concat('ComMConf_ComMChannel_', node:name(.))"!][!//
[!VAR "g_ComMChRefPath" = "concat('/ActiveEcuC/ComM/ComMConfigSet/', node:name(.))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve vSet and EcuC platform defines (defaults match StartApplication_org2) */!][!//
[!MACRO "LinSM_ResolvePlatformDefines"!][!//
[!VAR "g_UseDummyStmt" = "'STD_ON'"!][!//
[!VAR "g_DummyStmtKind" = "'ASSIGN_TO_ITSELF'"!][!//
[!VAR "g_BitOrder" = "'LSB2MSB'"!][!//
[!VAR "g_AtomicBitAccess" = "'STD_OFF'"!][!//
[!VAR "g_AtomicVarAccess" = "'32u'"!][!//
[!VAR "g_ProcMacro" = "'LINSM_PROCESSOR_TONGXIN_THA6206'"!][!//
[!VAR "g_CompMacro" = "'LINSM_COMP_LLVMHIGHTEC'"!][!//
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
[!CALL "LinSM_BoolVal", "val"="string(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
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
[!/* Resolve LinIfGeneral/LinIfScheduleEndNotificationSupported */!][!//
[!MACRO "LinSM_ResolveLinIfSchedEnd"!][!//
[!VAR "g_LinIfSchedEnd" = "'false'"!][!//
[!IF "node:exists(as:modconf('LinIf')[1]) and node:exists(as:modconf('LinIf')[1]/LinIfGeneral/LinIfScheduleEndNotificationSupported)"!][!//
[!CALL "LinSM_BoolVal", "val"="string(as:modconf('LinIf')[1]/LinIfGeneral/LinIfScheduleEndNotificationSupported)"!][!//
[!VAR "g_LinIfSchedEnd" = "$g_Ret"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* ============================================================================
 *  LinSM_InitModel — Build complete in-memory model for LinSM C/H emission
 * ============================================================================ */!][!//
[!MACRO "LinSM_InitModel"!][!//
[!CALL "LinSM_ResolvePlatformDefines"!][!//
[!CALL "LinSM_ResolveLinIfSchedEnd"!][!//
[!//
[!/* General parameters */!][!//
[!VAR "g_VersionInfoApi" = "'false'"!][!//
[!VAR "g_DevErrorReport" = "'true'"!][!//
[!VAR "g_SafeBswChecks" = "'false'"!][!//
[!VAR "g_MainPeriodMs" = "num:i(10)"!][!//
[!VAR "g_UserConfigFile" = "''"!][!//
[!VAR "g_ModeReqRepMax" = "num:i(0)"!][!//
[!//
[!SELECT "as:modconf('LinSM')[1]"!][!//
[!IF "node:exists(LinSMGeneral/LinSMVersionInfoApi)"!][!//
[!CALL "LinSM_BoolVal", "val"="string(LinSMGeneral/LinSMVersionInfoApi)"!][!//
[!VAR "g_VersionInfoApi" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinSMGeneral/LinSMDevErrorDetect)"!][!//
[!CALL "LinSM_BoolVal", "val"="string(LinSMGeneral/LinSMDevErrorDetect)"!][!//
[!VAR "g_DevErrorReport" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinSMGeneral/LinSMSafeBswChecks)"!][!//
[!CALL "LinSM_BoolVal", "val"="string(LinSMGeneral/LinSMSafeBswChecks)"!][!//
[!VAR "g_SafeBswChecks" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinSMGeneral/LinSMMainProcessingPeriod)"!][!//
[!CALL "LinSM_RoundMsVar", "sec"="string(LinSMGeneral/LinSMMainProcessingPeriod)"!][!//
[!VAR "g_MainPeriodMs" = "num:i($g_Ret)"!][!//
[!IF "$g_MainPeriodMs <= 0"!][!VAR "g_MainPeriodMs" = "num:i(10)"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(LinSMGeneral/LinSMUserConfigFile) and string(LinSMGeneral/LinSMUserConfigFile) != ''"!][!//
[!VAR "g_UserConfigFile" = "string(LinSMGeneral/LinSMUserConfigFile)"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinSMConfigSet/LinSMModeRequestRepetitionMax)"!][!//
[!VAR "g_ModeReqRepMax" = "num:i(LinSMConfigSet/LinSMModeRequestRepetitionMax)"!][!//
[!ENDIF!][!//
[!//
[!/* LinSMCustomDataModel.getDevErrorDetect(): DET || SafeBSW */!][!//
[!IF "$g_DevErrorReport = 'true' or $g_SafeBswChecks = 'true'"!][!//
[!VAR "g_DevErrorDetect" = "'true'"!][!//
[!ELSE!][!//
[!VAR "g_DevErrorDetect" = "'false'"!][!//
[!ENDIF!][!//
[!VAR "g_ModeReqRepMaxOn" = "'false'"!][!//
[!IF "$g_ModeReqRepMax > 0"!][!VAR "g_ModeReqRepMaxOn" = "'true'"!][!ENDIF!][!//
[!//
[!/* Iterate LinSMChannel/* in container order (matches TreeMap 0..N-1) */!][!//
[!VAR "g_ChRecords" = "''"!][!//
[!VAR "g_SchedSnvRecords" = "''"!][!//
[!VAR "g_NumChannels" = "num:i(0)"!][!//
[!VAR "g_ComMIdRange" = "num:i(0)"!][!//
[!VAR "g_MaxConfTo" = "num:i(0)"!][!//
[!VAR "g_MaxSilTo" = "num:i(0)"!][!//
[!VAR "g_AnySleepSup" = "'false'"!][!//
[!VAR "g_AnySchedEnd" = "'false'"!][!//
[!VAR "g_AnyTrcv" = "'false'"!][!//
[!VAR "g_FirstChIsMaster" = "'true'"!][!//
[!//
[!VAR "_firstComM" = "''"!][!VAR "g_ComMChIsDef" = "'true'"!][!//
[!VAR "_firstConfTo" = "num:i(0)"!][!VAR "g_ConfToIsDef" = "'true'"!][!//
[!VAR "_firstMaster" = "''"!][!VAR "g_MasterNodeIsDef" = "'true'"!][!//
[!VAR "_firstSchedEnd" = "''"!][!VAR "g_SchedEndIsDef" = "'true'"!][!//
[!VAR "_firstSilTo" = "num:i(0)"!][!VAR "g_SilToIsDef" = "'true'"!][!//
[!VAR "_firstSleep" = "''"!][!VAR "g_SleepSupIsDef" = "'true'"!][!//
[!VAR "_firstTrcvSym" = "''"!][!VAR "_firstTrcvNum" = "num:i(0)"!][!VAR "g_TrcvIsDef" = "'true'"!][!//
[!VAR "_firstSchedRange" = "num:i(0)"!][!VAR "g_SchedRangeIsDef" = "'true'"!][!//
[!//
[!LOOP "LinSMConfigSet/LinSMChannel/*"!][!//
[!VAR "_cIdx" = "num:i($g_NumChannels)"!][!//
[!VAR "_cSn" = "node:name(.)"!][!//
[!VAR "_cPath" = "concat('/ActiveEcuC/LinSM/LinSMConfigSet/', $_cSn)"!][!//
[!CALL "LinSM_ResolveComMChannel", "refPath"="string(LinSMComMNetworkHandleRef)"!][!//
[!VAR "_cmSym" = "$g_ComMChSym"!][!//
[!VAR "_cmId" = "num:i($g_ComMChId)"!][!//
[!VAR "_cmPath" = "$g_ComMChRefPath"!][!//
[!IF "$_cmId + 1 > $g_ComMIdRange"!][!VAR "g_ComMIdRange" = "num:i($_cmId + 1)"!][!ENDIF!][!//
[!//
[!/* ConfirmationTimeout ticks: ceil(confMs / mainMs) */!][!//
[!VAR "_confTicks" = "num:i(0)"!][!//
[!IF "node:exists(LinSMConfirmationTimeout)"!][!//
[!CALL "LinSM_RoundMsVar", "sec"="string(LinSMConfirmationTimeout)"!][!//
[!CALL "LinSM_CeilDivIntVar", "numVal"="$g_Ret", "denVal"="$g_MainPeriodMs"!][!//
[!VAR "_confTicks" = "num:i($g_Ret)"!][!//
[!ELSE!][!//
[!CALL "LinSM_CeilDivIntVar", "numVal"="1000", "denVal"="$g_MainPeriodMs"!][!//
[!VAR "_confTicks" = "num:i($g_Ret)"!][!//
[!ENDIF!][!//
[!IF "$_confTicks > $g_MaxConfTo"!][!VAR "g_MaxConfTo" = "num:i($_confTicks)"!][!ENDIF!][!//
[!//
[!/* NodeType */!][!//
[!VAR "_isMaster" = "'TRUE'"!][!//
[!IF "node:exists(LinSMNodeType) and string(LinSMNodeType) = 'SLAVE'"!][!VAR "_isMaster" = "'FALSE'"!][!ENDIF!][!//
[!IF "$_cIdx = 0"!][!IF "$_isMaster = 'TRUE'"!][!VAR "g_FirstChIsMaster" = "'true'"!][!ELSE!][!VAR "g_FirstChIsMaster" = "'false'"!][!ENDIF!][!ENDIF!][!//
[!//
[!/* SleepSupport */!][!//
[!VAR "_sleep" = "'FALSE'"!][!//
[!IF "node:exists(LinSMSleepSupport)"!][!//
[!CALL "LinSM_BoolVal", "val"="string(LinSMSleepSupport)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "_sleep" = "'TRUE'"!][!VAR "g_AnySleepSup" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* ScheduleEndNotification: (!isSlave) && LinIfScheduleEndNotificationSupported */!][!//
[!VAR "_schedEnd" = "'FALSE'"!][!//
[!IF "$_isMaster = 'TRUE' and $g_LinIfSchedEnd = 'true'"!][!//
[!VAR "_schedEnd" = "'TRUE'"!][!VAR "g_AnySchedEnd" = "'true'"!][!//
[!ENDIF!][!//
[!//
[!/* SilenceAfterWakeupTimeout: only if sleepSupport && isSlave && exists */!][!//
[!VAR "_silTicks" = "num:i(0)"!][!//
[!IF "$_sleep = 'TRUE' and $_isMaster = 'FALSE' and node:exists(LinSMSilenceAfterWakeupTimeout)"!][!//
[!CALL "LinSM_RoundMsVar", "sec"="string(LinSMSilenceAfterWakeupTimeout)"!][!//
[!CALL "LinSM_CeilDivIntVar", "numVal"="$g_Ret", "denVal"="$g_MainPeriodMs"!][!//
[!VAR "_silTicks" = "num:i($g_Ret)"!][!//
[!ENDIF!][!//
[!IF "$_silTicks > $g_MaxSilTo"!][!VAR "g_MaxSilTo" = "num:i($_silTicks)"!][!ENDIF!][!//
[!//
[!/* TransceiverHandling */!][!//
[!VAR "_trcvSym" = "'LINSM_TRCV_NONE'"!][!//
[!VAR "_trcvNum" = "num:i(0)"!][!//
[!IF "node:exists(LinSMTransceiverHandling)"!][!//
[!CALL "LinSM_BoolVal", "val"="string(LinSMTransceiverHandling)"!][!//
[!IF "$g_Ret = 'true' and node:exists(LinSMTransceiverPassiveMode)"!][!//
[!CALL "LinSM_BoolVal", "val"="string(LinSMTransceiverPassiveMode)"!][!//
[!IF "$g_Ret = 'true'"!][!//
[!VAR "_trcvSym" = "'LINSM_TRCV_STANDBY'"!][!VAR "_trcvNum" = "num:i(1)"!][!//
[!ELSE!][!//
[!VAR "_trcvSym" = "'LINSM_TRCV_SLEEP'"!][!VAR "_trcvNum" = "num:i(2)"!][!//
[!ENDIF!][!//
[!VAR "g_AnyTrcv" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* MaxScheduleId + 1 (if no schedules, max=-1 -> range=0) */!][!//
[!VAR "_maxSched" = "num:i(-1)"!][!//
[!LOOP "node:order(LinSMSchedule/*, 'LinSMScheduleIndex')"!][!//
[!VAR "_sSn" = "node:name(.)"!][!//
[!VAR "_sIdx" = "num:i(LinSMScheduleIndex)"!][!//
[!IF "$_sIdx > $_maxSched"!][!VAR "_maxSched" = "num:i($_sIdx)"!][!ENDIF!][!//
[!VAR "g_SchedSnvRecords" = "concat($g_SchedSnvRecords, $_sSn, '~', $_sIdx, ';')"!][!//
[!ENDLOOP!][!//
[!VAR "_schedRange" = "num:i($_maxSched + 1)"!][!//
[!//
[!/* Update ISDEF trackers */!][!//
[!IF "$_cIdx = 0"!][!//
[!VAR "_firstComM" = "$_cmSym"!][!//
[!VAR "_firstConfTo" = "$_confTicks"!][!//
[!VAR "_firstMaster" = "$_isMaster"!][!//
[!VAR "_firstSchedEnd" = "$_schedEnd"!][!//
[!VAR "_firstSilTo" = "$_silTicks"!][!//
[!VAR "_firstSleep" = "$_sleep"!][!//
[!VAR "_firstTrcvSym" = "$_trcvSym"!][!VAR "_firstTrcvNum" = "$_trcvNum"!][!//
[!VAR "_firstSchedRange" = "$_schedRange"!][!//
[!ELSE!][!//
[!IF "$_cmSym != $_firstComM"!][!VAR "g_ComMChIsDef" = "'false'"!][!ENDIF!][!//
[!IF "$_confTicks != $_firstConfTo"!][!VAR "g_ConfToIsDef" = "'false'"!][!ENDIF!][!//
[!IF "$_isMaster != $_firstMaster"!][!VAR "g_MasterNodeIsDef" = "'false'"!][!ENDIF!][!//
[!IF "$_schedEnd != $_firstSchedEnd"!][!VAR "g_SchedEndIsDef" = "'false'"!][!ENDIF!][!//
[!IF "$_silTicks != $_firstSilTo"!][!VAR "g_SilToIsDef" = "'false'"!][!ENDIF!][!//
[!IF "$_sleep != $_firstSleep"!][!VAR "g_SleepSupIsDef" = "'false'"!][!ENDIF!][!//
[!IF "$_trcvNum != $_firstTrcvNum"!][!VAR "g_TrcvIsDef" = "'false'"!][!ENDIF!][!//
[!IF "$_schedRange != $_firstSchedRange"!][!VAR "g_SchedRangeIsDef" = "'false'"!][!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Record: 1=cIdx, 2=cSn, 3=cPath, 4=cmSym, 5=cmId, 6=cmPath, 7=confTicks, 8=isMaster, 9=schedEnd, 10=silTicks, 11=sleep, 12=trcvSym, 13=trcvNum, 14=schedRange */!][!//
[!VAR "g_ChRecords" = "concat($g_ChRecords, $_cIdx, '~', $_cSn, '~', $_cPath, '~', $_cmSym, '~', $_cmId, '~', $_cmPath, '~', $_confTicks, '~', $_isMaster, '~', $_schedEnd, '~', $_silTicks, '~', $_sleep, '~', $_trcvSym, '~', $_trcvNum, '~', $_schedRange, ';')"!][!//
[!VAR "g_NumChannels" = "num:i($g_NumChannels + 1)"!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!//
[!/* Active & EQ2 flags */!][!//
[!VAR "g_ComMChActive" = "'true'"!][!VAR "g_ComMChEq2" = "$_firstComM"!][!//
[!VAR "g_ConfToOn" = "'false'"!][!IF "$g_MaxConfTo > 0"!][!VAR "g_ConfToOn" = "'true'"!][!ENDIF!][!//
[!VAR "g_ConfToEq2" = "concat(num:i($_firstConfTo), 'u')"!][!//
[!CALL "LinSM_UnsignedTypeVar", "maxVal"="$g_MaxConfTo"!][!VAR "g_ConfToType" = "$g_Ret"!][!//
[!CALL "LinSM_MemMapWidthVar", "cType"="$g_ConfToType"!][!VAR "g_ConfToMemSec" = "$g_Ret"!][!//
[!CALL "LinSM_MaxValOfTypeVar", "cType"="$g_ConfToType"!][!VAR "g_ConfToMax" = "$g_Ret"!][!//
[!//
[!VAR "g_MasterNodeActive" = "'true'"!][!VAR "g_MasterNodeEq2" = "$_firstMaster"!][!//
[!VAR "g_SchedEndOn" = "$g_AnySchedEnd"!][!VAR "g_SchedEndEq2" = "$_firstSchedEnd"!][!//
[!//
[!VAR "g_SilToOn" = "'false'"!][!IF "$g_MaxSilTo > 0"!][!VAR "g_SilToOn" = "'true'"!][!ENDIF!][!//
[!VAR "g_SilToEq2" = "concat(num:i($_firstSilTo), 'u')"!][!//
[!CALL "LinSM_UnsignedTypeVar", "maxVal"="$g_MaxSilTo"!][!VAR "g_SilToType" = "$g_Ret"!][!//
[!CALL "LinSM_MemMapWidthVar", "cType"="$g_SilToType"!][!VAR "g_SilToMemSec" = "$g_Ret"!][!//
[!CALL "LinSM_MaxValOfTypeVar", "cType"="$g_SilToType"!][!VAR "g_SilToMax" = "$g_Ret"!][!//
[!//
[!VAR "g_SleepSupOn" = "$g_AnySleepSup"!][!VAR "g_SleepSupEq2" = "$_firstSleep"!][!//
[!VAR "g_TrcvOn" = "$g_AnyTrcv"!][!VAR "g_TrcvEq2" = "$_firstTrcvSym"!][!//
[!//
[!/* Determine whether LinSM_ChannelConfig[N] needs a real struct body */!][!//
[!VAR "g_ChCfgHasStructFields" = "'false'"!][!//
[!IF "$g_ComMChIsDef = 'false'"!][!VAR "g_ChCfgHasStructFields" = "'true'"!][!ENDIF!][!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'false'"!][!VAR "g_ChCfgHasStructFields" = "'true'"!][!ENDIF!][!//
[!IF "$g_MasterNodeIsDef = 'false'"!][!VAR "g_ChCfgHasStructFields" = "'true'"!][!ENDIF!][!//
[!IF "$g_SchedEndOn = 'true' and $g_SchedEndIsDef = 'false'"!][!VAR "g_ChCfgHasStructFields" = "'true'"!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'false'"!][!VAR "g_ChCfgHasStructFields" = "'true'"!][!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true' and $g_SleepSupIsDef = 'false'"!][!VAR "g_ChCfgHasStructFields" = "'true'"!][!ENDIF!][!//
[!IF "$g_TrcvOn = 'true' and $g_TrcvIsDef = 'false'"!][!VAR "g_ChCfgHasStructFields" = "'true'"!][!ENDIF!][!//
[!//
[!/* ChannelPostBuildConfig & ScheduleTableIdRange (active iff DevErrorDetect) */!][!//
[!VAR "g_PbCfgOn" = "$g_DevErrorDetect"!][!//
[!VAR "g_SchedRangeOn" = "$g_DevErrorDetect"!][!//
[!VAR "g_SchedRangeEq2" = "concat(num:i($_firstSchedRange), 'u')"!][!//
[!VAR "g_PbCfgHasStructFields" = "'false'"!][!//
[!IF "$g_SchedRangeOn = 'true' and $g_SchedRangeIsDef = 'false'"!][!VAR "g_PbCfgHasStructFields" = "'true'"!][!ENDIF!][!//
[!//
[!/* Build ComMToLinSMChannel mapping & deactivation check (LinSMGenerator.java:111-136) */!][!//
[!VAR "g_ComMToLinSMEntries" = "''"!][!//
[!VAR "_deactMap" = "'true'"!][!//
[!VAR "_firstMap" = "''"!][!VAR "g_ComMToLinSMIsDef" = "'true'"!][!//
[!IF "$g_ComMIdRange > 0"!][!//
[!FOR "_mi" = "0" TO "num:i($g_ComMIdRange - 1)"!][!//
[!VAR "_foundIdx" = "'NO'"!][!//
[!VAR "_foundPath" = "'No LinSM Channel'"!][!//
[!LOOP "text:split($g_ChRecords, ';')"!][!//
[!IF ". != '' and num:i(text:split(., '~')[5]) = num:i($_mi)"!][!//
[!VAR "_foundIdx" = "string(num:i(text:split(., '~')[1]))"!][!//
[!VAR "_foundPath" = "text:split(., '~')[6]"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_foundIdx = 'NO' or num:i($_foundIdx) != num:i($_mi)"!][!VAR "_deactMap" = "'false'"!][!ENDIF!][!//
[!IF "$_mi = 0"!][!VAR "_firstMap" = "$_foundIdx"!][!ELSEIF "$_foundIdx != $_firstMap"!][!VAR "g_ComMToLinSMIsDef" = "'false'"!][!ENDIF!][!//
[!VAR "g_ComMToLinSMEntries" = "concat($g_ComMToLinSMEntries, $_mi, '~', $_foundIdx, '~', $_foundPath, ';')"!][!//
[!ENDFOR!][!//
[!ENDIF!][!//
[!IF "$_deactMap = 'true'"!][!VAR "g_ComMToLinSMOn" = "'false'"!][!ELSE!][!VAR "g_ComMToLinSMOn" = "'true'"!][!ENDIF!][!//
[!IF "$g_ComMIdRange <= 1"!][!VAR "g_ComMToLinSMIsDef" = "'false'"!][!ENDIF!][!//
[!//
[!/* RAM arrays are ALWAYS emitted by CSL (LinSMGenerator.java:79-102 have no deactivation condition) */!][!//
[!VAR "g_RamConfTimerOn" = "'true'"!][!//
[!VAR "g_RamSilTimerOn" = "'true'"!][!//
[!VAR "g_RamReqModeOn" = "'true'"!][!//
[!VAR "g_RamDesConfOn" = "'true'"!][!//
[!VAR "g_RamWuRetryOn" = "'true'"!][!//
[!VAR "g_RamNegConfOn" = "'true'"!][!//
[!VAR "g_RamComStateOn" = "'true'"!][!//
[!VAR "g_RamInitOn" = "$g_DevErrorDetect"!][!//
[!//
[!/* Compute max symbolic name width for Handle IDs */!][!//
[!VAR "g_SnvCount" = "num:i(0)"!][!//
[!LOOP "text:split($g_SchedSnvRecords, ';')"!][!//
[!IF ". != ''"!][!VAR "g_SnvCount" = "num:i($g_SnvCount + 1)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//