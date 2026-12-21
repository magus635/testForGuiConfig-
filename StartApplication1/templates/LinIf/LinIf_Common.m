[!/* LinIf_Common.m - Pure EB helper macros and data model for LinIf (If_Asr4IfLin 14.00.00) */!][!//
[!IF "not(var:defined('LINIF_COMMON_M'))"!][!//
[!VAR "LINIF_COMMON_M" = "'1'"!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* Basic Formatting Helpers                                              */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_StdOnOff", "cond"!][!//
[!IF "string($cond) = 'true' or string($cond) = 'TRUE' or string($cond) = 'True' or string($cond) = '1' or string($cond) = 'STD_ON'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_TrueFalse", "cond"!][!//
[!IF "string($cond) = 'true' or string($cond) = 'TRUE' or string($cond) = 'True' or string($cond) = '1' or string($cond) = 'STD_ON'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Uppercase DaVinci hex literal: e.g. 0x0Eu, 0x00000001u, 0x3E1Eu */!][!//
[!MACRO "LinIf_Hex", "val" = "0", "width" = "2"!][!//
[!VAR "_lhRaw" = "num:inttohex(num:i($val), num:i($width))"!][!//
0x[!"text:toupper(substring($_lhRaw, 3))"!]u[!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_HexVar", "val" = "0", "width" = "2"!][!//
[!VAR "_lhvRaw" = "num:inttohex(num:i($val), num:i($width))"!][!//
[!VAR "g_Ret" = "concat('0x', text:toupper(substring($_lhvRaw, 3)), 'u')"!][!//
[!ENDMACRO!][!//
[!//
[!VAR "_linifSpaces120" = "'                                                                                                                        '"!][!//
[!MACRO "LinIf_Pad", "name", "width" = "62"!][!//
[!VAR "_lpLen" = "string-length($name)"!][!//
[!IF "$_lpLen < num:i($width)"!][!//
[!"$name"!][!"substring($_linifSpaces120, 1, num:i($width) - $_lpLen)"!][!//
[!ELSE!][!//
[!"$name"!] [!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_PadLeft", "text", "width" = "6"!][!//
[!VAR "_lplLen" = "string-length($text)"!][!//
[!IF "$_lplLen < num:i($width)"!][!//
[!"substring($_linifSpaces120, 1, num:i($width) - $_lplLen)"!][!"$text"!][!//
[!ELSE!][!//
[!"$text"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_Define", "name", "value", "comment" = "''", "width" = "62"!][!//
#define [!CALL "LinIf_Pad", "name"="$name", "width"="$width"!][!"$value"!][!IF "$comment != ''"!]  [!"$comment"!][!ENDIF!]
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_DefineBool", "name", "cond", "comment" = "''", "width" = "100"!][!//
[!VAR "_ldbVal" = "'STD_OFF'"!][!//
[!IF "string($cond) = 'true' or string($cond) = 'TRUE' or string($cond) = 'True' or string($cond) = '1' or string($cond) = 'STD_ON'"!][!VAR "_ldbVal" = "'STD_ON'"!][!ENDIF!][!//
#define [!CALL "LinIf_Pad", "name"="$name", "width"="$width"!][!"$_ldbVal"!][!IF "$comment != ''"!]  [!"$comment"!][!ENDIF!]
[!ENDMACRO!][!//
[!//
[!/* Compute minimal unsigned C type for a max value (into $g_Ret) */!][!//
[!MACRO "LinIf_UnsignedTypeVar", "maxVal" = "0"!][!//
[!VAR "_lutM" = "num:i($maxVal)"!][!//
[!IF "$_lutM <= 255"!][!VAR "g_Ret" = "'uint8'"!][!ELSEIF "$_lutM <= 65535"!][!VAR "g_Ret" = "'uint16'"!][!ELSE!][!VAR "g_Ret" = "'uint32'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Compute minimal least iter type for a max value (into $g_Ret) */!][!//
[!MACRO "LinIf_IterTypeVar", "maxVal" = "0"!][!//
[!VAR "_litM" = "num:i($maxVal)"!][!//
[!IF "$_litM <= 255"!][!VAR "g_Ret" = "'uint8_least'"!][!ELSEIF "$_litM <= 65535"!][!VAR "g_Ret" = "'uint16_least'"!][!ELSE!][!VAR "g_Ret" = "'uint32_least'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Compute NO-reference sentinel literal for a C type (into $g_Ret) */!][!//
[!MACRO "LinIf_NoSentinelVar", "cType" = "'uint8'"!][!//
[!IF "$cType = 'uint8'"!][!VAR "g_Ret" = "'255u'"!][!ELSEIF "$cType = 'uint16'"!][!VAR "g_Ret" = "'65535u'"!][!ELSE!][!VAR "g_Ret" = "'4294967295u'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Safe integer boolean parser from string */!][!//
[!MACRO "LinIf_BoolVal", "val", "default" = "'false'"!][!//
[!IF "$val = 'true' or $val = 'TRUE' or $val = 'True' or $val = '1'"!][!VAR "g_Ret" = "'true'"!][!//
[!ELSEIF "$val = 'false' or $val = 'FALSE' or $val = 'False' or $val = '0'"!][!VAR "g_Ret" = "'false'"!][!//
[!ELSE!][!VAR "g_Ret" = "$default"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Extract last segment of an AUTOSAR path (after last '/') */!][!//
[!MACRO "LinIf_ShortNameOfPath", "path"!][!//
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
[!/* Check whether a LinIfChannel node is Slave (safe against empty wrapper nodes) */!][!//
[!MACRO "LinIf_IsSlaveChannelVar"!][!//
[!IF "node:exists(LinIfNodeType/LinIfSlave/LinIfLinProtocolVersion) and string(LinIfNodeType/LinIfSlave/LinIfLinProtocolVersion) != ''"!][!//
[!VAR "g_Ret" = "'true'"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "'false'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Check whether a LinIfChannel node is Master */!][!//
[!MACRO "LinIf_IsMasterChannelVar"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
[!VAR "g_Ret" = "'false'"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "'true'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Check whether a LinIfFrame has TxPdu (safe against empty wrapper nodes) */!][!//
[!MACRO "LinIf_FrameHasTxPduVar"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxPduRef) and string(LinIfPduDirection/LinIfTxPdu/LinIfTxPduRef) != ''"!][!//
[!VAR "g_Ret" = "'true'"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "'false'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Check whether a LinIfFrame has RxPdu (safe against empty wrapper nodes) */!][!//
[!MACRO "LinIf_FrameHasRxPduVar"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfRxPdu/LinIfRxPduRef) and string(LinIfPduDirection/LinIfRxPdu/LinIfRxPduRef) != ''"!][!//
[!VAR "g_Ret" = "'true'"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "'false'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Check whether a LinIfFrame has SlaveToSlavePdu */!][!//
[!MACRO "LinIf_FrameHasS2SPduVar"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfSlaveToSlavePdu) and count(LinIfPduDirection/LinIfSlaveToSlavePdu) > 0"!][!//
[!VAR "g_Ret" = "'true'"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "'false'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Check whether a LinIfFrame is FixedFrame */!][!//
[!MACRO "LinIf_IsFixedFrameTypeVar", "ft"!][!//
[!IF "$ft = 'ASSIGN' or $ft = 'ASSIGN_FRAME_ID_RANGE' or $ft = 'ASSIGN_NAD' or $ft = 'UNASSIGN' or $ft = 'CONDITIONAL' or $ft = 'FREE' or $ft = 'SAVE_CONFIGURATION'"!][!//
[!VAR "g_Ret" = "'true'"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "'false'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* FrameType enum -> numeric value (LinIfInternalTypeConvFrame.java) */!][!//
[!MACRO "LinIf_FrameTypeNumVar", "ft"!][!//
[!IF "$ft = 'UNCONDITIONAL'"!][!VAR "g_Ret" = "'0'"!][!//
[!ELSEIF "$ft = 'MRF'"!][!VAR "g_Ret" = "'1'"!][!//
[!ELSEIF "$ft = 'SRF'"!][!VAR "g_Ret" = "'2'"!][!//
[!ELSEIF "$ft = 'EVENT_TRIGGERED'"!][!VAR "g_Ret" = "'4'"!][!//
[!ELSEIF "$ft = 'SPORADIC'"!][!VAR "g_Ret" = "'5'"!][!//
[!ELSEIF "$ft = 'ASSIGN'"!][!VAR "g_Ret" = "'6'"!][!//
[!ELSEIF "$ft = 'UNASSIGN'"!][!VAR "g_Ret" = "'7'"!][!//
[!ELSEIF "$ft = 'ASSIGN_NAD'"!][!VAR "g_Ret" = "'8'"!][!//
[!ELSEIF "$ft = 'FREE'"!][!VAR "g_Ret" = "'9'"!][!//
[!ELSEIF "$ft = 'CONDITIONAL'"!][!VAR "g_Ret" = "'10'"!][!//
[!ELSEIF "$ft = 'ASSIGN_FRAME_ID_RANGE'"!][!VAR "g_Ret" = "'11'"!][!//
[!ELSEIF "$ft = 'SAVE_CONFIGURATION'"!][!VAR "g_Ret" = "'12'"!][!//
[!ELSE!][!VAR "g_Ret" = "'0'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* ProtocolVersion enum -> define name (LinIfInternalTypeConvProtocolVersion.java) */!][!//
[!MACRO "LinIf_ProtocolVersionDefineVar", "pv"!][!//
[!IF "$pv = 'LIN13'"!][!VAR "g_Ret" = "'LinIf_LinProtocolVersion_13'"!][!//
[!ELSEIF "$pv = 'LIN20'"!][!VAR "g_Ret" = "'LinIf_LinProtocolVersion_20'"!][!//
[!ELSEIF "$pv = 'LIN21'"!][!VAR "g_Ret" = "'LinIf_LinProtocolVersion_21'"!][!//
[!ELSEIF "$pv = 'LIN22'"!][!VAR "g_Ret" = "'LinIf_LinProtocolVersion_22'"!][!//
[!ELSEIF "$pv = 'ISO17987'"!][!VAR "g_Ret" = "'LinIf_LinProtocolVersion_ISO17987_2015'"!][!//
[!ELSEIF "$pv = 'SAE_J2602_2012'"!][!VAR "g_Ret" = "'LinIf_LinProtocolVersion_SAE_J2602_2012'"!][!//
[!ELSE!][!VAR "g_Ret" = "'LinIf_LinProtocolVersion_21'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* DatabaseSource enum -> define name */!][!//
[!MACRO "LinIf_DbSourceDefineVar", "ds"!][!//
[!IF "$ds = 'LDF'"!][!VAR "g_Ret" = "'LinIf_DatabaseSource_LDF'"!][!//
[!ELSEIF "$ds = 'NCF'"!][!VAR "g_Ret" = "'LinIf_DatabaseSource_NCF'"!][!//
[!ELSEIF "$ds = 'AUTOSAR'"!][!VAR "g_Ret" = "'LinIf_DatabaseSource_ASR'"!][!//
[!ELSE!][!VAR "g_Ret" = "'LinIf_DatabaseSource_UNUSED'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Math helpers: ceil(num/den) and integer floor(x) safely via num:i */!][!//
[!MACRO "LinIf_FloorDivVar", "numVal", "denVal"!][!//
[!VAR "_lfdN" = "number($numVal)"!][!//
[!VAR "_lfdD" = "number($denVal)"!][!//
[!VAR "g_Ret" = "num:i(floor($_lfdN div $_lfdD))"!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_CeilFloatVar", "val"!][!//
[!VAR "_lcfV" = "number($val)"!][!//
[!VAR "_lcfF" = "num:i(floor($_lcfV))"!][!//
[!IF "$_lcfV > ($_lcfF + 0.000000001)"!][!//
[!VAR "g_Ret" = "num:i($_lcfF + 1)"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "num:i($_lcfF)"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_MaxIntVar", "a", "b"!][!//
[!VAR "_lmiA" = "num:i($a)"!][!//
[!VAR "_lmiB" = "num:i($b)"!][!//
[!IF "$_lmiA >= $_lmiB"!][!VAR "g_Ret" = "$_lmiA"!][!ELSE!][!VAR "g_Ret" = "$_lmiB"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Bit shift left: 1 << n for n in 0..31 (into $g_Ret) */!][!//
[!MACRO "LinIf_BitShift1Var", "shift"!][!//
[!VAR "_lbsN" = "num:i($shift)"!][!//
[!VAR "_lbsRes" = "num:i(1)"!][!//
[!IF "$_lbsN > 0"!][!//
[!FOR "_lbsI" = "1" TO "$_lbsN"!][!//
[!VAR "_lbsRes" = "num:i($_lbsRes * 2)"!][!//
[!ENDFOR!][!//
[!ENDIF!][!//
[!VAR "g_Ret" = "$_lbsRes"!][!//
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* File Header (matches DaVinci layout)                                  */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_FileHeader", "fileName"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: [!"$fileName"!]
 *            Module: LinIf
 *         Generator: AUTOSAR BSW Configurator (EB Template - If_Asr4IfLin 14.00.00)
 *********************************************************************************************************************/
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* Cross-Module Lookup Helpers                                           */!][!//
[!/* ===================================================================== */!][!//
[!/* Resolve a referenced ComMChannel's ComMChannelId and Shortname        */!][!//
[!MACRO "LinIf_ResolveComMChannel", "refPath"!][!//
[!VAR "g_ComMChId" = "num:i(255)"!][!//
[!VAR "g_ComMChName" = "''"!][!//
[!VAR "_rceTarget" = "string($refPath)"!][!//
[!IF "$_rceTarget != ''"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$_rceTarget"!][!//
[!VAR "_rceSn" = "$g_Ret"!][!//
[!IF "node:exists(as:modconf('ComM')[1])"!][!//
[!LOOP "as:modconf('ComM')[1]/ComMConfigSet/ComMChannel/*"!][!//
[!IF "node:name(.) = $_rceSn or node:path(.) = $_rceTarget"!][!//
[!VAR "g_ComMChId" = "num:i(ComMChannelId)"!][!//
[!VAR "g_ComMChName" = "node:name(.)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve a referenced LinChannel's LinChannelId, Shortname, BaudRate,  */!][!//
[!/* WakeupSupport, WakeupSourceId, DriverName                             */!][!//
[!MACRO "LinIf_ResolveLinChannel", "refPath"!][!//
[!VAR "g_LinChId" = "num:i(255)"!][!//
[!VAR "g_LinChName" = "''"!][!//
[!VAR "g_LinChBaud" = "num:i(19200)"!][!//
[!VAR "g_LinChWakeupSup" = "'false'"!][!//
[!VAR "g_LinChWakeupSrcId" = "num:i(0)"!][!//
[!VAR "g_LinChDrvName" = "'Lin'"!][!//
[!VAR "_rlcTarget" = "string($refPath)"!][!//
[!IF "$_rlcTarget != ''"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$_rlcTarget"!][!//
[!VAR "_rlcSn" = "$g_Ret"!][!//
[!VAR "_rlcFound" = "'false'"!][!//
[!/* Extract module instance shortname from /ActiveEcuC/<ModName>/... */!][!//
[!VAR "_rlcMod" = "'Lin'"!][!//
[!IF "contains($_rlcTarget, '/ActiveEcuC/')"!][!//
[!VAR "_rlcAfter" = "substring-after($_rlcTarget, '/ActiveEcuC/')"!][!//
[!IF "contains($_rlcAfter, '/')"!][!//
[!VAR "_rlcMod" = "substring-before($_rlcAfter, '/')"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf($_rlcMod)[1])"!][!//
[!VAR "g_LinChDrvName" = "$_rlcMod"!][!//
[!LOOP "as:modconf($_rlcMod)[1]/LinGlobalConfig/LinChannel/*"!][!//
[!IF "node:name(.) = $_rlcSn or node:path(.) = $_rlcTarget"!][!//
[!VAR "_rlcFound" = "'true'"!][!//
[!VAR "g_LinChId" = "num:i(LinChannelId)"!][!//
[!VAR "g_LinChName" = "node:name(.)"!][!//
[!IF "node:exists(LinChannelBaudRate)"!][!//
[!VAR "g_LinChBaud" = "num:i(number(LinChannelBaudRate))"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinChannelWakeupSupport)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(LinChannelWakeupSupport)"!][!//
[!VAR "g_LinChWakeupSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "$g_LinChWakeupSup = 'true' and node:exists(LinChannelEcuMWakeupSource) and string(LinChannelEcuMWakeupSource) != ''"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(LinChannelEcuMWakeupSource)"!][!//
[!VAR "_rlcWsSn" = "$g_Ret"!][!//
[!IF "node:exists(as:modconf('EcuM')[1])"!][!//
[!LOOP "as:modconf('EcuM')[1]/EcuMConfiguration/EcuMCommonConfiguration/EcuMWakeupSource/*"!][!//
[!IF "node:name(.) = $_rlcWsSn"!][!//
[!VAR "g_LinChWakeupSrcId" = "num:i(EcuMWakeupSourceId)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* Fallback search across as:modconf('Lin') if module path didn't match */!][!//
[!IF "$_rlcFound = 'false' and node:exists(as:modconf('Lin')[1])"!][!//
[!LOOP "as:modconf('Lin')[1]/LinGlobalConfig/LinChannel/*"!][!//
[!IF "node:name(.) = $_rlcSn"!][!//
[!VAR "g_LinChId" = "num:i(LinChannelId)"!][!//
[!VAR "g_LinChName" = "node:name(.)"!][!//
[!IF "node:exists(LinChannelBaudRate)"!][!//
[!VAR "g_LinChBaud" = "num:i(number(LinChannelBaudRate))"!][!//
[!ENDIF!][!//
[!IF "node:exists(LinChannelWakeupSupport)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(LinChannelWakeupSupport)"!][!//
[!VAR "g_LinChWakeupSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve a referenced LinTrcvChannel */!][!//
[!MACRO "LinIf_ResolveLinTrcvChannel", "refPath"!][!//
[!VAR "g_TrcvId" = "num:i(255)"!][!//
[!VAR "g_TrcvName" = "'LinTrcv'"!][!//
[!VAR "g_TrcvChId" = "num:i(255)"!][!//
[!VAR "g_TrcvChName" = "''"!][!//
[!VAR "g_TrcvWakeupSup" = "'false'"!][!//
[!VAR "g_TrcvWakeupSrcId" = "num:i(0)"!][!//
[!VAR "_rtcTarget" = "string($refPath)"!][!//
[!IF "$_rtcTarget != ''"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$_rtcTarget"!][!//
[!VAR "_rtcSn" = "$g_Ret"!][!//
[!VAR "_rtcMod" = "'LinTrcv'"!][!//
[!IF "contains($_rtcTarget, '/ActiveEcuC/')"!][!//
[!VAR "_rtcAfter" = "substring-after($_rtcTarget, '/ActiveEcuC/')"!][!//
[!IF "contains($_rtcAfter, '/')"!][!//
[!VAR "_rtcMod" = "substring-before($_rtcAfter, '/')"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf($_rtcMod)[1])"!][!//
[!VAR "g_TrcvName" = "$_rtcMod"!][!//
[!IF "node:exists(as:modconf($_rtcMod)[1]/LinTrcvGeneral/LinTrcvIndex)"!][!//
[!VAR "g_TrcvId" = "num:i(as:modconf($_rtcMod)[1]/LinTrcvGeneral/LinTrcvIndex)"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf($_rtcMod)[1]/LinTrcvGeneral/LinTrcvWakeUpSupport)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(as:modconf($_rtcMod)[1]/LinTrcvGeneral/LinTrcvWakeUpSupport)"!][!//
[!VAR "g_TrcvWakeupSup" = "$g_Ret"!][!//
[!ENDIF!][!//
[!LOOP "as:modconf($_rtcMod)[1]/LinTrcvChannel/*"!][!//
[!IF "node:name(.) = $_rtcSn or node:path(.) = $_rtcTarget"!][!//
[!VAR "g_TrcvChId" = "num:i(LinTrcvChannelId)"!][!//
[!VAR "g_TrcvChName" = "node:name(.)"!][!//
[!IF "node:exists(LinTrcvWakeupSourceRef) and string(LinTrcvWakeupSourceRef) != ''"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(LinTrcvWakeupSourceRef)"!][!//
[!VAR "_rtcWsSn" = "$g_Ret"!][!//
[!IF "node:exists(as:modconf('EcuM')[1])"!][!//
[!LOOP "as:modconf('EcuM')[1]/EcuMConfiguration/EcuMCommonConfiguration/EcuMWakeupSource/*"!][!//
[!IF "node:name(.) = $_rtcWsSn"!][!//
[!VAR "g_TrcvWakeupSrcId" = "num:i(EcuMWakeupSourceId)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve PduR symbolic name for TxPdu (PduRDestPdu) or RxPdu (PduRSrcPdu) */!][!//
[!MACRO "LinIf_ResolvePduRSymName", "pduRefPath", "dir", "ul"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$pduRefPath"!][!//
[!VAR "_rpsPduSn" = "$g_Ret"!][!//
[!VAR "g_Ret" = "$_rpsPduSn"!][!//
[!IF "$ul = 'PDUR' and node:exists(as:modconf('PduR')[1])"!][!//
[!IF "$dir = 'TX'"!][!//
[!VAR "_rpsFound" = "'false'"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRRoutingPath/*"!][!//
[!IF "$_rpsFound = 'false'"!][!//
[!LOOP "PduRDestPdu/*"!][!//
[!IF "$_rpsFound = 'false' and node:exists(PduRDestPduRef)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(PduRDestPduRef)"!][!//
[!IF "string(PduRDestPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('PduRConf_PduRDestPdu_', node:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!/* Also check direct PduRRoutingPath under PduRRoutingTable (non-wrapped) */!][!//
[!IF "$_rpsFound = 'false'"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRDestPdu/*"!][!//
[!IF "$_rpsFound = 'false' and node:exists(PduRDestPduRef)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(PduRDestPduRef)"!][!//
[!IF "string(PduRDestPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('PduRConf_PduRDestPdu_', node:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!VAR "_rpsFound" = "'false'"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRRoutingPath/*/PduRSrcPdu"!][!//
[!IF "$_rpsFound = 'false' and node:exists(PduRSrcPduRef)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(PduRSrcPduRef)"!][!//
[!IF "string(PduRSrcPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('PduRConf_PduRSrcPdu_', as:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_rpsFound = 'false'"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRSrcPdu"!][!//
[!IF "$_rpsFound = 'false' and node:exists(PduRSrcPduRef)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(PduRSrcPduRef)"!][!//
[!IF "string(PduRSrcPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('PduRConf_PduRSrcPdu_', as:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$_rpsFound = 'false'"!][!VAR "g_Ret" = "$_rpsPduSn"!][!ENDIF!][!//
[!ELSEIF "$ul = 'CDD' and node:exists(as:modconf('Cdd')[1])"!][!//
[!VAR "_rpsFound" = "'false'"!][!//
[!IF "$dir = 'TX'"!][!//
[!LOOP "as:modconf('Cdd')[1]/CddComStackContribution/CddComIfUpperLayerContribution/CddComIfUpperLayerTxPdu/*"!][!//
[!IF "$_rpsFound = 'false' and node:exists(CddComIfPduRef)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(CddComIfPduRef)"!][!//
[!IF "string(CddComIfPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('CddConf_CddComIfUpperLayerTxPdu_', node:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
[!LOOP "as:modconf('Cdd')[1]/CddComStackContribution/CddComIfUpperLayerContribution/CddComIfUpperLayerRxPdu/*"!][!//
[!IF "$_rpsFound = 'false' and node:exists(CddComIfPduRef)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(CddComIfPduRef)"!][!//
[!IF "string(CddComIfPduRef) = string($pduRefPath) or $g_Ret = $_rpsPduSn"!][!//
[!VAR "g_Ret" = "concat('CddConf_CddComIfUpperLayerRxPdu_', node:name(.))"!][!//
[!VAR "_rpsFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$_rpsFound = 'false'"!][!VAR "g_Ret" = "$_rpsPduSn"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve ComSignal handleId & symbolic name from ComSignal ref path */!][!//
[!MACRO "LinIf_ResolveComSignal", "sigRefPath"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$sigRefPath"!][!//
[!VAR "_rcsSn" = "$g_Ret"!][!//
[!VAR "g_ComSigSym" = "concat('ComConf_ComSignal_', $_rcsSn)"!][!//
[!VAR "g_ComSigId" = "num:i(0)"!][!//
[!VAR "g_ComSigFound" = "'false'"!][!//
[!IF "node:exists(as:modconf('Com')[1])"!][!//
[!LOOP "as:modconf('Com')[1]/ComConfig/ComSignal/*"!][!//
[!IF "node:name(.) = $_rcsSn"!][!//
[!VAR "g_ComSigSym" = "concat('ComConf_ComSignal_', node:name(.))"!][!//
[!IF "node:exists(ComHandleId)"!][!//
[!VAR "g_ComSigId" = "num:i(ComHandleId)"!][!//
[!ENDIF!][!//
[!VAR "g_ComSigFound" = "'true'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve the Tx LinIfFrame index (in global FrameList) carrying a Slave's RespErrSignal */!][!//
[!MACRO "LinIf_ResolveRespErrTxFrameIdx", "chName", "sigRefPath"!][!//
[!VAR "g_RespErrTxFrameIdx" = "num:i(255)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$sigRefPath"!][!//
[!VAR "_rrSn" = "$g_Ret"!][!//
[!VAR "_rrPduSn" = "''"!][!//
[!IF "node:exists(as:modconf('Com')[1])"!][!//
[!LOOP "as:modconf('Com')[1]/ComConfig/ComIPdu/*"!][!//
[!IF "$_rrPduSn = ''"!][!//
[!VAR "_rrMatchedSig" = "'false'"!][!//
[!LOOP "ComIPduSignalRef/*"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(.)"!][!//
[!IF "$g_Ret = $_rrSn"!][!//
[!VAR "_rrMatchedSig" = "'true'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_rrMatchedSig = 'true' and node:exists(ComPduIdRef) and string(ComPduIdRef) != ''"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(ComPduIdRef)"!][!//
[!VAR "_rrPduSn" = "$g_Ret"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* Match EcuC Pdu against LinIfTxPdu directly or through PduR routing path */!][!//
[!VAR "_rrCandPdus" = "''"!][!//
[!IF "$_rrPduSn != ''"!][!//
[!VAR "_rrCandPdus" = "concat('|', $_rrPduSn, '|')"!][!//
[!IF "node:exists(as:modconf('PduR')[1])"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRRoutingTables/PduRRoutingTable/*/PduRRoutingPath/*"!][!//
[!VAR "_rrSrcHit" = "'false'"!][!//
[!IF "node:exists(PduRSrcPdu/PduRSrcPduRef)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(PduRSrcPdu/PduRSrcPduRef)"!][!//
[!IF "$g_Ret = $_rrPduSn"!][!VAR "_rrSrcHit" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$_rrSrcHit = 'true'"!][!//
[!LOOP "PduRDestPdu/*"!][!//
[!IF "node:exists(PduRDestPduRef)"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(PduRDestPduRef)"!][!//
[!VAR "_rrCandPdus" = "concat($_rrCandPdus, $g_Ret, '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!/* Search global frame index list $g_AllFrameKeys */!][!//
[!IF "$_rrCandPdus != ''"!][!//
[!LOOP "text:split($g_AllFrameKeys, ';')"!][!//
[!IF "$g_RespErrTxFrameIdx = 255 and . != ''"!][!//
[!VAR "_rrToks" = "string(.)"!][!//
[!VAR "_rrChN" = "text:split($_rrToks, '~')[2]"!][!//
[!VAR "_rrGIdx" = "num:i(text:split($_rrToks, '~')[4])"!][!//
[!VAR "_rrTxPdu" = "text:split($_rrToks, '~')[5]"!][!//
[!IF "$_rrChN = $chName and $_rrTxPdu != '-' and contains($_rrCandPdus, concat('|', $_rrTxPdu, '|'))"!][!//
[!VAR "g_RespErrTxFrameIdx" = "$_rrGIdx"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Helper: lookup range (chIdx:start:end;) into $g_RStart / $g_REnd */!][!//
[!MACRO "LinIf_LookupRange", "ranges", "chIdx"!][!//
[!VAR "g_RStart" = "'NO'"!][!//
[!VAR "g_REnd" = "'NO'"!][!//
[!LOOP "text:split($ranges, ';')"!][!//
[!IF ". != '' and text:split(., ':')[1] = string($chIdx)"!][!//
[!VAR "g_RStart" = "text:split(., ':')[2]"!][!//
[!VAR "g_REnd" = "text:split(., ':')[3]"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!/* Emit a single frame into g_AllFrameKeys */!][!//
[!MACRO "LinIf_AppendFrame", "chIdx", "chName", "isSlv", "chPath", "timeBaseMs", "baudRate", "jitterMs", "hdrTol", "rspTolTx", "isFixed"!][!//
[!VAR "_afName" = "node:name(.)"!][!//
[!VAR "_afFt" = "string(LinIfFrameType)"!][!//
[!IF "$isFixed = 'true'"!][!//
[!VAR "_afPid" = "num:i(60)"!][!//
[!VAR "_afLen" = "num:i(8)"!][!//
[!VAR "_afCs" = "'LIN_CLASSIC_CS'"!][!//
[!VAR "_afDir" = "'LIN_FRAMERESPONSE_TX'"!][!//
[!VAR "_afPduId" = "'0'"!][!//
[!VAR "_afTxSn" = "'-'"!][!//
[!VAR "_afIndFctIdx" = "'255'"!][!//
[!VAR "_afIndFctKind" = "'NONE'"!][!//
[!VAR "_afTrigFctIdx" = "'255'"!][!//
[!ELSE!][!//
[!VAR "_afPid" = "num:i(0)"!][!IF "node:exists(LinIfPid)"!][!VAR "_afPid" = "num:i(LinIfPid)"!][!ENDIF!][!//
[!VAR "_afLen" = "num:i(8)"!][!IF "node:exists(LinIfLength)"!][!VAR "_afLen" = "num:i(LinIfLength)"!][!ENDIF!][!//
[!VAR "_afCs" = "'LIN_ENHANCED_CS'"!][!IF "node:exists(LinIfChecksumType) and string(LinIfChecksumType) = 'CLASSIC'"!][!VAR "_afCs" = "'LIN_CLASSIC_CS'"!][!ENDIF!][!//
[!CALL "LinIf_FrameHasTxPduVar"!][!VAR "_hasTx" = "$g_Ret"!][!//
[!CALL "LinIf_FrameHasRxPduVar"!][!VAR "_hasRx" = "$g_Ret"!][!//
[!IF "$_afFt = 'MRF'"!][!VAR "_afDir" = "'LIN_FRAMERESPONSE_TX'"!][!//
[!ELSEIF "$_afFt = 'SRF'"!][!VAR "_afDir" = "'LIN_FRAMERESPONSE_RX'"!][!//
[!ELSEIF "$_afFt = 'SPORADIC'"!][!VAR "_afDir" = "'LIN_FRAMERESPONSE_TX'"!][!//
[!ELSEIF "$_afFt = 'EVENT_TRIGGERED'"!][!IF "$isSlv = 'true'"!][!VAR "_afDir" = "'LIN_FRAMERESPONSE_TX'"!][!ELSE!][!VAR "_afDir" = "'LIN_FRAMERESPONSE_RX'"!][!ENDIF!][!//
[!ELSEIF "$_hasTx = 'true'"!][!VAR "_afDir" = "'LIN_FRAMERESPONSE_TX'"!][!//
[!ELSEIF "$_hasRx = 'true'"!][!VAR "_afDir" = "'LIN_FRAMERESPONSE_RX'"!][!//
[!ELSE!][!VAR "_afDir" = "'LIN_FRAMERESPONSE_IGNORE'"!][!ENDIF!][!//
[!VAR "_afPduId" = "'0'"!][!//
[!VAR "_afTxSn" = "'-'"!][!//
[!VAR "_afIndFctIdx" = "'255'"!][!//
[!VAR "_afIndFctKind" = "'NONE'"!][!//
[!VAR "_afTrigFctIdx" = "'255'"!][!//
[!IF "$_afDir = 'LIN_FRAMERESPONSE_TX' and $_hasTx = 'true'"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(LinIfPduDirection/LinIfTxPdu/LinIfTxPduRef)"!][!//
[!VAR "_afTxSn" = "$g_Ret"!][!//
[!IF "$_afFt != 'SPORADIC' and $_afFt != 'EVENT_TRIGGERED'"!][!//
[!VAR "_txUl" = "'PDUR'"!][!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfUserTxUL)"!][!VAR "_txUl" = "string(LinIfPduDirection/LinIfTxPdu/LinIfUserTxUL)"!][!ENDIF!][!//
[!IF "$_txUl = 'PDUR' or $_txUl = 'CDD'"!][!//
[!CALL "LinIf_ResolvePduRSymName", "pduRefPath"="string(LinIfPduDirection/LinIfTxPdu/LinIfTxPduRef)", "dir"="'TX'", "ul"="$_txUl"!][!//
[!VAR "_afPduId" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "$_afFt = 'UNCONDITIONAL' and $g_PduROnlyUL = 'false'"!][!//
[!VAR "_tcf" = "'PduR_LinIfTxConfirmation'"!][!//
[!VAR "_ttf" = "'PduR_LinIfTriggerTransmit'"!][!//
[!IF "$_txUl = 'CDD'"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxConfirmationUL) and string(LinIfPduDirection/LinIfTxPdu/LinIfTxConfirmationUL) != ''"!][!VAR "_tcf" = "string(LinIfPduDirection/LinIfTxPdu/LinIfTxConfirmationUL)"!][!ELSE!][!VAR "_tcf" = "'CDD_LinIfTxConfirmation'"!][!ENDIF!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxTriggerTransmitUL) and string(LinIfPduDirection/LinIfTxPdu/LinIfTxTriggerTransmitUL) != ''"!][!VAR "_ttf" = "string(LinIfPduDirection/LinIfTxPdu/LinIfTxTriggerTransmitUL)"!][!ELSE!][!VAR "_ttf" = "'CDD_LinIfTriggerTransmit'"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_fi" = "num:i(0)"!][!LOOP "text:split($g_TxConfFctList, ';')"!][!IF ". = $_tcf"!][!VAR "_afIndFctIdx" = "string($_fi)"!][!VAR "_afIndFctKind" = "'TXCONF'"!][!ENDIF!][!VAR "_fi" = "num:i($_fi + 1)"!][!ENDLOOP!][!//
[!VAR "_fi" = "num:i(0)"!][!LOOP "text:split($g_TxTriggerFctList, ';')"!][!IF ". = $_ttf"!][!VAR "_afTrigFctIdx" = "string($_fi)"!][!ENDIF!][!VAR "_fi" = "num:i($_fi + 1)"!][!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ELSEIF "$_afDir = 'LIN_FRAMERESPONSE_RX' and $_hasRx = 'true'"!][!//
[!IF "$_afFt != 'EVENT_TRIGGERED'"!][!//
[!VAR "_rxUl" = "'PDUR'"!][!IF "node:exists(LinIfPduDirection/LinIfRxPdu/LinIfUserRxIndicationUL)"!][!VAR "_rxUl" = "string(LinIfPduDirection/LinIfRxPdu/LinIfUserRxIndicationUL)"!][!ENDIF!][!//
[!IF "$_rxUl = 'PDUR' or $_rxUl = 'CDD'"!][!//
[!CALL "LinIf_ResolvePduRSymName", "pduRefPath"="string(LinIfPduDirection/LinIfRxPdu/LinIfRxPduRef)", "dir"="'RX'", "ul"="$_rxUl"!][!//
[!VAR "_afPduId" = "$g_Ret"!][!//
[!ENDIF!][!//
[!IF "$_afFt = 'UNCONDITIONAL' and $g_PduROnlyUL = 'false'"!][!//
[!VAR "_rif" = "'PduR_LinIfRxIndication'"!][!//
[!IF "$_rxUl = 'CDD'"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfRxPdu/LinIfRxIndicationUL) and string(LinIfPduDirection/LinIfRxPdu/LinIfRxIndicationUL) != ''"!][!VAR "_rif" = "string(LinIfPduDirection/LinIfRxPdu/LinIfRxIndicationUL)"!][!ELSE!][!VAR "_rif" = "'CDD_LinIfRxIndication'"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_fi" = "num:i(0)"!][!LOOP "text:split($g_RxIndFctList, ';')"!][!IF ". = $_rif"!][!VAR "_afIndFctIdx" = "string($_fi)"!][!VAR "_afIndFctKind" = "'RXIND'"!][!ENDIF!][!VAR "_fi" = "num:i($_fi + 1)"!][!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!CALL "LinIf_FrameTypeNumVar", "ft"="$_afFt"!][!VAR "_afFtNum" = "$g_Ret"!][!//
[!/* Calculate J2602 ticks when J2602ResponseToleranceSupport is true */!][!//
[!VAR "_afJ2602" = "num:i(0)"!][!//
[!IF "$g_J2602RespTol = 'true'"!][!//
[!VAR "_jtBits" = "number(($_afLen * 10 + 44) * 1.4)"!][!//
[!VAR "_jtMs" = "($_jtBits * 1000.0 div number($baudRate)) + number($jitterMs)"!][!//
[!CALL "LinIf_CeilFloatVar", "val"="$_jtMs div number($timeBaseMs)"!][!//
[!VAR "_afJ2602" = "$g_Ret"!][!//
[!ENDIF!][!//
[!VAR "g_AllFrameKeys" = "concat($g_AllFrameKeys, $chIdx, '~', $chName, '~', $_afName, '~', $g_FrameCount, '~', $_afTxSn, '~', $_afFtNum, '~', $_afPid, '~', $_afLen, '~', $_afCs, '~', $_afDir, '~', $_afPduId, '~', $_afFt, '~', $_afJ2602, '~', $_afIndFctKind, '~', $_afIndFctIdx, '~', $_afTrigFctIdx, ';')"!][!//
[!IF "$isFixed = 'true' and node:exists(LinIfFixedFrameSdu) and count(LinIfFixedFrameSdu/LinIfFixedFrameSduByte/*) = 8"!][!//
[!FOR "_bp" = "0" TO "7"!][!//
[!VAR "_bval" = "num:i(0)"!][!//
[!LOOP "LinIfFixedFrameSdu/LinIfFixedFrameSduByte/*"!][!//
[!IF "num:i(LinIfFixedFrameSduBytePos) = $_bp"!][!VAR "_bval" = "num:i(LinIfFixedFrameSduByteVal)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_FixedSduKeys" = "concat($g_FixedSduKeys, $g_FrameCount, '~', $chName, '~', $_afName, '~', $_bval, ';')"!][!//
[!VAR "g_FixedSduCount" = "num:i($g_FixedSduCount + 1)"!][!//
[!ENDFOR!][!//
[!ENDIF!][!//
[!VAR "g_FrameCount" = "num:i($g_FrameCount + 1)"!][!//
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* Initialize Global Model from ActiveEcuC (LinIf + cross-module refs)   */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_InitModel"!][!//
[!SELECT "as:modconf('LinIf')[1]"!][!//
[!//
[!/* General switches with BSWMD defaults */!][!//
[!VAR "g_VersionInfoApi" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfVersionInfoApi)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfVersionInfoApi)"!][!VAR "g_VersionInfoApi" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_TpSupported" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfTpSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfTpSupported)"!][!VAR "g_TpSupported" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_TrcvSupported" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfTrcvDriverSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfTrcvDriverSupported)"!][!VAR "g_TrcvSupported" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_CancelTxSupported" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfCancelTransmitSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfCancelTransmitSupported)"!][!VAR "g_CancelTxSupported" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_MultipleDrivers" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfMultipleDriversSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfMultipleDriversSupported)"!][!VAR "g_MultipleDrivers" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_SporadicSupported" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfSporadicFrameSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfSporadicFrameSupported)"!][!VAR "g_SporadicSupported" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_EvtFrameSupported" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfEvtFrameSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfEvtFrameSupported)"!][!VAR "g_EvtFrameSupported" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_RtmSupport" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfRuntimeMeasurementSupport)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfRuntimeMeasurementSupport)"!][!VAR "g_RtmSupport" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_SchedEndNotif" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfScheduleEndNotificationSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfScheduleEndNotificationSupported)"!][!VAR "g_SchedEndNotif" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_J2602RespTol" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfJ2602ResponseToleranceSupport)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfJ2602ResponseToleranceSupport)"!][!VAR "g_J2602RespTol" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_SchedInfoApi" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfScheduleInfoApi)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfScheduleInfoApi)"!][!VAR "g_SchedInfoApi" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_BusMirroring" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfBusMirroringSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfBusMirroringSupported)"!][!VAR "g_BusMirroring" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_SeparatePostProc" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfSeparateMainFunctionPostProcessing)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfSeparateMainFunctionPostProcessing)"!][!VAR "g_SeparatePostProc" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_DevErrorReport" = "'true'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfDevErrorDetect)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfDevErrorDetect)", "default"="'true'"!][!VAR "g_DevErrorReport" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_SafeBswChecks" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfSafeBswChecks)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfSafeBswChecks)"!][!VAR "g_SafeBswChecks" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_DevErrorDetect" = "'false'"!][!//
[!IF "$g_SafeBswChecks = 'true' or $g_DevErrorReport = 'true'"!][!VAR "g_DevErrorDetect" = "'true'"!][!ENDIF!][!//
[!VAR "g_NcOptReq" = "'true'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfNcOptionalRequestSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfNcOptionalRequestSupported)", "default"="'true'"!][!VAR "g_NcOptReq" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_ProdIdCfg" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfProductIdentificationConfigurableSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfProductIdentificationConfigurableSupported)"!][!VAR "g_ProdIdCfg" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_RbiSerial" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfReadByIdentifierSerialNumberSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfReadByIdentifierSerialNumberSupported)"!][!VAR "g_RbiSerial" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_RbiUserDef" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfReadByIdentifierUserDefinedSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfReadByIdentifierUserDefinedSupported)"!][!VAR "g_RbiUserDef" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_DataDump" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfDataDumpSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfDataDumpSupported)"!][!VAR "g_DataDump" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_AutoAddr" = "'false'"!][!//
[!IF "node:exists(LinIfGeneral/LinIfAutoAddressingSupported)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfGeneral/LinIfAutoAddressingSupported)"!][!VAR "g_AutoAddr" = "$g_Ret"!][!ENDIF!][!//
[!VAR "g_RespErrCallout" = "''"!][!//
[!IF "node:exists(LinIfGeneral/LinIfResponseErrorSignalChangedCallout)"!][!VAR "g_RespErrCallout" = "normalize-space(string(LinIfGeneral/LinIfResponseErrorSignalChangedCallout))"!][!ENDIF!][!//
[!VAR "g_SaveCfgCallout" = "''"!][!//
[!IF "node:exists(LinIfGeneral/LinIfSaveConfigurationCallout)"!][!VAR "g_SaveCfgCallout" = "normalize-space(string(LinIfGeneral/LinIfSaveConfigurationCallout))"!][!ENDIF!][!//
[!VAR "g_UserConfigFile" = "''"!][!//
[!IF "node:exists(LinIfGeneral/LinIfUserConfigFile)"!][!VAR "g_UserConfigFile" = "normalize-space(string(LinIfGeneral/LinIfUserConfigFile))"!][!ENDIF!][!//
[!VAR "g_CddHeaders" = "''"!][!//
[!IF "node:exists(LinIfGeneral/LinIfPublicCddHeaderFile)"!][!//
[!LOOP "LinIfGeneral/LinIfPublicCddHeaderFile/*"!][!//
[!IF "normalize-space(string(.)) != ''"!][!VAR "g_CddHeaders" = "concat($g_CddHeaders, normalize-space(string(.)), ';')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "g_ConfigVariant" = "'PRECOMPILE'"!][!//
[!IF "node:exists(IMPLEMENTATION_CONFIG_VARIANT) and contains(string(IMPLEMENTATION_CONFIG_VARIANT), 'POSTBUILD')"!][!//
[!VAR "g_ConfigVariant" = "'POSTBUILD'"!][!//
[!ELSEIF "node:exists(IMPLEMENTATION_CONFIG_VARIANT) and contains(string(IMPLEMENTATION_CONFIG_VARIANT), 'LINK')"!][!//
[!VAR "g_ConfigVariant" = "'LINKTIME'"!][!//
[!ENDIF!][!//
[!VAR "g_IsPreCompile" = "'true'"!][!//
[!IF "$g_ConfigVariant != 'PRECOMPILE'"!][!VAR "g_IsPreCompile" = "'false'"!][!ENDIF!][!//
[!VAR "g_IsPostBuildLoadable" = "'false'"!][!//
[!IF "$g_ConfigVariant = 'POSTBUILD'"!][!VAR "g_IsPostBuildLoadable" = "'true'"!][!ENDIF!][!//
[!//
[!/* Pass 1: Scan all channels sorted by LinIfChannelId */!][!//
[!VAR "g_NumChannels" = "num:i(0)"!][!//
[!VAR "g_NumMaster" = "num:i(0)"!][!//
[!VAR "g_NumSlave" = "num:i(0)"!][!//
[!VAR "g_EvtMasterSup" = "'false'"!][!//
[!VAR "g_EvtSlaveSup" = "'false'"!][!//
[!VAR "g_LegacyFrameResp" = "'false'"!][!//
[!VAR "g_LinWakeupSup" = "'false'"!][!//
[!VAR "g_LinTrcvWakeupSup" = "'false'"!][!//
[!VAR "g_PduROnlyUL" = "$g_IsPreCompile"!][!//
[!VAR "g_LinSmOnlyUL" = "$g_IsPreCompile"!][!//
[!VAR "g_OnlyDiagFrames" = "'true'"!][!//
[!VAR "g_MaxTxPduId" = "num:i(0)"!][!//
[!VAR "g_MaxComMChId" = "num:i(-1)"!][!//
[!VAR "g_MaxLinChId" = "num:i(0)"!][!//
[!VAR "g_MaxCbkChIdx" = "num:i(0)"!][!//
[!//
[!/* Slave NC flags */!][!//
[!VAR "g_NcAssignNad" = "'false'"!][!//
[!VAR "g_NcAssignFrameIdRange" = "'false'"!][!//
[!VAR "g_NcSaveCfg" = "'false'"!][!//
[!VAR "g_NcRbi0" = "'false'"!][!//
[!VAR "g_NcRbi1" = "'false'"!][!//
[!VAR "g_NcRbi2" = "'false'"!][!//
[!VAR "g_NcRbi3" = "'false'"!][!//
[!VAR "g_NcRbi3263" = "'false'"!][!//
[!VAR "g_NcLin20AssignFrameId" = "'false'"!][!//
[!VAR "g_NcDataDump" = "'false'"!][!//
[!VAR "g_NcAutoAddr" = "'false'"!][!//
[!VAR "g_SlaveJ2602Sup" = "'false'"!][!//
[!VAR "g_AllAssignNad" = "'true'"!][!//
[!VAR "g_AllAssignFrameIdRange" = "'true'"!][!//
[!VAR "g_AllSaveCfg" = "'true'"!][!//
[!VAR "g_AllRbi0" = "'true'"!][!//
[!VAR "g_AllRbi2" = "'true'"!][!//
[!VAR "g_AllLin20AssignFrameId" = "'true'"!][!//
[!VAR "g_AllJ2602" = "'true'"!][!//
[!VAR "g_MultiRespErr" = "'false'"!][!//
[!//
[!/* Unique LIN drivers and LinTrcv instances */!][!//
[!VAR "g_DrvNamesList" = "''"!][!//
[!VAR "g_SingleDrvName" = "'Lin'"!][!//
[!VAR "g_TrcvList" = "''"!][!//
[!VAR "g_DrvDummyMasterReq" = "'false'"!][!//
[!VAR "g_RxIndFctList" = "''"!][!//
[!VAR "g_TxConfFctList" = "''"!][!//
[!VAR "g_TxTriggerFctList" = "''"!][!//
[!VAR "g_SchedReqConfFctList" = "''"!][!//
[!VAR "g_WakeupConfFctList" = "''"!][!//
[!VAR "g_GotoSleepConfFctList" = "''"!][!//
[!VAR "g_GotoSleepIndFctList" = "''"!][!//
[!//
[!LOOP "node:order(LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_chSn" = "node:name(.)"!][!//
[!VAR "_chId" = "num:i(LinIfChannelId)"!][!//
[!VAR "g_NumChannels" = "num:i($g_NumChannels + 1)"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!//
[!VAR "_isSlv" = "$g_Ret"!][!//
[!IF "$_isSlv = 'true'"!][!//
[!VAR "g_NumSlave" = "num:i($g_NumSlave + 1)"!][!//
[!ELSE!][!//
[!VAR "g_NumMaster" = "num:i($g_NumMaster + 1)"!][!//
[!ENDIF!][!//
[!//
[!/* Cross-module LinChannel */!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!IF "$g_NumChannels = 1"!][!VAR "g_SingleDrvName" = "$g_LinChDrvName"!][!ENDIF!][!//
[!IF "not(contains(concat(';', $g_DrvNamesList), concat(';', $g_LinChDrvName, ';')))"!][!//
[!VAR "g_DrvNamesList" = "concat($g_DrvNamesList, $g_LinChDrvName, ';')"!][!//
[!ENDIF!][!//
[!IF "$g_LinChWakeupSup = 'true'"!][!VAR "g_LinWakeupSup" = "'true'"!][!ENDIF!][!//
[!IF "$g_LinChId != 255 and $g_LinChId > $g_MaxLinChId"!][!VAR "g_MaxLinChId" = "$g_LinChId"!][!ENDIF!][!//
[!//
[!/* Cross-module ComMChannel */!][!//
[!CALL "LinIf_ResolveComMChannel", "refPath"="string(LinIfComMNetworkHandleRef)"!][!//
[!IF "$g_ComMChId != 255 and $g_ComMChId > $g_MaxComMChId"!][!VAR "g_MaxComMChId" = "$g_ComMChId"!][!ENDIF!][!//
[!//
[!/* Callback channel index max (Slave only) */!][!//
[!IF "$_isSlv = 'true'"!][!//
[!VAR "_cbkType" = "'CHANNEL_TYPE_LIN'"!][!//
[!IF "node:exists(LinIfLinDriverAutosarCompatibility/LinIfChannelHandleTypeInCallbacks)"!][!//
[!VAR "_cbkType" = "string(LinIfLinDriverAutosarCompatibility/LinIfChannelHandleTypeInCallbacks)"!][!//
[!ENDIF!][!//
[!IF "$_cbkType = 'CHANNEL_TYPE_LIN'"!][!//
[!IF "$g_LinChId != 255 and $g_LinChId > $g_MaxCbkChIdx"!][!VAR "g_MaxCbkChIdx" = "$g_LinChId"!][!ENDIF!][!//
[!ELSE!][!//
[!IF "$g_ComMChId != 255 and $g_ComMChId > $g_MaxCbkChIdx"!][!VAR "g_MaxCbkChIdx" = "$g_ComMChId"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Cross-module LinTrcvChannel */!][!//
[!IF "$g_TrcvSupported = 'true' and node:exists(LinIfTransceiverDrvConfig/LinIfTrcvIdRef) and string(LinIfTransceiverDrvConfig/LinIfTrcvIdRef) != ''"!][!//
[!CALL "LinIf_ResolveLinTrcvChannel", "refPath"="string(LinIfTransceiverDrvConfig/LinIfTrcvIdRef)"!][!//
[!IF "$g_TrcvWakeupSup = 'true'"!][!VAR "g_LinTrcvWakeupSup" = "'true'"!][!ENDIF!][!//
[!VAR "_trcvEntry" = "concat($g_TrcvId, ':', $g_TrcvName)"!][!//
[!IF "$g_TrcvId != 255 and not(contains(concat(';', $g_TrcvList), concat(';', $_trcvEntry, ';')))"!][!//
[!VAR "g_TrcvList" = "concat($g_TrcvList, $_trcvEntry, ';')"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Legacy FrameResponseType */!][!//
[!IF "node:exists(LinIfLinDriverAutosarCompatibility/LinIfUseLegacyFrameResponseType)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(LinIfLinDriverAutosarCompatibility/LinIfUseLegacyFrameResponseType)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "g_LegacyFrameResp" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Channel UL checks */!][!//
[!VAR "_wuUl" = "'LIN_SM'"!][!//
[!IF "node:exists(LinIfWakeupConfirmationUL)"!][!VAR "_wuUl" = "string(LinIfWakeupConfirmationUL)"!][!ENDIF!][!//
[!VAR "_wuFct" = "'LinSM_WakeupConfirmation'"!][!//
[!IF "$_wuUl != 'LIN_SM'"!][!VAR "g_LinSmOnlyUL" = "'false'"!][!//
[!IF "node:exists(LinIfWakeupConfirmationFctUL) and string(LinIfWakeupConfirmationFctUL) != ''"!][!VAR "_wuFct" = "string(LinIfWakeupConfirmationFctUL)"!][!ELSE!][!VAR "_wuFct" = "'CDD_WakeupConfirmation'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "not(contains(concat(';', $g_WakeupConfFctList), concat(';', $_wuFct, ';')))"!][!VAR "g_WakeupConfFctList" = "concat($g_WakeupConfFctList, $_wuFct, ';')"!][!ENDIF!][!//
[!//
[!VAR "_gsUl" = "'LIN_SM'"!][!//
[!IF "node:exists(LinIfGotoSleepConfirmationUL)"!][!VAR "_gsUl" = "string(LinIfGotoSleepConfirmationUL)"!][!ENDIF!][!//
[!VAR "_gsFct" = "'LinSM_GotoSleepConfirmation'"!][!//
[!IF "$_gsUl != 'LIN_SM'"!][!VAR "g_LinSmOnlyUL" = "'false'"!][!//
[!IF "node:exists(LinIfGotoSleepConfirmationFctUL) and string(LinIfGotoSleepConfirmationFctUL) != ''"!][!VAR "_gsFct" = "string(LinIfGotoSleepConfirmationFctUL)"!][!ELSE!][!VAR "_gsFct" = "'CDD_GotoSleepConfirmation'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "not(contains(concat(';', $g_GotoSleepConfFctList), concat(';', $_gsFct, ';')))"!][!VAR "g_GotoSleepConfFctList" = "concat($g_GotoSleepConfFctList, $_gsFct, ';')"!][!ENDIF!][!//
[!//
[!VAR "_srUl" = "'LIN_SM'"!][!//
[!IF "node:exists(LinIfScheduleRequestConfirmationUL) and string(LinIfScheduleRequestConfirmationUL) != ''"!][!VAR "_srUl" = "string(LinIfScheduleRequestConfirmationUL)"!][!ENDIF!][!//
[!VAR "_srFct" = "'LinSM_ScheduleRequestConfirmation'"!][!//
[!IF "$_srUl != 'LIN_SM'"!][!VAR "g_LinSmOnlyUL" = "'false'"!][!//
[!IF "node:exists(LinIfScheduleRequestConfirmationFctUL) and string(LinIfScheduleRequestConfirmationFctUL) != ''"!][!VAR "_srFct" = "string(LinIfScheduleRequestConfirmationFctUL)"!][!ELSE!][!VAR "_srFct" = "'CDD_ScheduleRequestConfirmation'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "not(contains(concat(';', $g_SchedReqConfFctList), concat(';', $_srFct, ';')))"!][!VAR "g_SchedReqConfFctList" = "concat($g_SchedReqConfFctList, $_srFct, ';')"!][!ENDIF!][!//
[!//
[!IF "$_isSlv = 'true'"!][!//
[!VAR "_gsiUl" = "'LIN_SM'"!][!//
[!IF "node:exists(LinIfGotoSleepIndicationUL) and string(LinIfGotoSleepIndicationUL) != ''"!][!VAR "_gsiUl" = "string(LinIfGotoSleepIndicationUL)"!][!ENDIF!][!//
[!VAR "_gsiFct" = "'LinSM_GotoSleepIndication'"!][!//
[!IF "$_gsiUl != 'LIN_SM'"!][!VAR "g_LinSmOnlyUL" = "'false'"!][!//
[!IF "node:exists(LinIfGotoSleepIndicationFctUL) and string(LinIfGotoSleepIndicationFctUL) != ''"!][!VAR "_gsiFct" = "string(LinIfGotoSleepIndicationFctUL)"!][!ELSE!][!VAR "_gsiFct" = "'CDD_GotoSleepIndication'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "not(contains(concat(';', $g_GotoSleepIndFctList), concat(';', $_gsiFct, ';')))"!][!VAR "g_GotoSleepIndFctList" = "concat($g_GotoSleepIndFctList, $_gsiFct, ';')"!][!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Slave NC service aggregation (LinIfCustomModelSlaveConfigGlobalCreator) */!][!//
[!IF "$_isSlv = 'true'"!][!//
[!VAR "_pv" = "string(LinIfNodeType/LinIfSlave/LinIfLinProtocolVersion)"!][!//
[!IF "$_pv != 'LIN13'"!][!//
[!IF "$g_NcOptReq = 'true'"!][!VAR "g_NcAssignNad" = "'true'"!][!ENDIF!][!//
[!IF "$g_NcOptReq = 'true' and ($_pv = 'LIN20' or $_pv = 'SAE_J2602_2012')"!][!VAR "g_NcLin20AssignFrameId" = "'true'"!][!ENDIF!][!//
[!IF "$_pv = 'LIN21' or $_pv = 'LIN22' or $_pv = 'ISO17987'"!][!VAR "g_NcAssignFrameIdRange" = "'true'"!][!ENDIF!][!//
[!IF "$g_SaveCfgCallout != '' and ($_pv = 'LIN21' or $_pv = 'LIN22' or $_pv = 'ISO17987')"!][!VAR "g_NcSaveCfg" = "'true'"!][!ENDIF!][!//
[!VAR "g_NcRbi0" = "'true'"!][!//
[!IF "$g_RbiSerial = 'true'"!][!VAR "g_NcRbi1" = "'true'"!][!ENDIF!][!//
[!IF "$_pv = 'ISO17987'"!][!VAR "g_NcRbi2" = "'true'"!][!ENDIF!][!//
[!IF "$g_RbiUserDef = 'true'"!][!VAR "g_NcRbi3263" = "'true'"!][!ENDIF!][!//
[!IF "$g_DataDump = 'true'"!][!VAR "g_NcDataDump" = "'true'"!][!ENDIF!][!//
[!IF "$g_AutoAddr = 'true'"!][!VAR "g_NcAutoAddr" = "'true'"!][!ENDIF!][!//
[!IF "$g_IsPostBuildLoadable = 'true'"!][!//
[!VAR "g_NcRbi3" = "'true'"!][!//
[!ELSEIF "node:exists(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfReadByIdDatabaseVersionSupported)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfReadByIdDatabaseVersionSupported)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "g_NcRbi3" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$_pv = 'SAE_J2602_2012'"!][!VAR "g_SlaveJ2602Sup" = "'true'"!][!ENDIF!][!//
[!IF "$_pv = 'LIN13' or $_pv = 'LIN20' or $_pv = 'SAE_J2602_2012'"!][!VAR "g_AllAssignFrameIdRange" = "'false'"!][!VAR "g_AllSaveCfg" = "'false'"!][!ENDIF!][!//
[!IF "$_pv != 'LIN20' and $_pv != 'SAE_J2602_2012'"!][!VAR "g_AllLin20AssignFrameId" = "'false'"!][!ENDIF!][!//
[!IF "$_pv = 'LIN13'"!][!VAR "g_AllAssignNad" = "'false'"!][!VAR "g_AllRbi0" = "'false'"!][!ENDIF!][!//
[!IF "$_pv != 'ISO17987'"!][!VAR "g_AllRbi2" = "'false'"!][!ENDIF!][!//
[!IF "$_pv != 'SAE_J2602_2012'"!][!VAR "g_AllJ2602" = "'false'"!][!ENDIF!][!//
[!IF "count(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal/*) > 1 or count(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal) > 1"!][!//
[!VAR "g_MultiRespErr" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Frame scan within channel */!][!//
[!LOOP "LinIfFrame/*"!][!//
[!VAR "_ft" = "string(LinIfFrameType)"!][!//
[!IF "$_ft != 'MRF' and $_ft != 'SRF'"!][!VAR "g_OnlyDiagFrames" = "'false'"!][!ENDIF!][!//
[!IF "$_ft = 'EVENT_TRIGGERED'"!][!//
[!IF "$_isSlv = 'true'"!][!VAR "g_EvtSlaveSup" = "'true'"!][!ELSE!][!VAR "g_EvtMasterSup" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!CALL "LinIf_FrameHasTxPduVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxPduId)"!][!//
[!VAR "_txId" = "num:i(LinIfPduDirection/LinIfTxPdu/LinIfTxPduId)"!][!//
[!IF "$_txId > $g_MaxTxPduId"!][!VAR "g_MaxTxPduId" = "$_txId"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_txUl" = "'PDUR'"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfUserTxUL)"!][!VAR "_txUl" = "string(LinIfPduDirection/LinIfTxPdu/LinIfUserTxUL)"!][!ENDIF!][!//
[!IF "$_txUl != 'PDUR'"!][!VAR "g_PduROnlyUL" = "'false'"!][!ENDIF!][!//
[!IF "$_ft = 'UNCONDITIONAL'"!][!//
[!VAR "_tcf" = "'PduR_LinIfTxConfirmation'"!][!//
[!VAR "_ttf" = "'PduR_LinIfTriggerTransmit'"!][!//
[!IF "$_txUl = 'CDD'"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxConfirmationUL) and string(LinIfPduDirection/LinIfTxPdu/LinIfTxConfirmationUL) != ''"!][!VAR "_tcf" = "string(LinIfPduDirection/LinIfTxPdu/LinIfTxConfirmationUL)"!][!ELSE!][!VAR "_tcf" = "'CDD_LinIfTxConfirmation'"!][!ENDIF!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxTriggerTransmitUL) and string(LinIfPduDirection/LinIfTxPdu/LinIfTxTriggerTransmitUL) != ''"!][!VAR "_ttf" = "string(LinIfPduDirection/LinIfTxPdu/LinIfTxTriggerTransmitUL)"!][!ELSE!][!VAR "_ttf" = "'CDD_LinIfTriggerTransmit'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "not(contains(concat(';', $g_TxConfFctList), concat(';', $_tcf, ';')))"!][!VAR "g_TxConfFctList" = "concat($g_TxConfFctList, $_tcf, ';')"!][!ENDIF!][!//
[!IF "not(contains(concat(';', $g_TxTriggerFctList), concat(';', $_ttf, ';')))"!][!VAR "g_TxTriggerFctList" = "concat($g_TxTriggerFctList, $_ttf, ';')"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!CALL "LinIf_FrameHasRxPduVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
[!VAR "_rxUl" = "'PDUR'"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfRxPdu/LinIfUserRxIndicationUL)"!][!VAR "_rxUl" = "string(LinIfPduDirection/LinIfRxPdu/LinIfUserRxIndicationUL)"!][!ENDIF!][!//
[!IF "$_rxUl != 'PDUR'"!][!VAR "g_PduROnlyUL" = "'false'"!][!ENDIF!][!//
[!IF "$_ft = 'UNCONDITIONAL'"!][!//
[!VAR "_rif" = "'PduR_LinIfRxIndication'"!][!//
[!IF "$_rxUl = 'CDD'"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfRxPdu/LinIfRxIndicationUL) and string(LinIfPduDirection/LinIfRxPdu/LinIfRxIndicationUL) != ''"!][!VAR "_rif" = "string(LinIfPduDirection/LinIfRxPdu/LinIfRxIndicationUL)"!][!ELSE!][!VAR "_rif" = "'CDD_LinIfRxIndication'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "not(contains(concat(';', $g_RxIndFctList), concat(';', $_rif, ';')))"!][!VAR "g_RxIndFctList" = "concat($g_RxIndFctList, $_rif, ';')"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!//
[!/* Derived NodeType flags */!][!//
[!VAR "g_HasMaster" = "'false'"!][!IF "$g_NumMaster > 0"!][!VAR "g_HasMaster" = "'true'"!][!ENDIF!][!//
[!VAR "g_HasSlave" = "'false'"!][!IF "$g_NumSlave > 0"!][!VAR "g_HasSlave" = "'true'"!][!ENDIF!][!//
[!VAR "g_IsMasterOnly" = "'false'"!][!IF "$g_HasMaster = 'true' and $g_HasSlave = 'false'"!][!VAR "g_IsMasterOnly" = "'true'"!][!ENDIF!][!//
[!VAR "g_IsSlaveOnly" = "'false'"!][!IF "$g_HasSlave = 'true' and $g_HasMaster = 'false'"!][!VAR "g_IsSlaveOnly" = "'true'"!][!ENDIF!][!//
[!VAR "g_EvtMasterOn" = "'false'"!][!IF "$g_EvtFrameSupported = 'true' and $g_EvtMasterSup = 'true'"!][!VAR "g_EvtMasterOn" = "'true'"!][!ENDIF!][!//
[!VAR "g_EvtSlaveOn" = "'false'"!][!IF "$g_EvtFrameSupported = 'true' and $g_EvtSlaveSup = 'true'"!][!VAR "g_EvtSlaveOn" = "'true'"!][!ENDIF!][!//
[!VAR "g_EvtAnyOn" = "'false'"!][!IF "$g_EvtMasterOn = 'true' or $g_EvtSlaveOn = 'true'"!][!VAR "g_EvtAnyOn" = "'true'"!][!ENDIF!][!//
[!VAR "g_RespErrCalloutOn" = "'false'"!][!IF "$g_RespErrCallout != ''"!][!VAR "g_RespErrCalloutOn" = "'true'"!][!ENDIF!][!//
[!VAR "g_SaveCfgCalloutOn" = "'false'"!][!IF "$g_SaveCfgCallout != ''"!][!VAR "g_SaveCfgCalloutOn" = "'true'"!][!ENDIF!][!//
[!//
[!/* NC derived flags */!][!//
[!VAR "g_NcGeneral" = "'false'"!][!//
[!IF "$g_NcAssignNad = 'true' or $g_NcAssignFrameIdRange = 'true' or $g_NcSaveCfg = 'true' or $g_NcRbi0 = 'true' or $g_NcRbi2 = 'true' or $g_NcRbi3 = 'true' or $g_NcLin20AssignFrameId = 'true'"!][!//
[!VAR "g_NcGeneral" = "'true'"!][!//
[!ENDIF!][!//
[!VAR "g_NcAssignFrameIdRangeAll" = "'false'"!][!IF "$g_NcAssignFrameIdRange = 'true' and $g_AllAssignFrameIdRange = 'true'"!][!VAR "g_NcAssignFrameIdRangeAll" = "'true'"!][!ENDIF!][!//
[!VAR "g_NcSaveCfgAll" = "'false'"!][!IF "$g_NcSaveCfg = 'true' and $g_AllSaveCfg = 'true'"!][!VAR "g_NcSaveCfgAll" = "'true'"!][!ENDIF!][!//
[!VAR "g_NcLin20AssignFrameIdAll" = "'false'"!][!IF "$g_NcLin20AssignFrameId = 'true' and $g_AllLin20AssignFrameId = 'true'"!][!VAR "g_NcLin20AssignFrameIdAll" = "'true'"!][!ENDIF!][!//
[!VAR "g_SlaveJ2602All" = "'false'"!][!IF "$g_SlaveJ2602Sup = 'true' and $g_AllJ2602 = 'true'"!][!VAR "g_SlaveJ2602All" = "'true'"!][!ENDIF!][!//
[!//
[!/* Check if any driver instance is Slave-only when MultipleDrivers=true */!][!//
[!IF "$g_MultipleDrivers = 'true' and $g_IsSlaveOnly = 'false'"!][!//
[!LOOP "text:split($g_DrvNamesList, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_chkDrv" = "string(.)"!][!//
[!VAR "_drvHasMaster" = "'false'"!][!//
[!LOOP "as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*"!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!IF "$g_LinChDrvName = $_chkDrv"!][!//
[!CALL "LinIf_IsMasterChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "_drvHasMaster" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_drvHasMaster = 'false'"!][!VAR "g_DrvDummyMasterReq" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* Check ComM total channels overall */!][!//
[!VAR "g_NumComMChannels" = "num:i($g_MaxComMChId + 1)"!][!//
[!IF "node:exists(as:modconf('ComM')[1])"!][!//
[!LOOP "as:modconf('ComM')[1]/ComMConfigSet/ComMChannel/*"!][!//
[!VAR "_cmId" = "num:i(ComMChannelId)"!][!//
[!IF "$_cmId >= $g_NumComMChannels"!][!VAR "g_NumComMChannels" = "num:i($_cmId + 1)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_NumComMChannels < 1"!][!VAR "g_NumComMChannels" = "num:i(1)"!][!ENDIF!][!//
[!//
[!/* Check PduR references to LinIf for OnlyDiagFrames and PduRTriggerTransmit */!][!//
[!VAR "g_PduRTriggerTxEnabled" = "'true'"!][!//
[!IF "node:exists(as:modconf('PduR')[1])"!][!//
[!VAR "_pdurRefLinIf" = "'false'"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRBswModules/*"!][!//
[!IF "node:name(.) = 'LinIf' or (node:exists(PduRBswModuleRef) and contains(string(PduRBswModuleRef), '/LinIf'))"!][!//
[!VAR "_pdurRefLinIf" = "'true'"!][!//
[!IF "node:exists(PduRTriggerTransmit)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(PduRTriggerTransmit)", "default"="'true'"!][!//
[!VAR "g_PduRTriggerTxEnabled" = "$g_Ret"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$g_OnlyDiagFrames = 'true' and $_pdurRefLinIf = 'true'"!][!VAR "g_OnlyDiagFrames" = "'false'"!][!ENDIF!][!//
[!ENDIF!][!//
[!//
[!VAR "g_UncTxFrmTotalNumber" = "num:i($g_MaxTxPduId + 1)"!][!//
[!//
[!/* General platform defines (from vSet + EcuC) */!][!//
[!VAR "g_DummyStmt" = "'true'"!][!//
[!VAR "g_DummyStmtExpr" = "'(v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */'"!][!//
[!VAR "g_DummyStmtConstExpr" = "'(void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */'"!][!//
[!VAR "g_BitOrderDefine" = "'LINIF_CPUTYPE_BITORDER_LSB2MSB'"!][!//
[!IF "node:exists(as:modconf('vSet')[1])"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)"!][!//
[!VAR "_dsk" = "string(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)"!][!//
[!IF "$_dsk = 'None'"!][!//
[!VAR "g_DummyStmt" = "'false'"!][!//
[!VAR "g_DummyStmtExpr" = "''"!][!//
[!VAR "g_DummyStmtConstExpr" = "''"!][!//
[!ELSEIF "$_dsk = 'VoidCast'"!][!//
[!VAR "g_DummyStmtExpr" = "'(void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder)"!][!//
[!IF "string(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder) = 'MSB_to_LSB'"!][!//
[!VAR "g_BitOrderDefine" = "'LINIF_CPUTYPE_BITORDER_MSB2LSB'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "g_AtomicBitAccess" = "'STD_OFF'"!][!//
[!VAR "g_AtomicVarAccess" = "'32u'"!][!//
[!IF "node:exists(as:modconf('EcuC')[1])"!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "g_AtomicBitAccess" = "'STD_ON'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)"!][!//
[!VAR "_ava" = "string(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)"!][!//
[!IF "contains($_ava, '8')"!][!VAR "g_AtomicVarAccess" = "'8u'"!][!//
[!ELSEIF "contains($_ava, '16')"!][!VAR "g_AtomicVarAccess" = "'16u'"!][!//
[!ELSE!][!VAR "g_AtomicVarAccess" = "'32u'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Pass 2: Build ordered FrameList keys so Slave RespErr & Master Entry can look up exact global frame indices */!][!//
[!/* Format per frame entry (separated by ';'):                                                                    */!][!//
[!/* chIdx~chName~frameName~globalIdx~txPduSnOrDash~frameType~pid~len~cs~dir~ulPduId~frameKind~j2602Ticks~ulIdx    */!][!//
[!VAR "g_AllFrameKeys" = "''"!][!//
[!VAR "g_FrameCount" = "num:i(0)"!][!//
[!VAR "g_FixedSduCount" = "num:i(0)"!][!//
[!VAR "g_FixedSduKeys" = "''"!][!//
[!VAR "g_CfgPidCount" = "num:i(0)"!][!//
[!VAR "g_CfgPidKeys" = "''"!][!//
[!VAR "g_MsgIdCount" = "num:i(0)"!][!//
[!VAR "g_MsgIdKeys" = "''"!][!//
[!VAR "g_ChFrameRanges" = "''"!][!//
[!VAR "g_ChCfgPidRanges" = "''"!][!//
[!VAR "g_ChMsgIdRanges" = "''"!][!//
[!VAR "g_ChFldRanges" = "''"!][!//
[!VAR "g_FldCount" = "num:i(0)"!][!//
[!VAR "g_FldKeys" = "''"!][!//
[!//
[!/* Build FrameList, FrameLengthDelayList, ConfiguredPIDTable, MessageIdList in exact Java order */!][!//
[!VAR "_chIdx" = "num:i(0)"!][!//
[!LOOP "node:order(LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_chSn" = "node:name(.)"!][!//
[!VAR "_chPath" = "node:path(.)"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!VAR "_isSlv" = "$g_Ret"!][!//
[!VAR "_tbMs" = "num:i(round(number(LinIfClusterTimeBase) * 1000.0))"!][!//
[!IF "$_tbMs < 1"!][!VAR "_tbMs" = "num:i(1)"!][!ENDIF!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!VAR "_baud" = "$g_LinChBaud"!][!//
[!VAR "_jitMs" = "0.0"!][!//
[!IF "$_isSlv = 'false' and node:exists(LinIfNodeType/LinIfMaster/LinIfJitter)"!][!//
[!VAR "_jitMs" = "number(LinIfNodeType/LinIfMaster/LinIfJitter) * 1000.0"!][!//
[!ENDIF!][!//
[!VAR "_fStart" = "$g_FrameCount"!][!//
[!//
[!IF "$_isSlv = 'false'"!][!//
[!/* Master channel frame order: UNC Tx -> UNC Rx -> UNC S2S -> MRF -> SRF -> SPORADIC -> EVENT_TRIGGERED -> fixed */!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'UNCONDITIONAL'"!][!CALL "LinIf_FrameHasTxPduVar"!][!IF "$g_Ret = 'true'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'UNCONDITIONAL'"!][!CALL "LinIf_FrameHasRxPduVar"!][!IF "$g_Ret = 'true'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'UNCONDITIONAL'"!][!CALL "LinIf_FrameHasS2SPduVar"!][!IF "$g_Ret = 'true'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'MRF'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'SRF'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'SPORADIC'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'EVENT_TRIGGERED'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDLOOP!][!//
[!//
[!/* FrameLengthDelayList for Master channel (n=1..8) */!][!//
[!IF "$g_J2602RespTol = 'false'"!][!//
[!VAR "_fldStart" = "$g_FldCount"!][!//
[!FOR "_n" = "1" TO "8"!][!//
[!VAR "_bits" = "number(($_n * 10 + 44) * 1.4)"!][!//
[!VAR "_durMs" = "($_bits * 1000.0 div number($_baud)) + number($_jitMs)"!][!//
[!CALL "LinIf_CeilFloatVar", "val"="$_durMs div number($_tbMs)"!][!//
[!VAR "g_FldKeys" = "concat($g_FldKeys, $_chSn, '~', $g_Ret, '~', $_baud, ';')"!][!//
[!VAR "g_FldCount" = "num:i($g_FldCount + 1)"!][!//
[!ENDFOR!][!//
[!VAR "g_ChFldRanges" = "concat($g_ChFldRanges, $_chIdx, ':', $_fldStart, ':', $g_FldCount, ';')"!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!/* Slave channel frame order: configurable (UNC/EVT sorted by MessageId for LIN20 or FrameIndex otherwise) -> SPORADIC -> MRF -> SRF -> fixed */!][!//
[!VAR "_pv" = "string(LinIfNodeType/LinIfSlave/LinIfLinProtocolVersion)"!][!//
[!VAR "_sortKey" = "'LinIfFrameIndex'"!][!//
[!IF "$_pv = 'LIN20'"!][!VAR "_sortKey" = "'LinIfMessageId'"!][!ENDIF!][!//
[!VAR "_cpStart" = "$g_CfgPidCount"!][!//
[!VAR "_miStart" = "$g_MsgIdCount"!][!//
[!LOOP "node:order(LinIfFrame/*[string(LinIfFrameType) = 'UNCONDITIONAL' or string(LinIfFrameType) = 'EVENT_TRIGGERED'], $_sortKey)"!][!//
[!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!//
[!VAR "g_CfgPidKeys" = "concat($g_CfgPidKeys, $_chSn, '~', node:name(.), ';')"!][!//
[!VAR "g_CfgPidCount" = "num:i($g_CfgPidCount + 1)"!][!//
[!IF "$g_NcLin20AssignFrameId = 'true'"!][!//
[!VAR "_mid" = "'65535'"!][!//
[!IF "node:exists(LinIfMessageId)"!][!VAR "_mid" = "string(num:i(LinIfMessageId))"!][!ENDIF!][!//
[!VAR "g_MsgIdKeys" = "concat($g_MsgIdKeys, $_chSn, '~', node:name(.), '~', $_mid, ';')"!][!//
[!VAR "g_MsgIdCount" = "num:i($g_MsgIdCount + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_ChCfgPidRanges" = "concat($g_ChCfgPidRanges, $_chIdx, ':', $_cpStart, ':', $g_CfgPidCount, ';')"!][!//
[!VAR "g_ChMsgIdRanges" = "concat($g_ChMsgIdRanges, $_chIdx, ':', $_miStart, ':', $g_MsgIdCount, ';')"!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'SPORADIC'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'MRF'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'SRF'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'false'"!][!ENDIF!][!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* Fixed frames in exact Java order */!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'ASSIGN'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'true'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'ASSIGN_FRAME_ID_RANGE'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'true'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'ASSIGN_NAD'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'true'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'UNASSIGN'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'true'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'CONDITIONAL'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'true'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'FREE'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'true'"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "LinIfFrame/*"!][!IF "string(LinIfFrameType) = 'SAVE_CONFIGURATION'"!][!CALL "LinIf_AppendFrame", "chIdx"="$_chIdx", "chName"="$_chSn", "isSlv"="$_isSlv", "chPath"="$_chPath", "timeBaseMs"="$_tbMs", "baudRate"="$_baud", "jitterMs"="$_jitMs", "hdrTol"="48", "rspTolTx"="40", "isFixed"="'true'"!][!ENDIF!][!ENDLOOP!][!//
[!//
[!VAR "g_ChFrameRanges" = "concat($g_ChFrameRanges, $_chIdx, ':', $_fStart, ':', $g_FrameCount, ';')"!][!//
[!VAR "_chIdx" = "num:i($_chIdx + 1)"!][!//
[!ENDLOOP!][!//
[!//
[!/* Pass 3: Build ScheduleTableList, ScheduleTableListInd, Entry */!][!//
[!VAR "g_SchedCount" = "num:i(0)"!][!//
[!VAR "g_SchedHasInvalid" = "'false'"!][!//
[!VAR "g_SchedKeys" = "''"!][!//  chName~schedName~nEntries~resumePos~runMode~eStart~eEnd~isInvalid
[!VAR "g_SchedIndCount" = "num:i(0)"!][!//
[!VAR "g_SchedIndKeys" = "''"!][!//  chName~schedListIdx
[!VAR "g_ChSchedIndRanges" = "''"!][!//
[!VAR "g_EntryCount" = "num:i(0)"!][!//
[!VAR "g_EntryKeys" = "''"!][!//  chName~schedName~frameName~delayTicks~frameListIdx
[!//
[!VAR "_chIdx" = "num:i(0)"!][!//
[!LOOP "node:order(LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_chSn" = "node:name(.)"!][!//
[!VAR "_tbMs" = "num:i(round(number(LinIfClusterTimeBase) * 1000.0))"!][!//
[!IF "$_tbMs < 1"!][!VAR "_tbMs" = "num:i(1)"!][!ENDIF!][!//
[!VAR "_siStart" = "$g_SchedIndCount"!][!//
[!VAR "_expectedIdx" = "num:i(0)"!][!//
[!LOOP "node:order(LinIfScheduleTable/*, 'LinIfScheduleTableIndex')"!][!//
[!VAR "_stSn" = "node:name(.)"!][!//
[!VAR "_stIdx" = "num:i(LinIfScheduleTableIndex)"!][!//
[!/* Fill gaps with invalid schedule rows (LinIfComStackLibMaster.buildScheduleTableList) */!][!//
[!IF "$_expectedIdx < $_stIdx"!][!//
[!FOR "_gap" = "$_expectedIdx" TO "num:i($_stIdx - 1)"!][!//
[!VAR "g_SchedHasInvalid" = "'true'"!][!//
[!VAR "g_SchedKeys" = "concat($g_SchedKeys, $_chSn, '~INVALID~0~0~0~NO~NO~true;')"!][!//
[!VAR "g_SchedCount" = "num:i($g_SchedCount + 1)"!][!//
[!VAR "_expectedIdx" = "num:i($_expectedIdx + 1)"!][!//
[!ENDFOR!][!//
[!ENDIF!][!//
[!IF "$_stIdx = 0"!][!//
[!VAR "_nEnt" = "num:i(0)"!][!//
[!VAR "_resPos" = "num:i(0)"!][!//
[!VAR "_runMode" = "num:i(0)"!][!//
[!VAR "_eStart" = "'NO'"!][!//
[!VAR "_eEnd" = "'NO'"!][!//
[!ELSE!][!//
[!VAR "_eStartNum" = "$g_EntryCount"!][!//
[!VAR "_nEnt" = "num:i(0)"!][!//
[!LOOP "node:order(LinIfEntry/*, 'LinIfEntryIndex')"!][!//
[!VAR "_dTicks" = "num:i(round(number(LinIfDelay) * 1000.0 div number($_tbMs)))"!][!//
[!VAR "_frRefVal" = "string(LinIfFrameRef)"!][!//
[!IF "count(LinIfFrameRef/*) > 0"!][!VAR "_frRefVal" = "string(LinIfFrameRef/*[1])"!][!ENDIF!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$_frRefVal"!][!//
[!VAR "_frSn" = "$g_Ret"!][!//
[!/* Look up global frame index for (chName, frSn) */!][!//
[!VAR "_fGIdx" = "num:i(0)"!][!//
[!LOOP "text:split($g_AllFrameKeys, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_fk" = "string(.)"!][!//
[!IF "text:split($_fk, '~')[2] = $_chSn and text:split($_fk, '~')[3] = $_frSn"!][!//
[!VAR "_fGIdx" = "num:i(text:split($_fk, '~')[4])"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_EntryKeys" = "concat($g_EntryKeys, $_chSn, '~', $_stSn, '~', $_frSn, '~', $_dTicks, '~', $_fGIdx, ';')"!][!//
[!VAR "g_EntryCount" = "num:i($g_EntryCount + 1)"!][!//
[!VAR "_nEnt" = "num:i($_nEnt + 1)"!][!//
[!ENDLOOP!][!//
[!IF "$_nEnt > 0"!][!//
[!VAR "_eStart" = "string($_eStartNum)"!][!//
[!VAR "_eEnd" = "string($g_EntryCount)"!][!//
[!ELSE!][!//
[!VAR "_eStart" = "'NO'"!][!//
[!VAR "_eEnd" = "'NO'"!][!//
[!ENDIF!][!//
[!VAR "_resPos" = "num:i(0)"!][!IF "node:exists(LinIfResumePosition) and string(LinIfResumePosition) = 'START_FROM_BEGINNING'"!][!VAR "_resPos" = "num:i(1)"!][!ENDIF!][!//
[!VAR "_runMode" = "num:i(0)"!][!IF "node:exists(LinIfRunMode) and string(LinIfRunMode) = 'RUN_ONCE'"!][!VAR "_runMode" = "num:i(1)"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "g_SchedIndKeys" = "concat($g_SchedIndKeys, $_chSn, '~', $g_SchedCount, ';')"!][!//
[!VAR "g_SchedIndCount" = "num:i($g_SchedIndCount + 1)"!][!//
[!VAR "g_SchedKeys" = "concat($g_SchedKeys, $_chSn, '~', $_stSn, '~', $_nEnt, '~', $_resPos, '~', $_runMode, '~', $_eStart, '~', $_eEnd, '~false;')"!][!//
[!VAR "g_SchedCount" = "num:i($g_SchedCount + 1)"!][!//
[!VAR "_expectedIdx" = "num:i($_expectedIdx + 1)"!][!//
[!ENDLOOP!][!//
[!IF "$g_SchedIndCount > $_siStart"!][!//
[!VAR "g_ChSchedIndRanges" = "concat($g_ChSchedIndRanges, $_chIdx, ':', $_siStart, ':', $g_SchedIndCount, ';')"!][!//
[!ELSE!][!//
[!VAR "g_ChSchedIndRanges" = "concat($g_ChSchedIndRanges, $_chIdx, ':NO:NO;')"!][!//
[!ENDIF!][!//
[!VAR "_chIdx" = "num:i($_chIdx + 1)"!][!//
[!ENDLOOP!][!//
[!//
[!/* Pass 4: Build Master Event-Triggered & Sporadic Frame Tables */!][!//
[!VAR "g_EvtInfoCount" = "num:i(0)"!][!//
[!VAR "g_EvtInfoKeys" = "''"!][!//  chName~evtFrName~evtFrGIdx~collSchedIdx~uStart~uEnd
[!VAR "g_EvtUncCount" = "num:i(0)"!][!//
[!VAR "g_EvtUncKeys" = "''"!][!//  evtFrName~uncFrName~uncPid~uncGIdx
[!VAR "g_ChEvtRanges" = "''"!][!//
[!//
[!VAR "g_SporSlotCount" = "num:i(0)"!][!//
[!VAR "g_SporSlotKeys" = "''"!][!//  chName~sporFrName~sporFrGIdx~uncCnt~pStart~pEnd
[!VAR "g_SporUncCount" = "num:i(0)"!][!//
[!VAR "g_SporUncKeys" = "''"!][!//  chName~uncFrName~uncGIdx~byteMsk~bitMsk~txPduId~prio
[!VAR "g_SporByPrioCount" = "num:i(0)"!][!//
[!VAR "g_SporByPrioKeys" = "''"!][!//  chName~sporFrName~uncFrName~sporUncIdx~prio
[!VAR "g_SporByHndCount" = "num:i(0)"!][!//
[!VAR "g_SporByHndKeys" = "''"!][!//  chName~uncFrName~sporUncIdx~uncGIdx
[!VAR "g_ChSporSlotRanges" = "''"!][!//
[!VAR "g_ChSporHndRanges" = "''"!][!//
[!VAR "_sporByte" = "num:i(0)"!][!//
[!VAR "_sporBit" = "num:i(1)"!][!//
[!//
[!IF "$g_EvtMasterOn = 'true' or $g_SporadicSupported = 'true'"!][!//
[!VAR "_chIdx" = "num:i(0)"!][!//
[!LOOP "node:order(LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_chSn" = "node:name(.)"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!VAR "_isSlv" = "$g_Ret"!][!//
[!//
[!/* Master EvtFrames */!][!//
[!VAR "_eiStart" = "$g_EvtInfoCount"!][!//
[!IF "$_isSlv = 'false' and $g_EvtMasterOn = 'true'"!][!//
[!LOOP "LinIfScheduleTable/*"!][!//
[!LOOP "LinIfEntry/*"!][!//
[!IF "node:exists(LinIfCollisionResolvingRef) and string(LinIfCollisionResolvingRef) != ''"!][!//
[!VAR "_evtFrRefVal" = "string(LinIfFrameRef)"!][!//
[!IF "count(LinIfFrameRef/*) > 0"!][!VAR "_evtFrRefVal" = "string(LinIfFrameRef/*[1])"!][!ENDIF!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$_evtFrRefVal"!][!VAR "_evtFrSn" = "$g_Ret"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(LinIfCollisionResolvingRef)"!][!VAR "_crStSn" = "$g_Ret"!][!//
[!VAR "_evtGIdx" = "num:i(0)"!][!//
[!LOOP "text:split($g_AllFrameKeys, ';')"!][!//
[!IF ". != '' and text:split(., '~')[2] = $_chSn and text:split(., '~')[3] = $_evtFrSn"!][!VAR "_evtGIdx" = "num:i(text:split(., '~')[4])"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_crStIdx" = "num:i(0)"!][!//
[!VAR "_euStart" = "$g_EvtUncCount"!][!//
[!LOOP "as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*"!][!//
[!IF "node:name(.) = $_chSn"!][!//
[!LOOP "LinIfScheduleTable/*"!][!//
[!IF "node:name(.) = $_crStSn"!][!//
[!VAR "_crStIdx" = "num:i(LinIfScheduleTableIndex)"!][!//
[!LOOP "LinIfEntry/*"!][!//
[!VAR "_ufRefVal" = "string(LinIfFrameRef)"!][!//
[!IF "count(LinIfFrameRef/*) > 0"!][!VAR "_ufRefVal" = "string(LinIfFrameRef/*[1])"!][!ENDIF!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="$_ufRefVal"!][!VAR "_ufSn" = "$g_Ret"!][!//
[!VAR "_ufGIdx" = "num:i(0)"!][!VAR "_ufPid" = "num:i(0)"!][!//
[!LOOP "text:split($g_AllFrameKeys, ';')"!][!//
[!IF ". != '' and text:split(., '~')[2] = $_chSn and text:split(., '~')[3] = $_ufSn"!][!//
[!VAR "_ufGIdx" = "num:i(text:split(., '~')[4])"!][!VAR "_ufPid" = "num:i(text:split(., '~')[7])"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_EvtUncKeys" = "concat($g_EvtUncKeys, $_evtFrSn, '~', $_ufSn, '~', $_ufPid, '~', $_ufGIdx, ';')"!][!//
[!VAR "g_EvtUncCount" = "num:i($g_EvtUncCount + 1)"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_EvtInfoKeys" = "concat($g_EvtInfoKeys, $_chSn, '~', $_evtFrSn, '~', $_evtGIdx, '~', $_crStIdx, '~', $_euStart, '~', $g_EvtUncCount, ';')"!][!//
[!VAR "g_EvtInfoCount" = "num:i($g_EvtInfoCount + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_EvtInfoCount > $_eiStart"!][!VAR "g_ChEvtRanges" = "concat($g_ChEvtRanges, $_chIdx, ':', $_eiStart, ':', $g_EvtInfoCount, ';')"!][!ELSE!][!VAR "g_ChEvtRanges" = "concat($g_ChEvtRanges, $_chIdx, ':NO:NO;')"!][!ENDIF!][!//
[!//
[!/* Master SporadicFrames */!][!//
[!VAR "_ssStart" = "$g_SporSlotCount"!][!//
[!VAR "_shStart" = "$g_SporByHndCount"!][!//
[!VAR "_chSporSeen" = "''"!][!//
[!IF "$_isSlv = 'false' and $g_SporadicSupported = 'true'"!][!//
[!LOOP "LinIfFrame/*[string(LinIfFrameType) = 'SPORADIC']"!][!//
[!VAR "_spFrSn" = "node:name(.)"!][!//
[!VAR "_spGIdx" = "num:i(0)"!][!//
[!LOOP "text:split($g_AllFrameKeys, ';')"!][!//
[!IF ". != '' and text:split(., '~')[2] = $_chSn and text:split(., '~')[3] = $_spFrSn"!][!VAR "_spGIdx" = "num:i(text:split(., '~')[4])"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_spUncCnt" = "num:i(0)"!][!//
[!VAR "_spPrioStart" = "$g_SporByPrioCount"!][!//
[!LOOP "node:order(LinIfSubstitutionFrames/*, '-LinIfFramePriority')"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(LinIfSubstitutionFrameRef)"!][!VAR "_suSn" = "$g_Ret"!][!//
[!VAR "_suPrio" = "num:i(0)"!][!IF "node:exists(LinIfFramePriority)"!][!VAR "_suPrio" = "num:i(LinIfFramePriority)"!][!ENDIF!][!//
[!VAR "_suGIdx" = "num:i(0)"!][!//
[!LOOP "text:split($g_AllFrameKeys, ';')"!][!//
[!IF ". != '' and text:split(., '~')[2] = $_chSn and text:split(., '~')[3] = $_suSn"!][!VAR "_suGIdx" = "num:i(text:split(., '~')[4])"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_suTxId" = "num:i(0)"!][!//
[!LOOP "as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*"!][!//
[!IF "node:name(.) = $_chSn"!][!//
[!LOOP "LinIfFrame/*"!][!//
[!IF "node:name(.) = $_suSn and node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxPduId)"!][!//
[!VAR "_suTxId" = "num:i(LinIfPduDirection/LinIfTxPdu/LinIfTxPduId)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_suIdx" = "num:i(-1)"!][!//
[!IF "contains(concat(';', $_chSporSeen), concat(';', $_suSn, ':'))"!][!//
[!LOOP "text:split($_chSporSeen, ';')"!][!//
[!IF ". != '' and text:split(., ':')[1] = $_suSn"!][!VAR "_suIdx" = "num:i(text:split(., ':')[2])"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
[!VAR "_suIdx" = "$g_SporUncCount"!][!//
[!VAR "g_SporUncKeys" = "concat($g_SporUncKeys, $_chSn, '~', $_suSn, '~', $_suGIdx, '~', $_sporByte, '~', $_sporBit, '~', $_suTxId, '~', $_suPrio, ';')"!][!//
[!VAR "_chSporSeen" = "concat($_chSporSeen, $_suSn, ':', $_suIdx, ';')"!][!//
[!VAR "g_SporUncCount" = "num:i($g_SporUncCount + 1)"!][!//
[!VAR "g_SporByHndKeys" = "concat($g_SporByHndKeys, $_chSn, '~', $_suSn, '~', $_suIdx, '~', $_suGIdx, ';')"!][!//
[!VAR "g_SporByHndCount" = "num:i($g_SporByHndCount + 1)"!][!//
[!IF "$_sporBit = 128"!][!//
[!VAR "_sporBit" = "num:i(1)"!][!//
[!VAR "_sporByte" = "num:i($_sporByte + 1)"!][!//
[!ELSE!][!//
[!VAR "_sporBit" = "num:i($_sporBit * 2)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "g_SporByPrioKeys" = "concat($g_SporByPrioKeys, $_chSn, '~', $_spFrSn, '~', $_suSn, '~', $_suIdx, '~', $_suPrio, ';')"!][!//
[!VAR "g_SporByPrioCount" = "num:i($g_SporByPrioCount + 1)"!][!//
[!VAR "_spUncCnt" = "num:i($_spUncCnt + 1)"!][!//
[!ENDLOOP!][!//
[!VAR "g_SporSlotKeys" = "concat($g_SporSlotKeys, $_chSn, '~', $_spFrSn, '~', $_spGIdx, '~', $_spUncCnt, '~', $_spPrioStart, '~', $g_SporByPrioCount, ';')"!][!//
[!VAR "g_SporSlotCount" = "num:i($g_SporSlotCount + 1)"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_SporSlotCount > $_ssStart"!][!VAR "g_ChSporSlotRanges" = "concat($g_ChSporSlotRanges, $_chIdx, ':', $_ssStart, ':', $g_SporSlotCount, ';')"!][!ELSE!][!VAR "g_ChSporSlotRanges" = "concat($g_ChSporSlotRanges, $_chIdx, ':NO:NO;')"!][!ENDIF!][!//
[!IF "$g_SporByHndCount > $_shStart"!][!VAR "g_ChSporHndRanges" = "concat($g_ChSporHndRanges, $_chIdx, ':', $_shStart, ':', $g_SporByHndCount, ';')"!][!ELSE!][!VAR "g_ChSporHndRanges" = "concat($g_ChSporHndRanges, $_chIdx, ':NO:NO;')"!][!ENDIF!][!//
[!VAR "_chIdx" = "num:i($_chIdx + 1)"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "g_SporMaxBytes" = "num:i($_sporByte + 1)"!][!//
[!//
[!/* Pass 5: Build Slave Event-Triggered & RespErrStatusSignalList tables */!][!//
[!VAR "g_SlvEvtCount" = "num:i(0)"!][!//
[!VAR "g_SlvEvtKeys" = "''"!][!//  chName~evtFrName~uncFrName~evtPid~txPduId~uncGIdx
[!VAR "g_ChSlvEvtRanges" = "''"!][!//
[!VAR "g_MultiRespErrCount" = "num:i(0)"!][!//
[!VAR "g_MultiRespErrKeys" = "''"!][!//  chName~comSigSym~comSigId
[!VAR "g_ChMultiRespErrRanges" = "''"!][!//
[!IF "$g_HasSlave = 'true'"!][!//
[!VAR "_chIdx" = "num:i(0)"!][!//
[!LOOP "node:order(LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_chSn" = "node:name(.)"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!VAR "_isSlv" = "$g_Ret"!][!//
[!VAR "_seStart" = "$g_SlvEvtCount"!][!//
[!VAR "_mrStart" = "$g_MultiRespErrCount"!][!//
[!IF "$_isSlv = 'true'"!][!//
[!IF "$g_EvtSlaveOn = 'true'"!][!//
[!LOOP "LinIfFrame/*[string(LinIfFrameType) = 'EVENT_TRIGGERED']"!][!//
[!VAR "_efSn" = "node:name(.)"!][!//
[!VAR "_efPid" = "num:i(LinIfPid)"!][!//
[!IF "count(LinIfSubstitutionFrames/*) >= 1"!][!//
[!CALL "LinIf_ShortNameOfPath", "path"="string(LinIfSubstitutionFrames/*[1]/LinIfSubstitutionFrameRef)"!][!VAR "_euSn" = "$g_Ret"!][!//
[!VAR "_euGIdx" = "num:i(0)"!][!//
[!LOOP "text:split($g_AllFrameKeys, ';')"!][!//
[!IF ". != '' and text:split(., '~')[2] = $_chSn and text:split(., '~')[3] = $_euSn"!][!VAR "_euGIdx" = "num:i(text:split(., '~')[4])"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_euTxId" = "num:i(0)"!][!//
[!LOOP "as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*"!][!//
[!IF "node:name(.) = $_chSn"!][!//
[!LOOP "LinIfFrame/*"!][!//
[!IF "node:name(.) = $_euSn and node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxPduId)"!][!//
[!VAR "_euTxId" = "num:i(LinIfPduDirection/LinIfTxPdu/LinIfTxPduId)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_SlvEvtKeys" = "concat($g_SlvEvtKeys, $_chSn, '~', $_efSn, '~', $_euSn, '~', $_efPid, '~', $_euTxId, '~', $_euGIdx, ';')"!][!//
[!VAR "g_SlvEvtCount" = "num:i($g_SlvEvtCount + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_MultiRespErr = 'true'"!][!//
[!IF "count(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal/*) > 0"!][!//
[!LOOP "LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal/*"!][!//
[!IF "string(.) != ''"!][!//
[!CALL "LinIf_ResolveComSignal", "sigRefPath"="string(.)"!][!//
[!VAR "g_MultiRespErrKeys" = "concat($g_MultiRespErrKeys, $_chSn, '~', $g_ComSigSym, '~', $g_ComSigId, ';')"!][!//
[!VAR "g_MultiRespErrCount" = "num:i($g_MultiRespErrCount + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSEIF "count(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal) > 0 and string(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal) != ''"!][!//
[!LOOP "LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal"!][!//
[!IF "string(.) != ''"!][!//
[!CALL "LinIf_ResolveComSignal", "sigRefPath"="string(.)"!][!//
[!VAR "g_MultiRespErrKeys" = "concat($g_MultiRespErrKeys, $_chSn, '~', $g_ComSigSym, '~', $g_ComSigId, ';')"!][!//
[!VAR "g_MultiRespErrCount" = "num:i($g_MultiRespErrCount + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_SlvEvtCount > $_seStart"!][!VAR "g_ChSlvEvtRanges" = "concat($g_ChSlvEvtRanges, $_chIdx, ':', $_seStart, ':', $g_SlvEvtCount, ';')"!][!ELSE!][!VAR "g_ChSlvEvtRanges" = "concat($g_ChSlvEvtRanges, $_chIdx, ':NO:NO;')"!][!ENDIF!][!//
[!IF "$g_MultiRespErrCount > $_mrStart"!][!VAR "g_ChMultiRespErrRanges" = "concat($g_ChMultiRespErrRanges, $_chIdx, ':', $_mrStart, ':', $g_MultiRespErrCount, ';')"!][!ELSE!][!VAR "g_ChMultiRespErrRanges" = "concat($g_ChMultiRespErrRanges, $_chIdx, ':NO:NO;')"!][!ENDIF!][!//
[!VAR "_chIdx" = "num:i($_chIdx + 1)"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* Compute count helpers */!][!//
[!VAR "g_NumDrvInst" = "num:i(0)"!][!LOOP "text:split($g_DrvNamesList, ';')"!][!IF ". != ''"!][!VAR "g_NumDrvInst" = "num:i($g_NumDrvInst + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!VAR "g_NumTrcvInst" = "num:i(0)"!][!LOOP "text:split($g_TrcvList, ';')"!][!IF ". != ''"!][!VAR "g_NumTrcvInst" = "num:i($g_NumTrcvInst + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!VAR "g_NumRxIndFct" = "num:i(0)"!][!LOOP "text:split($g_RxIndFctList, ';')"!][!IF ". != ''"!][!VAR "g_NumRxIndFct" = "num:i($g_NumRxIndFct + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!VAR "g_NumTxConfFct" = "num:i(0)"!][!LOOP "text:split($g_TxConfFctList, ';')"!][!IF ". != ''"!][!VAR "g_NumTxConfFct" = "num:i($g_NumTxConfFct + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!VAR "g_NumTxTrigFct" = "num:i(0)"!][!LOOP "text:split($g_TxTriggerFctList, ';')"!][!IF ". != ''"!][!VAR "g_NumTxTrigFct" = "num:i($g_NumTxTrigFct + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!VAR "g_NumSchedReqFct" = "num:i(0)"!][!LOOP "text:split($g_SchedReqConfFctList, ';')"!][!IF ". != ''"!][!VAR "g_NumSchedReqFct" = "num:i($g_NumSchedReqFct + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!VAR "g_NumWakeupConfFct" = "num:i(0)"!][!LOOP "text:split($g_WakeupConfFctList, ';')"!][!IF ". != ''"!][!VAR "g_NumWakeupConfFct" = "num:i($g_NumWakeupConfFct + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!VAR "g_NumGotoSleepConfFct" = "num:i(0)"!][!LOOP "text:split($g_GotoSleepConfFctList, ';')"!][!IF ". != ''"!][!VAR "g_NumGotoSleepConfFct" = "num:i($g_NumGotoSleepConfFct + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!VAR "g_NumGotoSleepIndFct" = "num:i(0)"!][!LOOP "text:split($g_GotoSleepIndFctList, ';')"!][!IF ". != ''"!][!VAR "g_NumGotoSleepIndFct" = "num:i($g_NumGotoSleepIndFct + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!//
[!/* Compute LinDrvToLinIfChannel size */!][!//
[!VAR "g_LinDrvToLinIfSize" = "num:i($g_MaxLinChId + 1)"!][!//
[!VAR "g_CbkIdxToLinIfSize" = "num:i($g_MaxCbkChIdx + 1)"!][!//
[!//
[!/* Check whether FixedFrameSduList union indirection on FrameList is active */!][!//
[!VAR "g_HasFixedFrameUnion" = "'false'"!][!//
[!IF "$g_FixedSduCount > 0 or $g_EvtInfoCount > 0 or $g_SporSlotCount > 0"!][!//
[!VAR "g_HasFixedFrameUnion" = "'true'"!][!//
[!ENDIF!][!//
[!VAR "g_HasSlvEvtFrameInd" = "'false'"!][!//
[!IF "$g_SlvEvtCount > 0"!][!VAR "g_HasSlvEvtFrameInd" = "'true'"!][!ENDIF!][!//
[!VAR "g_HasFldTable" = "'false'"!][!//
[!IF "$g_J2602RespTol = 'false' and $g_FldCount > 0"!][!VAR "g_HasFldTable" = "'true'"!][!ENDIF!][!//
[!VAR "g_HasLinkData" = "'false'"!][!//
[!IF "$g_TrcvSupported = 'true' or $g_PduROnlyUL = 'false' or $g_LinSmOnlyUL = 'false'"!][!//
[!VAR "g_HasLinkData" = "'true'"!][!//
[!ENDIF!][!//
[!//
[!ENDSELECT!][!//
[!ENDMACRO!][!//
[!//
[!ENDIF!][!//
