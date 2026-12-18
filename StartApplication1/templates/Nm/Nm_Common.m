[!NOCODE!]
[!IF "not(var:defined('NM_COMMON_M_INCLUDED'))"!][!//
[!VAR "NM_COMMON_M_INCLUDED" = "'true'"!][!//

[!/* ============================================================================
 *  Nm_Common.m
 *  Shared EB Tresos model analysis and code generation macros for Nm
 *  (Aligned with Vector Nm_Asr4NmIf Java Generator / ComStackLib pre-compile ABI)
 * ============================================================================ */!]

[!/* --- Helper: Map lookup (map stores key::=val~ entries; sets g_Ret) --- */!]
[!MACRO "Nm_MapGet", "mapStr"="", "key"="", "defaultVal"=""!][!NOCODE!]
[!IF "not(var:defined('mapStr')) or $mapStr = ''"!][!VAR "mapStr" = "''"!][!ENDIF!]
[!IF "not(var:defined('defaultVal'))"!][!VAR "defaultVal" = "''"!][!ENDIF!]
[!IF "$key != '' and contains(concat('~', $mapStr), concat('~', $key, '::='))"!]
  [!VAR "g_Ret" = "substring-before(substring-after(concat('~', $mapStr), concat('~', $key, '::=')), '~')"!]
[!ELSE!]
  [!VAR "g_Ret" = "$defaultVal"!]
[!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!/* --- Helper: Set membership test (sets g_Ret = 'true'/'false') --- */!]
[!MACRO "Nm_SetHas", "setStr"="", "item"=""!][!NOCODE!]
[!IF "$item != '' and contains(concat('~', $setStr), concat('~', $item, '~'))"!]
  [!VAR "g_Ret" = "'true'"!]
[!ELSE!]
  [!VAR "g_Ret" = "'false'"!]
[!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!/* --- Helper: Zero-pad non-negative integer to width digits (sets g_Ret) --- */!]
[!MACRO "Nm_ZeroPad", "val"="0", "width"="6", "_s"="", "_len"="", "_zeros"=""!][!NOCODE!]
[!VAR "_zeros" = "'0000000000000000'"!]
[!VAR "_s" = "string(num:i($val))"!]
[!VAR "_len" = "num:i(string-length($_s))"!]
[!IF "num:i($_len) < num:i($width)"!]
  [!VAR "g_Ret" = "concat(substring($_zeros, 1, num:i(num:i($width) - num:i($_len))), $_s)"!]
[!ELSE!]
  [!VAR "g_Ret" = "$_s"!]
[!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!/* --- Helper: Pad string to right width (sets g_Ret) --- */!]
[!MACRO "Nm_PadRight", "str"="", "width"="48", "_spaces"="", "_len"=""!][!NOCODE!]
[!VAR "_spaces" = "'                                                                                                                        '"!]
[!VAR "_len" = "num:i(string-length($str))"!]
[!IF "num:i($_len) < num:i($width)"!]
  [!VAR "g_Ret" = "concat($str, substring($_spaces, 1, num:i(num:i($width) - num:i($_len))))"!]
[!ELSE!]
  [!VAR "g_Ret" = "concat($str, ' ')"!]
[!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!/* --- Helper: Pad string to left width inside column (sets g_Ret) --- */!]
[!MACRO "Nm_PadLeft", "str"="", "width"="18", "_spaces"="", "_len"=""!][!NOCODE!]
[!VAR "_spaces" = "'                                                                                                                        '"!]
[!VAR "_len" = "num:i(string-length($str))"!]
[!IF "num:i($_len) < num:i($width)"!]
  [!VAR "g_Ret" = "concat(substring($_spaces, 1, num:i(num:i($width) - num:i($_len))), $str)"!]
[!ELSE!]
  [!VAR "g_Ret" = "$str"!]
[!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!/* --- Helper: Extract last '/' segment of a path (sets g_Ret) --- */!]
[!MACRO "Nm_LastSeg", "p"="", "_cur"=""!][!NOCODE!]
[!VAR "_cur" = "string($p)"!]
[!LOOP "text:split($_cur, '/')"!]
  [!VAR "_cur" = "."!]
[!ENDLOOP!]
[!VAR "g_Ret" = "$_cur"!]
[!ENDNOCODE!][!ENDMACRO!]

[!/* --- Helper: Wrapper-safe collection of child container paths matching childDef (sets g_Ret) --- */!]
[!MACRO "Nm_CollectChildPaths", "childDef"="", "_res"="", "_match"="", "_p"=""!][!NOCODE!]
[!VAR "_res" = "''"!]
[!LOOP "*"!]
  [!VAR "_match" = "'false'"!]
  [!IF "node:name(.) = $childDef or DEFINITION-NAME = $childDef"!]
    [!VAR "_match" = "'true'"!]
  [!ENDIF!]
  [!IF "$_match = 'true'"!]
    [!IF "count(*) > 0 and *[1]/DEFINITION-REF = DEFINITION-REF"!]
      [!LOOP "*"!]
        [!VAR "_p" = "node:path(.)"!]
        [!VAR "_res" = "concat($_res, $_p, '~')"!]
      [!ENDLOOP!]
    [!ELSE!]
      [!VAR "_p" = "node:path(.)"!]
      [!VAR "_res" = "concat($_res, $_p, '~')"!]
    [!ENDIF!]
  [!ENDIF!]
[!ENDLOOP!]
[!VAR "g_Ret" = "$_res"!]
[!ENDNOCODE!][!ENDMACRO!]

[!/* --- Helper: Resolve reference path cleanly (sets g_Ret) --- */!]
[!MACRO "Nm_ResolveRefPath", "refVal"=""!][!NOCODE!]
[!VAR "g_Ret" = "''"!]
[!IF "$refVal != '' and node:exists(node:ref($refVal))"!]
  [!VAR "g_Ret" = "node:path(node:ref($refVal))"!]
[!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!/* --- Helper: Emit #define Switch Line aligned to col 96 (like DaVinci CSL) --- */!]
[!MACRO "Nm_EmitSwitchLine", "macroName"="", "swVal"="STD_OFF", "sym"="", "reason"=""!][!//
[!CALL "Nm_PadRight", "str" = "concat('#define ', $macroName)", "width" = "96"!][!//
[!"$g_Ret"!][!"$swVal"!][!IF "$swVal = 'STD_OFF' and $reason != ''"!][!IF "$sym != ''"!][!"'  /**< Deactivateable: '''"!][!"$sym"!][!"''' Reason: '''"!][!"$reason"!][!"''' */'"!][!ELSE!][!"'  /**< '"!][!"$reason"!][!"' */'"!][!ENDIF!][!ENDIF!][!//
[!ENDMACRO!]

[!/* --- Helper: Emit #define EQ2 Line aligned to col 96 --- */!]
[!MACRO "Nm_EmitEq2Line", "macroName"="", "val"=""!][!//
[!CALL "Nm_PadRight", "str" = "concat('#define ', $macroName)", "width" = "96"!][!//
[!"$g_Ret"!][!"$val"!]
[!ENDMACRO!]

[!/* --- Helper: Emit a CSL MemMap Constant/Variable Block --- */!]
[!MACRO "Nm_EmitMemMapBegin", "sec"="CONST_UNSPECIFIED"!][!//
#define NM_START_SEC_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "Nm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDMACRO!]

[!MACRO "Nm_EmitMemMapEnd", "sec"="CONST_UNSPECIFIED"!][!//
#define NM_STOP_SEC_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "Nm_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDMACRO!]

[!/* ============================================================================
 *  Main Model Builder: Nm_InitModel
 * ============================================================================ */!]
[!MACRO "Nm_InitModel"!][!NOCODE!]
[!IF "not(var:defined('NM_MODEL_INITIALIZED'))"!][!//
[!VAR "NM_MODEL_INITIALIZED" = "'true'"!][!//

[!/* ------------------------------------------------------------------------
 * 1. Generation Timestamp & Platform Configuration (vSet / EcuC / Chip)
 * ------------------------------------------------------------------------ */!]
[!IF "var:defined('generation_time')"!]
  [!VAR "g_GenTime" = "$generation_time"!]
[!ELSEIF "var:defined('datetime')"!]
  [!VAR "g_GenTime" = "$datetime"!]
[!ELSE!]
  [!VAR "g_GenTime" = "'1970-01-01 00:00:00'"!]
[!ENDIF!]

[!VAR "g_DummyKind" = "'SelfAssignment'"!]
[!IF "node:exists(as:modconf('vSet')[1])"!]
  [!SELECT "as:modconf('vSet')[1]"!]
    [!CALL "Nm_CollectChildPaths", "childDef" = "'vSetGeneral'"!]
    [!LOOP "text:split($g_Ret, '~')"!]
      [!SELECT "node:ref(.)"!]
        [!IF "node:exists(vSetDummyStatementKind) and string(node:value(vSetDummyStatementKind)) != ''"!]
          [!VAR "g_DummyKind" = "string(node:value(vSetDummyStatementKind))"!]
        [!ENDIF!]
      [!ENDSELECT!]
    [!ENDLOOP!]
  [!ENDSELECT!]
[!ELSEIF "node:exists(as:modconf('EcuC')[1])"!]
  [!SELECT "as:modconf('EcuC')[1]"!]
    [!CALL "Nm_CollectChildPaths", "childDef" = "'EcucGeneral'"!]
    [!LOOP "text:split($g_Ret, '~')"!]
      [!SELECT "node:ref(.)"!]
        [!IF "node:exists(DummyStatement) and DummyStatement = 'false'"!]
          [!VAR "g_DummyKind" = "'None'"!]
        [!ELSEIF "node:exists(DummyStatementKind) and string(node:value(DummyStatementKind)) != ''"!]
          [!VAR "g_DummyKind" = "string(node:value(DummyStatementKind))"!]
        [!ENDIF!]
      [!ENDSELECT!]
    [!ENDLOOP!]
  [!ENDSELECT!]
[!ENDIF!]

[!VAR "g_AtomicBitAccess" = "'STD_OFF'"!]
[!VAR "g_AtomicVarAccess" = "'32u'"!]
[!VAR "g_BitOrder" = "'LSB_to_MSB'"!]
[!IF "node:exists(as:modconf('EcuC')[1])"!]
  [!SELECT "as:modconf('EcuC')[1]"!]
    [!CALL "Nm_CollectChildPaths", "childDef" = "'EcucGeneral'"!]
    [!LOOP "text:split($g_Ret, '~')"!]
      [!SELECT "node:ref(.)"!]
        [!IF "node:exists(AtomicBitAccessInBitfield) and AtomicBitAccessInBitfield = 'true'"!]
          [!VAR "g_AtomicBitAccess" = "'STD_ON'"!]
        [!ENDIF!]
        [!IF "node:exists(AtomicVariableAccess)"!]
          [!VAR "_ava" = "string(node:value(AtomicVariableAccess))"!]
          [!IF "$_ava = 'Atomic8BitAccess'"!][!VAR "g_AtomicVarAccess" = "'8u'"!]
          [!ELSEIF "$_ava = 'Atomic16BitAccess'"!][!VAR "g_AtomicVarAccess" = "'16u'"!]
          [!ELSEIF "$_ava = 'Atomic32BitAccess'"!][!VAR "g_AtomicVarAccess" = "'32u'"!]
          [!ELSEIF "$_ava = 'Atomic64BitAccess'"!][!VAR "g_AtomicVarAccess" = "'64u'"!]
          [!ENDIF!]
        [!ENDIF!]
        [!IF "node:exists(BitOrder) and string(node:value(BitOrder)) != ''"!]
          [!VAR "g_BitOrder" = "string(node:value(BitOrder))"!]
        [!ENDIF!]
      [!ENDSELECT!]
    [!ENDLOOP!]
  [!ENDSELECT!]
[!ENDIF!]
[!IF "node:exists(as:modconf('vSet')[1])"!]
  [!SELECT "as:modconf('vSet')[1]"!]
    [!CALL "Nm_CollectChildPaths", "childDef" = "'vSetPlatform'"!]
    [!LOOP "text:split($g_Ret, '~')"!]
      [!SELECT "node:ref(.)"!]
        [!IF "node:exists(vSetBitOrder) and string(node:value(vSetBitOrder)) != ''"!]
          [!VAR "g_BitOrder" = "string(node:value(vSetBitOrder))"!]
        [!ENDIF!]
      [!ENDSELECT!]
    [!ENDLOOP!]
  [!ENDSELECT!]
[!ENDIF!]

[!VAR "g_ProcessorDefine" = "'NM_PROCESSOR_TONGXIN_THA6206'"!]
[!IF "ecu:has('Nm.Processor')"!][!VAR "g_ProcessorDefine" = "ecu:get('Nm.Processor')"!][!ENDIF!]
[!VAR "g_CompilerDefine" = "'NM_COMP_LLVMHIGHTEC'"!]
[!IF "ecu:has('Nm.Compiler')"!][!VAR "g_CompilerDefine" = "ecu:get('Nm.Compiler')"!][!ENDIF!]

[!/* ------------------------------------------------------------------------
 * 2. Read Nm Module Configuration (Global Properties, Features, Generation)
 * ------------------------------------------------------------------------ */!]
[!IF "not(node:exists(as:modconf('Nm')[1]))"!]
  [!ERROR "Nm module configuration is missing!"!]
[!ENDIF!]

[!SELECT "as:modconf('Nm')[1]"!]

[!VAR "g_ConfigVariantStr" = "'VARIANT-PRE-COMPILE'"!]
[!IF "node:exists(IMPLEMENTATION_CONFIG_VARIANT)"!]
  [!VAR "g_ConfigVariantStr" = "string(node:value(IMPLEMENTATION_CONFIG_VARIANT))"!]
[!ELSEIF "node:exists(IMPLEMENTATION-CONFIG-VARIANT)"!]
  [!VAR "g_ConfigVariantStr" = "string(node:value(IMPLEMENTATION-CONFIG-VARIANT))"!]
[!ELSEIF "var:defined('implementation_config_variant')"!]
  [!IF "string($implementation_config_variant) != ''"!]
    [!VAR "g_ConfigVariantStr" = "string($implementation_config_variant)"!]
  [!ENDIF!]
[!ENDIF!]
[!VAR "g_IsLinkTime" = "'false'"!]
[!VAR "g_IsPbLoadable" = "'false'"!]
[!VAR "g_ConfigVariantDefine" = "'NM_CONFIGURATION_VARIANT_PRECOMPILE'"!]
[!IF "$g_ConfigVariantStr = 'VARIANT-LINK-TIME'"!]
  [!VAR "g_IsLinkTime" = "'true'"!]
  [!VAR "g_ConfigVariantDefine" = "'NM_CONFIGURATION_VARIANT_LINKTIME'"!]
[!ELSEIF "$g_ConfigVariantStr = 'VARIANT-POST-BUILD-LOADABLE'"!]
  [!VAR "g_IsPbLoadable" = "'true'"!]
  [!VAR "g_ConfigVariantDefine" = "'NM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE'"!]
[!ENDIF!]

[!CALL "Nm_CollectChildPaths", "childDef" = "'NmGlobalConfig'"!]
[!IF "$g_Ret = ''"!]
  [!ERROR "Nm requires NmGlobalConfig container!"!]
[!ENDIF!]
[!VAR "_globalPath" = "text:split($g_Ret, '~')[1]"!]

[!/* Defaults for GlobalProperties */!]
[!VAR "g_DevErrorDetect" = "'STD_ON'"!]
[!VAR "g_DevErrorReport" = "'STD_ON'"!]
[!VAR "g_VersionInfoApi" = "'STD_OFF'"!]
[!VAR "g_CycleTimeSec" = "'0.01'"!]
[!VAR "g_CycleTimeMs" = "num:i(10)"!]

[!/* Defaults for GlobalFeatures */!]
[!VAR "g_MacroLayerEnabled" = "'false'"!]
[!VAR "g_HasGlobalPassiveMode" = "'false'"!]
[!VAR "g_GlobalPassiveModeVal" = "'false'"!]
[!VAR "g_ComControlEnabled" = "'false'"!]
[!VAR "g_ComUserDataSupport" = "'false'"!]
[!VAR "g_NodeDetectionEnabled" = "'false'"!]
[!VAR "g_NodeIdEnabled" = "'false'"!]
[!VAR "g_UserDataEnabled" = "'false'"!]
[!VAR "g_RuntimeMeasurementSupport" = "'false'"!]
[!VAR "g_SynchronizedPncShutdownEnabled" = "'false'"!]
[!VAR "g_CoordinatorSupportEnabled" = "'false'"!]
[!VAR "g_HasGlobalCoordTime" = "'false'"!]
[!VAR "g_GlobalCoordTimeMs" = "num:i(0)"!]
[!VAR "g_BusSynchronizationEnabled" = "'false'"!]
[!VAR "g_CoordinatorSyncSupport" = "'false'"!]
[!VAR "g_SyncTimeoutTicks" = "num:i(0)"!]
[!VAR "g_CoordReqChInBusSleep" = "'false'"!]
[!VAR "g_CoordPassiveStartUpFwd" = "'false'"!]
[!VAR "g_PduRxIndEnabled" = "'false'"!]
[!VAR "g_BusNmSpecificPduRxIndEnabled" = "'false'"!]
[!VAR "g_RemoteSleepIndEnabled" = "'false'"!]
[!VAR "g_RepeatMsgIndEnabled" = "'false'"!]
[!VAR "g_StateChangeIndEnabled" = "'false'"!]
[!VAR "g_CarWakeUpRxEnabled" = "'false'"!]
[!VAR "g_CbStateChangeInd" = "''"!]
[!VAR "g_CbRemoteSleepInd" = "''"!]
[!VAR "g_CbRemoteSleepCancel" = "''"!]
[!VAR "g_CbPduReceiveInd" = "''"!]
[!VAR "g_CbRepeatMsgInd" = "''"!]
[!VAR "g_CbTxTimeoutError" = "''"!]
[!VAR "g_CbCarWakeUp" = "''"!]
[!VAR "g_CallbackHeaders" = "''"!]

[!/* Defaults for NmGeneration */!]
[!VAR "g_OutOfBoundsReadSanitizer" = "'false'"!]
[!VAR "g_OutOfBoundsWriteSanitizer" = "'false'"!]
[!VAR "g_ShortSymbols" = "'false'"!]
[!VAR "g_InterfacesForDeactivatedData" = "'false'"!]
[!VAR "g_ReferringKeysInComments" = "'false'"!]

[!SELECT "node:ref($_globalPath)"!]
  [!CALL "Nm_CollectChildPaths", "childDef" = "'NmGlobalProperties'"!]
  [!IF "$g_Ret != ''"!]
    [!SELECT "node:ref(text:split($g_Ret, '~')[1])"!]
      [!VAR "_det" = "'true'"!]
      [!VAR "_safe" = "'false'"!]
      [!IF "node:exists(NmDevErrorDetect)"!][!VAR "_det" = "string(node:value(NmDevErrorDetect))"!][!ENDIF!]
      [!IF "node:exists(NmSafeBswChecks)"!][!VAR "_safe" = "string(node:value(NmSafeBswChecks))"!][!ENDIF!]
      [!IF "$_det = 'true'"!][!VAR "g_DevErrorReport" = "'STD_ON'"!][!ELSE!][!VAR "g_DevErrorReport" = "'STD_OFF'"!][!ENDIF!]
      [!IF "$_det = 'true' or $_safe = 'true'"!][!VAR "g_DevErrorDetect" = "'STD_ON'"!][!ELSE!][!VAR "g_DevErrorDetect" = "'STD_OFF'"!][!ENDIF!]
      [!IF "node:exists(NmVersionInfoApi) and NmVersionInfoApi = 'true'"!][!VAR "g_VersionInfoApi" = "'STD_ON'"!][!ENDIF!]
      [!IF "node:exists(NmCycletimeMainFunction) and num:isnumber(string(node:value(NmCycletimeMainFunction)))"!]
        [!VAR "g_CycleTimeSec" = "string(node:value(NmCycletimeMainFunction))"!]
        [!VAR "_ctMs" = "num:i(num:round(num:f($g_CycleTimeSec) * 1000))"!]
        [!IF "num:i($_ctMs) > 0"!][!VAR "g_CycleTimeMs" = "num:i($_ctMs)"!][!ENDIF!]
      [!ENDIF!]
    [!ENDSELECT!]
  [!ENDIF!]

  [!CALL "Nm_CollectChildPaths", "childDef" = "'NmGlobalFeatures'"!]
  [!IF "$g_Ret != ''"!]
    [!SELECT "node:ref(text:split($g_Ret, '~')[1])"!]
      [!IF "node:exists(NmMacroLayerEnabled) and NmMacroLayerEnabled = 'true'"!][!VAR "g_MacroLayerEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmPassiveModeEnabled) and string(node:value(NmPassiveModeEnabled)) != ''"!]
        [!VAR "g_HasGlobalPassiveMode" = "'true'"!]
        [!VAR "g_GlobalPassiveModeVal" = "string(node:value(NmPassiveModeEnabled))"!]
      [!ENDIF!]
      [!IF "node:exists(NmComControlEnabled) and NmComControlEnabled = 'true'"!][!VAR "g_ComControlEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmComUserDataSupport) and NmComUserDataSupport = 'true'"!][!VAR "g_ComUserDataSupport" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmNodeDetectionEnabled) and NmNodeDetectionEnabled = 'true'"!][!VAR "g_NodeDetectionEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmNodeIdEnabled) and NmNodeIdEnabled = 'true'"!][!VAR "g_NodeIdEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmUserDataEnabled) and NmUserDataEnabled = 'true'"!][!VAR "g_UserDataEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmRuntimeMeasurementSupport) and NmRuntimeMeasurementSupport = 'true'"!][!VAR "g_RuntimeMeasurementSupport" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmSynchronizedPncShutdownEnabled) and NmSynchronizedPncShutdownEnabled = 'true'"!][!VAR "g_SynchronizedPncShutdownEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmCoordinatorSupportEnabled) and NmCoordinatorSupportEnabled = 'true'"!][!VAR "g_CoordinatorSupportEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmGlobalCoordinatorTime) and num:isnumber(string(node:value(NmGlobalCoordinatorTime)))"!]
        [!VAR "g_HasGlobalCoordTime" = "'true'"!]
        [!VAR "g_GlobalCoordTimeMs" = "num:i(num:round(num:f(string(node:value(NmGlobalCoordinatorTime))) * 1000))"!]
      [!ENDIF!]
      [!IF "node:exists(NmBusSynchronizationEnabled) and NmBusSynchronizationEnabled = 'true'"!][!VAR "g_BusSynchronizationEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmCoordinatorSyncSupport) and NmCoordinatorSyncSupport = 'true'"!][!VAR "g_CoordinatorSyncSupport" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmSynchronizationTimeoutTime) and num:isnumber(string(node:value(NmSynchronizationTimeoutTime)))"!]
        [!VAR "_stMs" = "num:i(num:round(num:f(string(node:value(NmSynchronizationTimeoutTime))) * 1000))"!]
        [!VAR "g_SyncTimeoutTicks" = "num:i(num:floor(num:i($_stMs) div num:i($g_CycleTimeMs)))"!]
      [!ENDIF!]
      [!IF "node:exists(NmCoordinatorRequestChannelsInBusSleep) and NmCoordinatorRequestChannelsInBusSleep = 'true'"!][!VAR "g_CoordReqChInBusSleep" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmCoordinatorPassiveStartUpForwarding) and NmCoordinatorPassiveStartUpForwarding = 'true'"!][!VAR "g_CoordPassiveStartUpFwd" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmPduRxIndicationEnabled) and NmPduRxIndicationEnabled = 'true'"!][!VAR "g_PduRxIndEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmBusNmSpecificPduRxIndicationEnabled) and NmBusNmSpecificPduRxIndicationEnabled = 'true'"!][!VAR "g_BusNmSpecificPduRxIndEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmRemoteSleepIndEnabled) and NmRemoteSleepIndEnabled = 'true'"!][!VAR "g_RemoteSleepIndEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmRepeatMsgIndEnabled) and NmRepeatMsgIndEnabled = 'true'"!][!VAR "g_RepeatMsgIndEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmStateChangeIndEnabled) and NmStateChangeIndEnabled = 'true'"!][!VAR "g_StateChangeIndEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmCarWakeUpRxEnabled) and NmCarWakeUpRxEnabled = 'true'"!][!VAR "g_CarWakeUpRxEnabled" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmStateChangeIndCallback)"!][!VAR "g_CbStateChangeInd" = "normalize-space(string(node:value(NmStateChangeIndCallback)))"!][!ENDIF!]
      [!IF "node:exists(NmRemoteSleepIndCallback)"!][!VAR "g_CbRemoteSleepInd" = "normalize-space(string(node:value(NmRemoteSleepIndCallback)))"!][!ENDIF!]
      [!IF "node:exists(NmRemoteSleepCancelCallback)"!][!VAR "g_CbRemoteSleepCancel" = "normalize-space(string(node:value(NmRemoteSleepCancelCallback)))"!][!ENDIF!]
      [!IF "node:exists(NmPduReceiveIndCallback)"!][!VAR "g_CbPduReceiveInd" = "normalize-space(string(node:value(NmPduReceiveIndCallback)))"!][!ENDIF!]
      [!IF "node:exists(NmRepeatMessageIndCallback)"!][!VAR "g_CbRepeatMsgInd" = "normalize-space(string(node:value(NmRepeatMessageIndCallback)))"!][!ENDIF!]
      [!IF "node:exists(NmTxTimeoutErrorCallback)"!][!VAR "g_CbTxTimeoutError" = "normalize-space(string(node:value(NmTxTimeoutErrorCallback)))"!][!ENDIF!]
      [!IF "node:exists(NmCarWakeUpCallback)"!][!VAR "g_CbCarWakeUp" = "normalize-space(string(node:value(NmCarWakeUpCallback)))"!][!ENDIF!]
      [!IF "node:exists(NmCallbacksPrototypeHeader)"!]
        [!IF "count(NmCallbacksPrototypeHeader/*) > 0"!]
          [!LOOP "NmCallbacksPrototypeHeader/*"!]
            [!VAR "_hdr" = "normalize-space(string(.))"!]
            [!IF "$_hdr != ''"!]
              [!CALL "Nm_SetHas", "setStr" = "$g_CallbackHeaders", "item" = "$_hdr"!]
              [!IF "$g_Ret = 'false'"!][!VAR "g_CallbackHeaders" = "concat($g_CallbackHeaders, $_hdr, '~')"!][!ENDIF!]
            [!ENDIF!]
          [!ENDLOOP!]
        [!ELSE!]
          [!VAR "_hdr" = "normalize-space(string(node:value(NmCallbacksPrototypeHeader)))"!]
          [!IF "$_hdr != ''"!]
            [!VAR "g_CallbackHeaders" = "concat($_hdr, '~')"!]
          [!ENDIF!]
        [!ENDIF!]
      [!ENDIF!]
    [!ENDSELECT!]
  [!ENDIF!]

  [!CALL "Nm_CollectChildPaths", "childDef" = "'NmGeneration'"!]
  [!IF "$g_Ret != ''"!]
    [!SELECT "node:ref(text:split($g_Ret, '~')[1])"!]
      [!IF "node:exists(NmOutOfBoundsReadSanitizer) and NmOutOfBoundsReadSanitizer = 'true'"!][!VAR "g_OutOfBoundsReadSanitizer" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmOutOfBoundsWriteSanitizer) and NmOutOfBoundsWriteSanitizer = 'true'"!][!VAR "g_OutOfBoundsWriteSanitizer" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmShortSymbols) and NmShortSymbols = 'true'"!][!VAR "g_ShortSymbols" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmInterfacesForDeactivatedData) and NmInterfacesForDeactivatedData = 'true'"!][!VAR "g_InterfacesForDeactivatedData" = "'true'"!][!ENDIF!]
      [!IF "node:exists(NmReferringKeysInComments) and NmReferringKeysInComments = 'true'"!][!VAR "g_ReferringKeysInComments" = "'true'"!][!ENDIF!]
    [!ENDSELECT!]
  [!ENDIF!]
[!ENDSELECT!]

[!/* ------------------------------------------------------------------------
 * 3. Pre-index CanNm / UdpNm Channel Shutdown Times by ComMChannel Path
 * ------------------------------------------------------------------------ */!]
[!VAR "_busShutdownMsMap" = "''"!]
[!IF "node:exists(as:modconf('CanNm')[1])"!]
  [!SELECT "as:modconf('CanNm')[1]"!]
    [!CALL "Nm_CollectChildPaths", "childDef" = "'CanNmGlobalConfig'"!]
    [!LOOP "text:split($g_Ret, '~')"!]
      [!SELECT "node:ref(.)"!]
        [!CALL "Nm_CollectChildPaths", "childDef" = "'CanNmChannelConfig'"!]
        [!LOOP "text:split($g_Ret, '~')"!]
          [!SELECT "node:ref(.)"!]
            [!IF "node:exists(CanNmComMNetworkHandleRef) and string(node:value(CanNmComMNetworkHandleRef)) != ''"!]
              [!CALL "Nm_ResolveRefPath", "refVal" = "string(node:value(CanNmComMNetworkHandleRef))"!]
              [!IF "$g_Ret != ''"!]
                [!VAR "_cPath" = "$g_Ret"!]
                [!VAR "_wbs" = "'0'"!]
                [!VAR "_tt" = "'0'"!]
                [!IF "node:exists(CanNmWaitBusSleepTime) and num:isnumber(string(node:value(CanNmWaitBusSleepTime)))"!][!VAR "_wbs" = "string(node:value(CanNmWaitBusSleepTime))"!][!ENDIF!]
                [!IF "node:exists(CanNmTimeoutTime) and num:isnumber(string(node:value(CanNmTimeoutTime)))"!][!VAR "_tt" = "string(node:value(CanNmTimeoutTime))"!][!ENDIF!]
                [!VAR "_sumMs" = "num:i(num:round((num:f($_wbs) + num:f($_tt)) * 1000))"!]
                [!VAR "_busShutdownMsMap" = "concat($_busShutdownMsMap, 'CanNm|', $_cPath, '::=', string($_sumMs), '~')"!]
              [!ENDIF!]
            [!ENDIF!]
          [!ENDSELECT!]
        [!ENDLOOP!]
      [!ENDSELECT!]
    [!ENDLOOP!]
  [!ENDSELECT!]
[!ENDIF!]
[!IF "node:exists(as:modconf('UdpNm')[1])"!]
  [!SELECT "as:modconf('UdpNm')[1]"!]
    [!CALL "Nm_CollectChildPaths", "childDef" = "'UdpNmGlobalConfig'"!]
    [!LOOP "text:split($g_Ret, '~')"!]
      [!SELECT "node:ref(.)"!]
        [!CALL "Nm_CollectChildPaths", "childDef" = "'UdpNmChannelConfig'"!]
        [!LOOP "text:split($g_Ret, '~')"!]
          [!SELECT "node:ref(.)"!]
            [!IF "node:exists(UdpNmComMNetworkHandleRef) and string(node:value(UdpNmComMNetworkHandleRef)) != ''"!]
              [!CALL "Nm_ResolveRefPath", "refVal" = "string(node:value(UdpNmComMNetworkHandleRef))"!]
              [!IF "$g_Ret != ''"!]
                [!VAR "_cPath" = "$g_Ret"!]
                [!VAR "_wbs" = "'0'"!]
                [!VAR "_tt" = "'0'"!]
                [!IF "node:exists(UdpNmWaitBusSleepTime) and num:isnumber(string(node:value(UdpNmWaitBusSleepTime)))"!][!VAR "_wbs" = "string(node:value(UdpNmWaitBusSleepTime))"!][!ENDIF!]
                [!IF "node:exists(UdpNmTimeoutTime) and num:isnumber(string(node:value(UdpNmTimeoutTime)))"!][!VAR "_tt" = "string(node:value(UdpNmTimeoutTime))"!][!ENDIF!]
                [!VAR "_sumMs" = "num:i(num:round((num:f($_wbs) + num:f($_tt)) * 1000))"!]
                [!VAR "_busShutdownMsMap" = "concat($_busShutdownMsMap, 'UdpNm|', $_cPath, '::=', string($_sumMs), '~')"!]
              [!ENDIF!]
            [!ENDIF!]
          [!ENDSELECT!]
        [!ENDLOOP!]
      [!ENDSELECT!]
    [!ENDLOOP!]
  [!ENDSELECT!]
[!ENDIF!]

[!/* ------------------------------------------------------------------------
 * 4. Collect & Sort NmChannelConfig Containers Ascending by NmChannelId
 * ------------------------------------------------------------------------ */!]
[!VAR "_chSortKeys" = "''"!]
[!CALL "Nm_CollectChildPaths", "childDef" = "'NmChannelConfig'"!]
[!LOOP "text:split($g_Ret, '~')"!]
  [!VAR "_chPath" = "."!]
  [!SELECT "node:ref($_chPath)"!]
    [!IF "not(node:exists(NmChannelId))"!]
      [!ERROR "NmChannelId is required on NmChannelConfig!"!]
    [!ENDIF!]
    [!VAR "_cid" = "num:i(NmChannelId)"!]
    [!CALL "Nm_ZeroPad", "val" = "$_cid", "width" = "6"!]
    [!VAR "_chSortKeys" = "concat($_chSortKeys, $g_Ret, '|', string($_cid), '|', $_chPath, '~')"!]
  [!ENDSELECT!]
[!ENDLOOP!]

[!VAR "g_NmChannelsPc" = "num:i(0)"!]
[!VAR "g_ChPaths" = "''"!]
[!VAR "g_ChNames" = "''"!]
[!VAR "g_ChIds" = "''"!]
[!VAR "g_ChComMRefMap" = "''"!]
[!VAR "g_ChComMNameMap" = "''"!]
[!VAR "g_ChComMSymMap" = "''"!]
[!VAR "g_ChComMBusMap" = "''"!]
[!VAR "g_ChPassiveMap" = "''"!]
[!VAR "g_ChStateRepEnMap" = "''"!]
[!VAR "g_ChStateRepSigSymMap" = "''"!]
[!VAR "g_ChCoordClusterMap" = "''"!]
[!VAR "g_ChActiveCoordMap" = "''"!]
[!VAR "g_ChSleepMasterMap" = "''"!]
[!VAR "g_ChSyncNetMap" = "''"!]
[!VAR "g_ChPrimaryBusMap" = "''"!]
[!VAR "g_ChPrimaryPduRxIndMap" = "''"!]
[!VAR "g_ChBusCountMap" = "''"!]
[!VAR "g_ChShutdownMsMap" = "''"!]
[!VAR "g_ChSleepMasterCntMap" = "''"!]

[!VAR "g_TotalBusNms" = "num:i(0)"!]
[!VAR "g_OptOneBusNmOnAChannel" = "'true'"!]
[!VAR "g_CanNmEnabled" = "'false'"!]
[!VAR "g_FrNmEnabled" = "'false'"!]
[!VAR "g_LinNmEnabled" = "'false'"!]
[!VAR "g_UdpNmEnabled" = "'false'"!]
[!VAR "g_J1939NmEnabled" = "'false'"!]
[!VAR "g_GenericNmEnabled" = "'false'"!]
[!VAR "g_GenericPrefixes" = "''"!]
[!VAR "g_PduRxIndPrefixes" = "''"!]
[!VAR "g_MacroLayerPduRxIndCb" = "''"!]
[!VAR "g_EnableCoordNmFiatC" = "'false'"!]
[!VAR "g_PrepBusSleepReq" = "'false'"!]
[!VAR "g_StateReportingEnabled" = "'false'"!]
[!VAR "g_StateReportAllTrue" = "'true'"!]
[!VAR "g_AnyPassiveChannel" = "'false'"!]
[!VAR "g_AllPassiveChannel" = "'true'"!]
[!VAR "_busPassiveCheckSet" = "''"!]
[!VAR "_maxAutoShutdownMs" = "num:i(0)"!]

[!IF "$g_IsLinkTime = 'true' or $g_IsPbLoadable = 'true'"!]
  [!VAR "g_StateReportingEnabled" = "'true'"!]
[!ENDIF!]

[!LOOP "text:order(text:split($_chSortKeys, '~'))"!]
  [!VAR "_cid" = "num:i(text:split(., '|')[2])"!]
  [!VAR "_chPath" = "text:split(., '|')[3]"!]
  [!VAR "_chIdx" = "num:i($g_NmChannelsPc)"!]
  [!VAR "_idxKey" = "string($_chIdx)"!]

  [!SELECT "node:ref($_chPath)"!]
    [!VAR "_chName" = "node:name(.)"!]
    [!VAR "g_ChPaths" = "concat($g_ChPaths, $_chPath, '~')"!]
    [!VAR "g_ChNames" = "concat($g_ChNames, $_idxKey, '::=', $_chName, '~')"!]
    [!VAR "g_ChIds" = "concat($g_ChIds, $_idxKey, '::=', string($_cid), '~')"!]

    [!/* Resolve ComMChannelRef */!]
    [!VAR "_comMPath" = "''"!]
    [!VAR "_comMName" = "$_chName"!]
    [!VAR "_comMBusType" = "''"!]
    [!IF "node:exists(NmComMChannelRef) and string(node:value(NmComMChannelRef)) != ''"!]
      [!CALL "Nm_ResolveRefPath", "refVal" = "string(node:value(NmComMChannelRef))"!]
      [!IF "$g_Ret != ''"!]
        [!VAR "_comMPath" = "$g_Ret"!]
        [!SELECT "node:ref($_comMPath)"!]
          [!VAR "_comMName" = "node:name(.)"!]
          [!IF "node:exists(ComMBusType)"!]
            [!VAR "_comMBusType" = "string(node:value(ComMBusType))"!]
          [!ENDIF!]
        [!ENDSELECT!]
      [!ELSE!]
        [!CALL "Nm_LastSeg", "p" = "string(node:value(NmComMChannelRef))"!]
        [!IF "$g_Ret != ''"!][!VAR "_comMName" = "$g_Ret"!][!ENDIF!]
      [!ENDIF!]
    [!ENDIF!]
    [!VAR "g_ChComMRefMap" = "concat($g_ChComMRefMap, $_idxKey, '::=', $_comMPath, '~')"!]
    [!VAR "g_ChComMNameMap" = "concat($g_ChComMNameMap, $_idxKey, '::=', $_comMName, '~')"!]
    [!VAR "g_ChComMSymMap" = "concat($g_ChComMSymMap, $_idxKey, '::=ComMConf_ComMChannel_', $_comMName, '~')"!]
    [!VAR "g_ChComMBusMap" = "concat($g_ChComMBusMap, $_idxKey, '::=', $_comMBusType, '~')"!]

    [!/* PassiveMode */!]
    [!VAR "_chPassive" = "'false'"!]
    [!IF "node:exists(NmPassiveModeEnabled) and string(node:value(NmPassiveModeEnabled)) != ''"!]
      [!VAR "_chPassive" = "string(node:value(NmPassiveModeEnabled))"!]
    [!ELSEIF "$g_HasGlobalPassiveMode = 'true'"!]
      [!VAR "_chPassive" = "$g_GlobalPassiveModeVal"!]
    [!ENDIF!]
    [!VAR "g_ChPassiveMap" = "concat($g_ChPassiveMap, $_idxKey, '::=', $_chPassive, '~')"!]
    [!IF "$_chPassive = 'true'"!][!VAR "g_AnyPassiveChannel" = "'true'"!][!ELSE!][!VAR "g_AllPassiveChannel" = "'false'"!][!ENDIF!]

    [!/* StateReporting */!]
    [!VAR "_srEn" = "'false'"!]
    [!IF "node:exists(NmStateReportEnabled) and NmStateReportEnabled = 'true'"!]
      [!VAR "_srEn" = "'true'"!]
      [!VAR "g_StateReportingEnabled" = "'true'"!]
    [!ELSE!]
      [!VAR "g_StateReportAllTrue" = "'false'"!]
    [!ENDIF!]
    [!VAR "g_ChStateRepEnMap" = "concat($g_ChStateRepEnMap, $_idxKey, '::=', $_srEn, '~')"!]
    [!VAR "_srSigSym" = "'0u'"!]
    [!IF "node:exists(NmStateReportSignalRef) and string(node:value(NmStateReportSignalRef)) != ''"!]
      [!CALL "Nm_ResolveRefPath", "refVal" = "string(node:value(NmStateReportSignalRef))"!]
      [!IF "$g_Ret != ''"!]
        [!SELECT "node:ref($g_Ret)"!][!VAR "_srSigName" = "node:name(.)"!][!ENDSELECT!]
      [!ELSE!]
        [!CALL "Nm_LastSeg", "p" = "string(node:value(NmStateReportSignalRef))"!]
        [!VAR "_srSigName" = "$g_Ret"!]
      [!ENDIF!]
      [!IF "$_srSigName != ''"!][!VAR "_srSigSym" = "concat('ComConf_ComSignal_', $_srSigName)"!][!ENDIF!]
    [!ENDIF!]
    [!VAR "g_ChStateRepSigSymMap" = "concat($g_ChStateRepSigSymMap, $_idxKey, '::=', $_srSigSym, '~')"!]

    [!/* Coordinator parameters on channel */!]
    [!VAR "_cluster" = "num:i(255)"!]
    [!IF "$g_CoordinatorSupportEnabled = 'true' and node:exists(NmCoordClusterIndex) and num:isnumber(string(node:value(NmCoordClusterIndex)))"!]
      [!VAR "_cluster" = "num:i(NmCoordClusterIndex)"!]
    [!ENDIF!]
    [!VAR "g_ChCoordClusterMap" = "concat($g_ChCoordClusterMap, $_idxKey, '::=', string($_cluster), '~')"!]
    [!VAR "_actCoord" = "'false'"!]
    [!IF "node:exists(NmActiveCoordinator) and NmActiveCoordinator = 'true'"!][!VAR "_actCoord" = "'true'"!][!ENDIF!]
    [!VAR "g_ChActiveCoordMap" = "concat($g_ChActiveCoordMap, $_idxKey, '::=', $_actCoord, '~')"!]
    [!VAR "_slpMst" = "'false'"!]
    [!IF "node:exists(NmChannelSleepMaster) and NmChannelSleepMaster = 'true'"!][!VAR "_slpMst" = "'true'"!][!ENDIF!]
    [!VAR "g_ChSleepMasterMap" = "concat($g_ChSleepMasterMap, $_idxKey, '::=', $_slpMst, '~')"!]
    [!VAR "_syncNet" = "'false'"!]
    [!IF "node:exists(NmSynchronizingNetwork) and NmSynchronizingNetwork = 'true'"!][!VAR "_syncNet" = "'true'"!][!ENDIF!]
    [!VAR "g_ChSyncNetMap" = "concat($g_ChSyncNetMap, $_idxKey, '::=', $_syncNet, '~')"!]

    [!/* Inspect NmBusType Choice Container(s) */!]
    [!VAR "_chBusCount" = "num:i(0)"!]
    [!VAR "_primBus" = "''"!]
    [!VAR "_primRxCb" = "'NULL_PTR'"!]
    [!VAR "_chShdMs" = "num:i(0)"!]
    [!VAR "_chSlpMstCnt" = "num:i(0)"!]

    [!/* Iterate all direct child containers (excluding wrapper if any) that represent NmBusType */!]
    [!VAR "_btPaths" = "''"!]
    [!LOOP "*"!]
      [!IF "node:name(.) = 'NmBusType' or DEFINITION-NAME = 'NmBusType' or node:exists(NmStandardBusNmConfig) or node:exists(NmGenericBusNmConfig)"!]
        [!IF "count(*) > 0 and *[1]/DEFINITION-REF = DEFINITION-REF"!]
          [!LOOP "*"!]
            [!VAR "_btPaths" = "concat($_btPaths, node:path(.), '~')"!]
          [!ENDLOOP!]
        [!ELSE!]
          [!VAR "_btPaths" = "concat($_btPaths, node:path(.), '~')"!]
        [!ENDIF!]
      [!ENDIF!]
    [!ENDLOOP!]

    [!LOOP "text:split($_btPaths, '~')"!]
      [!SELECT "node:ref(.)"!]
        [!VAR "_bPrefix" = "''"!]
        [!VAR "_bRxCb" = "''"!]
        [!VAR "_bShdMs" = "num:i(0)"!]
        [!VAR "_isStd" = "'false'"!]
        [!VAR "_stdType" = "''"!]

        [!CALL "Nm_CollectChildPaths", "childDef" = "'NmStandardBusNmConfig'"!]
        [!IF "$g_Ret != ''"!]
          [!VAR "_isStd" = "'true'"!]
          [!SELECT "node:ref(text:split($g_Ret, '~')[1])"!]
            [!IF "node:exists(NmStandardBusType)"!]
              [!VAR "_stdType" = "string(node:value(NmStandardBusType))"!]
            [!ENDIF!]
            [!IF "node:exists(NmStandardBusNmPduRxIndication)"!]
              [!VAR "_bRxCb" = "normalize-space(string(node:value(NmStandardBusNmPduRxIndication)))"!]
            [!ENDIF!]
          [!ENDSELECT!]
          [!IF "$_stdType = 'NM_BUSNM_CANNM'"!]
            [!VAR "_bPrefix" = "'CanNm'"!]
            [!VAR "g_CanNmEnabled" = "'true'"!]
            [!VAR "g_PrepBusSleepReq" = "'true'"!]
            [!IF "$g_BusNmSpecificPduRxIndEnabled = 'true'"!]
              [!CALL "Nm_SetHas", "setStr" = "$g_PduRxIndPrefixes", "item" = "'CanNm'"!]
              [!IF "$g_Ret = 'false'"!][!VAR "g_PduRxIndPrefixes" = "concat($g_PduRxIndPrefixes, 'CanNm~')"!][!ENDIF!]
            [!ENDIF!]
          [!ELSEIF "$_stdType = 'NM_BUSNM_FRNM'"!]
            [!VAR "_bPrefix" = "'FrNm'"!]
            [!VAR "g_FrNmEnabled" = "'true'"!]
          [!ELSEIF "$_stdType = 'NM_BUSNM_LINNM'"!]
            [!VAR "_bPrefix" = "'LinNm'"!]
            [!VAR "g_LinNmEnabled" = "'true'"!]
          [!ELSEIF "$_stdType = 'NM_BUSNM_UDPNM'"!]
            [!VAR "_bPrefix" = "'UdpNm'"!]
            [!VAR "g_UdpNmEnabled" = "'true'"!]
            [!VAR "g_PrepBusSleepReq" = "'true'"!]
            [!IF "$g_BusNmSpecificPduRxIndEnabled = 'true'"!]
              [!CALL "Nm_SetHas", "setStr" = "$g_PduRxIndPrefixes", "item" = "'UdpNm'"!]
              [!IF "$g_Ret = 'false'"!][!VAR "g_PduRxIndPrefixes" = "concat($g_PduRxIndPrefixes, 'UdpNm~')"!][!ENDIF!]
            [!ENDIF!]
          [!ELSEIF "$_stdType = 'NM_BUSNM_J1939NM'"!]
            [!VAR "_bPrefix" = "'J1939Nm'"!]
            [!VAR "g_J1939NmEnabled" = "'true'"!]
            [!VAR "_chSlpMstCnt" = "num:i($_chSlpMstCnt + 1)"!]
          [!ENDIF!]
          [!IF "$_bPrefix = 'CanNm' or $_bPrefix = 'UdpNm'"!]
            [!CALL "Nm_MapGet", "mapStr" = "$_busShutdownMsMap", "key" = "concat($_bPrefix, '|', $_comMPath)", "defaultVal" = "'0'"!]
            [!VAR "_bShdMs" = "num:i($g_Ret)"!]
          [!ENDIF!]
        [!ELSE!]
          [!CALL "Nm_CollectChildPaths", "childDef" = "'NmGenericBusNmConfig'"!]
          [!IF "$g_Ret != ''"!]
            [!SELECT "node:ref(text:split($g_Ret, '~')[1])"!]
              [!IF "node:exists(NmGenericBusNmPrefix)"!]
                [!VAR "_bPrefix" = "normalize-space(string(node:value(NmGenericBusNmPrefix)))"!]
              [!ENDIF!]
              [!IF "node:exists(NmGenericBusNmPduRxIndication)"!]
                [!VAR "_bRxCb" = "normalize-space(string(node:value(NmGenericBusNmPduRxIndication)))"!]
              [!ENDIF!]
              [!IF "node:exists(NmGenericBusNmShutdownTime) and num:isnumber(string(node:value(NmGenericBusNmShutdownTime)))"!]
                [!VAR "_bShdMs" = "num:i(num:round(num:f(string(node:value(NmGenericBusNmShutdownTime))) * 1000))"!]
              [!ENDIF!]
              [!IF "node:exists(NmGenericBusNmChannelSleepMaster) and NmGenericBusNmChannelSleepMaster = 'true'"!]
                [!VAR "_chSlpMstCnt" = "num:i($_chSlpMstCnt + 1)"!]
              [!ENDIF!]
            [!ENDSELECT!]
            [!IF "$_bPrefix != ''"!]
              [!VAR "g_GenericNmEnabled" = "'true'"!]
              [!CALL "Nm_SetHas", "setStr" = "$g_GenericPrefixes", "item" = "$_bPrefix"!]
              [!IF "$g_Ret = 'false'"!][!VAR "g_GenericPrefixes" = "concat($g_GenericPrefixes, $_bPrefix, '~')"!][!ENDIF!]
              [!IF "$_comMBusType = 'COMM_BUS_TYPE_CAN' or $_comMBusType = 'COMM_BUS_TYPE_ETH'"!]
                [!VAR "g_PrepBusSleepReq" = "'true'"!]
              [!ENDIF!]
              [!IF "$g_BusNmSpecificPduRxIndEnabled = 'true' and $_comMBusType = 'COMM_BUS_TYPE_CAN'"!]
                [!CALL "Nm_SetHas", "setStr" = "$g_PduRxIndPrefixes", "item" = "$_bPrefix"!]
                [!IF "$g_Ret = 'false'"!][!VAR "g_PduRxIndPrefixes" = "concat($g_PduRxIndPrefixes, $_bPrefix, '~')"!][!ENDIF!]
              [!ENDIF!]
              [!IF "num:i($_cluster) != 255 and $_bPrefix = 'NmFiatC'"!]
                [!VAR "g_EnableCoordNmFiatC" = "'true'"!]
              [!ENDIF!]
            [!ENDIF!]
          [!ENDIF!]
        [!ENDIF!]

        [!IF "$_bPrefix != ''"!]
          [!IF "$_bRxCb != '' and $g_MacroLayerEnabled = 'true' and $g_MacroLayerPduRxIndCb = ''"!]
            [!VAR "g_MacroLayerPduRxIndCb" = "$_bRxCb"!]
          [!ENDIF!]
          [!IF "num:i($_chBusCount) = 0"!]
            [!VAR "_primBus" = "$_bPrefix"!]
            [!IF "$_bRxCb != ''"!][!VAR "_primRxCb" = "$_bRxCb"!][!ELSE!][!VAR "_primRxCb" = "'NULL_PTR'"!][!ENDIF!]
            [!VAR "_chShdMs" = "num:i($_bShdMs)"!]
          [!ENDIF!]
          [!IF "$_chPassive = 'false'"!]
            [!CALL "Nm_SetHas", "setStr" = "$_busPassiveCheckSet", "item" = "$_bPrefix"!]
            [!IF "$g_Ret = 'false'"!][!VAR "_busPassiveCheckSet" = "concat($_busPassiveCheckSet, $_bPrefix, '~')"!][!ENDIF!]
          [!ENDIF!]
          [!IF "num:i($_bShdMs) > num:i($_maxAutoShutdownMs)"!]
            [!VAR "_maxAutoShutdownMs" = "num:i($_bShdMs)"!]
          [!ENDIF!]
          [!VAR "_chBusCount" = "num:i($_chBusCount + 1)"!]
          [!VAR "g_TotalBusNms" = "num:i($g_TotalBusNms + 1)"!]
        [!ENDIF!]
      [!ENDSELECT!]
    [!ENDLOOP!]

    [!IF "num:i($_chBusCount) > 1"!]
      [!VAR "g_OptOneBusNmOnAChannel" = "'false'"!]
    [!ENDIF!]
    [!VAR "g_ChPrimaryBusMap" = "concat($g_ChPrimaryBusMap, $_idxKey, '::=', $_primBus, '~')"!]
    [!VAR "g_ChPrimaryPduRxIndMap" = "concat($g_ChPrimaryPduRxIndMap, $_idxKey, '::=', $_primRxCb, '~')"!]
    [!VAR "g_ChBusCountMap" = "concat($g_ChBusCountMap, $_idxKey, '::=', string($_chBusCount), '~')"!]
    [!VAR "g_ChShutdownMsMap" = "concat($g_ChShutdownMsMap, $_idxKey, '::=', string($_chShdMs), '~')"!]
    [!VAR "g_ChSleepMasterCntMap" = "concat($g_ChSleepMasterCntMap, $_idxKey, '::=', string($_chSlpMstCnt), '~')"!]

    [!VAR "g_NmChannelsPc" = "num:i($g_NmChannelsPc + 1)"!]
  [!ENDSELECT!]
[!ENDLOOP!]

[!/* ------------------------------------------------------------------------
 * 5. Overall Passive Mode & Coordinator Cluster Set / Shutdown Delay Timers
 * ------------------------------------------------------------------------ */!]
[!VAR "g_NmPassiveModeEnabled" = "'false'"!]
[!IF "$g_IsLinkTime = 'false'"!]
  [!IF "$g_HasGlobalPassiveMode = 'true'"!]
    [!VAR "g_NmPassiveModeEnabled" = "$g_GlobalPassiveModeVal"!]
  [!ELSEIF "num:i($g_NmChannelsPc) > 0 and $g_AllPassiveChannel = 'true'"!]
    [!VAR "g_NmPassiveModeEnabled" = "'true'"!]
  [!ENDIF!]
[!ENDIF!]

[!IF "$g_HasGlobalCoordTime = 'true' and num:i($g_GlobalCoordTimeMs) > 0"!]
  [!VAR "_effGlobalCoordMs" = "num:i($g_GlobalCoordTimeMs)"!]
[!ELSE!]
  [!VAR "_effGlobalCoordMs" = "num:i($_maxAutoShutdownMs)"!]
[!ENDIF!]

[!/* Distinct sorted Coordinator Cluster IDs (!= 255) & Cluster -> 0-based index map */!]
[!VAR "_clusterSortKeys" = "''"!]
[!VAR "_clusterSeen" = "''"!]
[!VAR "_chIdx" = "num:i(0)"!]
[!LOOP "text:split($g_ChPaths, '~')"!]
  [!VAR "_idxKey" = "string($_chIdx)"!]
  [!CALL "Nm_MapGet", "mapStr" = "$g_ChCoordClusterMap", "key" = "$_idxKey", "defaultVal" = "'255'"!]
  [!VAR "_cl" = "num:i($g_Ret)"!]
  [!IF "$g_CoordinatorSupportEnabled = 'true' and num:i($_cl) != 255"!]
    [!CALL "Nm_SetHas", "setStr" = "$_clusterSeen", "item" = "string($_cl)"!]
    [!IF "$g_Ret = 'false'"!]
      [!VAR "_clusterSeen" = "concat($_clusterSeen, string($_cl), '~')"!]
      [!CALL "Nm_ZeroPad", "val" = "$_cl", "width" = "6"!]
      [!VAR "_clusterSortKeys" = "concat($_clusterSortKeys, $g_Ret, '|', string($_cl), '~')"!]
    [!ENDIF!]
  [!ENDIF!]
  [!VAR "_chIdx" = "num:i($_chIdx + 1)"!]
[!ENDLOOP!]

[!VAR "g_CoordPc" = "num:i(0)"!]
[!VAR "g_ClusterToCoordIdxMap" = "''"!]
[!LOOP "text:order(text:split($_clusterSortKeys, '~'))"!]
  [!VAR "_cl" = "num:i(text:split(., '|')[2])"!]
  [!VAR "g_ClusterToCoordIdxMap" = "concat($g_ClusterToCoordIdxMap, string($_cl), '::=', string($g_CoordPc), '~')"!]
  [!VAR "g_CoordPc" = "num:i($g_CoordPc + 1)"!]
[!ENDLOOP!]

[!/* Calculate per-channel ShutdownDelayTimer & Coordinator Optimizations */!]
[!VAR "g_ChShutdownTimerMap" = "''"!]
[!VAR "_optPassiveCoord" = "'false'"!]
[!VAR "_optSyncCh" = "'false'"!]
[!VAR "_optAllSyncCh" = "'true'"!]
[!VAR "_optAllChCoord" = "'true'"!]
[!VAR "_optNoSleepMst" = "'true'"!]
[!VAR "_optAllSleepMst" = "'true'"!]
[!VAR "_optAllOrNoneCoord" = "'true'"!]
[!VAR "_optAllTimerOne" = "'true'"!]
[!VAR "_firstClusterSeen" = "''"!]

[!VAR "_chIdx" = "num:i(0)"!]
[!LOOP "text:split($g_ChPaths, '~')"!]
  [!VAR "_idxKey" = "string($_chIdx)"!]
  [!CALL "Nm_MapGet", "mapStr" = "$g_ChCoordClusterMap", "key" = "$_idxKey", "defaultVal" = "'255'"!]
  [!VAR "_cl" = "num:i($g_Ret)"!]
  [!VAR "_tmr" = "num:i(1)"!]

  [!IF "$g_CoordinatorSupportEnabled = 'true'"!]
    [!IF "$_firstClusterSeen = ''"!]
      [!VAR "_firstClusterSeen" = "string($_cl)"!]
    [!ELSEIF "string($_cl) != $_firstClusterSeen"!]
      [!VAR "_optAllOrNoneCoord" = "'false'"!]
    [!ENDIF!]

    [!IF "num:i($_cl) != 255"!]
      [!CALL "Nm_MapGet", "mapStr" = "$g_ChActiveCoordMap", "key" = "$_idxKey", "defaultVal" = "'false'"!]
      [!IF "$g_Ret != 'true'"!][!VAR "_optPassiveCoord" = "'true'"!][!ENDIF!]

      [!CALL "Nm_MapGet", "mapStr" = "$g_ChSyncNetMap", "key" = "$_idxKey", "defaultVal" = "'false'"!]
      [!IF "$g_Ret = 'true'"!][!VAR "_optSyncCh" = "'true'"!][!ELSE!][!VAR "_optAllSyncCh" = "'false'"!][!ENDIF!]

      [!IF "$g_OptOneBusNmOnAChannel = 'true'"!]
        [!CALL "Nm_MapGet", "mapStr" = "$g_ChSleepMasterMap", "key" = "$_idxKey", "defaultVal" = "'false'"!]
        [!IF "$g_Ret = 'true'"!][!VAR "_optNoSleepMst" = "'false'"!][!ELSE!][!VAR "_optAllSleepMst" = "'false'"!][!ENDIF!]
      [!ENDIF!]

      [!CALL "Nm_MapGet", "mapStr" = "$g_ChShutdownMsMap", "key" = "$_idxKey", "defaultVal" = "'0'"!]
      [!VAR "_shMs" = "num:i($g_Ret)"!]
      [!VAR "_diffMs" = "num:i($_effGlobalCoordMs - $_shMs)"!]
      [!IF "num:i($_diffMs) < 0"!][!VAR "_diffMs" = "num:i(0)"!][!ENDIF!]
      [!VAR "_tmr" = "num:i(num:floor(num:i($_diffMs) div num:i($g_CycleTimeMs)) + 1)"!]
      [!IF "num:i($_tmr) < 1"!][!VAR "_tmr" = "num:i(1)"!][!ENDIF!]
      [!IF "num:i($_tmr) != 1"!][!VAR "_optAllTimerOne" = "'false'"!][!ENDIF!]
    [!ELSE!]
      [!VAR "_optAllChCoord" = "'false'"!]
    [!ENDIF!]
  [!ENDIF!]

  [!VAR "g_ChShutdownTimerMap" = "concat($g_ChShutdownTimerMap, $_idxKey, '::=', string($_tmr), '~')"!]
  [!VAR "_chIdx" = "num:i($_chIdx + 1)"!]
[!ENDLOOP!]

[!/* Optimize flags (matching CustomizedModelCreator.java) */!]
[!VAR "g_OptOnlyOneCoord" = "'STD_ON'"!]
[!IF "num:i($g_CoordPc) > 1"!][!VAR "g_OptOnlyOneCoord" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptAllChannelCoord" = "'STD_ON'"!]
[!IF "$_optAllChCoord = 'false'"!][!VAR "g_OptAllChannelCoord" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptNoPassiveCoord" = "'STD_ON'"!]
[!IF "$_optPassiveCoord = 'true'"!][!VAR "g_OptNoPassiveCoord" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptNoSyncChannel" = "'STD_ON'"!]
[!IF "$_optSyncCh = 'true'"!][!VAR "g_OptNoSyncChannel" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptAllSyncChannel" = "'STD_ON'"!]
[!IF "$_optAllSyncCh = 'false'"!][!VAR "g_OptAllSyncChannel" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptNoPassiveChannel" = "'STD_ON'"!]
[!IF "($g_HasGlobalPassiveMode = 'true' and $g_GlobalPassiveModeVal = 'true') or $g_AnyPassiveChannel = 'true'"!]
  [!VAR "g_OptNoPassiveChannel" = "'false'"!]
[!ENDIF!]
[!/* Keep both STD_ON/STD_OFF string and boolean convenience */!]
[!IF "$g_OptNoPassiveChannel = 'true' or $g_OptNoPassiveChannel = 'STD_ON'"!]
  [!VAR "g_OptNoPassiveChannelSw" = "'STD_ON'"!]
  [!VAR "g_OptNoPassiveChannelBool" = "'true'"!]
[!ELSE!]
  [!VAR "g_OptNoPassiveChannelSw" = "'STD_OFF'"!]
  [!VAR "g_OptNoPassiveChannelBool" = "'false'"!]
[!ENDIF!]

[!VAR "g_OptNoSleepMaster" = "'STD_ON'"!]
[!IF "$_optNoSleepMst = 'false'"!][!VAR "g_OptNoSleepMaster" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptAllSleepMaster" = "'STD_ON'"!]
[!IF "$_optAllSleepMst = 'false'"!][!VAR "g_OptAllSleepMaster" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptNoPrepBusSleepMode" = "'STD_ON'"!]
[!IF "$g_PrepBusSleepReq = 'true'"!][!VAR "g_OptNoPrepBusSleepMode" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptOneBusNmSw" = "'STD_ON'"!]
[!IF "$g_OptOneBusNmOnAChannel = 'false'"!][!VAR "g_OptOneBusNmSw" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptAllOrNoneCoord" = "'STD_ON'"!]
[!IF "$_optAllOrNoneCoord = 'false'"!][!VAR "g_OptAllOrNoneCoord" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptAllTimerOne" = "'STD_ON'"!]
[!IF "$_optAllTimerOne = 'false'"!][!VAR "g_OptAllTimerOne" = "'STD_OFF'"!][!ENDIF!]

[!VAR "g_OptNmExistsAllVar" = "'STD_ON'"!]
[!IF "num:i($g_NmChannelsPc) = 0"!][!VAR "g_OptNmExistsAllVar" = "'STD_OFF'"!][!ENDIF!]

[!IF "$g_IsLinkTime = 'true' or $g_IsPbLoadable = 'true'"!]
  [!VAR "g_OptOnlyOneCoord" = "'STD_OFF'"!]
  [!VAR "g_OptAllChannelCoord" = "'STD_OFF'"!]
  [!VAR "g_OptNoPassiveCoord" = "'STD_OFF'"!]
  [!VAR "g_OptNoSyncChannel" = "'STD_OFF'"!]
  [!VAR "g_OptAllSyncChannel" = "'STD_OFF'"!]
  [!VAR "g_OptNoPassiveChannelSw" = "'STD_OFF'"!]
  [!VAR "g_OptNoPassiveChannelBool" = "'false'"!]
  [!VAR "g_OptNoSleepMaster" = "'STD_OFF'"!]
  [!VAR "g_OptAllSleepMaster" = "'STD_OFF'"!]
  [!IF "$g_CoordinatorSupportEnabled = 'false'"!]
    [!VAR "g_OptOneBusNmSw" = "'STD_ON'"!]
    [!VAR "g_OptOneBusNmOnAChannel" = "'true'"!]
  [!ELSE!]
    [!VAR "g_OptOneBusNmSw" = "'STD_OFF'"!]
    [!VAR "g_OptOneBusNmOnAChannel" = "'false'"!]
  [!ENDIF!]
  [!VAR "g_OptAllOrNoneCoord" = "'STD_OFF'"!]
  [!VAR "g_OptAllTimerOne" = "'STD_OFF'"!]
[!ENDIF!]

[!/* UserPrototypeHeaderEnabled check */!]
[!VAR "g_UserPrototypeHeaderEnabled" = "'false'"!]
[!IF "$g_StateChangeIndEnabled = 'true' and $g_CbStateChangeInd != ''"!][!VAR "g_UserPrototypeHeaderEnabled" = "'true'"!][!ENDIF!]
[!IF "$g_RemoteSleepIndEnabled = 'true' and ($g_CbRemoteSleepInd != '' or $g_CbRemoteSleepCancel != '')"!][!VAR "g_UserPrototypeHeaderEnabled" = "'true'"!][!ENDIF!]
[!IF "$g_PduRxIndEnabled = 'true' and $g_CbPduReceiveInd != ''"!][!VAR "g_UserPrototypeHeaderEnabled" = "'true'"!][!ENDIF!]
[!IF "$g_NodeDetectionEnabled = 'true' and $g_CbRepeatMsgInd != ''"!][!VAR "g_UserPrototypeHeaderEnabled" = "'true'"!][!ENDIF!]
[!IF "$g_NmPassiveModeEnabled = 'false' and $g_CbTxTimeoutError != ''"!][!VAR "g_UserPrototypeHeaderEnabled" = "'true'"!][!ENDIF!]
[!IF "$g_CarWakeUpRxEnabled = 'true' and $g_CbCarWakeUp != ''"!][!VAR "g_UserPrototypeHeaderEnabled" = "'true'"!][!ENDIF!]
[!IF "$g_BusNmSpecificPduRxIndEnabled = 'true' and $g_PduRxIndPrefixes != ''"!][!VAR "g_UserPrototypeHeaderEnabled" = "'true'"!][!ENDIF!]

[!/* ------------------------------------------------------------------------
 * 6. Build Nm_NmFunctionTable Rows & Column Activation Switches
 * ------------------------------------------------------------------------ */!]
[!VAR "g_FuncTableBuses" = "''"!]
[!VAR "g_FuncTableSize" = "num:i(0)"!]
[!VAR "g_BusToFtIdxMap" = "''"!]
[!VAR "g_BusAllPassiveMap" = "''"!]

[!IF "$g_MacroLayerEnabled = 'false' and num:i($g_NmChannelsPc) > 0"!]
  [!VAR "_canonCandidates" = "''"!]
  [!IF "$g_CanNmEnabled = 'true'"!][!VAR "_canonCandidates" = "concat($_canonCandidates, 'CanNm~')"!][!ENDIF!]
  [!IF "$g_FrNmEnabled = 'true'"!][!VAR "_canonCandidates" = "concat($_canonCandidates, 'FrNm~')"!][!ENDIF!]
  [!IF "$g_LinNmEnabled = 'true'"!][!VAR "_canonCandidates" = "concat($_canonCandidates, 'LinNm~')"!][!ENDIF!]
  [!IF "$g_UdpNmEnabled = 'true'"!][!VAR "_canonCandidates" = "concat($_canonCandidates, 'UdpNm~')"!][!ENDIF!]
  [!IF "$g_J1939NmEnabled = 'true'"!][!VAR "_canonCandidates" = "concat($_canonCandidates, 'J1939Nm~')"!][!ENDIF!]
  [!LOOP "text:split($g_GenericPrefixes, '~')"!]
    [!VAR "_canonCandidates" = "concat($_canonCandidates, ., '~')"!]
  [!ENDLOOP!]

  [!LOOP "text:split($_canonCandidates, '~')"!]
    [!VAR "_b" = "."!]
    [!VAR "g_FuncTableBuses" = "concat($g_FuncTableBuses, $_b, '~')"!]
    [!VAR "g_BusToFtIdxMap" = "concat($g_BusToFtIdxMap, $_b, '::=', string($g_FuncTableSize), '~')"!]
    [!VAR "_busPassive" = "'true'"!]
    [!IF "$g_HasGlobalPassiveMode = 'true' and $g_GlobalPassiveModeVal = 'false'"!]
      [!VAR "_busPassive" = "'false'"!]
    [!ELSE!]
      [!CALL "Nm_SetHas", "setStr" = "$_busPassiveCheckSet", "item" = "$_b"!]
      [!IF "$g_Ret = 'true'"!][!VAR "_busPassive" = "'false'"!][!ENDIF!]
    [!ENDIF!]
    [!VAR "g_BusAllPassiveMap" = "concat($g_BusAllPassiveMap, $_b, '::=', $_busPassive, '~')"!]
    [!VAR "g_FuncTableSize" = "num:i($g_FuncTableSize + 1)"!]
  [!ENDLOOP!]
[!ENDIF!]

[!VAR "g_MacroLayerFirstBus" = "''"!]
[!IF "$g_MacroLayerEnabled = 'true'"!]
  [!IF "$g_CanNmEnabled = 'true'"!][!VAR "g_MacroLayerFirstBus" = "'CanNm'"!]
  [!ELSEIF "$g_FrNmEnabled = 'true'"!][!VAR "g_MacroLayerFirstBus" = "'FrNm'"!]
  [!ELSEIF "$g_LinNmEnabled = 'true'"!][!VAR "g_MacroLayerFirstBus" = "'LinNm'"!]
  [!ELSEIF "$g_UdpNmEnabled = 'true'"!][!VAR "g_MacroLayerFirstBus" = "'UdpNm'"!]
  [!ELSEIF "$g_J1939NmEnabled = 'true'"!][!VAR "g_MacroLayerFirstBus" = "'J1939Nm'"!]
  [!ELSEIF "$g_GenericPrefixes != ''"!][!VAR "g_MacroLayerFirstBus" = "text:split($g_GenericPrefixes, '~')[1]"!]
  [!ENDIF!]
[!ENDIF!]

[!/* Function table columns enabled flags */!]
[!VAR "g_FtCheckRemoteSleep" = "'false'"!][!IF "$g_RemoteSleepIndEnabled = 'true'"!][!VAR "g_FtCheckRemoteSleep" = "'true'"!][!ENDIF!]
[!VAR "g_FtGetLocalNodeId" = "'false'"!][!IF "$g_NodeIdEnabled = 'true'"!][!VAR "g_FtGetLocalNodeId" = "'true'"!][!ENDIF!]
[!VAR "g_FtGetNodeId" = "'false'"!][!IF "$g_NodeIdEnabled = 'true'"!][!VAR "g_FtGetNodeId" = "'true'"!][!ENDIF!]
[!VAR "g_FtGetPduData" = "'false'"!][!IF "$g_NodeIdEnabled = 'true' or $g_UserDataEnabled = 'true'"!][!VAR "g_FtGetPduData" = "'true'"!][!ENDIF!]
[!VAR "g_FtGetUserData" = "'false'"!][!IF "$g_UserDataEnabled = 'true'"!][!VAR "g_FtGetUserData" = "'true'"!][!ENDIF!]
[!VAR "g_FtGetState" = "'true'"!]
[!VAR "g_FtReqSyncPnc" = "'false'"!][!IF "$g_SynchronizedPncShutdownEnabled = 'true'"!][!VAR "g_FtReqSyncPnc" = "'true'"!][!ENDIF!]
[!VAR "g_FtSetSleepReady" = "'false'"!][!IF "$g_CoordinatorSyncSupport = 'true'"!][!VAR "g_FtSetSleepReady" = "'true'"!][!ENDIF!]
[!VAR "g_FtSetUserData" = "'false'"!][!IF "$g_UserDataEnabled = 'true' and $g_NmPassiveModeEnabled = 'false' and $g_ComUserDataSupport = 'false'"!][!VAR "g_FtSetUserData" = "'true'"!][!ENDIF!]
[!VAR "g_FtDisableCom" = "'false'"!][!IF "$g_ComControlEnabled = 'true'"!][!VAR "g_FtDisableCom" = "'true'"!][!ENDIF!]
[!VAR "g_FtEnableCom" = "'false'"!][!IF "$g_ComControlEnabled = 'true'"!][!VAR "g_FtEnableCom" = "'true'"!][!ENDIF!]
[!VAR "g_FtNetworkRelease" = "'false'"!][!IF "$g_NmPassiveModeEnabled = 'false'"!][!VAR "g_FtNetworkRelease" = "'true'"!][!ENDIF!]
[!VAR "g_FtNetworkRequest" = "'false'"!][!IF "$g_NmPassiveModeEnabled = 'false'"!][!VAR "g_FtNetworkRequest" = "'true'"!][!ENDIF!]
[!VAR "g_FtPassiveStartUp" = "'true'"!]
[!VAR "g_FtRepeatMsgReq" = "'false'"!][!IF "$g_NodeDetectionEnabled = 'true'"!][!VAR "g_FtRepeatMsgReq" = "'true'"!][!ENDIF!]
[!VAR "g_FtReqBusSync" = "'false'"!][!IF "$g_BusSynchronizationEnabled = 'true'"!][!VAR "g_FtReqBusSync" = "'true'"!][!ENDIF!]

[!/* ------------------------------------------------------------------------
 * 7. Scan ComM Channels for NM_SYS_CHANNELS_PC & Nm_SysToNmChInd[]
 * ------------------------------------------------------------------------ */!]
[!VAR "_sysMaxId" = "num:i(-1)"!]
[!VAR "_sysIdToComMPathMap" = "''"!]
[!IF "node:exists(as:modconf('ComM')[1])"!]
  [!SELECT "as:modconf('ComM')[1]"!]
    [!CALL "Nm_CollectChildPaths", "childDef" = "'ComMConfigSet'"!]
    [!LOOP "text:split($g_Ret, '~')"!]
      [!SELECT "node:ref(.)"!]
        [!CALL "Nm_CollectChildPaths", "childDef" = "'ComMChannel'"!]
        [!LOOP "text:split($g_Ret, '~')"!]
          [!VAR "_cmPath" = "."!]
          [!SELECT "node:ref($_cmPath)"!]
            [!IF "node:exists(ComMChannelId)"!]
              [!VAR "_cmId" = "num:i(ComMChannelId)"!]
              [!VAR "_sysIdToComMPathMap" = "concat($_sysIdToComMPathMap, string($_cmId), '::=', $_cmPath, '~')"!]
              [!IF "num:i($_cmId) > num:i($_sysMaxId)"!]
                [!VAR "_sysMaxId" = "num:i($_cmId)"!]
              [!ENDIF!]
            [!ENDIF!]
          [!ENDSELECT!]
        [!ENDLOOP!]
      [!ENDSELECT!]
    [!ENDLOOP!]
  [!ENDSELECT!]
[!ENDIF!]

[!IF "num:i($_sysMaxId) >= 0"!]
  [!VAR "g_SysChannelsPc" = "num:i($_sysMaxId + 1)"!]
[!ELSE!]
  [!/* Fallback if ComM module is not loaded in minimal unit test */!]
  [!VAR "_maxNmChId" = "num:i(-1)"!]
  [!VAR "_chIdx" = "num:i(0)"!]
  [!LOOP "text:split($g_ChPaths, '~')"!]
    [!CALL "Nm_MapGet", "mapStr" = "$g_ChIds", "key" = "string($_chIdx)", "defaultVal" = "'0'"!]
    [!IF "num:i($g_Ret) > num:i($_maxNmChId)"!][!VAR "_maxNmChId" = "num:i($g_Ret)"!][!ENDIF!]
    [!VAR "_chIdx" = "num:i($_chIdx + 1)"!]
  [!ENDLOOP!]
  [!IF "num:i($_maxNmChId) >= 0"!]
    [!VAR "g_SysChannelsPc" = "num:i($_maxNmChId + 1)"!]
  [!ELSE!]
    [!VAR "g_SysChannelsPc" = "num:i(0)"!]
  [!ENDIF!]
[!ENDIF!]

[!/* Map ComMPath -> NmChannelIdx and NmChannelId -> NmChannelIdx */!]
[!VAR "_comMPathToNmIdxMap" = "''"!]
[!VAR "_chIdToNmIdxMap" = "''"!]
[!VAR "_chIdx" = "num:i(0)"!]
[!LOOP "text:split($g_ChPaths, '~')"!]
  [!VAR "_idxKey" = "string($_chIdx)"!]
  [!CALL "Nm_MapGet", "mapStr" = "$g_ChComMRefMap", "key" = "$_idxKey", "defaultVal" = "''"!]
  [!IF "$g_Ret != ''"!]
    [!VAR "_comMPathToNmIdxMap" = "concat($_comMPathToNmIdxMap, $g_Ret, '::=', $_idxKey, '~')"!]
  [!ENDIF!]
  [!CALL "Nm_MapGet", "mapStr" = "$g_ChIds", "key" = "$_idxKey", "defaultVal" = "'0'"!]
  [!VAR "_chIdToNmIdxMap" = "concat($_chIdToNmIdxMap, $g_Ret, '::=', $_idxKey, '~')"!]
  [!VAR "_chIdx" = "num:i($_chIdx + 1)"!]
[!ENDLOOP!]

[!VAR "g_SysToNmEntries" = "''"!]
[!VAR "_sIdx" = "num:i(0)"!]
[!LOOP "text:split(substring('0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31', 1, 200), ',')"!]
  [!/* Dummy loop won't go beyond 32 if needed; better use numeric iteration below */!]
[!ENDLOOP!]

[!/* Build up to N = g_SysChannelsPc entries using string accumulation loop */!]
[!IF "num:i($g_SysChannelsPc) > 0"!]
  [!VAR "_rem" = "num:i($g_SysChannelsPc)"!]
  [!VAR "_sIdx" = "num:i(0)"!]
  [!/* Up to 64 channels cleanly expanded via nested loops or step list */!]
  [!FOR "_sIdx" = "0" TO "num:i($g_SysChannelsPc - 1)"!]
    [!CALL "Nm_MapGet", "mapStr" = "$_sysIdToComMPathMap", "key" = "string($_sIdx)", "defaultVal" = "''"!]
    [!VAR "_cmP" = "$g_Ret"!]
    [!VAR "_nmI" = "'NM_NO_SYSTONMCHIND'"!]
    [!IF "$_cmP != ''"!]
      [!CALL "Nm_MapGet", "mapStr" = "$_comMPathToNmIdxMap", "key" = "$_cmP", "defaultVal" = "''"!]
      [!IF "$g_Ret != ''"!]
        [!VAR "_nmI" = "concat($g_Ret, 'u')"!]
      [!ENDIF!]
    [!ELSE!]
      [!CALL "Nm_MapGet", "mapStr" = "$_chIdToNmIdxMap", "key" = "string($_sIdx)", "defaultVal" = "''"!]
      [!IF "$g_Ret != ''"!]
        [!VAR "_nmI" = "concat($g_Ret, 'u')"!]
      [!ENDIF!]
    [!ENDIF!]
    [!VAR "g_SysToNmEntries" = "concat($g_SysToNmEntries, $_nmI, '~')"!]
  [!ENDFOR!]
[!ENDIF!]

[!VAR "g_SysToNmChIndNeeded" = "'false'"!]
[!IF "$g_MacroLayerEnabled = 'false' and num:i($g_NmChannelsPc) > 0"!]
  [!IF "$g_IsLinkTime = 'true' or $g_IsPbLoadable = 'true' or (num:i($g_SysChannelsPc) != num:i($g_NmChannelsPc))"!]
    [!VAR "g_SysToNmChIndNeeded" = "'true'"!]
  [!ENDIF!]
[!ENDIF!]

[!/* ------------------------------------------------------------------------
 * 8. Compute All CSL Table/Column Switches (aligned with NmUserGenerationBase)
 * ------------------------------------------------------------------------ */!]
[!VAR "g_Active" = "'false'"!]
[!IF "$g_MacroLayerEnabled = 'false' and num:i($g_NmChannelsPc) > 0"!][!VAR "g_Active" = "'true'"!][!ENDIF!]

[!/* Core PRE_COMPILE tables/scalars */!]
[!VAR "g_Sw_CarWakeUp" = "'STD_OFF'"!]
[!VAR "g_Sw_ChannelConfig" = "'STD_OFF'"!]
[!VAR "g_Sw_NmFunctionTable" = "'STD_OFF'"!]
[!VAR "g_Sw_PartitionIdentifiers" = "'STD_ON'"!]
[!VAR "g_Sw_Initialized" = "'STD_OFF'"!]
[!VAR "g_Sw_PostInitialized" = "'STD_OFF'"!]
[!VAR "g_Sw_SysToNmChInd" = "'STD_OFF'"!]

[!IF "$g_MacroLayerEnabled = 'false'"!]
  [!VAR "g_Sw_CarWakeUp" = "'STD_ON'"!]
  [!VAR "g_Sw_Initialized" = "'STD_ON'"!]
  [!VAR "g_Sw_PostInitialized" = "'STD_ON'"!]
  [!IF "num:i($g_NmChannelsPc) > 0"!]
    [!VAR "g_Sw_ChannelConfig" = "'STD_ON'"!]
    [!VAR "g_Sw_NmFunctionTable" = "'STD_ON'"!]
  [!ENDIF!]
  [!IF "$g_SysToNmChIndNeeded = 'true'"!]
    [!VAR "g_Sw_SysToNmChInd" = "'STD_ON'"!]
  [!ENDIF!]
[!ENDIF!]

[!/* Coordinator RAM arrays */!]
[!VAR "g_Sw_ChActiveTimer" = "'STD_OFF'"!]
[!VAR "g_Sw_ChRequested" = "'STD_OFF'"!]
[!VAR "g_Sw_ChState" = "'STD_OFF'"!]
[!VAR "g_Sw_CoordState" = "'STD_OFF'"!]
[!IF "$g_Active = 'true' and $g_CoordinatorSupportEnabled = 'true'"!]
  [!VAR "g_Sw_ChActiveTimer" = "'STD_ON'"!]
  [!VAR "g_Sw_ChRequested" = "'STD_ON'"!]
  [!VAR "g_Sw_ChState" = "'STD_ON'"!]
  [!IF "num:i($g_CoordPc) > 0"!]
    [!VAR "g_Sw_CoordState" = "'STD_ON'"!]
  [!ENDIF!]
[!ENDIF!]

[!/* ChannelConfig column switches */!]
[!VAR "g_Sw_Ch_ShutdownDelayTimer" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_CoordClusterIdx" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_ActiveCoord" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_ChannelId" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_SleepMaster" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_FtIdx" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_PassiveMode" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_StateRepEn" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_SyncNet" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_PartIdx" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_StateRepSigRef" = "'STD_OFF'"!]
[!VAR "g_Sw_Ch_PduRxInd" = "'STD_OFF'"!]

[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!]
  [!VAR "g_Sw_Ch_ChannelId" = "'STD_ON'"!]
  [!VAR "g_Sw_Ch_FtIdx" = "'STD_ON'"!]
  [!VAR "g_Sw_Ch_PartIdx" = "'STD_ON'"!]
  [!VAR "g_Sw_Ch_PduRxInd" = "'STD_ON'"!]
  [!IF "$g_CoordinatorSupportEnabled = 'true'"!]
    [!VAR "g_Sw_Ch_ActiveCoord" = "'STD_ON'"!]
    [!IF "$g_OptAllTimerOne = 'STD_OFF'"!][!VAR "g_Sw_Ch_ShutdownDelayTimer" = "'STD_ON'"!][!ENDIF!]
    [!IF "num:i($g_CoordPc) > 0"!][!VAR "g_Sw_Ch_CoordClusterIdx" = "'STD_ON'"!][!ENDIF!]
    [!IF "$g_OptAllSleepMaster = 'STD_OFF'"!][!VAR "g_Sw_Ch_SleepMaster" = "'STD_ON'"!][!ENDIF!]
    [!IF "$g_OptAllSyncChannel = 'STD_OFF'"!][!VAR "g_Sw_Ch_SyncNet" = "'STD_ON'"!][!ENDIF!]
  [!ENDIF!]
  [!IF "$g_OptNoPassiveChannelBool = 'false'"!][!VAR "g_Sw_Ch_PassiveMode" = "'STD_ON'"!][!ENDIF!]
  [!IF "$g_StateReportingEnabled = 'true'"!]
    [!VAR "g_Sw_Ch_StateRepSigRef" = "'STD_ON'"!]
    [!IF "$g_StateReportAllTrue = 'false'"!][!VAR "g_Sw_Ch_StateRepEn" = "'STD_ON'"!][!ENDIF!]
  [!ENDIF!]
[!ENDIF!]

[!/* LinkTime vs PreCompile switch banner */!]
[!VAR "g_NotConfiguredInPcReason" = "'Not configured in VARIANT-PRE-COMPILE'"!]
[!VAR "g_VariantIsPcReason" = "'the module configuration is VARIANT_PRE_COMPILE.'"!]
[!VAR "g_MagicNumber" = "'0x201Eu'"!]
[!VAR "g_InitHashCode" = "'-14429271'"!]

[!ENDIF!][!// NM_MODEL_INITIALIZED
[!ENDNOCODE!][!ENDMACRO!]

[!/* ============================================================================
 *  Helper Macro: Emit ChannelConfig Rows (for Cfg.c / Lcfg.c)
 * ============================================================================ */!]
[!MACRO "Nm_EmitChannelConfigTable"!][!//
/**********************************************************************************************************************
  Nm_ChannelConfig
**********************************************************************************************************************/
/** 
  \var    Nm_ChannelConfig
  \brief  Structure for channel specific configuration parameters
  \details
  Element               Description
[!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!]  NmShutdownDelayTimer        
[!ENDIF!][!//
[!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!]  CoordinatorStateClusterIdx  the index of the 0:1 relation pointing to Nm_CoordinatorState
[!ENDIF!][!//
[!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!]  NmActiveCoordinator         
[!ENDIF!][!//
  NmChannelId       
[!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!]  NmChannelSleepMaster        
[!ENDIF!][!//
  NmFunctionTableIdx    the index of the 1:1 relation pointing to Nm_NmFunctionTable
[!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!]  NmPassiveModeEnabled        
[!ENDIF!][!//
[!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!]  NmStateReportEnabled        
[!ENDIF!][!//
[!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!]  NmSynchronizingNetwork      
[!ENDIF!][!//
  PartitionConfigIdx    the index of the 1:1 relation pointing to Nm_PCPartitionConfig
[!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!]  NmStateReportSignalRef      
[!ENDIF!][!//
  PduRxIndication   
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_UNSPECIFIED'"!][!//
CONST(Nm_ChannelConfigType, NM_CONST) Nm_ChannelConfig[[!"$g_NmChannelsPc"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    [!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!]NmShutdownDelayTimer  [!ENDIF!][!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!]CoordinatorStateClusterIdx  [!ENDIF!][!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!]NmActiveCoordinator  [!ENDIF!]NmChannelId                           [!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!]NmChannelSleepMaster  [!ENDIF!]NmFunctionTableIdx  [!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!]NmPassiveModeEnabled  [!ENDIF!][!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!]NmStateReportEnabled  [!ENDIF!][!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!]NmSynchronizingNetwork  [!ENDIF!]PartitionConfigIdx  [!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!]NmStateReportSignalRef  [!ENDIF!]PduRxIndication        Referable Keys */
[!VAR "_chIdx" = "num:i(0)"!][!//
[!LOOP "text:split($g_ChPaths, '~')"!][!//
[!VAR "_idxKey" = "string($_chIdx)"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChComMSymMap", "key" = "$_idxKey"!][!VAR "_cSym" = "$g_Ret"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChComMRefMap", "key" = "$_idxKey"!][!VAR "_cRef" = "$g_Ret"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChPrimaryBusMap", "key" = "$_idxKey"!][!VAR "_pBus" = "$g_Ret"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_BusToFtIdxMap", "key" = "$_pBus", "defaultVal" = "'0'"!][!VAR "_ftIdx" = "$g_Ret"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChPrimaryPduRxIndMap", "key" = "$_idxKey", "defaultVal" = "'NULL_PTR'"!][!VAR "_rxCb" = "$g_Ret"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChShutdownTimerMap", "key" = "$_idxKey", "defaultVal" = "'1'"!][!VAR "_tmr" = "$g_Ret"!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChCoordClusterMap", "key" = "$_idxKey", "defaultVal" = "'255'"!][!VAR "_clRaw" = "$g_Ret"!][!//
[!VAR "_clIdxStr" = "'NM_NO_COORDINATORSTATECLUSTERIDXOFCHANNELCONFIG'"!][!//
[!IF "num:i($_clRaw) != 255"!][!CALL "Nm_MapGet", "mapStr" = "$g_ClusterToCoordIdxMap", "key" = "$_clRaw", "defaultVal" = "'0'"!][!VAR "_clIdxStr" = "concat($g_Ret, 'u')"!][!ENDIF!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChActiveCoordMap", "key" = "$_idxKey", "defaultVal" = "'false'"!][!IF "$g_Ret = 'true'"!][!VAR "_actStr" = "'TRUE'"!][!ELSE!][!VAR "_actStr" = "'FALSE'"!][!ENDIF!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChSleepMasterMap", "key" = "$_idxKey", "defaultVal" = "'false'"!][!IF "$g_Ret = 'true'"!][!VAR "_slpStr" = "'TRUE'"!][!ELSE!][!VAR "_slpStr" = "'FALSE'"!][!ENDIF!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChPassiveMap", "key" = "$_idxKey", "defaultVal" = "'false'"!][!IF "$g_Ret = 'true'"!][!VAR "_pasStr" = "'TRUE'"!][!ELSE!][!VAR "_pasStr" = "'FALSE'"!][!ENDIF!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChStateRepEnMap", "key" = "$_idxKey", "defaultVal" = "'false'"!][!IF "$g_Ret = 'true'"!][!VAR "_srEnStr" = "'TRUE'"!][!ELSE!][!VAR "_srEnStr" = "'FALSE'"!][!ENDIF!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChSyncNetMap", "key" = "$_idxKey", "defaultVal" = "'false'"!][!IF "$g_Ret = 'true'"!][!VAR "_synStr" = "'TRUE'"!][!ELSE!][!VAR "_synStr" = "'FALSE'"!][!ENDIF!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_ChStateRepSigSymMap", "key" = "$_idxKey", "defaultVal" = "'0u'"!][!VAR "_srSig" = "$g_Ret"!][!//
[!CALL "Nm_PadLeft", "str" = "$_idxKey", "width" = "5"!][!VAR "_idxPad" = "$g_Ret"!][!//
[!CALL "Nm_PadLeft", "str" = "concat($_ftIdx, 'u')", "width" = "18"!][!VAR "_ftPad" = "$g_Ret"!][!//
[!CALL "Nm_PadLeft", "str" = "'0u'", "width" = "18"!][!VAR "_partPad" = "$g_Ret"!][!//
[!CALL "Nm_PadRight", "str" = "$_rxCb", "width" = "15"!][!VAR "_rxPad" = "$g_Ret"!][!//
[!IF "num:i($_chIdx) < num:i($g_NmChannelsPc - 1)"!][!VAR "_comma" = "','"!][!ELSE!][!VAR "_comma" = "' '"!][!ENDIF!][!//
  { /* [!"$_idxPad"!] */ [!IF "$g_Sw_Ch_ShutdownDelayTimer = 'STD_ON'"!][!"$_tmr"!]uL, [!ENDIF!][!IF "$g_Sw_Ch_CoordClusterIdx = 'STD_ON'"!][!"$_clIdxStr"!], [!ENDIF!][!IF "$g_Sw_Ch_ActiveCoord = 'STD_ON'"!][!"$_actStr"!], [!ENDIF!][!"$_cSym"!], [!IF "$g_Sw_Ch_SleepMaster = 'STD_ON'"!][!"$_slpStr"!], [!ENDIF!][!"$_ftPad"!], [!IF "$g_Sw_Ch_PassiveMode = 'STD_ON'"!][!"$_pasStr"!], [!ENDIF!][!IF "$g_Sw_Ch_StateRepEn = 'STD_ON'"!][!"$_srEnStr"!], [!ENDIF!][!IF "$g_Sw_Ch_SyncNet = 'STD_ON'"!][!"$_synStr"!], [!ENDIF!][!"$_partPad"!], [!IF "$g_Sw_Ch_StateRepSigRef = 'STD_ON'"!][!"$_srSig"!], [!ENDIF!][!"$_rxPad"!] }[!"$_comma"!]  /* [[!"$_cRef"!]] */
[!VAR "_chIdx" = "num:i($_chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_UNSPECIFIED'"!][!//
[!ENDMACRO!]

[!/* ============================================================================
 *  Helper Macro: Emit Nm_NmFunctionTable Rows (exact CSL struct column order)
 * ============================================================================ */!]
[!MACRO "Nm_EmitFunctionTable"!][!//
/**********************************************************************************************************************
  Nm_NmFunctionTable
**********************************************************************************************************************/
/** 
  \var    Nm_NmFunctionTable
  \details
  Element                   Description
[!IF "$g_FtCheckRemoteSleep = 'true'"!]  CheckRemoteSleepIndication
[!ENDIF!][!//
[!IF "$g_FtGetLocalNodeId = 'true'"!]  GetLocalNodeIdentifier    
[!ENDIF!][!//
[!IF "$g_FtGetNodeId = 'true'"!]  GetNodeIdentifier         
[!ENDIF!][!//
[!IF "$g_FtGetPduData = 'true'"!]  GetPduData                
[!ENDIF!][!//
[!IF "$g_FtGetUserData = 'true'"!]  GetUserData               
[!ENDIF!][!//
  GetState                  
[!IF "$g_FtReqSyncPnc = 'true'"!]  RequestSynchronizedPncShutdown
[!ENDIF!][!//
[!IF "$g_FtSetSleepReady = 'true'"!]  SetSleepReadyBit          
[!ENDIF!][!//
[!IF "$g_FtSetUserData = 'true'"!]  SetUserData               
[!ENDIF!][!//
[!IF "$g_FtDisableCom = 'true'"!]  DisableCommunication      
[!ENDIF!][!//
[!IF "$g_FtEnableCom = 'true'"!]  EnableCommunication       
[!ENDIF!][!//
[!IF "$g_FtNetworkRelease = 'true'"!]  NetworkRelease            
[!ENDIF!][!//
[!IF "$g_FtNetworkRequest = 'true'"!]  NetworkRequest            
[!ENDIF!][!//
  PassiveStartUp            
[!IF "$g_FtRepeatMsgReq = 'true'"!]  RepeatMessageRequest      
[!ENDIF!][!//
[!IF "$g_FtReqBusSync = 'true'"!]  RequestBusSynchronization 
[!ENDIF!][!//
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_UNSPECIFIED'"!][!//
CONST(Nm_NmFunctionTableType, NM_CONST) Nm_NmFunctionTable[[!"$g_FuncTableSize"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    Functions... Referable Keys */
[!VAR "_ftRow" = "num:i(0)"!][!//
[!LOOP "text:split($g_FuncTableBuses, '~')"!][!//
[!VAR "_b" = "."!][!//
[!CALL "Nm_MapGet", "mapStr" = "$g_BusAllPassiveMap", "key" = "$_b", "defaultVal" = "'false'"!][!VAR "_bPas" = "$g_Ret"!][!//
[!VAR "_vals" = "''"!][!//
[!IF "$g_FtCheckRemoteSleep = 'true'"!][!IF "$_bPas = 'true'"!][!VAR "_vals" = "concat($_vals, 'NULL_PTR, ')"!][!ELSE!][!VAR "_vals" = "concat($_vals, $_b, '_CheckRemoteSleepIndication, ')"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_FtGetLocalNodeId = 'true'"!][!VAR "_vals" = "concat($_vals, $_b, '_GetLocalNodeIdentifier, ')"!][!ENDIF!][!//
[!IF "$g_FtGetNodeId = 'true'"!][!VAR "_vals" = "concat($_vals, $_b, '_GetNodeIdentifier, ')"!][!ENDIF!][!//
[!IF "$g_FtGetPduData = 'true'"!][!VAR "_vals" = "concat($_vals, $_b, '_GetPduData, ')"!][!ENDIF!][!//
[!IF "$g_FtGetUserData = 'true'"!][!VAR "_vals" = "concat($_vals, $_b, '_GetUserData, ')"!][!ENDIF!][!//
[!VAR "_vals" = "concat($_vals, $_b, '_GetState')"!][!//
[!IF "$g_FtReqSyncPnc = 'true'"!][!IF "$_b = 'CanNm' or $_b = 'UdpNm' or $_b = 'FrNm'"!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_RequestSynchronizedPncShutdown')"!][!ELSE!][!VAR "_vals" = "concat($_vals, ', NULL_PTR')"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_FtSetSleepReady = 'true'"!][!IF "$_bPas = 'true'"!][!VAR "_vals" = "concat($_vals, ', NULL_PTR')"!][!ELSE!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_SetSleepReadyBit')"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_FtSetUserData = 'true'"!][!IF "$_bPas = 'true'"!][!VAR "_vals" = "concat($_vals, ', NULL_PTR')"!][!ELSE!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_SetUserData')"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_FtDisableCom = 'true'"!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_DisableCommunication')"!][!ENDIF!][!//
[!IF "$g_FtEnableCom = 'true'"!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_EnableCommunication')"!][!ENDIF!][!//
[!IF "$g_FtNetworkRelease = 'true'"!][!IF "$_bPas = 'true'"!][!VAR "_vals" = "concat($_vals, ', NULL_PTR')"!][!ELSE!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_NetworkRelease')"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_FtNetworkRequest = 'true'"!][!IF "$_bPas = 'true'"!][!VAR "_vals" = "concat($_vals, ', NULL_PTR')"!][!ELSE!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_NetworkRequest')"!][!ENDIF!][!ENDIF!][!//
[!VAR "_vals" = "concat($_vals, ', ', $_b, '_PassiveStartUp')"!][!//
[!IF "$g_FtRepeatMsgReq = 'true'"!][!IF "$_bPas = 'true'"!][!VAR "_vals" = "concat($_vals, ', NULL_PTR')"!][!ELSE!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_RepeatMessageRequest')"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_FtReqBusSync = 'true'"!][!IF "$_bPas = 'true'"!][!VAR "_vals" = "concat($_vals, ', NULL_PTR')"!][!ELSE!][!VAR "_vals" = "concat($_vals, ', ', $_b, '_RequestBusSynchronization')"!][!ENDIF!][!ENDIF!][!//
[!CALL "Nm_PadLeft", "str" = "string($_ftRow)", "width" = "5"!][!VAR "_rowPad" = "$g_Ret"!][!//
[!IF "num:i($_ftRow) < num:i($g_FuncTableSize - 1)"!][!VAR "_comma" = "','"!][!ELSE!][!VAR "_comma" = "' '"!][!ENDIF!][!//
  { /* [!"$_rowPad"!] */ [!"$_vals"!] }[!"$_comma"!]  /* [[!"$_b"!]] */
[!VAR "_ftRow" = "num:i($_ftRow + 1)"!][!//
[!ENDLOOP!][!//
};
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_UNSPECIFIED'"!][!//
[!ENDMACRO!]

[!/* ============================================================================
 *  Helper Macro: Emit LTBLOCK Body (matches Nm_LPartCJet.java)
 * ============================================================================ */!]
[!MACRO "Nm_EmitLPartBody"!][!//
[!VAR "_includeCfgH" = "'true'"!][!//
/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
[!IF "$g_IsLinkTime = 'true' or $g_CarWakeUpRxEnabled = 'true'"!][!//
#include "Nm_Cbk.h"

[!VAR "_includeCfgH" = "'false'"!][!//
[!ENDIF!][!//
[!IF "$_includeCfgH = 'true'"!][!//
#include "Nm_Cfg.h"
[!ENDIF!][!//

[!IF "$g_MacroLayerEnabled = 'false'"!][!//
#include "ComM.h"
[!IF "$g_CanNmEnabled = 'true'"!]#include "CanNm.h"
[!ENDIF!][!//
[!IF "$g_FrNmEnabled = 'true'"!]#include "FrNm.h"
[!ENDIF!][!//
[!IF "$g_LinNmEnabled = 'true'"!]#include "LinNm.h"
[!ENDIF!][!//
[!IF "$g_UdpNmEnabled = 'true'"!]#include "UdpNm.h"
[!ENDIF!][!//
[!IF "$g_J1939NmEnabled = 'true'"!]#include "J1939Nm.h"
[!ENDIF!][!//
[!IF "$g_GenericNmEnabled = 'true'"!][!//
[!LOOP "text:split($g_GenericPrefixes, '~')"!][!//
#include "[!"."!].h"
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_UserPrototypeHeaderEnabled = 'true'"!][!//
[!LOOP "text:split($g_CallbackHeaders, '~')"!][!//
#include "[!"."!]"
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_RuntimeMeasurementSupport = 'true'"!][!//
#include "Rtm.h"
[!ENDIF!][!//
[!ENDIF!][!//

/**********************************************************************************************************************
 *  LOCAL CONSTANT MACROS
 **********************************************************************************************************************/

/**********************************************************************************************************************
 *  LOCAL FUNCTION MACROS
 **********************************************************************************************************************/
/* (NM_SYSTONMCHIND == STD_ON) If the number of system channels is not equal to the number of NM channels,
 * channel indirection is needed. Otherwise, the channel index is equals to the network handler. */
# if ( NM_SYSTONMCHIND == STD_ON )
#  define NM_CHANNEL_IDX                          Nm_GetSysToNmChInd(nmNetworkHandle)
# else
#  define NM_CHANNEL_IDX                          nmNetworkHandle
# endif

/**********************************************************************************************************************
 *  LOCAL DATA TYPES AND STRUCTURES
 **********************************************************************************************************************/

/**********************************************************************************************************************
 *  LOCAL DATA PROTOTYPES
 **********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA
**********************************************************************************************************************/


/**********************************************************************************************************************
 *  GLOBAL DATA
 **********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!IF "$g_Sw_CarWakeUp = 'STD_ON'"!][!//
/**********************************************************************************************************************
  Nm_CarWakeUpCallbackFctPtr
**********************************************************************************************************************/
/** 
  \var    Nm_CarWakeUpCallbackFctPtr
  \brief  Car Wake Up Callback
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_UNSPECIFIED'"!][!//
[!IF "$g_CbCarWakeUp != ''"!][!VAR "_cwuFct" = "$g_CbCarWakeUp"!][!ELSE!][!VAR "_cwuFct" = "'NULL_PTR'"!][!ENDIF!][!//
CONST(Nm_CallbackFunction, NM_CONST) Nm_CarWakeUpCallbackFctPtr = [!"$_cwuFct"!];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_UNSPECIFIED'"!][!//

[!ENDIF!][!//
[!IF "$g_Sw_ChannelConfig = 'STD_ON'"!][!//
[!CALL "Nm_EmitChannelConfigTable"!][!//

[!ENDIF!][!//
[!IF "$g_Sw_NmFunctionTable = 'STD_ON'"!][!//
[!CALL "Nm_EmitFunctionTable"!][!//

[!ENDIF!][!//
/**********************************************************************************************************************
  Nm_PartitionIdentifiers
**********************************************************************************************************************/
/** 
  \var    Nm_PartitionIdentifiers
  \brief  the partition context in Config
  \details
  Element                 Description
  PartitionSNV        
  PCPartitionConfigIdx    the index of the 1:1 relation pointing to Nm_PCPartitionConfig
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_UNSPECIFIED'"!][!//
CONST(Nm_PartitionIdentifiersType, NM_CONST) Nm_PartitionIdentifiers[1] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    PartitionSNV         PCPartitionConfigIdx */
  { /*     0 */ NM_SINGLE_PARTITION,                   0u }
};
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_UNSPECIFIED'"!][!//
[!IF "$g_Sw_SysToNmChInd = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_SysToNmChInd
**********************************************************************************************************************/
/** 
  \var    Nm_SysToNmChInd
  \brief  Channel indirection: System Channel handle to NM channel handle
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'CONST_8'"!][!//
CONST(Nm_SysToNmChIndType, NM_CONST) Nm_SysToNmChInd[[!"$g_SysChannelsPc"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     SysToNmChInd        */
[!VAR "_sIdx" = "num:i(0)"!][!//
[!LOOP "text:split($g_SysToNmEntries, '~')"!][!//
[!CALL "Nm_PadLeft", "str" = "string($_sIdx)", "width" = "5"!][!VAR "_sPad" = "$g_Ret"!][!//
[!CALL "Nm_PadLeft", "str" = ".", "width" = "18"!][!VAR "_vPad" = "$g_Ret"!][!//
[!IF "num:i($_sIdx) < num:i($g_SysChannelsPc - 1)"!][!VAR "_comma" = "','"!][!ELSE!][!VAR "_comma" = "''"!][!ENDIF!][!//
  /* [!"$_sPad"!] */ [!"$_vPad"!][!"$_comma"!]
[!VAR "_sIdx" = "num:i($_sIdx + 1)"!][!//
[!ENDLOOP!][!//
};
[!CALL "Nm_EmitMemMapEnd", "sec" = "'CONST_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_ChActiveTimer = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_ChannelActiveTimer
**********************************************************************************************************************/
/** 
  \var    Nm_ChannelActiveTimer
  \brief  Shutdown Delay Timer for BusNm on channel / Synchronization Point timeout timer
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_32'"!][!//
VAR(Nm_ChannelActiveTimerType, NM_VAR_NO_INIT) Nm_ChannelActiveTimer[[!"$g_NmChannelsPc"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_32'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_ChRequested = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_ChannelRequested
**********************************************************************************************************************/
/** 
  \var    Nm_ChannelRequested
  \brief  Channel Requested State
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
VAR(Nm_ChannelRequestedType, NM_VAR_NO_INIT) Nm_ChannelRequested[[!"$g_NmChannelsPc"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_ChState = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_ChannelState
**********************************************************************************************************************/
/** 
  \var    Nm_ChannelState
  \brief  The current channel state
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
VAR(Nm_ChannelStateType, NM_VAR_NO_INIT) Nm_ChannelState[[!"$g_NmChannelsPc"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_CoordState = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_CoordinatorState
**********************************************************************************************************************/
/** 
  \var    Nm_CoordinatorState
  \brief  Coordinator State
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
VAR(Nm_CoordinatorStateType, NM_VAR_NO_INIT) Nm_CoordinatorState[[!"$g_CoordPc"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_Initialized = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_Initialized
**********************************************************************************************************************/
/** 
  \var    Nm_Initialized
  \brief  Initialized state
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
VAR(Nm_InitializedType, NM_VAR_NO_INIT) Nm_Initialized;  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//
[!IF "$g_Sw_PostInitialized = 'STD_ON'"!][!//

/**********************************************************************************************************************
  Nm_PostInitialized
**********************************************************************************************************************/
/** 
  \var    Nm_PostInitialized
  \brief  Post-Initialized state
*/ 
[!CALL "Nm_EmitMemMapBegin", "sec" = "'VAR_NO_INIT_8'"!][!//
VAR(Nm_PostInitializedType, NM_VAR_NO_INIT) Nm_PostInitialized[1];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!CALL "Nm_EmitMemMapEnd", "sec" = "'VAR_NO_INIT_8'"!][!//
[!ENDIF!][!//


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL DATA
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL DATA
**********************************************************************************************************************/



#if ( NM_USE_INIT_POINTER == STD_ON )
# define NM_START_SEC_VAR_INIT_UNSPECIFIED
# include "Nm_MemMap.h"    /* PRQA S 5087 */ /* MD_MSR_MemMap */

/* Pointer to Postbuild configuration */
P2CONST(Nm_ConfigType, NM_VAR_INIT, NM_CONST) Nm_ConfigPtr = NULL_PTR;

# define NM_STOP_SEC_VAR_INIT_UNSPECIFIED
# include "Nm_MemMap.h"    /* PRQA S 5087 */ /* MD_MSR_MemMap */
#endif

/**********************************************************************************************************************
 *  GLOBAL FUNCTIONS
 **********************************************************************************************************************/

[!ENDMACRO!]

[!ENDIF!][!// NM_COMMON_M_INCLUDED
[!ENDNOCODE!]
