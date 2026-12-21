[!/* Fee_30_FlexNor_Model.m - Pure EB ECUC & cross-module model extraction matching If_Fee_FlexNor */!][!//
[!IF "not(var:defined('FEE_30_FLEXNOR_MODEL_M'))"!][!//
[!VAR "FEE_30_FLEXNOR_MODEL_M" = "'1'"!][!//
[!NOCODE!][!//
[!//
[!MACRO "Fee_HexU", "val", "width"!][!//
[!"concat('0x', string:upper(substring(num:inttohex(num:i($val), num:i($width)), 3)), 'u')"!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "Fee_StdOnOff", "cond"!][!//
[!IF "$cond = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "Fee_TrueFalse", "cond"!][!//
[!IF "$cond = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "Fee_FileHeader", "fileName"!][!//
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
 *            Module: Fee_30_FlexNor
 *         Generator: AUTOSAR BSW Configurator (EB Template - If_Fee_FlexNor 3.3.0)
 *
 *********************************************************************************************************************/
[!ENDMACRO!][!//
[!//
[!IF "not(node:exists(as:modconf('Fee')[1]))"!][!//
  [!ERROR "Fee module configuration not found!"!][!//
[!ENDIF!][!//
[!//
[!SELECT "as:modconf('Fee')[1]"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 1. General Settings (FeeGeneralSettingsCreator.java)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_FeeDevErrorDetectParam" = "'true'"!][!//
[!IF "node:exists(FeeGeneral/FeeDevErrorDetect)"!][!//
  [!VAR "g_FeeDevErrorDetectParam" = "string(node:value(FeeGeneral/FeeDevErrorDetect))"!][!//
[!ENDIF!][!//
[!VAR "g_FeeSafeBswChecks" = "'true'"!][!//
[!IF "node:exists(FeeGeneral/FeeSafeBswChecks)"!][!//
  [!VAR "g_FeeSafeBswChecks" = "string(node:value(FeeGeneral/FeeSafeBswChecks))"!][!//
[!ENDIF!][!//
[!IF "$g_FeeDevErrorDetectParam = 'true' or $g_FeeSafeBswChecks = 'true'"!][!//
  [!VAR "g_DevErrorDetect" = "'true'"!][!//
[!ELSE!][!//
  [!VAR "g_DevErrorDetect" = "'false'"!][!//
[!ENDIF!][!//
[!VAR "g_DevErrorReport" = "$g_FeeDevErrorDetectParam"!][!//
[!//
[!VAR "g_VersionInfoApi" = "'false'"!][!//
[!IF "node:exists(FeeGeneral/FeeVersionInfoApi) and node:value(FeeGeneral/FeeVersionInfoApi) = 'true'"!][!//
  [!VAR "g_VersionInfoApi" = "'true'"!][!//
[!ENDIF!][!//
[!VAR "g_PollingMode" = "'true'"!][!//
[!IF "node:exists(FeeGeneral/FeePollingMode) and node:value(FeeGeneral/FeePollingMode) = 'false'"!][!//
  [!VAR "g_PollingMode" = "'false'"!][!//
[!ENDIF!][!//
[!VAR "g_BootloaderMode" = "'false'"!][!//
[!IF "node:exists(FeeGeneral/FeeBootloaderMode) and node:value(FeeGeneral/FeeBootloaderMode) = 'true'"!][!//
  [!VAR "g_BootloaderMode" = "'true'"!][!//
[!ENDIF!][!//
[!VAR "g_LutCompatMode" = "'false'"!][!//
[!IF "node:exists(FeeGeneral/FeeLookupTableCompatibilityMode) and node:value(FeeGeneral/FeeLookupTableCompatibilityMode) = 'true'"!][!//
  [!VAR "g_LutCompatMode" = "'true'"!][!//
[!ENDIF!][!//
[!VAR "g_InternalBufferSize" = "num:i(128)"!][!//
[!IF "node:exists(FeeGeneral/FeeInternalBufferSize)"!][!//
  [!VAR "g_InternalBufferSize" = "num:i(FeeGeneral/FeeInternalBufferSize)"!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 2. General Define Block (ModuleSpecificDefines via EcuC + vSet)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_HasEcuC" = "'false'"!][!//
[!IF "node:exists(as:modconf('EcuC')[1])"!][!//
  [!VAR "g_HasEcuC" = "'true'"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_UseDummyStatement" = "'true'"!][!//
[!VAR "g_DummyStatementKind" = "'SelfAssignment'"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)"!][!//
  [!VAR "g_DummyStatementKind" = "string(node:value(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind))"!][!//
  [!IF "$g_DummyStatementKind != 'None'"!][!VAR "g_UseDummyStatement" = "'true'"!][!ELSE!][!VAR "g_UseDummyStatement" = "'false'"!][!ENDIF!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/DummyStatement)"!][!//
  [!IF "node:value(as:modconf('EcuC')[1]/EcucGeneral/DummyStatement) = 'true'"!][!VAR "g_UseDummyStatement" = "'true'"!][!ELSE!][!VAR "g_UseDummyStatement" = "'false'"!][!ENDIF!][!//
  [!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/DummyStatementKind)"!][!//
    [!VAR "g_DummyStatementKind" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/DummyStatementKind))"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!//
[!VAR "g_AtomicBitAccess" = "'false'"!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield) and node:value(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield) = 'true'"!][!//
  [!VAR "g_AtomicBitAccess" = "'true'"!][!//
[!ENDIF!][!//
[!VAR "g_AtomicVarAccess" = "'32u'"!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)"!][!//
  [!VAR "_ava" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess))"!][!//
  [!IF "$_ava = 'Atomic8BitAccess'"!][!VAR "g_AtomicVarAccess" = "'8u'"!][!//
  [!ELSEIF "$_ava = 'Atomic16BitAccess'"!][!VAR "g_AtomicVarAccess" = "'16u'"!][!//
  [!ELSE!][!VAR "g_AtomicVarAccess" = "'32u'"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!VAR "g_BitOrder" = "'LSB_to_MSB'"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder)"!][!//
  [!VAR "g_BitOrder" = "string(node:value(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder))"!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/BitOrder)"!][!//
  [!VAR "g_BitOrder" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/BitOrder))"!][!//
[!ENDIF!][!//
[!VAR "g_ProcessorDefine" = "'FEE_PROCESSOR_TONGXIN_THA6206'"!][!//
[!IF "ecu:has('Fee.Processor')"!][!VAR "g_ProcessorDefine" = "string(ecu:get('Fee.Processor'))"!][!ENDIF!][!//
[!VAR "g_CompilerDefine" = "'FEE_COMP_LLVMHIGHTEC'"!][!//
[!IF "ecu:has('Fee.Compiler')"!][!VAR "g_CompilerDefine" = "string(ecu:get('Fee.Compiler'))"!][!ENDIF!][!//
[!//
[!VAR "g_ImplVariant" = "'VARIANT-PRE-COMPILE'"!][!//
[!IF "node:exists(IMPLEMENTATION_CONFIG_VARIANT)"!][!//
  [!VAR "g_ImplVariant" = "string(node:value(IMPLEMENTATION_CONFIG_VARIANT))"!][!//
[!ELSEIF "node:exists(IMPLEMENTATION-CONFIG-VARIANT)"!][!//
  [!VAR "g_ImplVariant" = "string(node:value(IMPLEMENTATION-CONFIG-VARIANT))"!][!//
[!ELSEIF "var:defined('implementation_config_variant')"!][!//
  [!IF "string($implementation_config_variant) != ''"!][!//
    [!VAR "g_ImplVariant" = "string($implementation_config_variant)"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!IF "contains($g_ImplVariant, 'POST-BUILD')"!][!//
  [!VAR "g_ConfigVariantMacro" = "'FEE_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE'"!][!//
[!ELSEIF "contains($g_ImplVariant, 'LINK')"!][!//
  [!VAR "g_ConfigVariantMacro" = "'FEE_CONFIGURATION_VARIANT_LINKTIME'"!][!//
[!ELSE!][!//
  [!VAR "g_ConfigVariantMacro" = "'FEE_CONFIGURATION_VARIANT_PRECOMPILE'"!][!//
[!ENDIF!][!//
[!VAR "g_PostbuildVariantSupport" = "'false'"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 3. Partition Summary (FeePartitionCreator + FeeCustomModel)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_PartitionCount" = "num:i(count(FeePartitionConfiguration/*))"!][!//
[!VAR "g_MaxSectorCount" = "num:i(0)"!][!//
[!VAR "g_BlankCheckEnabled" = "'false'"!][!//
[!VAR "g_SecureLayoutEnabled" = "'false'"!][!//
[!VAR "g_SlimLayoutEnabled" = "'false'"!][!//
[!LOOP "FeePartitionConfiguration/*"!][!//
  [!VAR "_secCnt" = "num:i(count(FeeSectorConfiguration/*))"!][!//
  [!IF "$_secCnt > $g_MaxSectorCount"!][!//
    [!VAR "g_MaxSectorCount" = "$_secCnt"!][!//
  [!ENDIF!][!//
  [!IF "node:exists(FeeBlankCheckRequired) and node:value(FeeBlankCheckRequired) = 'true'"!][!//
    [!VAR "g_BlankCheckEnabled" = "'true'"!][!//
  [!ENDIF!][!//
  [!IF "not(node:exists(FeePartitionLayout)) or node:value(FeePartitionLayout) = 'SecureLayout'"!][!//
    [!VAR "g_SecureLayoutEnabled" = "'true'"!][!//
  [!ELSE!][!//
    [!VAR "g_SlimLayoutEnabled" = "'true'"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 4. NvM Polling Mode & Callbacks (FeeGeneralSettingsCreator.getNvMReferencingFee)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_NvmPollingMode" = "'true'"!][!//
[!VAR "g_NvmCallbackInclude" = "''"!][!//
[!VAR "g_NvmJobEndNotification" = "''"!][!//
[!VAR "g_NvmJobErrorNotification" = "''"!][!//
[!VAR "g_HasNvmRefToFee" = "'false'"!][!//
[!IF "node:exists(as:modconf('NvM')[1])"!][!//
  [!LOOP "as:modconf('NvM')[1]/NvMBlockDescriptor/*"!][!//
    [!IF "$g_HasNvmRefToFee = 'false'"!][!//
      [!IF "node:exists(NvMTargetBlockReference/NvMFeeRef/NvMNameOfFeeBlock)"!][!//
        [!VAR "_refVal" = "string(node:value(NvMTargetBlockReference/NvMFeeRef/NvMNameOfFeeBlock))"!][!//
        [!IF "$_refVal != ''"!][!//
          [!IF "node:refvalid(NvMTargetBlockReference/NvMFeeRef/NvMNameOfFeeBlock) or contains($_refVal, '/Fee/')"!][!//
            [!VAR "g_HasNvmRefToFee" = "'true'"!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!IF "$g_HasNvmRefToFee = 'true' and node:exists(as:modconf('NvM')[1]/NvMCommon/NvMPollingMode) and node:value(as:modconf('NvM')[1]/NvMCommon/NvMPollingMode) = 'false'"!][!//
    [!VAR "g_NvmPollingMode" = "'false'"!][!//
    [!IF "node:exists(FeeGeneral/FeeNvmCbkIncludeFile)"!][!//
      [!VAR "_cbkInc" = "string(node:value(FeeGeneral/FeeNvmCbkIncludeFile))"!][!//
      [!IF "$_cbkInc != ''"!][!//
        [!VAR "g_NvmCallbackInclude" = "$_cbkInc"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeNvmJobEndNotification)"!][!//
      [!VAR "g_NvmJobEndNotification" = "string(node:value(FeeGeneral/FeeNvmJobEndNotification))"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeNvmJobErrorNotification)"!][!//
      [!VAR "g_NvmJobErrorNotification" = "string(node:value(FeeGeneral/FeeNvmJobErrorNotification))"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 5. Memory Interface Detection (FeeMemoryInterfaceCreator.java)
 *    Priority order matching Java:
 *      1. MemAcc (partition target references MemAccAddressAreaConfiguration)
 *      2. FeeFlsApi container configured (explicit non-empty container!)
 *      3. FlsDirect (partition target references Fls/Fls_* FlsConfigSet)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_IsMemAcc" = "'false'"!][!//
[!VAR "g_IsFlsApi" = "'false'"!][!//
[!VAR "g_HasMemAccAreaId" = "'false'"!][!//
[!VAR "g_MemAccAreaId" = "num:i(0)"!][!//
[!VAR "g_MemoryIncludeFile" = "'Fls.h'"!][!//
[!VAR "g_MemoryVariant" = "'FEE_30_FLEXNOR_MEMORY_VARIANT_FLS'"!][!//
[!VAR "g_FlsModulePrefix" = "'Fls'"!][!//
[!//
[!VAR "g_FlsApiGetStatus" = "'Fls_GetStatus'"!][!//
[!VAR "g_FlsApiGetJobResult" = "'Fls_GetJobResult'"!][!//
[!VAR "g_FlsApiRead" = "'Fls_Read'"!][!//
[!VAR "g_FlsApiBlankCheck" = "'Fls_BlankCheck'"!][!//
[!VAR "g_FlsApiWrite" = "'Fls_Write'"!][!//
[!VAR "g_FlsApiErase" = "'Fls_Erase'"!][!//
[!VAR "g_FlsApiCancel" = "'Fls_Cancel'"!][!//
[!VAR "g_FlsApiAddressType" = "'Fls_AddressType'"!][!//
[!VAR "g_FlsApiLengthType" = "'Fls_LengthType'"!][!//
[!//
[!IF "$g_PartitionCount > 0"!][!//
  [!SELECT "FeePartitionConfiguration/*[1]"!][!//
    [!VAR "_firstTargetStr" = "''"!][!//
    [!IF "node:exists(FeePartitionTarget)"!][!//
      [!VAR "_firstTargetStr" = "string(node:value(FeePartitionTarget))"!][!//
    [!ENDIF!][!//
    [!IF "(node:refvalid(FeePartitionTarget) and node:exists(node:ref(FeePartitionTarget)/MemAccAddressAreaId)) or contains($_firstTargetStr, 'MemAcc')"!][!//
      [!VAR "g_IsMemAcc" = "'true'"!][!//
      [!VAR "g_MemoryVariant" = "'FEE_30_FLEXNOR_MEMORY_VARIANT_MEMACC'"!][!//
      [!VAR "g_MemoryIncludeFile" = "'MemAcc.h'"!][!//
      [!VAR "g_HasMemAccAreaId" = "'true'"!][!//
      [!IF "node:refvalid(FeePartitionTarget) and node:exists(node:ref(FeePartitionTarget)/MemAccAddressAreaId)"!][!//
        [!VAR "g_MemAccAreaId" = "num:i(node:ref(FeePartitionTarget)/MemAccAddressAreaId)"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDSELECT!][!//
[!ENDIF!][!//
[!//
[!IF "$g_IsMemAcc = 'false'"!][!//
  [!IF "node:exists(FeeGeneral/FeeFlsApi) and (count(FeeGeneral/FeeFlsApi/*) > 0)"!][!//
    [!VAR "g_IsFlsApi" = "'true'"!][!//
    [!VAR "g_MemoryVariant" = "'FEE_30_FLEXNOR_MEMORY_VARIANT_FLS'"!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsIncludeFile)"!][!//
      [!VAR "g_MemoryIncludeFile" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsIncludeFile))"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsGetStatus)"!][!VAR "g_FlsApiGetStatus" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsGetStatus))"!][!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsGetJobResult)"!][!VAR "g_FlsApiGetJobResult" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsGetJobResult))"!][!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsRead)"!][!VAR "g_FlsApiRead" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsRead))"!][!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsBlankCheck)"!][!VAR "g_FlsApiBlankCheck" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsBlankCheck))"!][!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsWrite)"!][!VAR "g_FlsApiWrite" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsWrite))"!][!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsErase)"!][!VAR "g_FlsApiErase" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsErase))"!][!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsCancel)"!][!VAR "g_FlsApiCancel" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsCancel))"!][!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsAddressType)"!][!VAR "g_FlsApiAddressType" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsAddressType))"!][!ENDIF!][!//
    [!IF "node:exists(FeeGeneral/FeeFlsApi/FeeFlsLengthType)"!][!VAR "g_FlsApiLengthType" = "string(node:value(FeeGeneral/FeeFlsApi/FeeFlsLengthType))"!][!ENDIF!][!//
  [!ELSE!][!//
    [!VAR "g_MemoryVariant" = "'FEE_30_FLEXNOR_MEMORY_VARIANT_FLS'"!][!//
    [!IF "$g_PartitionCount > 0"!][!//
      [!SELECT "FeePartitionConfiguration/*[1]"!][!//
        [!VAR "_flsTargetStr" = "''"!][!//
        [!IF "node:exists(FeePartitionTarget)"!][!//
          [!VAR "_flsTargetStr" = "string(node:value(FeePartitionTarget))"!][!//
        [!ENDIF!][!//
        [!IF "node:refvalid(FeePartitionTarget)"!][!//
          [!VAR "_modName" = "node:name(node:ref(FeePartitionTarget)/..)"!][!//
          [!IF "$_modName != ''"!][!//
            [!VAR "g_FlsModulePrefix" = "$_modName"!][!//
          [!ENDIF!][!//
        [!ELSEIF "contains($_flsTargetStr, '/Fls_')"!][!//
          [!VAR "_afterFls" = "concat('Fls_', substring-after($_flsTargetStr, '/Fls_'))"!][!//
          [!VAR "g_FlsModulePrefix" = "substring-before($_afterFls, '/')"!][!//
        [!ENDIF!][!//
      [!ENDSELECT!][!//
    [!ENDIF!][!//
    [!VAR "g_MemoryIncludeFile" = "concat($g_FlsModulePrefix, '.h')"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Helper macro: get erasedValue (uint8, e.g. 0xFFu) for the current FeePartitionConfiguration node */!][!//
[!MACRO "Fee_GetPartitionErasedValue"!][!//
[!NOCODE!][!//
[!VAR "_erasedInt" = "num:i(255)"!][!//
[!IF "$g_IsMemAcc = 'true'"!][!//
  [!IF "node:refvalid(FeePartitionTarget) and node:exists(node:ref(FeePartitionTarget)/MemAccSubAddressAreaConfiguration/*[1]/MemAccSectorBatchRef) and node:refvalid(node:ref(FeePartitionTarget)/MemAccSubAddressAreaConfiguration/*[1]/MemAccSectorBatchRef)"!][!//
    [!IF "node:exists(node:ref(node:ref(FeePartitionTarget)/MemAccSubAddressAreaConfiguration/*[1]/MemAccSectorBatchRef)/../../MemPublishedInformation/MemErasedValue)"!][!//
      [!VAR "_erasedInt" = "num:i(node:ref(node:ref(FeePartitionTarget)/MemAccSubAddressAreaConfiguration/*[1]/MemAccSectorBatchRef)/../../MemPublishedInformation/MemErasedValue)"!][!//
    [!ELSEIF "node:exists(node:ref(node:ref(FeePartitionTarget)/MemAccSubAddressAreaConfiguration/*[1]/MemAccSectorBatchRef)/../../../MemPublishedInformation/MemErasedValue)"!][!//
      [!VAR "_erasedInt" = "num:i(node:ref(node:ref(FeePartitionTarget)/MemAccSubAddressAreaConfiguration/*[1]/MemAccSectorBatchRef)/../../../MemPublishedInformation/MemErasedValue)"!][!//
    [!ELSEIF "node:exists(as:modconf('Mem')[1]/MemPublishedInformation/MemErasedValue)"!][!//
      [!VAR "_erasedInt" = "num:i(as:modconf('Mem')[1]/MemPublishedInformation/MemErasedValue)"!][!//
    [!ENDIF!][!//
  [!ELSEIF "node:exists(as:modconf('Mem')[1]/MemPublishedInformation/MemErasedValue)"!][!//
    [!VAR "_erasedInt" = "num:i(as:modconf('Mem')[1]/MemPublishedInformation/MemErasedValue)"!][!//
  [!ENDIF!][!//
[!ELSE!][!//
  [!IF "node:refvalid(FeePartitionTarget) and node:exists(node:ref(FeePartitionTarget)/../FlsPublishedInformation/FlsErasedValue)"!][!//
    [!VAR "_erasedInt" = "num:i(node:ref(FeePartitionTarget)/../FlsPublishedInformation/FlsErasedValue)"!][!//
  [!ELSEIF "node:exists(as:modconf('Fls')[1]/FlsPublishedInformation/FlsErasedValue)"!][!//
    [!VAR "_erasedInt" = "num:i(as:modconf('Fls')[1]/FlsPublishedInformation/FlsErasedValue)"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_erasedByte" = "num:i($_erasedInt mod 256)"!][!//
[!ENDNOCODE!][!//
[!CALL "Fee_HexU", "val"="$_erasedByte", "width"="2"!][!//
[!ENDMACRO!][!//
[!//
[!ENDSELECT!][!//
[!ENDNOCODE!][!//
[!ENDIF!][!//
