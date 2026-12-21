[!/* FiM_Model.m - Pure EB ECUC & cross-module model extraction matching SysService_Asr4FiM */!][!//
[!IF "not(var:defined('FIM_MODEL_M'))"!][!//
[!VAR "FIM_MODEL_M" = "'1'"!][!//
[!INCLUDE "FiM_Common.m"!][!//
[!NOCODE!][!//
[!//
[!IF "not(node:exists(as:modconf('FiM')[1]))"!][!//
  [!ERROR "FiM module configuration not found!"!][!//
[!ENDIF!][!//
[!SELECT "as:modconf('FiM')[1]"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 1. Variant & General Configuration (CmGeneralImporter + FiM_CfgHJet)
 * ------------------------------------------------------------------------- */!][!//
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
[!IF "contains($g_ImplVariant, 'POST-BUILD-LOADABLE')"!][!//
  [!VAR "g_IsPostbuildLoadable" = "'true'"!][!//
  [!VAR "g_IsPrecompile" = "'false'"!][!//
  [!VAR "g_PbCalDataSection" = "'FIM_PBCFG'"!][!//
[!ELSE!][!//
  [!VAR "g_IsPostbuildLoadable" = "'false'"!][!//
  [!VAR "g_IsPrecompile" = "'true'"!][!//
  [!VAR "g_PbCalDataSection" = "'FIM_CONST'"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_DummyStatement" = "'true'"!][!//
[!VAR "g_DummyStatementKind" = "'SelfAssignment'"!][!//
[!VAR "g_AtomicBitAccess" = "'false'"!][!//
[!VAR "g_AtomicVarAccess" = "'Atomic32BitAccess'"!][!//
[!VAR "g_BitOrder" = "'LSB_to_MSB'"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)"!][!//
  [!VAR "g_DummyStatementKind" = "string(node:value(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind))"!][!//
  [!IF "$g_DummyStatementKind != 'None'"!][!VAR "g_DummyStatement" = "'true'"!][!ELSE!][!VAR "g_DummyStatement" = "'false'"!][!ENDIF!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/DummyStatement)"!][!//
  [!IF "node:value(as:modconf('EcuC')[1]/EcucGeneral/DummyStatement) = 'true'"!][!VAR "g_DummyStatement" = "'true'"!][!ELSE!][!VAR "g_DummyStatement" = "'false'"!][!ENDIF!][!//
  [!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/DummyStatementKind)"!][!//
    [!VAR "g_DummyStatementKind" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/DummyStatementKind))"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield) and node:value(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield) = 'true'"!][!//
  [!VAR "g_AtomicBitAccess" = "'true'"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)"!][!//
  [!VAR "g_AtomicVarAccess" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess))"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder)"!][!//
  [!VAR "g_BitOrder" = "string(node:value(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder))"!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/BitOrder)"!][!//
  [!VAR "g_BitOrder" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/BitOrder))"!][!//
[!ENDIF!][!//
[!VAR "g_ProcessorDefine" = "'FIM_PROCESSOR_TONGXIN_THA6206'"!][!//
[!IF "ecu:has('FiM.Processor')"!][!VAR "g_ProcessorDefine" = "ecu:get('FiM.Processor')"!][!ENDIF!][!//
[!VAR "g_CompilerDefine" = "'FIM_COMP_LLVMHIGHTEC'"!][!//
[!IF "ecu:has('FiM.Compiler')"!][!VAR "g_CompilerDefine" = "ecu:get('FiM.Compiler')"!][!ENDIF!][!//
[!//
[!IF "not(node:exists(FiMGeneral/FiMDevErrorDetect)) or node:value(FiMGeneral/FiMDevErrorDetect) = 'true'"!][!VAR "g_DevErrorDetect" = "'true'"!][!ELSE!][!VAR "g_DevErrorDetect" = "'false'"!][!ENDIF!][!//
[!IF "not(node:exists(FiMGeneral/FiMSafeBswChecks)) or node:value(FiMGeneral/FiMSafeBswChecks) = 'true'"!][!VAR "g_SafeBswChecks" = "'true'"!][!ELSE!][!VAR "g_SafeBswChecks" = "'false'"!][!ENDIF!][!//
[!IF "node:exists(FiMGeneral/FiMVersionInfoApi) and node:value(FiMGeneral/FiMVersionInfoApi) = 'true'"!][!VAR "g_VersionInfoApi" = "'true'"!][!ELSE!][!VAR "g_VersionInfoApi" = "'false'"!][!ENDIF!][!//
[!IF "node:exists(FiMGeneral/FiMOBDSupport) and node:value(FiMGeneral/FiMOBDSupport) = 'true'"!][!VAR "g_FeatureOBD" = "'true'"!][!ELSE!][!VAR "g_FeatureOBD" = "'false'"!][!ENDIF!][!//
[!IF "not(node:exists(FiMGeneral/FiMUseRte)) or node:value(FiMGeneral/FiMUseRte) = 'true'"!][!VAR "g_UseRte" = "'true'"!][!ELSE!][!VAR "g_UseRte" = "'false'"!][!ENDIF!][!//
[!IF "node:exists(FiMGeneral/FiMOptimizationForInhibitionMasks) and node:value(FiMGeneral/FiMOptimizationForInhibitionMasks) = 'true'"!][!VAR "g_OptInhMasks" = "'true'"!][!ELSE!][!VAR "g_OptInhMasks" = "'false'"!][!ENDIF!][!//
[!IF "node:exists(FiMGeneral/FiMUserDefinedCompareAndSwap) and node:value(FiMGeneral/FiMUserDefinedCompareAndSwap) = 'true'"!][!VAR "g_UserDefinedCas" = "'true'"!][!ELSE!][!VAR "g_UserDefinedCas" = "'false'"!][!ENDIF!][!//
[!IF "node:exists(FiMGeneral/FiMCyclicFidCalculation) and node:value(FiMGeneral/FiMCyclicFidCalculation) = 'true'"!][!VAR "g_CyclicFidCalc" = "'true'"!][!ELSE!][!VAR "g_CyclicFidCalc" = "'false'"!][!ENDIF!][!//
[!IF "$g_CyclicFidCalc = 'true' and node:exists(FiMGeneral/FiMAffectedFIDsIdentification) and node:value(FiMGeneral/FiMAffectedFIDsIdentification) = 'true'"!][!VAR "g_AffectedFidsId" = "'true'"!][!ELSE!][!VAR "g_AffectedFidsId" = "'false'"!][!ENDIF!][!//
[!IF "node:exists(FiMGeneral/FiMCalibrationSupport) and node:value(FiMGeneral/FiMCalibrationSupport) = 'true'"!][!VAR "g_Calibration" = "'true'"!][!ELSE!][!VAR "g_Calibration" = "'false'"!][!ENDIF!][!//
[!IF "$g_Calibration = 'true' and node:exists(FiMGeneral/FiMGeneralCalibration/FiMCalibrationOfPendingConfigSupport) and node:value(FiMGeneral/FiMGeneralCalibration/FiMCalibrationOfPendingConfigSupport) = 'true'"!][!VAR "g_CalibPending" = "'true'"!][!ELSE!][!VAR "g_CalibPending" = "'false'"!][!ENDIF!][!//
[!//
[!VAR "g_CalibMaxPendingFidsPerEvent" = "num:i(0)"!][!//
[!IF "node:exists(FiMGeneral/FiMGeneralCalibration/FiMCalibrationMaxPendingFidsPerEvent)"!][!//
  [!VAR "g_CalibMaxPendingFidsPerEvent" = "num:i(FiMGeneral/FiMGeneralCalibration/FiMCalibrationMaxPendingFidsPerEvent)"!][!//
[!ENDIF!][!//
[!VAR "g_CalibMaxPendingEvents" = "num:i(1)"!][!//
[!IF "node:exists(FiMGeneral/FiMGeneralCalibration/FiMCalibrationMaxPendingEvents)"!][!//
  [!VAR "g_CalibMaxPendingEvents" = "num:i(FiMGeneral/FiMGeneralCalibration/FiMCalibrationMaxPendingEvents)"!][!//
[!ENDIF!][!//
[!VAR "g_CalibMaxAffectedLinks" = "num:i(1)"!][!//
[!IF "node:exists(FiMGeneral/FiMGeneralCalibration/FiMCalibrationMaxAffectedFIDEventLinks)"!][!//
  [!VAR "g_CalibMaxAffectedLinks" = "num:i(FiMGeneral/FiMGeneralCalibration/FiMCalibrationMaxAffectedFIDEventLinks)"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_MasterOsApp" = "'INVALID_OSAPPLICATION'"!][!//
[!IF "node:exists(FiMGeneral/FiMMasterOsApplicationRef) and node:refvalid(FiMGeneral/FiMMasterOsApplicationRef)"!][!//
  [!VAR "g_MasterOsApp" = "node:name(node:ref(FiMGeneral/FiMMasterOsApplicationRef))"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_HeaderInclusions" = "''"!][!//
[!IF "count(FiMGeneral/FiMHeaderFileInclusion/*) > 0"!][!//
  [!LOOP "FiMGeneral/FiMHeaderFileInclusion/*"!][!//
    [!VAR "_hf" = "string(node:value(.))"!][!//
    [!IF "$_hf != '' and $_hf != 'None'"!][!//
      [!VAR "g_HeaderInclusions" = "concat($g_HeaderInclusions, '|', $_hf)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "g_UserConfigFile" = "''"!][!//
[!IF "node:exists(FiMGeneral/FiMUserConfigFile)"!][!//
  [!VAR "_ucf" = "string(node:value(FiMGeneral/FiMUserConfigFile))"!][!//
  [!IF "$_ucf != '' and $_ucf != 'None'"!][!//
    [!VAR "g_UserConfigFile" = "$_ucf"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 2. Satellites (CmSatelliteImporter)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_SatIdList" = "''"!][!//
[!VAR "g_SatOsAppMap" = "''"!][!//
[!VAR "g_SatMaxStatesMap" = "''"!][!//
[!VAR "g_SatWordCountMap" = "''"!][!//
[!VAR "g_OsAppToSatIdxMap" = "''"!][!//
[!VAR "g_NumSatellites" = "num:i(0)"!][!//
[!//
[!LOOP "FiMConfigSet/FiMSatellite/*"!][!//
  [!VAR "_sIdx" = "$g_NumSatellites"!][!//
  [!VAR "_sOsApp" = "$g_MasterOsApp"!][!//
  [!IF "node:exists(FiMOsApplicationRef) and node:refvalid(FiMOsApplicationRef)"!][!//
    [!VAR "_sOsApp" = "node:name(node:ref(FiMOsApplicationRef))"!][!//
  [!ENDIF!][!//
  [!VAR "_sMaxStates" = "num:i(1)"!][!//
  [!IF "node:exists(FiMMaxNrInhStates)"!][!//
    [!VAR "_sMaxStates" = "num:i(FiMMaxNrInhStates)"!][!//
  [!ENDIF!][!//
  [!CALL "FiM_CeilDiv32Var", "n"="$_sMaxStates"!][!//
  [!VAR "_sWords" = "$g_Ret"!][!//
  [!IF "num:i($_sWords) < 1"!][!VAR "_sWords" = "num:i(1)"!][!ENDIF!][!//
  [!IF "$g_SatIdList = ''"!][!//
    [!VAR "g_SatIdList" = "string($_sIdx)"!][!//
  [!ELSE!][!//
    [!VAR "g_SatIdList" = "concat($g_SatIdList, '|', $_sIdx)"!][!//
  [!ENDIF!][!//
  [!VAR "g_SatOsAppMap" = "concat($g_SatOsAppMap, '~', $_sIdx, '::=', $_sOsApp, '~')"!][!//
  [!VAR "g_SatMaxStatesMap" = "concat($g_SatMaxStatesMap, '~', $_sIdx, '::=', $_sMaxStates, '~')"!][!//
  [!VAR "g_SatWordCountMap" = "concat($g_SatWordCountMap, '~', $_sIdx, '::=', $_sWords, '~')"!][!//
  [!CALL "FiM_MapSetVar", "map"="$g_OsAppToSatIdxMap", "key"="$_sOsApp", "val"="$_sIdx"!][!//
  [!VAR "g_OsAppToSatIdxMap" = "$g_MapRet"!][!//
  [!VAR "g_NumSatellites" = "num:i($g_NumSatellites + 1)"!][!//
[!ENDLOOP!][!//
[!//
[!IF "$g_NumSatellites = 0"!][!//
  [!VAR "g_NumSatellites" = "num:i(1)"!][!//
  [!VAR "g_SatIdList" = "'0'"!][!//
  [!VAR "g_SatOsAppMap" = "concat('~0::=', $g_MasterOsApp, '~')"!][!//
  [!VAR "g_SatMaxStatesMap" = "'~0::=1~'"!][!//
  [!VAR "g_SatWordCountMap" = "'~0::=1~'"!][!//
  [!VAR "g_OsAppToSatIdxMap" = "concat('~', $g_MasterOsApp, '::=0~')"!][!//
[!ENDIF!][!//
[!IF "$g_NumSatellites > 1"!][!VAR "g_MultiSatellites" = "'true'"!][!ELSE!][!VAR "g_MultiSatellites" = "'false'"!][!ENDIF!][!//
[!//
[!/* Resolve master satellite index (fallback 0) */!][!//
[!CALL "FiM_MapGetVar", "map"="$g_OsAppToSatIdxMap", "key"="$g_MasterOsApp", "default"="'0'"!][!//
[!VAR "g_MasterSatIdx" = "num:i($g_Ret)"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 3. FIDs (CmFidImporter) - ordered ascending by FiMFunctionId
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_FidOrderIds" = "''"!][!//
[!VAR "g_FidIdToNameMap" = "''"!][!//
[!VAR "g_FidIdToMaxEventsMap" = "''"!][!//
[!VAR "g_NumFids" = "num:i(0)"!][!//
[!VAR "g_MaxFidId" = "num:i(0)"!][!//
[!//
[!LOOP "node:order(FiMConfigSet/FiMFID/*, 'num:i(FiMFunctionId)')"!][!//
  [!VAR "_fId" = "num:i(FiMFunctionId)"!][!//
  [!VAR "_fName" = "node:name(.)"!][!//
  [!VAR "_fMaxEv" = "num:i(1)"!][!//
  [!IF "node:exists(FiMMaxEvents)"!][!//
    [!VAR "_fMaxEv" = "num:i(FiMMaxEvents)"!][!//
  [!ENDIF!][!//
  [!IF "$g_FidOrderIds = ''"!][!//
    [!VAR "g_FidOrderIds" = "string($_fId)"!][!//
  [!ELSE!][!//
    [!VAR "g_FidOrderIds" = "concat($g_FidOrderIds, '|', $_fId)"!][!//
  [!ENDIF!][!//
  [!VAR "g_FidIdToNameMap" = "concat($g_FidIdToNameMap, '~', $_fId, '::=', $_fName, '~')"!][!//
  [!VAR "g_FidIdToMaxEventsMap" = "concat($g_FidIdToMaxEventsMap, '~', $_fId, '::=', $_fMaxEv, '~')"!][!//
  [!VAR "g_NumFids" = "num:i($g_NumFids + 1)"!][!//
  [!IF "$_fId > $g_MaxFidId"!][!VAR "g_MaxFidId" = "$_fId"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_FidUnusedVal" = "num:i($g_MaxFidId + 1)"!][!//
[!IF "$g_NumFids = 0"!][!VAR "g_FidUnusedVal" = "num:i(1)"!][!ENDIF!][!//
[!//
[!VAR "g_MaxHandledFidsPerCycle" = "num:i(0)"!][!//
[!IF "$g_CyclicFidCalc = 'true'"!][!//
  [!IF "node:exists(FiMGeneral/FiMMaxHandledFidsPerCycle)"!][!//
    [!VAR "g_MaxHandledFidsPerCycle" = "num:i(FiMGeneral/FiMMaxHandledFidsPerCycle)"!][!//
  [!ELSE!][!//
    [!VAR "g_MaxHandledFidsPerCycle" = "$g_NumFids"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 4. Dem Events (CmEventImporter) - ordered ascending by DemEventId
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_AllEventOrderIds" = "''"!][!//
[!VAR "g_EvIdToShortNameMap" = "''"!][!//
[!VAR "g_EvIdToSymNameMap" = "''"!][!//
[!VAR "g_EvIdToSatIdxMap" = "''"!][!//
[!VAR "g_NumAllDemEvents" = "num:i(0)"!][!//
[!//
[!IF "node:exists(as:modconf('Dem')[1]/DemConfigSet)"!][!//
  [!LOOP "node:order(as:modconf('Dem')[1]/DemConfigSet/DemEventParameter/*, 'num:i(DemEventId)')"!][!//
    [!VAR "_eId" = "num:i(DemEventId)"!][!//
    [!VAR "_eName" = "node:name(.)"!][!//
    [!VAR "_eSym" = "concat('DemConf_DemEventParameter_', $_eName)"!][!//
    [!VAR "_eOsApp" = "$g_MasterOsApp"!][!//
    [!IF "node:exists(DemEventOsApplicationRef) and node:refvalid(DemEventOsApplicationRef)"!][!//
      [!VAR "_eOsApp" = "node:name(node:ref(DemEventOsApplicationRef))"!][!//
    [!ENDIF!][!//
    [!CALL "FiM_MapGetVar", "map"="$g_OsAppToSatIdxMap", "key"="$_eOsApp", "default"="string($g_MasterSatIdx)"!][!//
    [!VAR "_eSat" = "$g_Ret"!][!//
    [!IF "$g_AllEventOrderIds = ''"!][!//
      [!VAR "g_AllEventOrderIds" = "string($_eId)"!][!//
    [!ELSE!][!//
      [!VAR "g_AllEventOrderIds" = "concat($g_AllEventOrderIds, '|', $_eId)"!][!//
    [!ENDIF!][!//
    [!VAR "g_EvIdToShortNameMap" = "concat($g_EvIdToShortNameMap, '~', $_eId, '::=', $_eName, '~')"!][!//
    [!VAR "g_EvIdToSymNameMap" = "concat($g_EvIdToSymNameMap, '~', $_eId, '::=', $_eSym, '~')"!][!//
    [!VAR "g_EvIdToSatIdxMap" = "concat($g_EvIdToSatIdxMap, '~', $_eId, '::=', $_eSat, '~')"!][!//
    [!VAR "g_NumAllDemEvents" = "num:i($g_NumAllDemEvents + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 5. Inhibition Configurations & Mask Optimization (CmInhConfigImporter)
 *    Mask order:
 *      1 = FIM_INHCODE_LAST_FAILED
 *      2 = FIM_INHCODE_NOT_TESTED
 *      3 = FIM_INHCODE_TESTED
 *      4 = FIM_INHCODE_TESTED_AND_FAILED
 *      5 = FIM_INHCODE_NOT_TESTED_OR_FAILED
 *      6 = FIM_INHCODE_PENDING
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_UsedEvSet" = "''"!][!//
[!VAR "g_PendingEvSet" = "''"!][!//
[!VAR "g_TripleSet" = "''"!][!//
[!VAR "g_FidEvSet" = "''"!][!//
[!VAR "g_FidEvPairs" = "''"!][!//
[!VAR "g_FidToEvsMap" = "''"!][!//
[!VAR "g_FidToPendEvSet" = "''"!][!//
[!VAR "g_EvToPendFidsMap" = "''"!][!//
[!//
[!LOOP "FiMConfigSet/FiMInhibitionConfiguration/*"!][!//
  [!IF "node:exists(FiMInhFunctionIdRef) and node:refvalid(FiMInhFunctionIdRef) and node:exists(FiMInhInhibitionMask)"!][!//
    [!VAR "_icFidId" = "num:i(node:ref(FiMInhFunctionIdRef)/FiMFunctionId)"!][!//
    [!VAR "_icMaskLit" = "string(node:value(FiMInhInhibitionMask))"!][!//
    [!VAR "_icMaskOrd" = "'0'"!][!//
    [!IF "$_icMaskLit = 'FIM_LAST_FAILED'"!][!VAR "_icMaskOrd" = "'1'"!][!//
    [!ELSEIF "$_icMaskLit = 'FIM_NOT_TESTED'"!][!VAR "_icMaskOrd" = "'2'"!][!//
    [!ELSEIF "$_icMaskLit = 'FIM_TESTED'"!][!VAR "_icMaskOrd" = "'3'"!][!//
    [!ELSEIF "$_icMaskLit = 'FIM_TESTED_AND_FAILED'"!][!VAR "_icMaskOrd" = "'4'"!][!//
    [!ELSEIF "$_icMaskLit = 'FIM_NOT_TESTED_OR_FAILED'"!][!VAR "_icMaskOrd" = "'5'"!][!//
    [!ELSEIF "$_icMaskLit = 'FIM_PENDING'"!][!VAR "_icMaskOrd" = "'6'"!][!//
    [!ENDIF!][!//
    [!IF "$_icMaskOrd != '0'"!][!//
      [!/* Support multi-valued FiMInhEventRef/* as well as single reference fallback */!][!//
      [!VAR "_evRefNodes" = "count(FiMInhEventRef/*[node:refvalid(.)])"!][!//
      [!IF "$_evRefNodes > 0"!][!//
        [!LOOP "FiMInhEventRef/*[node:refvalid(.)]"!][!//
          [!VAR "_icEvId" = "num:i(node:ref(.)/DemEventId)"!][!//
          [!VAR "_uTok" = "concat('~', $_icEvId, '~')"!][!//
          [!IF "not(contains($g_UsedEvSet, $_uTok))"!][!VAR "g_UsedEvSet" = "concat($g_UsedEvSet, $_uTok)"!][!ENDIF!][!//
          [!VAR "_tKey" = "concat('~', $_icFidId, '_', $_icEvId, '_', $_icMaskOrd, '~')"!][!//
          [!IF "not(contains($g_TripleSet, $_tKey))"!][!VAR "g_TripleSet" = "concat($g_TripleSet, $_tKey)"!][!ENDIF!][!//
          [!IF "$_icMaskOrd = '6'"!][!//
            [!IF "not(contains($g_PendingEvSet, $_uTok))"!][!VAR "g_PendingEvSet" = "concat($g_PendingEvSet, $_uTok)"!][!ENDIF!][!//
          [!ELSE!][!//
            [!VAR "_feTok" = "concat('~', $_icFidId, '_', $_icEvId, '~')"!][!//
            [!IF "not(contains($g_FidEvSet, $_feTok))"!][!//
              [!VAR "g_FidEvSet" = "concat($g_FidEvSet, $_feTok)"!][!//
              [!VAR "g_FidEvPairs" = "concat($g_FidEvPairs, '|', $_icFidId, '_', $_icEvId)"!][!//
              [!CALL "FiM_MapGetVar", "map"="$g_FidToEvsMap", "key"="string($_icFidId)", "default"="''"!][!//
              [!IF "$g_Ret = ''"!][!VAR "_nv" = "string($_icEvId)"!][!ELSE!][!VAR "_nv" = "concat($g_Ret, ',', $_icEvId)"!][!ENDIF!][!//
              [!CALL "FiM_MapSetVar", "map"="$g_FidToEvsMap", "key"="string($_icFidId)", "val"="$_nv"!][!//
              [!VAR "g_FidToEvsMap" = "$g_MapRet"!][!//
            [!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ELSEIF "node:exists(FiMInhEventRef) and node:refvalid(FiMInhEventRef)"!][!//
        [!VAR "_icEvId" = "num:i(node:ref(FiMInhEventRef)/DemEventId)"!][!//
        [!VAR "_uTok" = "concat('~', $_icEvId, '~')"!][!//
        [!IF "not(contains($g_UsedEvSet, $_uTok))"!][!VAR "g_UsedEvSet" = "concat($g_UsedEvSet, $_uTok)"!][!ENDIF!][!//
        [!VAR "_tKey" = "concat('~', $_icFidId, '_', $_icEvId, '_', $_icMaskOrd, '~')"!][!//
        [!IF "not(contains($g_TripleSet, $_tKey))"!][!VAR "g_TripleSet" = "concat($g_TripleSet, $_tKey)"!][!ENDIF!][!//
        [!IF "$_icMaskOrd = '6'"!][!//
          [!IF "not(contains($g_PendingEvSet, $_uTok))"!][!VAR "g_PendingEvSet" = "concat($g_PendingEvSet, $_uTok)"!][!ENDIF!][!//
        [!ELSE!][!//
          [!VAR "_feTok" = "concat('~', $_icFidId, '_', $_icEvId, '~')"!][!//
          [!IF "not(contains($g_FidEvSet, $_feTok))"!][!//
            [!VAR "g_FidEvSet" = "concat($g_FidEvSet, $_feTok)"!][!//
            [!VAR "g_FidEvPairs" = "concat($g_FidEvPairs, '|', $_icFidId, '_', $_icEvId)"!][!//
            [!CALL "FiM_MapGetVar", "map"="$g_FidToEvsMap", "key"="string($_icFidId)", "default"="''"!][!//
            [!IF "$g_Ret = ''"!][!VAR "_nv" = "string($_icEvId)"!][!ELSE!][!VAR "_nv" = "concat($g_Ret, ',', $_icEvId)"!][!ENDIF!][!//
            [!CALL "FiM_MapSetVar", "map"="$g_FidToEvsMap", "key"="string($_icFidId)", "val"="$_nv"!][!//
            [!VAR "g_FidToEvsMap" = "$g_MapRet"!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!//
[!/* Apply OptimizationForInhibitionMasks: (LAST_FAILED + NOT_TESTED) -> NOT_TESTED_OR_FAILED */!][!//
[!VAR "g_MergedPairSet" = "''"!][!//
[!IF "$g_OptInhMasks = 'true' and $g_FidEvPairs != ''"!][!//
  [!VAR "_pairClean" = "substring($g_FidEvPairs, 2)"!][!//
  [!LOOP "text:split($_pairClean, '|')"!][!//
    [!VAR "_pStr" = "string(.)"!][!//
    [!VAR "_k1" = "concat('~', $_pStr, '_1~')"!][!//
    [!VAR "_k2" = "concat('~', $_pStr, '_2~')"!][!//
    [!IF "contains($g_TripleSet, $_k1) and contains($g_TripleSet, $_k2)"!][!//
      [!VAR "g_MergedPairSet" = "concat($g_MergedPairSet, '~', $_pStr, '~')"!][!//
      [!VAR "_k5" = "concat('~', $_pStr, '_5~')"!][!//
      [!IF "not(contains($g_TripleSet, $_k5))"!][!//
        [!VAR "g_TripleSet" = "concat($g_TripleSet, $_k5)"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 6. Build EventIdTable Rows (EventDataCreator)
 *    Row format in g_EventTableRows: "EventId|EventSatIdx|SatInfoIdx|SymComment"
 *    Row 0 is always FIM_DEM_EVENT_INVALID (0|0|0|0).
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_EvIdToTableIdxMap" = "''"!][!//
[!VAR "g_EventRowList" = "'0|0|0|0'"!][!//
[!VAR "g_EventIdTableSize" = "num:i(1)"!][!//
[!VAR "g_ActiveEventOrderIds" = "''"!][!//
[!VAR "g_SatCounterMap" = "''"!][!//
[!//
[!IF "$g_AllEventOrderIds != ''"!][!//
  [!LOOP "text:split($g_AllEventOrderIds, '|')"!][!//
    [!VAR "_aeId" = "string(.)"!][!//
    [!VAR "_uTok" = "concat('~', $_aeId, '~')"!][!//
    [!VAR "_inTbl" = "'false'"!][!//
    [!IF "$g_Calibration = 'true'"!][!//
      [!VAR "_inTbl" = "'true'"!][!//
    [!ELSEIF "contains($g_UsedEvSet, $_uTok)"!][!//
      [!VAR "_inTbl" = "'true'"!][!//
    [!ENDIF!][!//
    [!IF "$_inTbl = 'true'"!][!//
      [!CALL "FiM_MapGetVar", "map"="$g_EvIdToSatIdxMap", "key"="$_aeId", "default"="'0'"!][!//
      [!VAR "_aeSat" = "$g_Ret"!][!//
      [!CALL "FiM_MapGetVar", "map"="$g_SatCounterMap", "key"="$_aeSat", "default"="'0'"!][!//
      [!VAR "_aeSatCnt" = "num:i($g_Ret)"!][!//
      [!CALL "FiM_MapSetVar", "map"="$g_SatCounterMap", "key"="$_aeSat", "val"="string(num:i($_aeSatCnt + 1))"!][!//
      [!VAR "g_SatCounterMap" = "$g_MapRet"!][!//
      [!CALL "FiM_MapGetVar", "map"="$g_EvIdToShortNameMap", "key"="$_aeId", "default"="$_aeId"!][!//
      [!VAR "_aeShort" = "$g_Ret"!][!//
      [!VAR "g_EventRowList" = "concat($g_EventRowList, ';', $_aeId, '|', $_aeSatCnt, '|', $_aeSat, '|', $_aeShort)"!][!//
      [!VAR "g_EvIdToTableIdxMap" = "concat($g_EvIdToTableIdxMap, '~', $_aeId, '::=', $g_EventIdTableSize, '~')"!][!//
      [!VAR "g_EventIdTableSize" = "num:i($g_EventIdTableSize + 1)"!][!//
      [!IF "$g_ActiveEventOrderIds = ''"!][!//
        [!VAR "g_ActiveEventOrderIds" = "$_aeId"!][!//
      [!ELSE!][!//
        [!VAR "g_ActiveEventOrderIds" = "concat($g_ActiveEventOrderIds, '|', $_aeId)"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 7. Build InhConfigTable & FidTable Metadata (InhCfgDataCreator + FidDataCreator)
 *    Note: InhCode enum literals in C:
 *      1 -> FIM_INHCODE_LAST_FAILED
 *      2 -> FIM_INHCODE_NOT_TESTED
 *      3 -> FIM_INHCODE_TESTED
 *      4 -> FIM_INHCODE_TESTED_AND_FAILED
 *      5 -> FIM_INHCODE_NOT_TESTED_OR_FAILED
 *    Each row in g_InhConfigRows: "EventTableIdx|InhCodeLiteral|Comment"
 *    Each row in g_FidTableRows:  "StartIdx|EndIdx|UsedBool|FidSymName"
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_InhCodeNameMap" = "'~1::=FIM_INHCODE_LAST_FAILED~~2::=FIM_INHCODE_NOT_TESTED~~3::=FIM_INHCODE_TESTED~~4::=FIM_INHCODE_TESTED_AND_FAILED~~5::=FIM_INHCODE_NOT_TESTED_OR_FAILED~'"!][!//
[!VAR "g_InhConfigRows" = "''"!][!//
[!VAR "g_InhConfigTableSize" = "num:i(0)"!][!//
[!VAR "g_FidRangeMap" = "''"!][!//
[!VAR "g_MaskLoopList" = "'1|2|3|4|5'"!][!//
[!//
[!IF "$g_FidOrderIds != ''"!][!//
  [!LOOP "text:split($g_FidOrderIds, '|')"!][!//
    [!VAR "_fId" = "string(.)"!][!//
    [!VAR "_fStartIdx" = "$g_InhConfigTableSize"!][!//
    [!VAR "_fCount" = "num:i(0)"!][!//
    [!CALL "FiM_MapGetVar", "map"="$g_FidToEvsMap", "key"="$_fId", "default"="''"!][!//
    [!VAR "_fEvRaw" = "$g_Ret"!][!//
    [!IF "$_fEvRaw != ''"!][!//
      [!VAR "_fEvSorted" = "''"!][!//
      [!LOOP "num:order(text:split($_fEvRaw, ','))"!][!//
        [!IF "$_fEvSorted = ''"!][!VAR "_fEvSorted" = "string(.)"!][!ELSE!][!VAR "_fEvSorted" = "concat($_fEvSorted, '|', string(.))"!][!ENDIF!][!//
      [!ENDLOOP!][!//
      [!LOOP "text:split($g_MaskLoopList, '|')"!][!//
        [!VAR "_mOrd" = "string(.)"!][!//
        [!CALL "FiM_MapGetVar", "map"="$g_InhCodeNameMap", "key"="$_mOrd", "default"="'FIM_INHCODE_TESTED'"!][!//
        [!VAR "_mName" = "$g_Ret"!][!//
        [!LOOP "text:split($_fEvSorted, '|')"!][!//
          [!VAR "_evId" = "string(.)"!][!//
          [!VAR "_tKey" = "concat('~', $_fId, '_', $_evId, '_', $_mOrd, '~')"!][!//
          [!VAR "_pKey" = "concat('~', $_fId, '_', $_evId, '~')"!][!//
          [!VAR "_suppressed" = "'false'"!][!//
          [!IF "($_mOrd = '1' or $_mOrd = '2') and contains($g_MergedPairSet, $_pKey)"!][!//
            [!VAR "_suppressed" = "'true'"!][!//
          [!ENDIF!][!//
          [!IF "contains($g_TripleSet, $_tKey) and $_suppressed = 'false'"!][!//
            [!CALL "FiM_MapGetVar", "map"="$g_EvIdToTableIdxMap", "key"="$_evId", "default"="'0'"!][!//
            [!VAR "_evTblIdx" = "$g_Ret"!][!//
            [!CALL "FiM_MapGetVar", "map"="$g_EvIdToSymNameMap", "key"="$_evId", "default"="$_evId"!][!//
            [!VAR "_evSym" = "$g_Ret"!][!//
            [!VAR "_cmt" = "concat('Event, Mask at generation time: ', $_evSym, ', ', $_mName)"!][!//
            [!VAR "_row" = "concat($_evTblIdx, '|', $_mName, '|', $_cmt)"!][!//
            [!IF "$g_InhConfigRows = ''"!][!VAR "g_InhConfigRows" = "$_row"!][!ELSE!][!VAR "g_InhConfigRows" = "concat($g_InhConfigRows, ';', $_row)"!][!ENDIF!][!//
            [!VAR "g_InhConfigTableSize" = "num:i($g_InhConfigTableSize + 1)"!][!//
            [!VAR "_fCount" = "num:i($_fCount + 1)"!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
    [!IF "$g_Calibration = 'true'"!][!//
      [!CALL "FiM_MapGetVar", "map"="$g_FidIdToMaxEventsMap", "key"="$_fId", "default"="'1'"!][!//
      [!VAR "_maxRel" = "num:i($g_Ret)"!][!//
      [!IF "$_fCount < $_maxRel"!][!//
        [!VAR "_padN" = "num:i($_maxRel - $_fCount)"!][!//
        [!FOR "_pi" = "1" TO "$_padN"!][!//
          [!VAR "_row" = "'0|FIM_INHCODE_TESTED|Generated for calibration'"!][!//
          [!IF "$g_InhConfigRows = ''"!][!VAR "g_InhConfigRows" = "$_row"!][!ELSE!][!VAR "g_InhConfigRows" = "concat($g_InhConfigRows, ';', $_row)"!][!ENDIF!][!//
          [!VAR "g_InhConfigTableSize" = "num:i($g_InhConfigTableSize + 1)"!][!//
          [!VAR "_fCount" = "num:i($_fCount + 1)"!][!//
        [!ENDFOR!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "$_fCount > 0"!][!//
      [!VAR "g_FidRangeMap" = "concat($g_FidRangeMap, '~', $_fId, '::=', $_fStartIdx, '|', num:i($_fStartIdx + $_fCount), '|TRUE~')"!][!//
    [!ELSE!][!//
      [!VAR "g_FidRangeMap" = "concat($g_FidRangeMap, '~', $_fId, '::=NO|NO|FALSE~')"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* Compute minimal CSL types for FidTable StartIdx/EndIdx & InhConfigTable.EventIdTableIdx */!][!//
[!CALL "FiM_CalcUnsignedTypeVar", "maxVal"="$g_InhConfigTableSize"!][!//
[!VAR "g_InhCfgIdxType" = "$g_Ret"!][!//
[!CALL "FiM_NoSentinelVar", "cType"="$g_InhCfgIdxType"!][!//
[!VAR "g_NoInhCfgIdxVal" = "$g_Ret"!][!//
[!//
[!CALL "FiM_CalcUnsignedTypeVar", "maxVal"="$g_EventIdTableSize"!][!//
[!VAR "g_EvTblIdxType" = "$g_Ret"!][!//
[!//
[!CALL "FiM_CalcUnsignedTypeVar", "maxVal"="$g_NumSatellites"!][!//
[!VAR "g_SatInfoIdxType" = "$g_Ret"!][!//
[!//
[!/* Build concrete g_FidTableRows with resolved Start/End/Used/SymName */!][!//
[!VAR "g_FidTableRows" = "''"!][!//
[!IF "$g_FidOrderIds != ''"!][!//
  [!LOOP "text:split($g_FidOrderIds, '|')"!][!//
    [!VAR "_fId" = "string(.)"!][!//
    [!CALL "FiM_MapGetVar", "map"="$g_FidIdToNameMap", "key"="$_fId", "default"="$_fId"!][!//
    [!VAR "_fName" = "$g_Ret"!][!//
    [!VAR "_fSym" = "concat('FiMConf_FiMFID_', $_fName)"!][!//
    [!CALL "FiM_MapGetVar", "map"="$g_FidRangeMap", "key"="$_fId", "default"="'NO|NO|FALSE'"!][!//
    [!VAR "_rng" = "$g_Ret"!][!//
    [!VAR "_st" = "substring-before($_rng, '|')"!][!//
    [!VAR "_rng2" = "substring-after($_rng, '|')"!][!//
    [!VAR "_en" = "substring-before($_rng2, '|')"!][!//
    [!VAR "_us" = "substring-after($_rng2, '|')"!][!//
    [!IF "$_st = 'NO'"!][!VAR "_stC" = "$g_NoInhCfgIdxVal"!][!ELSE!][!VAR "_stC" = "concat($_st, 'u')"!][!ENDIF!][!//
    [!IF "$_en = 'NO'"!][!VAR "_enC" = "$g_NoInhCfgIdxVal"!][!ELSE!][!VAR "_enC" = "concat($_en, 'u')"!][!ENDIF!][!//
    [!VAR "_row" = "concat($_stC, '|', $_enC, '|', $_us, '|', $_fSym)"!][!//
    [!IF "$g_FidTableRows = ''"!][!VAR "g_FidTableRows" = "$_row"!][!ELSE!][!VAR "g_FidTableRows" = "concat($g_FidTableRows, ';', $_row)"!][!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 8. Build EventToFidTable & EventToFidIdxTable (EventDataCreator)
 *    Only active when AffectedFIDsIdentification && !Calibration
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_EventToFidList" = "''"!][!//
[!VAR "g_EventToFidIdxList" = "'0'"!][!//
[!VAR "g_EventToFidTableSize" = "num:i(0)"!][!//
[!VAR "g_EventToFidIdxTableSize" = "num:i(1)"!][!//
[!//
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
  [!VAR "_etfOffset" = "num:i(0)"!][!//
  [!IF "$g_ActiveEventOrderIds != ''"!][!//
    [!LOOP "text:split($g_ActiveEventOrderIds, '|')"!][!//
      [!VAR "_evId" = "string(.)"!][!//
      [!VAR "g_EventToFidIdxList" = "concat($g_EventToFidIdxList, '|', $_etfOffset)"!][!//
      [!VAR "g_EventToFidIdxTableSize" = "num:i($g_EventToFidIdxTableSize + 1)"!][!//
      [!IF "$g_FidOrderIds != ''"!][!//
        [!LOOP "text:split($g_FidOrderIds, '|')"!][!//
          [!VAR "_fId" = "string(.)"!][!//
          [!VAR "_pKey" = "concat('~', $_fId, '_', $_evId, '~')"!][!//
          [!IF "contains($g_FidEvSet, $_pKey)"!][!//
            [!CALL "FiM_MapGetVar", "map"="$g_FidIdToNameMap", "key"="$_fId", "default"="$_fId"!][!//
            [!VAR "_fSym" = "concat('FiMConf_FiMFID_', $g_Ret)"!][!//
            [!IF "$g_EventToFidList = ''"!][!VAR "g_EventToFidList" = "$_fSym"!][!ELSE!][!VAR "g_EventToFidList" = "concat($g_EventToFidList, '|', $_fSym)"!][!ENDIF!][!//
            [!VAR "_etfOffset" = "num:i($_etfOffset + 1)"!][!//
            [!VAR "g_EventToFidTableSize" = "num:i($g_EventToFidTableSize + 1)"!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!VAR "g_EventToFidIdxList" = "concat($g_EventToFidIdxList, '|', $_etfOffset)"!][!//
  [!VAR "g_EventToFidIdxTableSize" = "num:i($g_EventToFidIdxTableSize + 1)"!][!//
  [!/* Trailing dummy 0u */!][!//
  [!IF "$g_EventToFidList = ''"!][!VAR "g_EventToFidList" = "'0u'"!][!ELSE!][!VAR "g_EventToFidList" = "concat($g_EventToFidList, '|0u')"!][!ENDIF!][!//
  [!VAR "g_EventToFidTableSize" = "num:i($g_EventToFidTableSize + 1)"!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 9. Build EventIdPendingTable & EventToFidPendingTable (EventPendingDataCreator)
 *    Row format in g_EventPendRows: "EventIdExpr|OffsetOrZero|Comment"
 *    Row format in g_EventToFidPendRows: "FidExpr|Comment"
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_EventPendRows" = "''"!][!//
[!VAR "g_EventIdPendingTableSize" = "num:i(0)"!][!//
[!VAR "g_EventToFidPendRows" = "''"!][!//
[!VAR "g_EventToFidPendingTableSize" = "num:i(0)"!][!//
[!//
[!IF "$g_CalibPending = 'true'"!][!//
  [!VAR "_pendRowIdx" = "num:i(0)"!][!//
  [!IF "$g_ActiveEventOrderIds != ''"!][!//
    [!LOOP "text:split($g_ActiveEventOrderIds, '|')"!][!//
      [!VAR "_evId" = "string(.)"!][!//
      [!IF "contains($g_PendingEvSet, concat('~', $_evId, '~')) and $_pendRowIdx < $g_CalibMaxPendingEvents"!][!//
        [!CALL "FiM_MapGetVar", "map"="$g_EvIdToSymNameMap", "key"="$_evId", "default"="$_evId"!][!//
        [!VAR "_evSym" = "$g_Ret"!][!//
        [!VAR "_row" = "concat($_evSym, '|0|Event at generation time: ', $_evSym)"!][!//
        [!IF "$g_EventPendRows = ''"!][!VAR "g_EventPendRows" = "$_row"!][!ELSE!][!VAR "g_EventPendRows" = "concat($g_EventPendRows, ';', $_row)"!][!ENDIF!][!//
        [!VAR "_slot" = "num:i(0)"!][!//
        [!IF "$g_FidOrderIds != ''"!][!//
          [!LOOP "text:split($g_FidOrderIds, '|')"!][!//
            [!VAR "_fId" = "string(.)"!][!//
            [!IF "contains($g_TripleSet, concat('~', $_fId, '_', $_evId, '_6~')) and $_slot < $g_CalibMaxPendingFidsPerEvent"!][!//
              [!CALL "FiM_MapGetVar", "map"="$g_FidIdToNameMap", "key"="$_fId", "default"="$_fId"!][!//
              [!VAR "_fSym" = "concat('FiMConf_FiMFID_', $g_Ret)"!][!//
              [!VAR "_fRow" = "concat($_fSym, '|FiM_EventIdPendingTable[', $_pendRowIdx, '] Fid at generation time: ', $_fSym)"!][!//
              [!IF "$g_EventToFidPendRows = ''"!][!VAR "g_EventToFidPendRows" = "$_fRow"!][!ELSE!][!VAR "g_EventToFidPendRows" = "concat($g_EventToFidPendRows, ';', $_fRow)"!][!ENDIF!][!//
              [!VAR "g_EventToFidPendingTableSize" = "num:i($g_EventToFidPendingTableSize + 1)"!][!//
              [!VAR "_slot" = "num:i($_slot + 1)"!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
        [!IF "$_slot < $g_CalibMaxPendingFidsPerEvent"!][!//
          [!FOR "_sp" = "1" TO "num:i($g_CalibMaxPendingFidsPerEvent - $_slot)"!][!//
            [!VAR "_fRow" = "concat('FIM_FID_UNUSED|FiM_EventIdPendingTable[', $_pendRowIdx, '] Generated for calibration')"!][!//
            [!IF "$g_EventToFidPendRows = ''"!][!VAR "g_EventToFidPendRows" = "$_fRow"!][!ELSE!][!VAR "g_EventToFidPendRows" = "concat($g_EventToFidPendRows, ';', $_fRow)"!][!ENDIF!][!//
            [!VAR "g_EventToFidPendingTableSize" = "num:i($g_EventToFidPendingTableSize + 1)"!][!//
          [!ENDFOR!][!//
        [!ENDIF!][!//
        [!VAR "g_EventIdPendingTableSize" = "num:i($g_EventIdPendingTableSize + 1)"!][!//
        [!VAR "_pendRowIdx" = "num:i($_pendRowIdx + 1)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!IF "$_pendRowIdx < $g_CalibMaxPendingEvents"!][!//
    [!VAR "_padRows" = "num:i($g_CalibMaxPendingEvents - $_pendRowIdx)"!][!//
    [!FOR "_pr" = "1" TO "$_padRows"!][!//
      [!VAR "_row" = "'FIM_DEM_EVENT_INVALID|0|Generated for calibration'"!][!//
      [!IF "$g_EventPendRows = ''"!][!VAR "g_EventPendRows" = "$_row"!][!ELSE!][!VAR "g_EventPendRows" = "concat($g_EventPendRows, ';', $_row)"!][!ENDIF!][!//
      [!FOR "_sp" = "1" TO "$g_CalibMaxPendingFidsPerEvent"!][!//
        [!VAR "_fRow" = "concat('FIM_FID_UNUSED|FiM_EventIdPendingTable[', $_pendRowIdx, '] Generated for calibration')"!][!//
        [!IF "$g_EventToFidPendRows = ''"!][!VAR "g_EventToFidPendRows" = "$_fRow"!][!ELSE!][!VAR "g_EventToFidPendRows" = "concat($g_EventToFidPendRows, ';', $_fRow)"!][!ENDIF!][!//
        [!VAR "g_EventToFidPendingTableSize" = "num:i($g_EventToFidPendingTableSize + 1)"!][!//
      [!ENDFOR!][!//
      [!VAR "g_EventIdPendingTableSize" = "num:i($g_EventIdPendingTableSize + 1)"!][!//
      [!VAR "_pendRowIdx" = "num:i($_pendRowIdx + 1)"!][!//
    [!ENDFOR!][!//
  [!ENDIF!][!//
  [!/* Dummy row */!][!//
  [!VAR "_dRow" = "'FIM_DEM_EVENT_INVALID|0|Dummy row'"!][!//
  [!IF "$g_EventPendRows = ''"!][!VAR "g_EventPendRows" = "$_dRow"!][!ELSE!][!VAR "g_EventPendRows" = "concat($g_EventPendRows, ';', $_dRow)"!][!ENDIF!][!//
  [!VAR "g_EventIdPendingTableSize" = "num:i($g_EventIdPendingTableSize + 1)"!][!//
  [!VAR "_dfRow" = "'0u|Dummy row'"!][!//
  [!IF "$g_EventToFidPendRows = ''"!][!VAR "g_EventToFidPendRows" = "$_dfRow"!][!ELSE!][!VAR "g_EventToFidPendRows" = "concat($g_EventToFidPendRows, ';', $_dfRow)"!][!ENDIF!][!//
  [!VAR "g_EventToFidPendingTableSize" = "num:i($g_EventToFidPendingTableSize + 1)"!][!//
[!ELSE!][!//
  [!VAR "_pOffset" = "num:i(0)"!][!//
  [!IF "$g_ActiveEventOrderIds != ''"!][!//
    [!LOOP "text:split($g_ActiveEventOrderIds, '|')"!][!//
      [!VAR "_evId" = "string(.)"!][!//
      [!IF "contains($g_PendingEvSet, concat('~', $_evId, '~'))"!][!//
        [!CALL "FiM_MapGetVar", "map"="$g_EvIdToSymNameMap", "key"="$_evId", "default"="$_evId"!][!//
        [!VAR "_evSym" = "$g_Ret"!][!//
        [!VAR "_row" = "concat($_evSym, '|', $_pOffset, '|ID at generation time: ', $_evId)"!][!//
        [!IF "$g_EventPendRows = ''"!][!VAR "g_EventPendRows" = "$_row"!][!ELSE!][!VAR "g_EventPendRows" = "concat($g_EventPendRows, ';', $_row)"!][!ENDIF!][!//
        [!VAR "g_EventIdPendingTableSize" = "num:i($g_EventIdPendingTableSize + 1)"!][!//
        [!IF "$g_FidOrderIds != ''"!][!//
          [!LOOP "text:split($g_FidOrderIds, '|')"!][!//
            [!VAR "_fId" = "string(.)"!][!//
            [!IF "contains($g_TripleSet, concat('~', $_fId, '_', $_evId, '_6~'))"!][!//
              [!CALL "FiM_MapGetVar", "map"="$g_FidIdToNameMap", "key"="$_fId", "default"="$_fId"!][!//
              [!VAR "_fSym" = "concat('FiMConf_FiMFID_', $g_Ret)"!][!//
              [!VAR "_fRow" = "concat($_fSym, '|')"!][!//
              [!IF "$g_EventToFidPendRows = ''"!][!VAR "g_EventToFidPendRows" = "$_fRow"!][!ELSE!][!VAR "g_EventToFidPendRows" = "concat($g_EventToFidPendRows, ';', $_fRow)"!][!ENDIF!][!//
              [!VAR "g_EventToFidPendingTableSize" = "num:i($g_EventToFidPendingTableSize + 1)"!][!//
              [!VAR "_pOffset" = "num:i($_pOffset + 1)"!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!/* Sentinel row */!][!//
  [!VAR "_sRow" = "concat('FIM_DEM_EVENT_INVALID|', $_pOffset, '|')"!][!//
  [!IF "$g_EventPendRows = ''"!][!VAR "g_EventPendRows" = "$_sRow"!][!ELSE!][!VAR "g_EventPendRows" = "concat($g_EventPendRows, ';', $_sRow)"!][!ENDIF!][!//
  [!VAR "g_EventIdPendingTableSize" = "num:i($g_EventIdPendingTableSize + 1)"!][!//
  [!VAR "_sfRow" = "'0u|'"!][!//
  [!IF "$g_EventToFidPendRows = ''"!][!VAR "g_EventToFidPendRows" = "$_sfRow"!][!ELSE!][!VAR "g_EventToFidPendRows" = "concat($g_EventToFidPendRows, ';', $_sfRow)"!][!ENDIF!][!//
  [!VAR "g_EventToFidPendingTableSize" = "num:i($g_EventToFidPendingTableSize + 1)"!][!//
[!ENDIF!][!//
[!//
[!/* Word count for FID bitfields (PermStatusTable & FidEventChangedTable) */!][!//
[!CALL "FiM_CeilDiv32Var", "n"="$g_NumFids"!][!//
[!VAR "g_FidWordCount" = "$g_Ret"!][!//
[!//
[!ENDSELECT!][!//
[!ENDNOCODE!][!//
[!ENDIF!][!//
