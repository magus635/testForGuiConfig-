[!/* ============================================================================
 *  Cdd_Common.m — Shared utilities, cross-module resolvers & custom model
 *  Matches Vector Cdd_AsrCddCfg5 (Generator version 9.00.00)
 * ============================================================================ */!][!//
[!//
[!/* Convert boolean string to STD_ON / STD_OFF */!][!//
[!MACRO "Cdd_StdOnOff", "cond"!][!//
[!IF "$cond = 'true' or $cond = 'TRUE' or $cond = 'True' or $cond = '1'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Safe boolean parser returning 'true' / 'false' in $g_Ret */!][!//
[!MACRO "Cdd_BoolVal", "val", "default" = "'false'"!][!//
[!IF "$val = 'true' or $val = 'TRUE' or $val = 'True' or $val = '1'"!][!VAR "g_Ret" = "'true'"!][!//
[!ELSEIF "$val = 'false' or $val = 'FALSE' or $val = 'False' or $val = '0'"!][!VAR "g_Ret" = "'false'"!][!//
[!ELSE!][!VAR "g_Ret" = "$default"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Extract last segment of an AUTOSAR path (loop-safe in bsw-main) */!][!//
[!MACRO "Cdd_ShortNameOfPath", "path"!][!//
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
[!/* Right-pad text with spaces to total width (at least 1 space) */!][!//
[!MACRO "Cdd_Pad", "text", "width" = "70"!][!//
[!VAR "_p" = "string($text)"!][!//
[!VAR "_rem" = "num:i($width - string-length($_p))"!][!//
[!"$_p"!][!IF "$_rem > 0"!][!FOR "_pi" = "1" TO "$_rem"!] [!ENDFOR!][!ELSE!] [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Strip optional _Cbk.h suffix (case-insensitive check) -> $g_Ret */!][!//
[!MACRO "Cdd_StripCbkSuffix", "fname"!][!//
[!VAR "_fn" = "string($fname)"!][!//
[!VAR "_fl" = "text:tolower($_fn)"!][!//
[!IF "ends-with($_fl, '_cbk.h')"!][!//
[!VAR "g_Ret" = "substring($_fn, 1, string-length($_fn) - 6)"!][!//
[!ELSE!][!//
[!VAR "g_Ret" = "$_fn"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Standard file header matching Vector DaVinci format */!][!//
[!MACRO "Cdd_FileHeader", "fileName"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: [!"$fileName"!]
 *            Module: Cdd
 *         Generator: AUTOSAR BSW Configurator (EB Template - aligned with Cdd_AsrCddCfg5 9.00.00)
 *
 *********************************************************************************************************************/
[!ENDMACRO!][!//
[!//
[!/* Dynamically resolve $g_MsnUpper and exact mixed-case $g_Msn */!][!//
[!MACRO "Cdd_ResolveMsn"!][!//
[!VAR "g_Msn" = "''"!][!//
[!VAR "g_MsnUpper" = "''"!][!//
[!IF "string($module_name) != ''"!][!//
[!VAR "g_Msn" = "string($module_name)"!][!//
[!VAR "g_MsnUpper" = "text:toupper($g_Msn)"!][!//
[!ELSE!][!//
[!VAR "g_MsnUpper" = "'CDD'"!][!//
[!IF "string($header_guard) != ''"!][!//
[!VAR "_hg" = "string($header_guard)"!][!//
[!IF "ends-with($_hg, '_CFG_H')"!][!//
[!VAR "g_MsnUpper" = "substring($_hg, 1, string-length($_hg) - 6)"!][!//
[!ELSEIF "ends-with($_hg, '_CBK_H')"!][!//
[!VAR "g_MsnUpper" = "substring($_hg, 1, string-length($_hg) - 6)"!][!//
[!ELSEIF "ends-with($_hg, '_CDD_H')"!][!//
[!VAR "g_MsnUpper" = "substring($_hg, 1, string-length($_hg) - 6)"!][!//
[!ELSEIF "ends-with($_hg, '_H')"!][!//
[!VAR "g_MsnUpper" = "substring($_hg, 1, string-length($_hg) - 2)"!][!//
[!ELSE!][!//
[!VAR "g_MsnUpper" = "text:toupper($_hg)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!/* 1. Search PduR/PduRBswModules */!][!//
[!IF "$g_Msn = '' and node:exists(as:modconf('PduR')[1]/PduRBswModules)"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRBswModules/*"!][!//
[!IF "$g_Msn = ''"!][!//
[!IF "node:exists(PduRBswModuleRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(PduRBswModuleRef)"!][!//
[!IF "text:toupper($g_Ret) = $g_MsnUpper"!][!VAR "g_Msn" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_Msn = '' and text:toupper(as:name(.)) = $g_MsnUpper"!][!//
[!VAR "g_Msn" = "as:name(.)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* 2. Search SoAd/SoAdBswModules */!][!//
[!IF "$g_Msn = '' and node:exists(as:modconf('SoAd')[1]/SoAdBswModules)"!][!//
[!LOOP "as:modconf('SoAd')[1]/SoAdBswModules/*"!][!//
[!IF "$g_Msn = ''"!][!//
[!IF "node:exists(SoAdBswModuleRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(SoAdBswModuleRef)"!][!//
[!IF "text:toupper($g_Ret) = $g_MsnUpper"!][!VAR "g_Msn" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_Msn = '' and text:toupper(as:name(.)) = $g_MsnUpper"!][!//
[!VAR "g_Msn" = "as:name(.)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* 3. Search CanIf / LinIf / FrIf Cdd callback header files */!][!//
[!IF "$g_Msn = '' and node:exists(as:modconf('CanIf')[1]/CanIfPublicCfg/CanIfPublicCddHeaderFile)"!][!//
[!LOOP "as:modconf('CanIf')[1]/CanIfPublicCfg/CanIfPublicCddHeaderFile/*"!][!//
[!IF "$g_Msn = ''"!][!//
[!CALL "Cdd_StripCbkSuffix", "fname"="string(.)"!][!//
[!IF "text:toupper($g_Ret) = $g_MsnUpper"!][!VAR "g_Msn" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_Msn = '' and node:exists(as:modconf('LinIf')[1]/LinIfGeneral/LinIfPublicCddHeaderFile)"!][!//
[!LOOP "as:modconf('LinIf')[1]/LinIfGeneral/LinIfPublicCddHeaderFile/*"!][!//
[!IF "$g_Msn = ''"!][!//
[!CALL "Cdd_StripCbkSuffix", "fname"="string(.)"!][!//
[!IF "text:toupper($g_Ret) = $g_MsnUpper"!][!VAR "g_Msn" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_Msn = '' and node:exists(as:modconf('FrIf')[1]/FrIfGeneral/FrIfPublicCddHeaderFile)"!][!//
[!LOOP "as:modconf('FrIf')[1]/FrIfGeneral/FrIfPublicCddHeaderFile/*"!][!//
[!IF "$g_Msn = ''"!][!//
[!CALL "Cdd_StripCbkSuffix", "fname"="string(.)"!][!//
[!IF "text:toupper($g_Ret) = $g_MsnUpper"!][!VAR "g_Msn" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* 4. Fallback */!][!//
[!IF "$g_Msn = ''"!][!//
[!IF "$g_MsnUpper = 'CDD'"!][!VAR "g_Msn" = "'Cdd'"!][!ELSE!][!VAR "g_Msn" = "$g_MsnUpper"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Resolve vSet and EcuC platform defines (parameterized by $g_MsnUpper) */!][!//
[!MACRO "Cdd_ResolvePlatformDefines"!][!//
[!VAR "g_UseDummyStmt" = "'STD_ON'"!][!//
[!VAR "g_DummyStmtKind" = "'ASSIGN_TO_ITSELF'"!][!//
[!VAR "g_BitOrder" = "'LSB2MSB'"!][!//
[!VAR "g_AtomicBitAccess" = "'STD_OFF'"!][!//
[!VAR "g_AtomicVarAccess" = "'32u'"!][!//
[!VAR "g_ProcMacro" = "concat($g_MsnUpper, '_PROCESSOR_TONGXIN_THA6206')"!][!//
[!VAR "g_CompMacro" = "concat($g_MsnUpper, '_COMP_LLVMHIGHTEC')"!][!//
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
[!CALL "Cdd_BoolVal", "val"="string(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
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
[!/* Emit Vector ModuleSpecificDefines general block */!][!//
[!MACRO "Cdd_EmitGeneralDefines"!][!//
#ifndef [!"$g_MsnUpper"!]_USE_DUMMY_STATEMENT
#define [!"$g_MsnUpper"!]_USE_DUMMY_STATEMENT [!"$g_UseDummyStmt"!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef [!"$g_MsnUpper"!]_DUMMY_STATEMENT
[!IF "$g_DummyStmtKind = 'NONE'"!][!//
#define [!"$g_MsnUpper"!]_DUMMY_STATEMENT(v)  /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSEIF "$g_DummyStmtKind = 'VOID_CAST'"!][!//
#define [!"$g_MsnUpper"!]_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSE!][!//
#define [!"$g_MsnUpper"!]_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ENDIF!][!//
#endif
#ifndef [!"$g_MsnUpper"!]_DUMMY_STATEMENT_CONST
#define [!"$g_MsnUpper"!]_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef [!"$g_MsnUpper"!]_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define [!"$g_MsnUpper"!]_ATOMIC_BIT_ACCESS_IN_BITFIELD [!"$g_AtomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef [!"$g_MsnUpper"!]_ATOMIC_VARIABLE_ACCESS
#define [!"$g_MsnUpper"!]_ATOMIC_VARIABLE_ACCESS [!"$g_AtomicVarAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef [!"$g_ProcMacro"!]
#define [!"$g_ProcMacro"!]
#endif
#ifndef [!"$g_CompMacro"!]
#define [!"$g_CompMacro"!]
#endif
#ifndef [!"$g_MsnUpper"!]_GEN_GENERATOR_MSR
#define [!"$g_MsnUpper"!]_GEN_GENERATOR_MSR
#endif
#ifndef [!"$g_MsnUpper"!]_CPUTYPE_BITORDER_[!"$g_BitOrder"!]
#define [!"$g_MsnUpper"!]_CPUTYPE_BITORDER_[!"$g_BitOrder"!] /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT_PRECOMPILE
#define [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT_LINKTIME
#define [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT
#define [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT [!"$g_MsnUpper"!]_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef [!"$g_MsnUpper"!]_POSTBUILD_VARIANT_SUPPORT
#define [!"$g_MsnUpper"!]_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif
[!ENDMACRO!][!//
[!//
[!/* Emit a single HandleIdSnvGenerator handle-space block (col 70 padding) */!][!//
[!MACRO "Cdd_EmitSnvGroup", "spaceName", "briefDesc", "entries"!][!//
[!IF "$entries != ''"!][!//
/**
 * \defgroup [!"$g_Msn"!]HandleIds[!"$spaceName"!] Handle IDs of handle space [!"$spaceName"!].
 * \brief [!"$briefDesc"!]
 * \{
 */

/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "text:split($entries, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_snvMacro" = "text:split(., '~')[1]"!][!//
[!VAR "_snvVal" = "text:split(., '~')[2]"!][!//
[!CALL "Cdd_Pad", "text"="concat('#define ', $_snvMacro)", "width"="70"!][!"$_snvVal"!]u
[!ENDIF!][!//
[!ENDLOOP!][!//
/**\} */

[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Record valid callback function name (ignoring empty / NULL_PTR) */!][!//
[!MACRO "Cdd_ValidFnName", "fn"!][!//
[!VAR "_fnv" = "string($fn)"!][!//
[!IF "$_fnv != '' and $_fnv != 'NULL_PTR'"!][!VAR "g_Ret" = "$_fnv"!][!ELSE!][!VAR "g_Ret" = "''"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Initialize complete CddDataRep model from current CDD module context (.) */!][!//
[!MACRO "Cdd_InitModel"!][!//
[!CALL "Cdd_ResolveMsn"!][!//
[!CALL "Cdd_ResolvePlatformDefines"!][!//
[!/* ComIf UpperLayer flags */!][!//
[!VAR "g_HasComIfCdd" = "'false'"!][!//
[!VAR "g_ComIfRx" = "'false'"!][!//
[!VAR "g_ComIfTx" = "'false'"!][!//
[!VAR "g_ComIfTriggerTransmit" = "'false'"!][!//
[!VAR "g_ComIfRxIndication" = "''"!][!//
[!VAR "g_ComIfTxConfirmation" = "''"!][!//
[!VAR "g_ComIfTxTriggerTransmit" = "''"!][!//
[!VAR "g_SnvComIfRx" = "''"!][!//
[!VAR "g_SnvComIfTx" = "''"!][!//
[!/* PduR BswModule flags */!][!//
[!VAR "g_HasPduRBsw" = "'false'"!][!//
[!VAR "g_PduRBswComIf" = "'false'"!][!//
[!VAR "g_PduRBswComTp" = "'false'"!][!//
[!VAR "g_PduRBswTrigTx" = "'false'"!][!//
[!VAR "g_PduRBswCancelTx" = "'false'"!][!//
[!VAR "g_PduRBswCancelRx" = "'false'"!][!//
[!VAR "g_PduRBswChangeParam" = "'false'"!][!//
[!/* PduR UpperLayer flags */!][!//
[!VAR "g_HasPduRUlComIf" = "'false'"!][!//
[!VAR "g_HasPduRUlComTp" = "'false'"!][!//
[!VAR "g_PduRUlComIfTriggerTransmit" = "'false'"!][!//
[!VAR "g_SnvPduRUlRx" = "''"!][!//
[!VAR "g_SnvPduRUlTx" = "''"!][!//
[!/* PduR LowerLayer flags */!][!//
[!VAR "g_HasPduRLlComIf" = "'false'"!][!//
[!VAR "g_HasPduRLlComTp" = "'false'"!][!//
[!VAR "g_PduRLlComIfRx" = "'false'"!][!//
[!VAR "g_PduRLlComIfTx" = "'false'"!][!//
[!VAR "g_PduRLlTpRx" = "'false'"!][!//
[!VAR "g_PduRLlTpTx" = "'false'"!][!//
[!VAR "g_PduRLlIfCancelTx" = "'false'"!][!//
[!VAR "g_PduRLlComIfTriggerTransmit" = "'false'"!][!//
[!VAR "g_PduRLlTpCancelRx" = "'false'"!][!//
[!VAR "g_PduRLlTpChangeRx" = "'false'"!][!//
[!VAR "g_PduRLlTpCancelTx" = "'false'"!][!//
[!VAR "g_SnvPduRLlRx" = "''"!][!//
[!VAR "g_SnvPduRLlTx" = "''"!][!//
[!/* SoAd UpperLayer flags */!][!//
[!VAR "g_HasSoAdUl" = "'false'"!][!//
[!VAR "g_SoAdUlCallerInfix" = "''"!][!//
[!VAR "g_SoAdUlIfTypeInfix" = "''"!][!//
[!VAR "g_SoAdUlTpTypeInfix" = "''"!][!//
[!VAR "g_SoAdUlComIfRx" = "'false'"!][!//
[!VAR "g_SoAdUlComIfTriggerTransmit" = "'false'"!][!//
[!VAR "g_SoAdUlComIfTxConfirmation" = "'false'"!][!//
[!VAR "g_SoAdUlComTpRx" = "'false'"!][!//
[!VAR "g_SoAdUlComTpTx" = "'false'"!][!//
[!VAR "g_SnvSoAdIfRx" = "''"!][!//
[!VAR "g_SnvSoAdIfTx" = "''"!][!//
[!VAR "g_SnvSoAdTpRx" = "''"!][!//
[!VAR "g_SnvSoAdTpTx" = "''"!][!//
[!/* J1939Rm flags */!][!//
[!VAR "g_HasJ1939Rm" = "'false'"!][!//
[!VAR "g_J1939RmReqInd" = "'false'"!][!//
[!VAR "g_J1939RmAckInd" = "'false'"!][!//
[!VAR "g_J1939RmReqTimeoutInd" = "'false'"!][!//
[!/* ---------------- 1. Lookup matching PduRBswModules entry ---------------- */!][!//
[!IF "node:exists(as:modconf('PduR')[1]/PduRBswModules)"!][!//
[!LOOP "as:modconf('PduR')[1]/PduRBswModules/*"!][!//
[!VAR "_pmatch" = "'false'"!][!//
[!IF "node:exists(PduRBswModuleRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(PduRBswModuleRef)"!][!//
[!IF "text:toupper($g_Ret) = $g_MsnUpper"!][!VAR "_pmatch" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$_pmatch = 'false' and text:toupper(as:name(.)) = $g_MsnUpper"!][!VAR "_pmatch" = "'true'"!][!ENDIF!][!//
[!IF "$_pmatch = 'true' and $g_HasPduRBsw = 'false'"!][!//
[!VAR "g_HasPduRBsw" = "'true'"!][!//
[!IF "node:exists(PduRCommunicationInterface)"!][!CALL "Cdd_BoolVal", "val"="string(PduRCommunicationInterface)"!][!VAR "g_PduRBswComIf" = "$g_Ret"!][!ENDIF!][!//
[!IF "node:exists(PduRTransportProtocol)"!][!CALL "Cdd_BoolVal", "val"="string(PduRTransportProtocol)"!][!VAR "g_PduRBswComTp" = "$g_Ret"!][!ENDIF!][!//
[!IF "node:exists(PduRTriggertransmit)"!][!CALL "Cdd_BoolVal", "val"="string(PduRTriggertransmit)"!][!VAR "g_PduRBswTrigTx" = "$g_Ret"!][!//
[!ELSEIF "node:exists(PduRTriggerTransmit)"!][!CALL "Cdd_BoolVal", "val"="string(PduRTriggerTransmit)"!][!VAR "g_PduRBswTrigTx" = "$g_Ret"!][!ENDIF!][!//
[!IF "node:exists(PduRCancelTransmit)"!][!CALL "Cdd_BoolVal", "val"="string(PduRCancelTransmit)"!][!VAR "g_PduRBswCancelTx" = "$g_Ret"!][!ENDIF!][!//
[!IF "node:exists(PduRCancelReceive)"!][!CALL "Cdd_BoolVal", "val"="string(PduRCancelReceive)"!][!VAR "g_PduRBswCancelRx" = "$g_Ret"!][!ENDIF!][!//
[!IF "node:exists(PduRChangeParameterRequestApi)"!][!CALL "Cdd_BoolVal", "val"="string(PduRChangeParameterRequestApi)"!][!VAR "g_PduRBswChangeParam" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* ---------------- 2. ComIf UpperLayer Contribution ---------------- */!][!//
[!IF "node:exists(CddComStackContribution/CddComIfUpperLayerContribution)"!][!//
[!IF "node:exists(CddComStackContribution/CddComIfUpperLayerContribution/CddComIfUpperLayerRxPdu) and count(CddComStackContribution/CddComIfUpperLayerContribution/CddComIfUpperLayerRxPdu/*) > 0"!][!//
[!VAR "g_ComIfRx" = "'true'"!][!//
[!LOOP "node:order(CddComStackContribution/CddComIfUpperLayerContribution/CddComIfUpperLayerRxPdu/*, 'as:name(.)')"!][!//
[!VAR "_sn" = "as:name(.)"!][!//
[!VAR "_hid" = "num:i(0)"!][!//
[!IF "node:exists(CddComIfHandleId)"!][!VAR "_hid" = "num:i(CddComIfHandleId)"!][!ENDIF!][!//
[!VAR "g_SnvComIfRx" = "concat($g_SnvComIfRx, $g_Msn, 'Conf_CddComIfUpperLayerRxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!VAR "_pref" = "''"!][!IF "node:exists(CddComIfPduRef)"!][!VAR "_pref" = "string(CddComIfPduRef)"!][!ENDIF!][!//
[!IF "$_pref != ''"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="$_pref"!][!VAR "_psn" = "$g_Ret"!][!//
[!/* Check CanIf Rx */!][!//
[!IF "node:exists(as:modconf('CanIf')[1]/CanIfInitCfg/CanIfRxPduCfg)"!][!//
[!LOOP "as:modconf('CanIf')[1]/CanIfInitCfg/CanIfRxPduCfg/*"!][!//
[!IF "node:exists(CanIfRxPduRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(CanIfRxPduRef)"!][!//
[!IF "$g_Ret = $_psn and node:exists(CanIfRxPduUserRxIndicationName)"!][!//
[!CALL "Cdd_ValidFnName", "fn"="string(CanIfRxPduUserRxIndicationName)"!][!//
[!IF "$g_Ret != ''"!][!VAR "g_ComIfRxIndication" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* Check FrIf Rx */!][!//
[!IF "node:exists(as:modconf('FrIf')[1]/FrIfConfig/FrIfPdu)"!][!//
[!LOOP "as:modconf('FrIf')[1]/FrIfConfig/FrIfPdu/*"!][!//
[!IF "node:exists(FrIfPduDirection/FrIfRxPdu/FrIfRxPduRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(FrIfPduDirection/FrIfRxPdu/FrIfRxPduRef)"!][!//
[!IF "$g_Ret = $_psn and node:exists(FrIfPduDirection/FrIfRxPdu/FrIfRxIndicationName)"!][!//
[!CALL "Cdd_ValidFnName", "fn"="string(FrIfPduDirection/FrIfRxPdu/FrIfRxIndicationName)"!][!//
[!IF "$g_Ret != ''"!][!VAR "g_ComIfRxIndication" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* Check LinIf Rx */!][!//
[!IF "node:exists(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel)"!][!//
[!LOOP "as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*/LinIfFrame/*"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfRxPdu/LinIfRxPduRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(LinIfPduDirection/LinIfRxPdu/LinIfRxPduRef)"!][!//
[!IF "$g_Ret = $_psn and node:exists(LinIfPduDirection/LinIfRxPdu/LinIfRxIndicationUL)"!][!//
[!CALL "Cdd_ValidFnName", "fn"="string(LinIfPduDirection/LinIfRxPdu/LinIfRxIndicationUL)"!][!//
[!IF "$g_Ret != ''"!][!VAR "g_ComIfRxIndication" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(CddComStackContribution/CddComIfUpperLayerContribution/CddComIfUpperLayerTxPdu) and count(CddComStackContribution/CddComIfUpperLayerContribution/CddComIfUpperLayerTxPdu/*) > 0"!][!//
[!VAR "g_ComIfTx" = "'true'"!][!//
[!LOOP "node:order(CddComStackContribution/CddComIfUpperLayerContribution/CddComIfUpperLayerTxPdu/*, 'as:name(.)')"!][!//
[!VAR "_sn" = "as:name(.)"!][!//
[!VAR "_hid" = "num:i(0)"!][!//
[!IF "node:exists(CddComIfHandleId)"!][!VAR "_hid" = "num:i(CddComIfHandleId)"!][!ENDIF!][!//
[!VAR "g_SnvComIfTx" = "concat($g_SnvComIfTx, $g_Msn, 'Conf_CddComIfUpperLayerTxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!VAR "_pref" = "''"!][!IF "node:exists(CddComIfPduRef)"!][!VAR "_pref" = "string(CddComIfPduRef)"!][!ENDIF!][!//
[!IF "$_pref != ''"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="$_pref"!][!VAR "_psn" = "$g_Ret"!][!//
[!/* Check CanIf Tx */!][!//
[!IF "node:exists(as:modconf('CanIf')[1]/CanIfInitCfg/CanIfTxPduCfg)"!][!//
[!LOOP "as:modconf('CanIf')[1]/CanIfInitCfg/CanIfTxPduCfg/*"!][!//
[!IF "node:exists(CanIfTxPduRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(CanIfTxPduRef)"!][!//
[!IF "$g_Ret = $_psn"!][!//
[!IF "node:exists(CanIfTxPduUserTxConfirmationName)"!][!//
[!CALL "Cdd_ValidFnName", "fn"="string(CanIfTxPduUserTxConfirmationName)"!][!//
[!IF "$g_Ret != ''"!][!VAR "g_ComIfTxConfirmation" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* Check FrIf Tx */!][!//
[!IF "node:exists(as:modconf('FrIf')[1]/FrIfConfig/FrIfPdu)"!][!//
[!LOOP "as:modconf('FrIf')[1]/FrIfConfig/FrIfPdu/*"!][!//
[!IF "node:exists(FrIfPduDirection/FrIfTxPdu/FrIfTxPduRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(FrIfPduDirection/FrIfTxPdu/FrIfTxPduRef)"!][!//
[!IF "$g_Ret = $_psn"!][!//
[!VAR "_frImm" = "'false'"!][!//
[!IF "node:exists(FrIfPduDirection/FrIfTxPdu/FrIfImmediate)"!][!CALL "Cdd_BoolVal", "val"="string(FrIfPduDirection/FrIfTxPdu/FrIfImmediate)"!][!VAR "_frImm" = "$g_Ret"!][!ENDIF!][!//
[!IF "$_frImm = 'false'"!][!VAR "g_ComIfTriggerTransmit" = "'true'"!][!ENDIF!][!//
[!IF "node:exists(FrIfPduDirection/FrIfTxPdu/FrIfTxConfirmationName)"!][!//
[!CALL "Cdd_ValidFnName", "fn"="string(FrIfPduDirection/FrIfTxPdu/FrIfTxConfirmationName)"!][!//
[!IF "$g_Ret != ''"!][!VAR "g_ComIfTxConfirmation" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(FrIfPduDirection/FrIfTxPdu/FrIfUserTriggerTransmitName)"!][!//
[!CALL "Cdd_ValidFnName", "fn"="string(FrIfPduDirection/FrIfTxPdu/FrIfUserTriggerTransmitName)"!][!//
[!IF "$g_Ret != ''"!][!VAR "g_ComIfTxTriggerTransmit" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* Check LinIf Tx */!][!//
[!IF "node:exists(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel)"!][!//
[!LOOP "as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*/LinIfFrame/*"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxPduRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(LinIfPduDirection/LinIfTxPdu/LinIfTxPduRef)"!][!//
[!IF "$g_Ret = $_psn"!][!//
[!VAR "g_ComIfTriggerTransmit" = "'true'"!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxConfirmationUL)"!][!//
[!CALL "Cdd_ValidFnName", "fn"="string(LinIfPduDirection/LinIfTxPdu/LinIfTxConfirmationUL)"!][!//
[!IF "$g_Ret != ''"!][!VAR "g_ComIfTxConfirmation" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxTriggerTransmitUL)"!][!//
[!CALL "Cdd_ValidFnName", "fn"="string(LinIfPduDirection/LinIfTxPdu/LinIfTxTriggerTransmitUL)"!][!//
[!IF "$g_Ret != ''"!][!VAR "g_ComIfTxTriggerTransmit" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_ComIfRx = 'true' or $g_ComIfTx = 'true'"!][!VAR "g_HasComIfCdd" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!/* ---------------- 3. PduR UpperLayer Contribution ---------------- */!][!//
[!IF "node:exists(CddComStackContribution/CddPduRUpperLayerContribution)"!][!//
[!VAR "_ulHasAny" = "'false'"!][!//
[!IF "node:exists(CddComStackContribution/CddPduRUpperLayerContribution/CddPduRUpperLayerRxPdu) and count(CddComStackContribution/CddPduRUpperLayerContribution/CddPduRUpperLayerRxPdu/*) > 0"!][!//
[!VAR "_ulHasAny" = "'true'"!][!//
[!LOOP "node:order(CddComStackContribution/CddPduRUpperLayerContribution/CddPduRUpperLayerRxPdu/*, 'as:name(.)')"!][!//
[!VAR "_sn" = "as:name(.)"!][!//
[!VAR "_hid" = "num:i(0)"!][!//
[!IF "node:exists(CddPduRUpperLayerHandleId)"!][!VAR "_hid" = "num:i(CddPduRUpperLayerHandleId)"!][!ENDIF!][!//
[!VAR "g_SnvPduRUlRx" = "concat($g_SnvPduRUlRx, $g_Msn, 'Conf_CddPduRUpperLayerRxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(CddComStackContribution/CddPduRUpperLayerContribution/CddPduRUpperLayerTxPdu) and count(CddComStackContribution/CddPduRUpperLayerContribution/CddPduRUpperLayerTxPdu/*) > 0"!][!//
[!VAR "_ulHasAny" = "'true'"!][!//
[!LOOP "node:order(CddComStackContribution/CddPduRUpperLayerContribution/CddPduRUpperLayerTxPdu/*, 'as:name(.)')"!][!//
[!VAR "_sn" = "as:name(.)"!][!//
[!VAR "_hid" = "num:i(0)"!][!//
[!IF "node:exists(CddPduRUpperLayerHandleId)"!][!VAR "_hid" = "num:i(CddPduRUpperLayerHandleId)"!][!ENDIF!][!//
[!VAR "g_SnvPduRUlTx" = "concat($g_SnvPduRUlTx, $g_Msn, 'Conf_CddPduRUpperLayerTxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$_ulHasAny = 'true' and $g_HasPduRBsw = 'true'"!][!//
[!IF "$g_PduRBswComIf = 'true' and $g_PduRBswComTp = 'false'"!][!VAR "g_HasPduRUlComIf" = "'true'"!][!ENDIF!][!//
[!IF "$g_PduRBswComIf = 'false' and $g_PduRBswComTp = 'true'"!][!VAR "g_HasPduRUlComTp" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_HasPduRBsw = 'true'"!][!VAR "g_PduRUlComIfTriggerTransmit" = "$g_PduRBswTrigTx"!][!ENDIF!][!//
[!ENDIF!][!//
[!/* ---------------- 4. PduR LowerLayer Contribution ---------------- */!][!//
[!IF "node:exists(CddComStackContribution/CddPduRLowerLayerContribution)"!][!//
[!VAR "_llHasRx" = "'false'"!][!//
[!VAR "_llHasTx" = "'false'"!][!//
[!IF "node:exists(CddComStackContribution/CddPduRLowerLayerContribution/CddPduRLowerLayerRxPdu) and count(CddComStackContribution/CddPduRLowerLayerContribution/CddPduRLowerLayerRxPdu/*) > 0"!][!//
[!VAR "_llHasRx" = "'true'"!][!//
[!LOOP "node:order(CddComStackContribution/CddPduRLowerLayerContribution/CddPduRLowerLayerRxPdu/*, 'as:name(.)')"!][!//
[!VAR "_sn" = "as:name(.)"!][!//
[!VAR "_hid" = "num:i(0)"!][!//
[!IF "node:exists(CddPduRLowerLayerHandleId)"!][!VAR "_hid" = "num:i(CddPduRLowerLayerHandleId)"!][!ENDIF!][!//
[!VAR "g_SnvPduRLlRx" = "concat($g_SnvPduRLlRx, $g_Msn, 'Conf_CddPduRLowerLayerRxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(CddComStackContribution/CddPduRLowerLayerContribution/CddPduRLowerLayerTxPdu) and count(CddComStackContribution/CddPduRLowerLayerContribution/CddPduRLowerLayerTxPdu/*) > 0"!][!//
[!VAR "_llHasTx" = "'true'"!][!//
[!LOOP "node:order(CddComStackContribution/CddPduRLowerLayerContribution/CddPduRLowerLayerTxPdu/*, 'as:name(.)')"!][!//
[!VAR "_sn" = "as:name(.)"!][!//
[!VAR "_hid" = "num:i(0)"!][!//
[!IF "node:exists(CddPduRLowerLayerHandleId)"!][!VAR "_hid" = "num:i(CddPduRLowerLayerHandleId)"!][!ENDIF!][!//
[!VAR "g_SnvPduRLlTx" = "concat($g_SnvPduRLlTx, $g_Msn, 'Conf_CddPduRLowerLayerTxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$g_HasPduRBsw = 'true'"!][!//
[!IF "$g_PduRBswComIf = 'true' and $g_PduRBswComTp = 'false'"!][!//
[!IF "$_llHasRx = 'true'"!][!VAR "g_PduRLlComIfRx" = "'true'"!][!ENDIF!][!//
[!IF "$_llHasTx = 'true'"!][!VAR "g_PduRLlComIfTx" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_PduRBswComIf = 'false' and $g_PduRBswComTp = 'true'"!][!//
[!IF "$_llHasRx = 'true'"!][!VAR "g_PduRLlTpRx" = "'true'"!][!ENDIF!][!//
[!IF "$_llHasTx = 'true'"!][!VAR "g_PduRLlTpTx" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_PduRLlComIfRx = 'true' or $g_PduRLlComIfTx = 'true'"!][!VAR "g_HasPduRLlComIf" = "'true'"!][!ENDIF!][!//
[!IF "$g_PduRLlTpRx = 'true' or $g_PduRLlTpTx = 'true'"!][!VAR "g_HasPduRLlComTp" = "'true'"!][!ENDIF!][!//
[!IF "$g_PduRBswComIf = 'true'"!][!//
[!VAR "g_PduRLlIfCancelTx" = "$g_PduRBswCancelTx"!][!//
[!VAR "g_PduRLlComIfTriggerTransmit" = "$g_PduRBswTrigTx"!][!//
[!ENDIF!][!//
[!IF "$g_PduRBswComTp = 'true'"!][!//
[!VAR "g_PduRLlTpCancelRx" = "$g_PduRBswCancelRx"!][!//
[!VAR "g_PduRLlTpChangeRx" = "$g_PduRBswChangeParam"!][!//
[!VAR "g_PduRLlTpCancelTx" = "$g_PduRBswCancelTx"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!/* ---------------- 5. SoAd UpperLayer Contribution ---------------- */!][!//
[!IF "node:exists(CddComStackContribution/CddSoAdUpperLayerContribution)"!][!//
[!VAR "_soAdFound" = "'false'"!][!//
[!VAR "_soAdTrigTx" = "'false'"!][!//
[!VAR "_soAdTxConf" = "'false'"!][!//
[!IF "node:exists(as:modconf('SoAd')[1]/SoAdBswModules)"!][!//
[!LOOP "as:modconf('SoAd')[1]/SoAdBswModules/*"!][!//
[!VAR "_smatch" = "'false'"!][!//
[!IF "node:exists(SoAdBswModuleRef)"!][!//
[!CALL "Cdd_ShortNameOfPath", "path"="string(SoAdBswModuleRef)"!][!//
[!IF "text:toupper($g_Ret) = $g_MsnUpper"!][!VAR "_smatch" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$_smatch = 'false' and text:toupper(as:name(.)) = $g_MsnUpper"!][!VAR "_smatch" = "'true'"!][!ENDIF!][!//
[!IF "$_smatch = 'true' and $_soAdFound = 'false'"!][!//
[!VAR "_soAdFound" = "'true'"!][!//
[!IF "node:exists(SoAdUseCallerInfix)"!][!CALL "Cdd_BoolVal", "val"="string(SoAdUseCallerInfix)"!][!IF "$g_Ret = 'true'"!][!VAR "g_SoAdUlCallerInfix" = "'SoAd'"!][!ENDIF!][!ENDIF!][!//
[!IF "node:exists(SoAdUseTypeInfix)"!][!CALL "Cdd_BoolVal", "val"="string(SoAdUseTypeInfix)"!][!IF "$g_Ret = 'true'"!][!VAR "g_SoAdUlIfTypeInfix" = "'If'"!][!VAR "g_SoAdUlTpTypeInfix" = "'Tp'"!][!ENDIF!][!ENDIF!][!//
[!IF "node:exists(SoAdIfTriggerTransmit)"!][!CALL "Cdd_BoolVal", "val"="string(SoAdIfTriggerTransmit)"!][!VAR "_soAdTrigTx" = "$g_Ret"!][!ENDIF!][!//
[!IF "node:exists(SoAdIfTxConfirmation)"!][!CALL "Cdd_BoolVal", "val"="string(SoAdIfTxConfirmation)"!][!VAR "_soAdTxConf" = "$g_Ret"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$_soAdFound = 'true'"!][!//
[!VAR "_soAdAny" = "'false'"!][!//
[!VAR "_soAdHasIfTx" = "'false'"!][!//
[!IF "node:exists(CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerRxPdu) and count(CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerRxPdu/*) > 0"!][!//
[!VAR "_soAdAny" = "'true'"!][!//
[!LOOP "node:order(CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerRxPdu/*, 'as:name(.)')"!][!//
[!VAR "_sn" = "as:name(.)"!][!//
[!VAR "_hid" = "num:i(0)"!][!//
[!IF "node:exists(CddSoAdUpperLayerHandleId)"!][!VAR "_hid" = "num:i(CddSoAdUpperLayerHandleId)"!][!ENDIF!][!//
[!VAR "_at" = "string(CddPduRApiType)"!][!//
[!IF "$_at = 'IF'"!][!//
[!VAR "g_SoAdUlComIfRx" = "'true'"!][!//
[!VAR "g_SnvSoAdIfRx" = "concat($g_SnvSoAdIfRx, $g_Msn, 'Conf_CddSoAdUpperLayerRxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!ELSEIF "$_at = 'TP'"!][!//
[!VAR "g_SoAdUlComTpRx" = "'true'"!][!//
[!VAR "g_SnvSoAdTpRx" = "concat($g_SnvSoAdTpRx, $g_Msn, 'Conf_CddSoAdUpperLayerRxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerTxPdu) and count(CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerTxPdu/*) > 0"!][!//
[!VAR "_soAdAny" = "'true'"!][!//
[!LOOP "node:order(CddComStackContribution/CddSoAdUpperLayerContribution/CddSoAdUpperLayerTxPdu/*, 'as:name(.)')"!][!//
[!VAR "_sn" = "as:name(.)"!][!//
[!VAR "_hid" = "num:i(0)"!][!//
[!IF "node:exists(CddSoAdUpperLayerHandleId)"!][!VAR "_hid" = "num:i(CddSoAdUpperLayerHandleId)"!][!ENDIF!][!//
[!VAR "_at" = "string(CddPduRApiType)"!][!//
[!IF "$_at = 'IF'"!][!//
[!VAR "_soAdHasIfTx" = "'true'"!][!//
[!VAR "g_SnvSoAdIfTx" = "concat($g_SnvSoAdIfTx, $g_Msn, 'Conf_CddSoAdUpperLayerTxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!ELSEIF "$_at = 'TP'"!][!//
[!VAR "g_SoAdUlComTpTx" = "'true'"!][!//
[!VAR "g_SnvSoAdTpTx" = "concat($g_SnvSoAdTpTx, $g_Msn, 'Conf_CddSoAdUpperLayerTxPdu_', $_sn, '~', $_hid, ';')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$_soAdHasIfTx = 'true'"!][!//
[!VAR "g_SoAdUlComIfTriggerTransmit" = "$_soAdTrigTx"!][!//
[!VAR "g_SoAdUlComIfTxConfirmation" = "$_soAdTxConf"!][!//
[!ENDIF!][!//
[!IF "$_soAdAny = 'true'"!][!VAR "g_HasSoAdUl" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!/* ---------------- 6. J1939Rm Contribution ---------------- */!][!//
[!IF "node:exists(CddComStackContribution/CddJ1939RmContribution)"!][!//
[!IF "node:exists(CddComStackContribution/CddJ1939RmContribution/CddJ1939RmRequestIndication)"!][!CALL "Cdd_BoolVal", "val"="string(CddComStackContribution/CddJ1939RmContribution/CddJ1939RmRequestIndication)"!][!VAR "g_J1939RmReqInd" = "$g_Ret"!][!ENDIF!][!//
[!IF "node:exists(CddComStackContribution/CddJ1939RmContribution/CddJ1939RmAckIndication)"!][!CALL "Cdd_BoolVal", "val"="string(CddComStackContribution/CddJ1939RmContribution/CddJ1939RmAckIndication)"!][!VAR "g_J1939RmAckInd" = "$g_Ret"!][!ENDIF!][!//
[!IF "node:exists(CddComStackContribution/CddJ1939RmContribution/CddJ1939RmRequestTimeoutIndication)"!][!CALL "Cdd_BoolVal", "val"="string(CddComStackContribution/CddJ1939RmContribution/CddJ1939RmRequestTimeoutIndication)"!][!VAR "g_J1939RmReqTimeoutInd" = "$g_Ret"!][!ENDIF!][!//
[!IF "$g_J1939RmReqInd = 'true' or $g_J1939RmAckInd = 'true' or $g_J1939RmReqTimeoutInd = 'true'"!][!VAR "g_HasJ1939Rm" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
