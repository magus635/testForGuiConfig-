[!/* IoHwAb_Model.m - Pure EB ECUC model extraction matching EcuAb_AsrIoHwAb 9.0.1 */!][!//
[!IF "not(var:defined('IOHWAB_MODEL_M'))"!][!//
[!VAR "IOHWAB_MODEL_M" = "'1'"!][!//
[!NOCODE!][!//
[!//
[!MACRO "IoHwAb_FileHeader", "fileName"!][!//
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
 *            Module: IoHwAb
 *         Generator: AUTOSAR BSW Configurator (EB Template - EcuAb_AsrIoHwAb 9.0.1)
 *
 *********************************************************************************************************************/
[!ENDMACRO!][!//
[!//
[!MACRO "IoHwAb_CslBool", "cond"!][!//
[!IF "$cond = 'true'"!](((TRUE)) != FALSE)[!ELSE!](((FALSE)) != FALSE)[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Helper: resolves C type string for current IoHwAbOperationArgument node */!][!//
[!MACRO "IoHwAb_ResolveArgType"!][!//
[!NOCODE!][!//
[!VAR "_argDir" = "'IOHWAB_IN'"!][!//
[!IF "node:exists(IoHwAbArgDirection)"!][!//
  [!VAR "_argDir" = "string(node:value(IoHwAbArgDirection))"!][!//
[!ENDIF!][!//
[!VAR "_resType" = "'uint8'"!][!//
[!IF "node:exists(IoHwAbArgTypeRef) and node:refvalid(IoHwAbArgTypeRef)"!][!//
  [!SELECT "node:ref(IoHwAbArgTypeRef)"!][!//
    [!IF "node:exists(IoHwAbBaseDataType)"!][!//
      [!VAR "_baseName" = "string(node:value(IoHwAbBaseDataType))"!][!//
      [!IF "$_argDir = 'IOHWAB_IN'"!][!//
        [!VAR "_resType" = "$_baseName"!][!//
      [!ELSE!][!//
        [!VAR "_resType" = "concat('P2VAR(', $_baseName, ', AUTOMATIC, RTE_IOHWAB_APPL_VAR)')"!][!//
      [!ENDIF!][!//
    [!ELSEIF "node:exists(IoHwAbTypeReferenceTypeRef)"!][!//
      [!VAR "_tName" = "node:name(.)"!][!//
      [!IF "$_argDir = 'IOHWAB_IN'"!][!//
        [!VAR "_resType" = "$_tName"!][!//
      [!ELSE!][!//
        [!VAR "_resType" = "concat('P2VAR(', $_tName, ', AUTOMATIC, RTE_IOHWAB_APPL_VAR)')"!][!//
      [!ENDIF!][!//
    [!ELSEIF "node:exists(IoHwAbArrayTypeRef)"!][!//
      [!VAR "_elemType" = "'UnknownType'"!][!//
      [!IF "node:refvalid(IoHwAbArrayTypeRef)"!][!//
        [!SELECT "node:ref(IoHwAbArrayTypeRef)"!][!//
          [!IF "node:exists(IoHwAbBaseDataType)"!][!//
            [!VAR "_elemType" = "string(node:value(IoHwAbBaseDataType))"!][!//
          [!ELSE!][!//
            [!VAR "_elemType" = "node:name(.)"!][!//
          [!ENDIF!][!//
        [!ENDSELECT!][!//
      [!ENDIF!][!//
      [!IF "$_argDir = 'IOHWAB_IN'"!][!//
        [!VAR "_resType" = "concat('P2CONST(', $_elemType, ', AUTOMATIC, RTE_IOHWAB_APPL_DATA)')"!][!//
      [!ELSE!][!//
        [!VAR "_resType" = "concat('P2VAR(', $_elemType, ', AUTOMATIC, RTE_IOHWAB_APPL_VAR)')"!][!//
      [!ENDIF!][!//
    [!ELSE!][!//
      [!VAR "_recName" = "node:name(.)"!][!//
      [!IF "$_argDir = 'IOHWAB_IN'"!][!//
        [!VAR "_resType" = "concat('P2CONST(', $_recName, ', AUTOMATIC, RTE_IOHWAB_APPL_DATA)')"!][!//
      [!ELSE!][!//
        [!VAR "_resType" = "concat('P2VAR(', $_recName, ', AUTOMATIC, RTE_IOHWAB_APPL_VAR)')"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
[!"$_resType"!][!//
[!ENDMACRO!][!//
[!//
[!IF "not(node:exists(as:modconf('IoHwAb')[1]))"!][!//
  [!ERROR "IoHwAb module configuration not found!"!][!//
[!ENDIF!][!//
[!//
[!SELECT "as:modconf('IoHwAb')[1]"!][!//
[!//
[!VAR "g_CfgMajor" = "'9'"!][!//
[!VAR "g_CfgMinor" = "'0'"!][!//
[!VAR "g_CfgPatch" = "'1'"!][!//
[!//
[!VAR "g_DevErrorReport" = "'true'"!][!//
[!IF "node:exists(IoHwAbGeneral/IoHwAbDevErrorDetect)"!][!//
  [!VAR "g_DevErrorReport" = "string(node:value(IoHwAbGeneral/IoHwAbDevErrorDetect))"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_SafeBswChecks" = "'false'"!][!//
[!IF "node:exists(IoHwAbGeneral/IoHwAbSafeBswChecks)"!][!//
  [!VAR "g_SafeBswChecks" = "string(node:value(IoHwAbGeneral/IoHwAbSafeBswChecks))"!][!//
[!ENDIF!][!//
[!//
[!IF "$g_DevErrorReport = 'true' or $g_SafeBswChecks = 'true'"!][!//
  [!VAR "g_DevErrorDetect" = "'true'"!][!//
[!ELSE!][!//
  [!VAR "g_DevErrorDetect" = "'false'"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_UseVersionInfoApi" = "'false'"!][!//
[!IF "node:exists(IoHwAbGeneral/IoHwAbVersionInfoApi) and node:value(IoHwAbGeneral/IoHwAbVersionInfoApi) = 'true'"!][!//
  [!VAR "g_UseVersionInfoApi" = "'true'"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_UseInitFunction" = "'true'"!][!//
[!IF "node:exists(IoHwAbGeneral/IoHwAbUseInitFunction) and node:value(IoHwAbGeneral/IoHwAbUseInitFunction) = 'false'"!][!//
  [!VAR "g_UseInitFunction" = "'false'"!][!//
[!ENDIF!][!//
[!//
[!ENDSELECT!][!//
[!ENDNOCODE!][!//
[!ENDIF!][!//
