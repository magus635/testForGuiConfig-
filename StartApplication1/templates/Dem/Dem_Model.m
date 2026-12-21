[!/* Dem_Model.m - Pure EB ECUC & cross-module model extraction for Dem */!][!//
[!IF "not(var:defined('DEM_MODEL_M'))"!][!//
[!VAR "DEM_MODEL_M" = "'1'"!][!//
[!INCLUDE "Dem_Common.m"!][!//
[!NOCODE!][!//
[!//
[!/* Select Dem configuration root */!][!//
[!IF "not(node:exists(as:modconf('Dem')[1]))"!][!//
  [!ERROR "Dem module configuration not found!"!][!//
[!ENDIF!][!//
[!SELECT "as:modconf('Dem')[1]"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 1. Variant & EcuC / vSet Platform Properties
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_ImplVariant" = "'VARIANT-PRE-COMPILE'"!][!//
[!IF "node:exists(IMPLEMENTATION-CONFIG-VARIANT)"!][!//
  [!VAR "g_ImplVariant" = "string(node:value(IMPLEMENTATION-CONFIG-VARIANT))"!][!//
[!ENDIF!][!//
[!VAR "g_IsPrecompile" = "$g_ImplVariant = 'VARIANT-PRE-COMPILE'"!][!//
[!VAR "g_IsPostbuildSelectable" = "$g_ImplVariant = 'VARIANT-POST-BUILD-SELECTABLE'"!][!//
[!VAR "g_IsPostbuildLoadable" = "$g_ImplVariant = 'VARIANT-POST-BUILD-LOADABLE'"!][!//
[!//
[!VAR "g_DummyStatement" = "true()"!][!//
[!VAR "g_DummyStatementKind" = "'SelfAssignment'"!][!//
[!VAR "g_AtomicBitAccess" = "false()"!][!//
[!VAR "g_AtomicVarAccess" = "'Atomic32BitAccess'"!][!//
[!VAR "g_BitOrder" = "'LSB_to_MSB'"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)"!][!//
  [!VAR "g_DummyStatementKind" = "string(node:value(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind))"!][!//
  [!VAR "g_DummyStatement" = "$g_DummyStatementKind != 'None'"!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/DummyStatement)"!][!//
  [!VAR "g_DummyStatement" = "node:value(as:modconf('EcuC')[1]/EcucGeneral/DummyStatement) = 'true'"!][!//
  [!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/DummyStatementKind)"!][!//
    [!VAR "g_DummyStatementKind" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/DummyStatementKind))"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
  [!VAR "g_AtomicBitAccess" = "node:value(as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield) = 'true'"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)"!][!//
  [!VAR "g_AtomicVarAccess" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess))"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder)"!][!//
  [!VAR "g_BitOrder" = "string(node:value(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder))"!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')[1]/EcucGeneral/BitOrder)"!][!//
  [!VAR "g_BitOrder" = "string(node:value(as:modconf('EcuC')[1]/EcucGeneral/BitOrder))"!][!//
[!ENDIF!][!//
[!VAR "g_ProcessorDefine" = "'DEM_PROCESSOR_TONGXIN_THA6206'"!][!//
[!IF "ecu:has('Dem.Processor')"!][!VAR "g_ProcessorDefine" = "ecu:get('Dem.Processor')"!][!ENDIF!][!//
[!VAR "g_CompilerDefine" = "'DEM_COMP_LLVMHIGHTEC'"!][!//
[!IF "ecu:has('Dem.Compiler')"!][!VAR "g_CompilerDefine" = "ecu:get('Dem.Compiler')"!][!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 2. DemGeneral Scalar Parameters (matching PpmGlobalSettings defaults)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_UseRte" = "node:exists(DemGeneral/DemUseRte) and node:value(DemGeneral/DemUseRte) = 'true'"!][!//
[!VAR "g_DevErrorDetect" = "node:exists(DemGeneral/DemDevErrorDetect) and node:value(DemGeneral/DemDevErrorDetect) = 'true'"!][!//
[!VAR "g_SafeBswChecks" = "node:exists(DemGeneral/DemSafeBswChecks) and node:value(DemGeneral/DemSafeBswChecks) = 'true'"!][!//
[!VAR "g_VersionInfoApi" = "node:exists(DemGeneral/DemVersionInfoApi) and node:value(DemGeneral/DemVersionInfoApi) = 'true'"!][!//
[!//
[!VAR "g_MasterPartition" = "'Invalid_OsApplication'"!][!//
[!IF "node:exists(DemGeneral/DemMasterOsApplicationRef) and node:refvalid(DemGeneral/DemMasterOsApplicationRef)"!][!//
  [!VAR "g_MasterPartition" = "node:name(node:ref(DemGeneral/DemMasterOsApplicationRef))"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_AvailabilitySupport" = "'DEM_NO_AVAILABILITY'"!][!//
[!IF "node:exists(DemGeneral/DemAvailabilitySupport)"!][!VAR "g_AvailabilitySupport" = "string(node:value(DemGeneral/DemAvailabilitySupport))"!][!ENDIF!][!//
[!VAR "g_AvailabilityStorage" = "node:exists(DemGeneral/DemAvailabilityStorage) and node:value(DemGeneral/DemAvailabilityStorage) = 'true'"!][!//
[!VAR "g_ClearDtcBehavior" = "'DEM_CLRRESP_VOLATILE'"!][!//
[!IF "node:exists(DemGeneral/DemClearDTCBehavior)"!][!VAR "g_ClearDtcBehavior" = "string(node:value(DemGeneral/DemClearDTCBehavior))"!][!ENDIF!][!//
[!VAR "g_ClearDtcLimitation" = "'DEM_ALL_SUPPORTED_DTCS'"!][!//
[!IF "node:exists(DemGeneral/DemClearDTCLimitation)"!][!VAR "g_ClearDtcLimitation" = "string(node:value(DemGeneral/DemClearDTCLimitation))"!][!ENDIF!][!//
[!VAR "g_SuppressionSupport" = "'DEM_NO_SUPPRESSION'"!][!//
[!IF "node:exists(DemGeneral/DemSuppressionSupport)"!][!VAR "g_SuppressionSupport" = "string(node:value(DemGeneral/DemSuppressionSupport))"!][!ENDIF!][!//
[!VAR "g_DebounceCounterSupport" = "not(node:exists(DemGeneral/DemDebounceCounterBasedSupport)) or node:value(DemGeneral/DemDebounceCounterBasedSupport) = 'true'"!][!//
[!VAR "g_DebounceTimeSupport" = "node:exists(DemGeneral/DemDebounceTimeBasedSupport) and node:value(DemGeneral/DemDebounceTimeBasedSupport) = 'true'"!][!//
[!VAR "g_DtcStatusAvailabilityMask" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemDtcStatusAvailabilityMask)"!][!VAR "g_DtcStatusAvailabilityMask" = "num:i(DemGeneral/DemDtcStatusAvailabilityMask)"!][!ENDIF!][!//
[!VAR "g_EnableConditionSupport" = "node:exists(DemGeneral/DemEnableConditionSupport) and node:value(DemGeneral/DemEnableConditionSupport) = 'true'"!][!//
[!VAR "g_StorageConditionSupport" = "node:exists(DemGeneral/DemStorageConditionSupport) and node:value(DemGeneral/DemStorageConditionSupport) = 'true'"!][!//
[!VAR "g_EventCombinationSupport" = "'DEM_EVCOMB_DISABLED'"!][!//
[!IF "node:exists(DemGeneral/DemEventCombinationSupport)"!][!VAR "g_EventCombinationSupport" = "string(node:value(DemGeneral/DemEventCombinationSupport))"!][!ENDIF!][!//
[!VAR "g_EventDisplacementStrategy" = "'DEM_DISPLACEMENT_LEGACY_403'"!][!//
[!IF "node:exists(DemGeneral/DemEventDisplacementStrategy)"!][!VAR "g_EventDisplacementStrategy" = "string(node:value(DemGeneral/DemEventDisplacementStrategy))"!][!ENDIF!][!//
[!VAR "g_EventDisplacementFallback" = "'DEM_FALLBACK_DISCARD_NEW_EVENT'"!][!//
[!IF "node:exists(DemGeneral/DemEventDisplacementFallbackStrategy)"!][!VAR "g_EventDisplacementFallback" = "string(node:value(DemGeneral/DemEventDisplacementFallbackStrategy))"!][!ENDIF!][!//
[!VAR "g_ExtendedDataCapture" = "'DEM_TRIGGER_EVENT_MEMORY_STORAGE'"!][!//
[!IF "node:exists(DemGeneral/DemExtendedDataCapture)"!][!VAR "g_ExtendedDataCapture" = "string(node:value(DemGeneral/DemExtendedDataCapture))"!][!ENDIF!][!//
[!VAR "g_FreezeFrameCapture" = "'DEM_TRIGGER_EVENT_MEMORY_STORAGE'"!][!//
[!IF "node:exists(DemGeneral/DemFreezeFrameCapture)"!][!VAR "g_FreezeFrameCapture" = "string(node:value(DemGeneral/DemFreezeFrameCapture))"!][!ENDIF!][!//
[!VAR "g_ExistsImmediateNvLimit" = "node:exists(DemGeneral/DemImmediateNvStorageLimit)"!][!//
[!VAR "g_ImmediateNvLimit" = "num:i(0)"!][!//
[!IF "string($g_ExistsImmediateNvLimit) = 'true' or string($g_ExistsImmediateNvLimit) = 'True'"!][!VAR "g_ImmediateNvLimit" = "num:i(DemGeneral/DemImmediateNvStorageLimit)"!][!ENDIF!][!//
[!VAR "g_MaxMirror" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemMaxNumberEventEntryMirror)"!][!VAR "g_MaxMirror" = "num:i(DemGeneral/DemMaxNumberEventEntryMirror)"!][!ENDIF!][!//
[!VAR "g_MaxPermanent" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemMaxNumberEventEntryPermanent)"!][!VAR "g_MaxPermanent" = "num:i(DemGeneral/DemMaxNumberEventEntryPermanent)"!][!ENDIF!][!//
[!VAR "g_MaxPrestoredFF" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemMaxNumberPrestoredFF)"!][!VAR "g_MaxPrestoredFF" = "num:i(DemGeneral/DemMaxNumberPrestoredFF)"!][!ENDIF!][!//
[!VAR "g_MaxObdFF" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemMaxNumberEventEntryOBDFreezeFrame)"!][!VAR "g_MaxObdFF" = "num:i(DemGeneral/DemMaxNumberEventEntryOBDFreezeFrame)"!][!ENDIF!][!//
[!VAR "g_ObdSupport" = "'DEM_OBD_NO_OBD_SUPPORT'"!][!//
[!IF "node:exists(DemGeneral/DemOBDSupport)"!][!VAR "g_ObdSupport" = "string(node:value(DemGeneral/DemOBDSupport))"!][!ENDIF!][!//
[!VAR "g_OccurrenceCounterProcessing" = "'DEM_PROCESS_OCCCTR_CDTC'"!][!//
[!IF "node:exists(DemGeneral/DemOccurrenceCounterProcessing)"!][!VAR "g_OccurrenceCounterProcessing" = "string(node:value(DemGeneral/DemOccurrenceCounterProcessing))"!][!ENDIF!][!//
[!VAR "g_OpCycleStatusStorage" = "node:exists(DemGeneral/DemOperationCycleStatusStorage) and node:value(DemGeneral/DemOperationCycleStatusStorage) = 'true'"!][!//
[!VAR "g_StatusBitTfslc" = "'DEM_STATUS_BIT_NORMAL'"!][!//
[!IF "node:exists(DemGeneral/DemStatusBitHandlingTestFailedSinceLastClear)"!][!VAR "g_StatusBitTfslc" = "string(node:value(DemGeneral/DemStatusBitHandlingTestFailedSinceLastClear))"!][!ENDIF!][!//
[!VAR "g_StatusBitStorageTF" = "node:exists(DemGeneral/DemStatusBitStorageTestFailed) and node:value(DemGeneral/DemStatusBitStorageTestFailed) = 'true'"!][!//
[!VAR "g_TypeOfDTCSupported" = "'DEM_DTC_TRANSLATION_ISO14229_1'"!][!//
[!IF "node:exists(DemGeneral/DemTypeOfDTCSupported)"!][!VAR "g_TypeOfDTCSupported" = "string(node:value(DemGeneral/DemTypeOfDTCSupported))"!][!ENDIF!][!//
[!VAR "g_ClearDtcRuntimeLimitExists" = "node:exists(DemGeneral/DemClearDTCRuntimeLimit)"!][!//
[!VAR "g_ClearDtcRuntimeLimit" = "num:i(0)"!][!//
[!IF "string($g_ClearDtcRuntimeLimitExists) = 'true' or string($g_ClearDtcRuntimeLimitExists) = 'True'"!][!VAR "g_ClearDtcRuntimeLimit" = "num:i(DemGeneral/DemClearDTCRuntimeLimit)"!][!ENDIF!][!//
[!VAR "g_CompiledConfigId" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemCompiledConfigId)"!][!VAR "g_CompiledConfigId" = "num:i(DemGeneral/DemCompiledConfigId)"!][!ENDIF!][!//
[!VAR "g_CompiledPostbuildCrc" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemCompiledPostbuildCrc)"!][!VAR "g_CompiledPostbuildCrc" = "num:i(DemGeneral/DemCompiledPostbuildCrc)"!][!ENDIF!][!//
[!VAR "g_ImmediateNvStorageSupport" = "node:exists(DemGeneral/DemImmediateNvStorageSupport) and node:value(DemGeneral/DemImmediateNvStorageSupport) = 'true'"!][!//
[!/* EvMemOverflowIndicationSupport defaults to TRUE when absent (DemUtil.valueOrTrue) */!][!//
[!VAR "g_EvMemOverflowIndicationSupport" = "not(node:exists(DemGeneral/DemEvMemOverflowIndicationSupport)) or node:value(DemGeneral/DemEvMemOverflowIndicationSupport) = 'true'"!][!//
[!VAR "g_UserControlledWirSupport" = "node:exists(DemGeneral/DemUserControlledWirSupport) and node:value(DemGeneral/DemUserControlledWirSupport) = 'true'"!][!//
[!VAR "g_UserControlledWirBehavior" = "'DEM_DISABLED_DURING_CONTROLDTCSETTING'"!][!//
[!IF "node:exists(DemGeneral/DemUserControlledWirBehavior)"!][!VAR "g_UserControlledWirBehavior" = "string(node:value(DemGeneral/DemUserControlledWirBehavior))"!][!ENDIF!][!//
[!VAR "g_PendingDtcProcessing" = "'DEM_PROCESS_PDTC_STOREDONLY'"!][!//
[!IF "node:exists(DemGeneral/DemPendingDtcProcessing)"!][!VAR "g_PendingDtcProcessing" = "string(node:value(DemGeneral/DemPendingDtcProcessing))"!][!ENDIF!][!//
[!VAR "g_WirProcessing" = "'DEM_PROCESS_WIR_STOREDONLY'"!][!//
[!IF "node:exists(DemGeneral/DemWarningIndicatorRequestedProcessing)"!][!VAR "g_WirProcessing" = "string(node:value(DemGeneral/DemWarningIndicatorRequestedProcessing))"!][!ENDIF!][!//
[!VAR "g_AgingAfterHealing" = "'DEM_AGING_WHILE_HEALING'"!][!//
[!IF "node:exists(DemGeneral/DemAgingAfterHealing)"!][!VAR "g_AgingAfterHealing" = "string(node:value(DemGeneral/DemAgingAfterHealing))"!][!ENDIF!][!//
[!VAR "g_AgingBehavior" = "'DEM_AGING_TYPE_1'"!][!//
[!IF "node:exists(DemGeneral/DemAgingBehavior)"!][!VAR "g_AgingBehavior" = "string(node:value(DemGeneral/DemAgingBehavior))"!][!ENDIF!][!//
[!VAR "g_AgingRetainEnvData" = "node:exists(DemGeneral/DemAgingRetainEnvironmentalData) and node:value(DemGeneral/DemAgingRetainEnvironmentalData) = 'true'"!][!//
[!VAR "g_ResetConfirmedBitOnOverflow" = "not(node:exists(DemGeneral/DemResetConfirmedBitOnOverflow)) or node:value(DemGeneral/DemResetConfirmedBitOnOverflow) = 'true'"!][!//
[!VAR "g_UseMemcopyMacros" = "not(node:exists(DemGeneral/DemUseMemcopyMacros)) or node:value(DemGeneral/DemUseMemcopyMacros) = 'true'"!][!//
[!VAR "g_DcmSupport" = "not(node:exists(DemGeneral/DemDcmSupport)) or node:value(DemGeneral/DemDcmSupport) = 'true'"!][!//
[!VAR "g_Svc1916" = "node:exists(DemGeneral/DemSupportService19x16) and node:value(DemGeneral/DemSupportService19x16) = 'true'"!][!//
[!VAR "g_Svc1956" = "node:exists(DemGeneral/DemSupportService19x56) and node:value(DemGeneral/DemSupportService19x56) = 'true'"!][!//
[!VAR "g_Svc191A" = "node:exists(DemGeneral/DemSupportService19x1A) and node:value(DemGeneral/DemSupportService19x1A) = 'true'"!][!//
[!VAR "g_UseOhds" = "node:exists(DemGeneral/DemUseOHDS) and node:value(DemGeneral/DemUseOHDS) = 'true'"!][!//
[!VAR "g_NvSyncSupport" = "node:exists(DemGeneral/DemNvSynchronizeSupport) and node:value(DemGeneral/DemNvSynchronizeSupport) = 'true'"!][!//
[!VAR "g_ResetDebounceBehavior" = "'DEM_RESET_DEBOUNCE_ON_DISABLE_ENABLE_CONDITIONS'"!][!//
[!IF "node:exists(DemGeneral/DemResetDebounceBehavior)"!][!VAR "g_ResetDebounceBehavior" = "string(node:value(DemGeneral/DemResetDebounceBehavior))"!][!ENDIF!][!//
[!VAR "g_ResetTFOnOpCycleStart" = "node:exists(DemGeneral/DemResetTestFailedOnOperationCycleStart) and node:value(DemGeneral/DemResetTestFailedOnOperationCycleStart) = 'true'"!][!//
[!VAR "g_AgingCounterBehavior" = "'DEM_AGING_COUNT_ALWAYS'"!][!//
[!IF "node:exists(DemGeneral/DemAgingCounterBehavior)"!][!VAR "g_AgingCounterBehavior" = "string(node:value(DemGeneral/DemAgingCounterBehavior))"!][!ENDIF!][!//
[!VAR "g_AgingCounterReporting" = "'DEM_AGING_NORMAL_REPORTING'"!][!//
[!IF "node:exists(DemGeneral/DemAgingCounterReporting)"!][!VAR "g_AgingCounterReporting" = "string(node:value(DemGeneral/DemAgingCounterReporting))"!][!ENDIF!][!//
[!VAR "g_RetryStorageSupport" = "node:exists(DemGeneral/DemRetryStorageSupport) and node:value(DemGeneral/DemRetryStorageSupport) = 'true'"!][!//
[!VAR "g_UserDefinedCas" = "node:exists(DemGeneral/DemUserDefinedCompareAndSwap) and node:value(DemGeneral/DemUserDefinedCompareAndSwap) = 'true'"!][!//
[!VAR "g_UseMultiPartFim" = "node:exists(DemGeneral/DemUseMultiPartitionFiM) and node:value(DemGeneral/DemUseMultiPartitionFiM) = 'true'"!][!//
[!VAR "g_ReportSuppressedIn190A" = "node:exists(DemGeneral/DemReportSuppressedDTCsInService19x0A) and node:value(DemGeneral/DemReportSuppressedDTCsInService19x0A) = 'true'"!][!//
[!VAR "g_SupportAgingForAllDTCs" = "node:exists(DemGeneral/DemSupportAgingForAllDTCs) and node:value(DemGeneral/DemSupportAgingForAllDTCs) = 'true'"!][!//
[!VAR "g_SupportMemIndepCycleCounters" = "node:exists(DemGeneral/DemSupportStorageIndependentCycleCounters) and node:value(DemGeneral/DemSupportStorageIndependentCycleCounters) = 'true'"!][!//
[!VAR "g_SupportExtendedFiM" = "node:exists(DemGeneral/DemSupportExtendedFiM) and node:value(DemGeneral/DemSupportExtendedFiM) = 'true'"!][!//
[!VAR "g_SupportPowertrain" = "node:exists(DemGeneral/DemSupportPowertrain) and node:value(DemGeneral/DemSupportPowertrain) = 'true'"!][!//
[!VAR "g_SupportDevFreezeFrame" = "node:exists(DemGeneral/DemDevFreezeFrameSupport) and node:value(DemGeneral/DemDevFreezeFrameSupport) = 'true'"!][!//
[!VAR "g_SupportDidLen1904" = "node:exists(DemGeneral/DemSupportService19x04DIDLength) and node:value(DemGeneral/DemSupportService19x04DIDLength) = 'true'"!][!//
[!VAR "g_SupportMemIndepMaxFdcSlc" = "node:exists(DemGeneral/DemSupportStorageIndependentMaxFDCSinceLastClear) and node:value(DemGeneral/DemSupportStorageIndependentMaxFDCSinceLastClear) = 'true'"!][!//
[!VAR "g_LatchTfBehavior" = "'DEM_LATCH_TF_CONFIRMED_AND_THIS_CYCLE'"!][!//
[!IF "node:exists(DemGeneral/DemLatchTestFailedBehavior)"!][!VAR "g_LatchTfBehavior" = "string(node:value(DemGeneral/DemLatchTestFailedBehavior))"!][!ENDIF!][!//
[!VAR "g_EventAvailableDefault" = "node:exists(DemGeneral/DemPostbuild/DemEventAvailableDefaultSupport) and node:value(DemGeneral/DemPostbuild/DemEventAvailableDefaultSupport) = 'true'"!][!//
[!VAR "g_MaxSizeFFConfigured" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemPostbuild/DemMaxSizeFreezeFrame)"!][!VAR "g_MaxSizeFFConfigured" = "num:i(DemGeneral/DemPostbuild/DemMaxSizeFreezeFrame)"!][!ENDIF!][!//
[!//
[!VAR "g_TaskTime" = "num:f(0.01)"!][!//
[!IF "node:exists(DemGeneral/DemTaskTime)"!][!VAR "g_TaskTime" = "num:f(DemGeneral/DemTaskTime)"!][!ENDIF!][!//
[!VAR "g_TriggerDcmReports" = "not(node:exists(DemGeneral/DemTriggerDcmReports)) or node:value(DemGeneral/DemTriggerDcmReports) = 'true'"!][!//
[!VAR "g_TriggerDltReports" = "node:exists(DemGeneral/DemTriggerDltReports) and node:value(DemGeneral/DemTriggerDltReports) = 'true'"!][!//
[!VAR "g_TriggerFimReports" = "node:exists(DemGeneral/DemTriggerFiMReports) and node:value(DemGeneral/DemTriggerFiMReports) = 'true'"!][!//
[!VAR "g_TriggerFimReportsExt" = "node:exists(DemGeneral/DemTriggerFiMReportsExtended) and node:value(DemGeneral/DemTriggerFiMReportsExtended) = 'true'"!][!//
[!VAR "g_TriggerControlDtcSetting" = "node:exists(DemGeneral/DemTriggerControlDTCSetting) and node:value(DemGeneral/DemTriggerControlDTCSetting) = 'true'"!][!//
[!VAR "g_TriggerMonitorInitBeforeClearOk" = "node:exists(DemGeneral/DemTriggerMonitorInitBeforeClearOk) and node:value(DemGeneral/DemTriggerMonitorInitBeforeClearOk) = 'true'"!][!//
[!VAR "g_TriggerMonitorInitForEnCond" = "node:exists(DemGeneral/DemTriggerMonitorInitForEnableConditions) and node:value(DemGeneral/DemTriggerMonitorInitForEnableConditions) = 'true'"!][!//
[!VAR "g_MultipleTripSupportExists" = "node:exists(DemGeneral/DemMultipleTripSupport)"!][!//
[!VAR "g_MultipleTripSupportVal" = "$g_MultipleTripSupportExists and node:value(DemGeneral/DemMultipleTripSupport) = 'true'"!][!//
[!VAR "g_CalibrationSupport" = "node:exists(DemGeneral/DemCalibrationSupport) and node:value(DemGeneral/DemCalibrationSupport) = 'true'"!][!//
[!VAR "g_J1939Support" = "node:exists(DemGeneral/DemJ1939Support) and node:value(DemGeneral/DemJ1939Support) = 'true'"!][!//
[!VAR "g_UserConfigFile" = "''"!][!//
[!IF "node:exists(DemGeneral/DemUserConfigFile)"!][!VAR "g_UserConfigFile" = "string(node:value(DemGeneral/DemUserConfigFile))"!][!ENDIF!][!//
[!//
[!/* Callback override flags */!][!//
[!VAR "g_TrigEvtStatusCbkVal" = "not(node:exists(DemGeneral/DemTriggerEventStatusChangedCallback)) or node:value(DemGeneral/DemTriggerEventStatusChangedCallback) = 'true'"!][!//
[!VAR "g_TrigDtcStatusCbkVal" = "not(node:exists(DemGeneral/DemTriggerDtcStatusChangedCallback)) or node:value(DemGeneral/DemTriggerDtcStatusChangedCallback) = 'true'"!][!//
[!VAR "g_TrigEvtDataCbkVal" = "not(node:exists(DemGeneral/DemTriggerEventDataChangedCallback)) or node:value(DemGeneral/DemTriggerEventDataChangedCallback) = 'true'"!][!//
[!VAR "g_TrigGlobEvtStatusCbkExists" = "node:exists(DemGeneral/DemTriggerGlobalEventStatusChangedCallback)"!][!//
[!VAR "g_TrigGlobEvtStatusCbkVal" = "$g_TrigGlobEvtStatusCbkExists and node:value(DemGeneral/DemTriggerGlobalEventStatusChangedCallback) = 'true'"!][!//
[!VAR "g_TrigGlobEvtDataCbkExists" = "node:exists(DemGeneral/DemTriggerGlobalEventDataChangedCallback)"!][!//
[!VAR "g_TrigGlobEvtDataCbkVal" = "$g_TrigGlobEvtDataCbkExists and node:value(DemGeneral/DemTriggerGlobalEventDataChangedCallback) = 'true'"!][!//
[!VAR "g_GenMonStatusFnc" = "''"!][!//
[!IF "node:exists(DemGeneral/DemGeneralCallbackMonitorStatusChangedFnc)"!][!VAR "g_GenMonStatusFnc" = "string(node:value(DemGeneral/DemGeneralCallbackMonitorStatusChangedFnc))"!][!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 3. Operation Cycles (sorted alphabetically by short-name)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_CycleCount" = "num:i(0)"!][!//
[!VAR "g_CycleNames" = "''"!][!//
[!VAR "g_CycleIdMap" = "''"!][!//
[!VAR "g_CycleTypeMap" = "''"!][!//
[!VAR "g_CycleAutoEndMap" = "''"!][!//
[!VAR "g_CycleAutoStartMap" = "''"!][!//
[!VAR "g_CycleHasAutoEnd" = "false()"!][!//
[!VAR "g_CycleHasIgnHybrid" = "false()"!][!//
[!IF "node:exists(DemGeneral/DemOperationCycle)"!][!//
  [!LOOP "node:order(DemGeneral/DemOperationCycle/*)"!][!//
    [!VAR "_cname" = "node:name(.)"!][!//
    [!VAR "_ctype" = "'DEM_OPCYC_OTHER'"!][!//
    [!IF "node:exists(DemOperationCycleType)"!][!VAR "_ctype" = "string(node:value(DemOperationCycleType))"!][!ENDIF!][!//
    [!VAR "_cautoend" = "node:exists(DemOperationCycleAutomaticEnd) and node:value(DemOperationCycleAutomaticEnd) = 'true'"!][!//
    [!VAR "_cautostart" = "node:exists(DemOperationCycleAutostart) and node:value(DemOperationCycleAutostart) = 'true'"!][!//
    [!IF "string($_cautoend) = 'true' or string($_cautoend) = 'True'"!][!VAR "g_CycleHasAutoEnd" = "true()"!][!ENDIF!][!//
    [!IF "$_ctype = 'DEM_OPCYC_IGNITION_HYBRID'"!][!VAR "g_CycleHasIgnHybrid" = "true()"!][!ENDIF!][!//
    [!VAR "g_CycleNames" = "concat($g_CycleNames, '~', $_cname)"!][!//
    [!VAR "g_CycleIdMap" = "concat($g_CycleIdMap, '~', $_cname, '::=', $g_CycleCount, '~')"!][!//
    [!VAR "g_CycleTypeMap" = "concat($g_CycleTypeMap, '~', $_cname, '::=', $_ctype, '~')"!][!//
    [!VAR "g_CycleAutoEndMap" = "concat($g_CycleAutoEndMap, '~', $_cname, '::=', node:when(string($_cautoend) = 'true' or string($_cautoend) = 'True', 'TRUE', 'FALSE'), '~')"!][!//
    [!VAR "g_CycleAutoStartMap" = "concat($g_CycleAutoStartMap, '~', $_cname, '::=', node:when(string($_cautostart) = 'true' or string($_cautostart) = 'True', 'TRUE', 'FALSE'), '~')"!][!//
    [!VAR "g_CycleCount" = "num:i($g_CycleCount + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "g_RestartCycleId" = "num:i(0)"!][!//
[!VAR "g_HasRestartCycle" = "false()"!][!//
[!VAR "g_RestartCycleName" = "''"!][!//
[!IF "node:exists(DemGeneral/DemRestartCycleOnInitRef) and node:refvalid(DemGeneral/DemRestartCycleOnInitRef)"!][!//
  [!VAR "g_HasRestartCycle" = "true()"!][!//
  [!VAR "g_RestartCycleName" = "node:name(node:ref(DemGeneral/DemRestartCycleOnInitRef))"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CycleIdMap", "key"="$g_RestartCycleName", "default"="'0'"!][!//
  [!VAR "g_RestartCycleId" = "num:i($g_Ret)"!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 4. Enable Conditions & Enable Condition Groups
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_EnCondNames" = "''"!][!//
[!VAR "g_EnCondCount" = "num:i(0)"!][!//
[!VAR "g_EnCondInitMap" = "''"!][!//
[!IF "node:exists(DemGeneral/DemEnableCondition)"!][!//
  [!LOOP "node:order(DemGeneral/DemEnableCondition/*)"!][!//
    [!VAR "_ecName" = "node:name(.)"!][!//
    [!VAR "_ecInit" = "node:exists(DemEnableConditionStatus) and node:value(DemEnableConditionStatus) = 'true'"!][!//
    [!VAR "g_EnCondNames" = "concat($g_EnCondNames, '~', $_ecName)"!][!//
    [!VAR "g_EnCondInitMap" = "concat($g_EnCondInitMap, '~', $_ecName, '::=', node:when(string($_ecInit) = 'true' or string($_ecInit) = 'True', 'TRUE', 'FALSE'), '~')"!][!//
    [!VAR "g_EnCondCount" = "num:i($g_EnCondCount + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "g_EnCondGrpCount" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemEnableConditionGroup)"!][!//
  [!VAR "g_EnCondGrpCount" = "num:i(count(DemGeneral/DemEnableConditionGroup/*))"!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 5. Storage Conditions
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_StoCondCount" = "num:i(0)"!][!//
[!VAR "g_StoCondGrpCount" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemStorageCondition)"!][!//
  [!VAR "g_StoCondCount" = "num:i(count(DemGeneral/DemStorageCondition/*))"!][!//
[!ENDIF!][!//
[!IF "node:exists(DemGeneral/DemStorageConditionGroup)"!][!//
  [!VAR "g_StoCondGrpCount" = "num:i(count(DemGeneral/DemStorageConditionGroup/*))"!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 6. Event Memories (Primary / Mirror / Permanent / UserDefined)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_PrimaryMemSize" = "num:i(0)"!][!//
[!VAR "g_PrimaryStorageTrigger" = "'DEM_STORAGE_ON_CONFIRMED'"!][!//
[!VAR "g_PrimaryFFNumType" = "'DEM_FF_RECNUM_CALCULATED'"!][!//
[!VAR "g_PrimaryTimeSeriesMax" = "num:i(0)"!][!//
[!VAR "g_PrimaryCustomTrigMax" = "num:i(0)"!][!//
[!VAR "g_PrimaryTssrFifo" = "false()"!][!//
[!IF "node:exists(DemGeneral/DemEventMemorySet/DemPrimaryMemory)"!][!//
  [!SELECT "DemGeneral/DemEventMemorySet/DemPrimaryMemory"!][!//
    [!IF "node:exists(DemMaxNumberEventEntryPrimary)"!][!VAR "g_PrimaryMemSize" = "num:i(DemMaxNumberEventEntryPrimary)"!][!ENDIF!][!//
    [!IF "node:exists(DemEventMemoryEntryStorageTrigger)"!][!VAR "g_PrimaryStorageTrigger" = "string(node:value(DemEventMemoryEntryStorageTrigger))"!][!ENDIF!][!//
    [!IF "node:exists(DemTypeOfFreezeFrameRecordNumeration)"!][!VAR "g_PrimaryFFNumType" = "string(node:value(DemTypeOfFreezeFrameRecordNumeration))"!][!ENDIF!][!//
    [!IF "node:exists(DemMaxNumberTimeSeriesSnapshots)"!][!VAR "g_PrimaryTimeSeriesMax" = "num:i(DemMaxNumberTimeSeriesSnapshots)"!][!ENDIF!][!//
    [!IF "node:exists(DemMaxNumberCustomTriggeredSnapshots)"!][!VAR "g_PrimaryCustomTrigMax" = "num:i(DemMaxNumberCustomTriggeredSnapshots)"!][!ENDIF!][!//
    [!IF "node:exists(DemTimeSeriesSnapshotFifoSupport) and node:value(DemTimeSeriesSnapshotFifoSupport) = 'true'"!][!VAR "g_PrimaryTssrFifo" = "true()"!][!ENDIF!][!//
  [!ENDSELECT!][!//
[!ENDIF!][!//
[!VAR "g_UserDefinedMemCount" = "num:i(0)"!][!//
[!VAR "g_SumTimeSeriesMax" = "num:i($g_PrimaryTimeSeriesMax)"!][!//
[!VAR "g_SumCustomTrigMax" = "num:i($g_PrimaryCustomTrigMax)"!][!//
[!VAR "g_AnyTssrFifo" = "$g_PrimaryTssrFifo"!][!//
[!IF "node:exists(DemGeneral/DemEventMemorySet/DemUserDefinedMemory)"!][!//
  [!LOOP "DemGeneral/DemEventMemorySet/DemUserDefinedMemory/*"!][!//
    [!VAR "g_UserDefinedMemCount" = "num:i($g_UserDefinedMemCount + 1)"!][!//
    [!IF "node:exists(DemMaxNumberTimeSeriesSnapshots)"!][!VAR "g_SumTimeSeriesMax" = "num:i($g_SumTimeSeriesMax + num:i(DemMaxNumberTimeSeriesSnapshots))"!][!ENDIF!][!//
    [!IF "node:exists(DemMaxNumberCustomTriggeredSnapshots)"!][!VAR "g_SumCustomTrigMax" = "num:i($g_SumCustomTrigMax + num:i(DemMaxNumberCustomTriggeredSnapshots))"!][!ENDIF!][!//
    [!IF "node:exists(DemTimeSeriesSnapshotFifoSupport) and node:value(DemTimeSeriesSnapshotFifoSupport) = 'true'"!][!VAR "g_AnyTssrFifo" = "true()"!][!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 7. Data Elements (ECUC container order under DemGeneral/DemDataClass)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_DataElmtCount" = "num:i(1)"!][!//
[!VAR "g_DataElmtIdxMap" = "'~#NoDataElementConfigured::=0~'"!][!//
[!VAR "g_DataElmtSizeMap" = "'~#NoDataElementConfigured::=0~'"!][!//
[!VAR "g_DataElmtTypeMap" = "'~#NoDataElementConfigured::=DEM_CFG_DATAELEMENT_UINT8_N~'"!][!//
[!VAR "g_DataElmtKindMap" = "'~#NoDataElementConfigured::=DEM_CFG_DATAELEMENT_INVALID~'"!][!//
[!VAR "g_DataElmtFuncMap" = "'~#NoDataElementConfigured::=NULL_PTR~'"!][!//
[!VAR "g_DataElmtNvMap" = "'~#NoDataElementConfigured::=FALSE~'"!][!//
[!VAR "g_DataElmtStorageKindMap" = "'~#NoDataElementConfigured::=DEM_CFG_EREC_TYPE_GLOBAL~'"!][!//
[!VAR "g_DataElmtInternalDataMap" = "''"!][!//
[!VAR "g_DataElmtKeys" = "'#NoDataElementConfigured'"!][!//
[!VAR "g_Max16BitArray" = "num:i(1)"!][!//
[!VAR "g_Max32BitArray" = "num:i(1)"!][!//
[!VAR "g_MaxDataValueBytes" = "num:i(1)"!][!//
[!//
[!IF "node:exists(DemGeneral/DemDataClass)"!][!//
  [!LOOP "DemGeneral/DemDataClass/*"!][!//
    [!VAR "_deName" = "node:name(.)"!][!//
    [!VAR "_deUsePort" = "''"!][!//
    [!IF "node:exists(DemDataElementUsePort)"!][!VAR "_deUsePort" = "string(node:value(DemDataElementUsePort))"!][!ENDIF!][!//
    [!VAR "_deRawType" = "'UINT8_N'"!][!//
    [!IF "node:exists(DemDataElementDataType)"!][!VAR "_deRawType" = "string(node:value(DemDataElementDataType))"!][!ENDIF!][!//
    [!VAR "_deByteSize" = "num:i(1)"!][!//
    [!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_UINT8_N'"!][!//
    [!IF "$_deRawType = 'BOOLEAN'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_BOOLEAN'"!][!VAR "_deByteSize" = "num:i(1)"!][!//
    [!ELSEIF "$_deRawType = 'UINT8'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_UINT8'"!][!VAR "_deByteSize" = "num:i(1)"!][!//
    [!ELSEIF "$_deRawType = 'SINT8'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_SINT8'"!][!VAR "_deByteSize" = "num:i(1)"!][!//
    [!ELSEIF "$_deRawType = 'UINT8_N'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_UINT8_N'"!][!//
    [!ELSEIF "$_deRawType = 'SINT8_N'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_SINT8_N'"!][!//
    [!ELSEIF "$_deRawType = 'UINT16'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_UINT16'"!][!VAR "_deByteSize" = "num:i(2)"!][!//
    [!ELSEIF "$_deRawType = 'SINT16'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_SINT16'"!][!VAR "_deByteSize" = "num:i(2)"!][!//
    [!ELSEIF "$_deRawType = 'UINT16_N'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_UINT16_N'"!][!VAR "_deByteSize" = "num:i(2)"!][!//
    [!ELSEIF "$_deRawType = 'SINT16_N'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_SINT16_N'"!][!VAR "_deByteSize" = "num:i(2)"!][!//
    [!ELSEIF "$_deRawType = 'UINT32'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_UINT32'"!][!VAR "_deByteSize" = "num:i(4)"!][!//
    [!ELSEIF "$_deRawType = 'SINT32'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_SINT32'"!][!VAR "_deByteSize" = "num:i(4)"!][!//
    [!ELSEIF "$_deRawType = 'FLOAT'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_FLOAT'"!][!VAR "_deByteSize" = "num:i(4)"!][!//
    [!ELSEIF "$_deRawType = 'UINT32_N'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_UINT32_N'"!][!VAR "_deByteSize" = "num:i(4)"!][!//
    [!ELSEIF "$_deRawType = 'SINT32_N'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_SINT32_N'"!][!VAR "_deByteSize" = "num:i(4)"!][!//
    [!ELSEIF "$_deRawType = 'FLOAT_N'"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_FLOAT_N'"!][!VAR "_deByteSize" = "num:i(4)"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(DemDataElementDataSize)"!][!//
      [!VAR "_deByteSize" = "num:i(DemDataElementDataSize)"!][!//
    [!ELSEIF "node:exists(DemDataElementArraySize)"!][!//
      [!VAR "_deArraySize" = "num:i(DemDataElementArraySize)"!][!//
      [!IF "$_deRawType = 'UINT8_N' or $_deRawType = 'SINT8_N'"!][!VAR "_deByteSize" = "$_deArraySize"!][!//
      [!ELSEIF "$_deRawType = 'UINT16_N' or $_deRawType = 'SINT16_N'"!][!VAR "_deByteSize" = "num:i($_deArraySize * 2)"!][!//
      [!ELSEIF "$_deRawType = 'UINT32_N' or $_deRawType = 'SINT32_N' or $_deRawType = 'FLOAT_N'"!][!VAR "_deByteSize" = "num:i($_deArraySize * 4)"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "$_deRawType = 'UINT16_N' or $_deRawType = 'SINT16_N'"!][!//
      [!VAR "_cnt16" = "num:i($_deByteSize div 2)"!][!IF "$_cnt16 > $g_Max16BitArray"!][!VAR "g_Max16BitArray" = "$_cnt16"!][!ENDIF!][!//
    [!ELSEIF "$_deRawType = 'UINT32_N' or $_deRawType = 'SINT32_N' or $_deRawType = 'FLOAT_N'"!][!//
      [!VAR "_cnt32" = "num:i($_deByteSize div 4)"!][!IF "$_cnt32 > $g_Max32BitArray"!][!VAR "g_Max32BitArray" = "$_cnt32"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!//
    [!VAR "_deNv" = "'TRUE'"!][!//
    [!VAR "_deKind" = "'DEM_CFG_DATAELEMENT_INVALID'"!][!//
    [!VAR "_deFunc" = "'NULL_PTR'"!][!//
    [!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_USER'"!][!//
    [!VAR "_deStoreNv" = "string(not(node:exists(DemDataElementStoreNonVolatile)) or node:value(DemDataElementStoreNonVolatile) = 'true') = 'true' or string(not(node:exists(DemDataElementStoreNonVolatile)) or node:value(DemDataElementStoreNonVolatile) = 'true') = 'True'"!][!//
    [!VAR "_deStoreNvFlag" = "not(node:exists(DemDataElementStoreNonVolatile)) or node:value(DemDataElementStoreNonVolatile) = 'true'"!][!//
    [!IF "$_deUsePort = 'USE_DATA_CLIENT_SERVER_PORT'"!][!//
      [!IF "string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CS_PORT'"!][!VAR "_deNv" = "'TRUE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_USER'"!][!ELSE!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CS_PORT_CURRENT'"!][!VAR "_deNv" = "'FALSE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!ENDIF!][!//
      [!VAR "_deFunc" = "concat('Rte_Call_CBReadData_', $_deName, '_ReadData')"!][!//
    [!ELSEIF "$_deUsePort = 'USE_DATA_CLIENT_SERVER_PORT_WITH_EVENTID'"!][!//
      [!IF "string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CS_PORT_WITH_EVENTID'"!][!VAR "_deNv" = "'TRUE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_USER'"!][!ELSE!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CS_PORT_WITH_EVENTID_CURRENT'"!][!VAR "_deNv" = "'FALSE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!ENDIF!][!//
      [!VAR "_deFunc" = "concat('Rte_Call_CBReadData_', $_deName, '_ReadData')"!][!//
    [!ELSEIF "$_deUsePort = 'USE_DATA_SENDER_RECEIVER'"!][!//
      [!IF "string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_SR_PORT'"!][!VAR "_deNv" = "'TRUE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_USER'"!][!ELSE!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_SR_PORT_CURRENT'"!][!VAR "_deNv" = "'FALSE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!ENDIF!][!//
      [!VAR "_deFunc" = "concat('Rte_Read_RPort_', $_deName, '_', $_deName)"!][!//
    [!ELSEIF "$_deUsePort = 'USE_DATA_FUNCTION_CALL' or $_deUsePort = 'USE_DATA_FUNCTION_CALL_WITH_EVENTID' or $_deUsePort = 'USE_DATA_FUNCTION_CALL_WITH_EVENTID_BUFFERLENGTH' or $_deUsePort = 'USE_DATA_FUNCTION_CALL_WITH_PROXY'"!][!//
      [!IF "node:exists(DemDataElementReadFnc)"!][!VAR "_deFunc" = "string(node:value(DemDataElementReadFnc))"!][!ENDIF!][!//
      [!VAR "_invSt" = "string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True'"!][!//
      [!IF "$_deUsePort = 'USE_DATA_FUNCTION_CALL_WITH_PROXY'"!][!//
        [!VAR "_deKind" = "node:when(string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True', 'DEM_CFG_DATA_FROM_FCT_WITH_PROXY', 'DEM_CFG_DATA_FROM_FCT_CURRENT_WITH_PROXY')"!][!//
      [!ELSEIF "$_deUsePort = 'USE_DATA_FUNCTION_CALL_WITH_EVENTID_BUFFERLENGTH'"!][!//
        [!VAR "_deKind" = "node:when(string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True', 'DEM_CFG_DATA_FROM_FCT_WITH_EVENTID_BUFFERLENGTH', 'DEM_CFG_DATA_FROM_FCT_CURRENT_WITH_EVENTID_BUFFERLENGTH')"!][!//
      [!ELSEIF "$_deUsePort = 'USE_DATA_FUNCTION_CALL_WITH_EVENTID'"!][!//
        [!VAR "_deKind" = "node:when(string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True', 'DEM_CFG_DATA_FROM_FCT_WITH_EVENTID', 'DEM_CFG_DATA_FROM_FCT_CURRENT_WITH_EVENTID')"!][!//
      [!ELSE!][!//
        [!VAR "_deKind" = "node:when(string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True', 'DEM_CFG_DATA_FROM_FCT', 'DEM_CFG_DATA_FROM_FCT_CURRENT')"!][!//
      [!ENDIF!][!//
      [!VAR "_deNv" = "node:when(string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True', 'TRUE', 'FALSE')"!][!//
      [!VAR "_deStoKind" = "node:when(string($_deStoreNvFlag) = 'true' or string($_deStoreNvFlag) = 'True' or $_deUsePort = 'USE_DATA_FUNCTION_CALL_WITH_EVENTID_BUFFERLENGTH' or $_deUsePort = 'USE_DATA_FUNCTION_CALL_WITH_PROXY', 'DEM_CFG_EREC_TYPE_USER', 'DEM_CFG_EREC_TYPE_GLOBAL')"!][!//
    [!ELSEIF "$_deUsePort = 'USE_DATA_INTERNAL'"!][!//
      [!VAR "_deIntName" = "string(node:value(DemDataElementInternalData))"!][!//
      [!VAR "_deFunc" = "'NULL_PTR'"!][!//
      [!VAR "_deNv" = "'TRUE'"!][!//
      [!IF "$_deIntName = 'DEM_AGINGCTR' or $_deIntName = 'DEM_AGINGCTR_UPCNT'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_AGINGCTR'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_AGINGCOUNTER'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_AGINGCTR_INVERTED' or $_deIntName = 'DEM_AGINGCTR_DOWNCNT'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_AGINGCTR_INVERTED'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_AGINGCOUNTER'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_OCCCTR'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_OCCCTR'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_INTERNAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_OCCCTR_2BYTE'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_OCCCTR_2BYTE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_INTERNAL'"!][!VAR "_deByteSize" = "num:i(2)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_OVFLIND'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_OVFLIND'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_SIGNIFICANCE'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_SIGNIFICANCE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_PRIORITY'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_PRIORITY'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_MAX_FDC_SINCE_LAST_CLEAR'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_MAX_FDC_SINCE_LAST_CLEAR'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_MAX_FDC_SLC'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_MAX_FDC_DURING_CURRENT_CYCLE'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_MAX_FDC_DURING_CURRENT_CYCLE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_CYCLES_SINCE_LAST_FAILED'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CYCLES_SINCE_LAST_FAILED'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_INTERNAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_CYCLES_SINCE_FIRST_FAILED'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CYCLES_SINCE_FIRST_FAILED'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_INTERNAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_FAILED_CYCLES'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_FAILED_CYCLES'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_CYCLECOUNTER'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_CONSECUTIVE_FAILED_CYCLES'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CONSECUTIVE_FAILED_CYCLES'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_INTERNAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_FAULT_PENDING_COUNTER'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_FAULT_PENDING_COUNTER'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_CYCLECOUNTER'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_CURRENT_FDC'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CURRENT_FDC'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_ROOTCAUSE_EVENTID'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_ROOTCAUSE_EVENTID'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_USER'"!][!VAR "_deByteSize" = "num:i(2)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_OBDDTC'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_OBDDTC'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(2)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_OBDDTC_3BYTE'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_OBDDTC_3BYTE'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(3)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_CYCLES_TESTED_SINCE_FIRST_FAILED'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CYCLES_TESTED_SINCE_FIRST_FAILED'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_INTERNAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_CYCLES_TESTED_SINCE_LAST_FAILED'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_CYCLES_TESTED_SINCE_LAST_FAILED'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_HEALINGCTR_DOWNCNT'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_HEALINGCTR_DOWNCNT'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_AGED_COUNTER'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_AGED_COUNTER'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_OBD_RATIO'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_OBD_RATIO'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(4)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_WUC_SINCE_LAST_FAILED'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_WUC_SINCE_LAST_FAILED'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_INTERNAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_SI30_STATUS'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_SI30_STATUS'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_INTERNAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_IUMPR'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_IUMPR'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_DTR'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_DTR'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ELSEIF "$_deIntName = 'DEM_MONITOR_ACTIVITY_DATA'"!][!VAR "_deKind" = "'DEM_CFG_DATA_FROM_MONITOR_ACTIVITY_DATA'"!][!VAR "_deStoKind" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deByteSize" = "num:i(1)"!][!VAR "_deElemType" = "'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "$_deElemType != 'DEM_CFG_DATAELEMENT_INTERNAL' and $_deByteSize > $g_MaxDataValueBytes"!][!VAR "g_MaxDataValueBytes" = "$_deByteSize"!][!ENDIF!][!//
    [!VAR "g_DataElmtKeys" = "concat($g_DataElmtKeys, '|', $_deName)"!][!//
    [!VAR "g_DataElmtIdxMap" = "concat($g_DataElmtIdxMap, '~', $_deName, '::=', $g_DataElmtCount, '~')"!][!//
    [!VAR "g_DataElmtSizeMap" = "concat($g_DataElmtSizeMap, '~', $_deName, '::=', $_deByteSize, '~')"!][!//
    [!VAR "g_DataElmtTypeMap" = "concat($g_DataElmtTypeMap, '~', $_deName, '::=', $_deElemType, '~')"!][!//
    [!VAR "g_DataElmtKindMap" = "concat($g_DataElmtKindMap, '~', $_deName, '::=', $_deKind, '~')"!][!//
    [!VAR "g_DataElmtFuncMap" = "concat($g_DataElmtFuncMap, '~', $_deName, '::=', $_deFunc, '~')"!][!//
    [!VAR "g_DataElmtNvMap" = "concat($g_DataElmtNvMap, '~', $_deName, '::=', $_deNv, '~')"!][!//
    [!VAR "g_DataElmtStorageKindMap" = "concat($g_DataElmtStorageKindMap, '~', $_deName, '::=', $_deStoKind, '~')"!][!//
    [!VAR "g_DataElmtInternalDataMap" = "concat($g_DataElmtInternalDataMap, '~', $_deKind, '::=1~')"!][!//
    [!VAR "g_DataElmtCount" = "num:i($g_DataElmtCount + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 8. Data Collections (Edr, Did) & Col2Elmt Indirection
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_CollCount" = "num:i(1)"!][!//
[!VAR "g_CollKeys" = "'#NoDataCollectionConfigured'"!][!//
[!VAR "g_CollIdxMap" = "'~#NoDataCollectionConfigured::=0~'"!][!//
[!VAR "g_CollSizeMap" = "'~#NoDataCollectionConfigured::=0~'"!][!//
[!VAR "g_CollIdNumMap" = "'~#NoDataCollectionConfigured::=0~'"!][!//
[!VAR "g_CollStoKindMap" = "'~#NoDataCollectionConfigured::=DEM_CFG_EREC_TYPE_GLOBAL~'"!][!//
[!VAR "g_CollTriggerMap" = "'~#NoDataCollectionConfigured::=DEM_CFG_TRIGGER_NONE~'"!][!//
[!VAR "g_CollUpdateMap" = "'~#NoDataCollectionConfigured::=FALSE~'"!][!//
[!VAR "g_CollStartMap" = "'~#NoDataCollectionConfigured::=255~'"!][!//
[!VAR "g_CollEndMap" = "'~#NoDataCollectionConfigured::=255~'"!][!//
[!VAR "g_CollUsedMap" = "'~#NoDataCollectionConfigured::=FALSE~'"!][!//
[!VAR "g_Col2ElmtIndList" = "''"!][!//
[!VAR "g_Col2ElmtCount" = "num:i(0)"!][!//
[!VAR "g_TrigFdcFirst" = "false()"!][!//
[!VAR "g_TrigPassed" = "false()"!][!//
[!VAR "g_TrigFdcThresh" = "false()"!][!//
[!VAR "g_ActiveInternalKinds" = "''"!][!//
[!//
[!MACRO "Dem_AppendCollElem", "refNode"!][!//
  [!IF "node:refvalid($refNode)"!][!//
    [!VAR "_de" = "node:name(node:ref($refNode))"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_DataElmtIdxMap", "key"="$_de", "default"="'0'"!][!VAR "_deIdx" = "$g_Ret"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_DataElmtSizeMap", "key"="$_de", "default"="'0'"!][!VAR "_deSz" = "$g_Ret"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_DataElmtStorageKindMap", "key"="$_de", "default"="'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_deSk" = "$g_Ret"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_DataElmtKindMap", "key"="$_de", "default"="'DEM_CFG_DATAELEMENT_INVALID'"!][!VAR "_deKd" = "$g_Ret"!][!//
    [!VAR "g_ActiveInternalKinds" = "concat($g_ActiveInternalKinds, '~', $_deKd, '::=1~')"!][!//
    [!VAR "_cSize" = "num:i($_cSize + num:i($_deSz))"!][!//
    [!IF "$_deSk != 'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_cSto" = "$_deSk"!][!ENDIF!][!//
    [!VAR "g_Col2ElmtIndList" = "concat($g_Col2ElmtIndList, node:when($g_Col2ElmtCount > 0, '|', ''), $_deIdx)"!][!//
    [!VAR "g_Col2ElmtCount" = "num:i($g_Col2ElmtCount + 1)"!][!//
    [!VAR "_elmtAdded" = "num:i($_elmtAdded + 1)"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!IF "node:exists(DemGeneral/DemExtendedDataRecordClass)"!][!//
  [!LOOP "node:order(DemGeneral/DemExtendedDataRecordClass/*)"!][!//
    [!VAR "_rName" = "node:name(.)"!][!//
    [!VAR "_cKey" = "concat('Edr', $_rName)"!][!//
    [!VAR "_rId" = "num:i(0)"!][!//
    [!IF "node:exists(DemExtendedDataRecordNumber)"!][!VAR "_rId" = "num:i(DemExtendedDataRecordNumber)"!][!//
    [!ELSEIF "node:exists(DemExtendedDataRecordId)"!][!VAR "_rId" = "num:i(DemExtendedDataRecordId)"!][!ENDIF!][!//
    [!VAR "_rUpd" = "node:exists(DemExtendedDataRecordUpdate) and node:value(DemExtendedDataRecordUpdate) = 'DEM_UPDATE_RECORD_YES'"!][!//
    [!VAR "_rTrig" = "'DEM_CFG_TRIGGER_NONE'"!][!//
    [!IF "node:exists(DemExtendedDataRecordTrigger)"!][!//
      [!VAR "_rawT" = "string(node:value(DemExtendedDataRecordTrigger))"!][!//
      [!IF "$_rawT = 'DEM_TRIGGER_ON_FDC_FIRST_IN_CYCLE'"!][!VAR "g_TrigFdcFirst" = "true()"!][!//
      [!ELSEIF "$_rawT = 'DEM_TRIGGER_ON_PASSED'"!][!VAR "g_TrigPassed" = "true()"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!VAR "_cSize" = "num:i(0)"!][!//
    [!VAR "_cSto" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!//
    [!VAR "_start" = "$g_Col2ElmtCount"!][!//
    [!VAR "_elmtAdded" = "num:i(0)"!][!//
    [!IF "node:exists(DemDataClassRef)"!][!//
      [!LOOP "DemDataClassRef/*"!][!CALL "Dem_AppendCollElem", "refNode"="."!][!ENDLOOP!][!//
    [!ELSEIF "node:exists(DemDataElementClassRef)"!][!//
      [!LOOP "DemDataElementClassRef/*"!][!CALL "Dem_AppendCollElem", "refNode"="."!][!ENDLOOP!][!//
    [!ENDIF!][!//
    [!VAR "_end" = "num:i($g_Col2ElmtCount)"!][!//
    [!VAR "g_CollKeys" = "concat($g_CollKeys, '|', $_cKey)"!][!//
    [!VAR "g_CollIdxMap" = "concat($g_CollIdxMap, '~', $_cKey, '::=', $g_CollCount, '~')"!][!//
    [!VAR "g_CollSizeMap" = "concat($g_CollSizeMap, '~', $_cKey, '::=', $_cSize, '~')"!][!//
    [!VAR "g_CollIdNumMap" = "concat($g_CollIdNumMap, '~', $_cKey, '::=', $_rId, '~')"!][!//
    [!VAR "g_CollStoKindMap" = "concat($g_CollStoKindMap, '~', $_cKey, '::=', $_cSto, '~')"!][!//
    [!VAR "g_CollTriggerMap" = "concat($g_CollTriggerMap, '~', $_cKey, '::=', $_rTrig, '~')"!][!//
    [!VAR "g_CollUpdateMap" = "concat($g_CollUpdateMap, '~', $_cKey, '::=', node:when(string($_rUpd) = 'true' or string($_rUpd) = 'True', 'TRUE', 'FALSE'), '~')"!][!//
    [!VAR "g_CollStartMap" = "concat($g_CollStartMap, '~', $_cKey, '::=', node:when($_elmtAdded > 0, $_start, 255), '~')"!][!//
    [!VAR "g_CollEndMap" = "concat($g_CollEndMap, '~', $_cKey, '::=', node:when($_elmtAdded > 0, $_end, 255), '~')"!][!//
    [!VAR "g_CollUsedMap" = "concat($g_CollUsedMap, '~', $_cKey, '::=', node:when($_elmtAdded > 0, 'TRUE', 'FALSE'), '~')"!][!//
    [!VAR "g_CollCount" = "num:i($g_CollCount + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!IF "node:exists(DemGeneral/DemDidClass)"!][!//
  [!LOOP "node:order(DemGeneral/DemDidClass/*)"!][!//
    [!VAR "_dName" = "node:name(.)"!][!//
    [!VAR "_cKey" = "concat('Did', $_dName)"!][!//
    [!VAR "_dId" = "num:i(DemDidIdentifier)"!][!//
    [!VAR "_cSize" = "num:i(0)"!][!//
    [!VAR "_cSto" = "'DEM_CFG_EREC_TYPE_GLOBAL'"!][!//
    [!VAR "_start" = "$g_Col2ElmtCount"!][!//
    [!VAR "_elmtAdded" = "num:i(0)"!][!//
    [!IF "node:exists(DemDidDataClassRef)"!][!//
      [!LOOP "DemDidDataClassRef/*"!][!CALL "Dem_AppendCollElem", "refNode"="."!][!ENDLOOP!][!//
    [!ELSEIF "node:exists(DemDidDataElementClassRef)"!][!//
      [!LOOP "DemDidDataElementClassRef/*"!][!CALL "Dem_AppendCollElem", "refNode"="."!][!ENDLOOP!][!//
    [!ENDIF!][!//
    [!VAR "_end" = "num:i($g_Col2ElmtCount)"!][!//
    [!VAR "g_CollKeys" = "concat($g_CollKeys, '|', $_cKey)"!][!//
    [!VAR "g_CollIdxMap" = "concat($g_CollIdxMap, '~', $_cKey, '::=', $g_CollCount, '~')"!][!//
    [!VAR "g_CollSizeMap" = "concat($g_CollSizeMap, '~', $_cKey, '::=', $_cSize, '~')"!][!//
    [!VAR "g_CollIdNumMap" = "concat($g_CollIdNumMap, '~', $_cKey, '::=', $_dId, '~')"!][!//
    [!VAR "g_CollStoKindMap" = "concat($g_CollStoKindMap, '~', $_cKey, '::=', $_cSto, '~')"!][!//
    [!VAR "g_CollTriggerMap" = "concat($g_CollTriggerMap, '~', $_cKey, '::=DEM_CFG_TRIGGER_NONE~')"!][!//
    [!VAR "g_CollUpdateMap" = "concat($g_CollUpdateMap, '~', $_cKey, '::=FALSE~')"!][!//
    [!VAR "g_CollStartMap" = "concat($g_CollStartMap, '~', $_cKey, '::=', node:when($_elmtAdded > 0, $_start, 255), '~')"!][!//
    [!VAR "g_CollEndMap" = "concat($g_CollEndMap, '~', $_cKey, '::=', node:when($_elmtAdded > 0, $_end, 255), '~')"!][!//
    [!VAR "g_CollUsedMap" = "concat($g_CollUsedMap, '~', $_cKey, '::=', node:when($_elmtAdded > 0, 'TRUE', 'FALSE'), '~')"!][!//
    [!VAR "g_CollCount" = "num:i($g_CollCount + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!IF "node:exists(DemGeneral/DemFreezeFrameRecordClass)"!][!//
  [!LOOP "DemGeneral/DemFreezeFrameRecordClass/*"!][!//
    [!IF "node:exists(DemFreezeFrameRecordTrigger)"!][!//
      [!VAR "_fT" = "string(node:value(DemFreezeFrameRecordTrigger))"!][!//
      [!IF "$_fT = 'DEM_TRIGGER_ON_FDC_FIRST_IN_CYCLE'"!][!VAR "g_TrigFdcFirst" = "true()"!][!//
      [!ELSEIF "$_fT = 'DEM_TRIGGER_ON_PASSED'"!][!VAR "g_TrigPassed" = "true()"!][!//
      [!ELSEIF "$_fT = 'DEM_TRIGGER_ON_FDC_THRESHOLD'"!][!VAR "g_TrigFdcThresh" = "true()"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 9. ExtendedDataTable & FreezeFrameTable
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_ExtDataKeys" = "'#NoExtendedDataRecordConfigured'"!][!//
[!VAR "g_ExtDataIdxMap" = "'~#NoExtendedDataRecordConfigured::=0~'"!][!//
[!VAR "g_ExtDataCount" = "num:i(1)"!][!//
[!VAR "g_ExtDataMaxRecSizeMap" = "'~#NoExtendedDataRecordConfigured::=0~'"!][!//
[!VAR "g_ExtDataHasUserErec" = "false()"!][!//
[!VAR "g_ExtDataStartMap" = "'~#NoExtendedDataRecordConfigured::=255~'"!][!//
[!VAR "g_ExtDataEndMap" = "'~#NoExtendedDataRecordConfigured::=255~'"!][!//
[!VAR "g_ExtDataEdr2CollInd" = "''"!][!//
[!VAR "g_ExtDataEdr2CollCount" = "num:i(0)"!][!//
[!VAR "g_ExtDataRecNums" = "''"!][!//
[!IF "node:exists(DemGeneral/DemExtendedDataClass)"!][!//
  [!LOOP "node:order(DemGeneral/DemExtendedDataClass/*)"!][!//
    [!VAR "_edName" = "node:name(.)"!][!//
    [!VAR "_maxRec" = "num:i(0)"!][!//
    [!VAR "_st" = "$g_ExtDataEdr2CollCount"!][!//
    [!VAR "_nAdded" = "num:i(0)"!][!//
    [!LOOP "node:order(DemExtendedDataRecordClassRef/*[node:refvalid(.)], 'num:i(node:ref(.)/DemExtendedDataRecordNumber)')"!][!//
      [!VAR "_rName" = "node:name(node:ref(.))"!][!//
      [!VAR "_rId" = "num:i(0)"!][!//
      [!IF "node:exists(node:ref(.)/DemExtendedDataRecordNumber)"!][!VAR "_rId" = "num:i(node:ref(.)/DemExtendedDataRecordNumber)"!][!//
      [!ELSEIF "node:exists(node:ref(.)/DemExtendedDataRecordId)"!][!VAR "_rId" = "num:i(node:ref(.)/DemExtendedDataRecordId)"!][!ENDIF!][!//
      [!VAR "_cKey" = "concat('Edr', $_rName)"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_CollIdxMap", "key"="$_cKey", "default"="'0'"!][!VAR "_cIdx" = "$g_Ret"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_CollSizeMap", "key"="$_cKey", "default"="'0'"!][!VAR "_cSz" = "$g_Ret"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_CollStoKindMap", "key"="$_cKey", "default"="'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_cSk" = "$g_Ret"!][!//
      [!IF "num:i($_cSz) > $_maxRec"!][!VAR "_maxRec" = "num:i($_cSz)"!][!ENDIF!][!//
      [!IF "$_cSk = 'DEM_CFG_EREC_TYPE_USER'"!][!VAR "g_ExtDataHasUserErec" = "true()"!][!ENDIF!][!//
      [!VAR "g_ExtDataEdr2CollInd" = "concat($g_ExtDataEdr2CollInd, node:when($g_ExtDataEdr2CollCount > 0, '|', ''), $_cIdx)"!][!//
      [!VAR "g_ExtDataEdr2CollCount" = "num:i($g_ExtDataEdr2CollCount + 1)"!][!//
      [!VAR "_nAdded" = "num:i($_nAdded + 1)"!][!//
      [!IF "$_rId >= 1 and $_rId <= 239 and not(contains($g_ExtDataRecNums, concat('~', $_rId, '~')))"!][!//
        [!VAR "g_ExtDataRecNums" = "concat($g_ExtDataRecNums, '~', $_rId, '~')"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!VAR "g_ExtDataKeys" = "concat($g_ExtDataKeys, '|', $_edName)"!][!//
    [!VAR "g_ExtDataIdxMap" = "concat($g_ExtDataIdxMap, '~', $_edName, '::=', $g_ExtDataCount, '~')"!][!//
    [!VAR "g_ExtDataMaxRecSizeMap" = "concat($g_ExtDataMaxRecSizeMap, '~', $_edName, '::=', $_maxRec, '~')"!][!//
    [!VAR "g_ExtDataStartMap" = "concat($g_ExtDataStartMap, '~', $_edName, '::=', node:when($_nAdded > 0, $_st, 255), '~')"!][!//
    [!VAR "g_ExtDataEndMap" = "concat($g_ExtDataEndMap, '~', $_edName, '::=', node:when($_nAdded > 0, $g_ExtDataEdr2CollCount, 255), '~')"!][!//
    [!VAR "g_ExtDataCount" = "num:i($g_ExtDataCount + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!VAR "g_FFKeys" = "'#NoFreezeFrameConfigured'"!][!//
[!VAR "g_FFIdxMap" = "'~#NoFreezeFrameConfigured::=0~'"!][!//
[!VAR "g_FFCount" = "num:i(1)"!][!//
[!VAR "g_FFRecSizeMap" = "'~#NoFreezeFrameConfigured::=0~'"!][!//
[!VAR "g_FFRecSizeUdsMap" = "'~#NoFreezeFrameConfigured::=0~'"!][!//
[!VAR "g_FFStartMap" = "'~#NoFreezeFrameConfigured::=255~'"!][!//
[!VAR "g_FFEndMap" = "'~#NoFreezeFrameConfigured::=255~'"!][!//
[!VAR "g_Ffm2CollInd" = "''"!][!//
[!VAR "g_Ffm2CollCount" = "num:i(0)"!][!//
[!VAR "g_MaxSizeFFDerived" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemFreezeFrameClass)"!][!//
  [!LOOP "node:order(DemGeneral/DemFreezeFrameClass/*)"!][!//
    [!VAR "_ffName" = "node:name(.)"!][!//
    [!VAR "_ffSize" = "num:i(0)"!][!//
    [!VAR "_ffUdsSize" = "num:i(0)"!][!//
    [!VAR "_numDids" = "num:i(0)"!][!//
    [!VAR "_st" = "$g_Ffm2CollCount"!][!//
    [!LOOP "node:order(DemDidClassRef/*[node:refvalid(.)], 'num:i(node:ref(.)/DemDidIdentifier)')"!][!//
      [!VAR "_dName" = "node:name(node:ref(.))"!][!//
      [!VAR "_cKey" = "concat('Did', $_dName)"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_CollIdxMap", "key"="$_cKey", "default"="'0'"!][!VAR "_cIdx" = "$g_Ret"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_CollSizeMap", "key"="$_cKey", "default"="'0'"!][!VAR "_cSz" = "$g_Ret"!][!//
      [!VAR "_ffSize" = "num:i($_ffSize + num:i($_cSz))"!][!//
      [!VAR "_ffUdsSize" = "num:i($_ffUdsSize + num:i($_cSz))"!][!//
      [!VAR "_numDids" = "num:i($_numDids + 1)"!][!//
      [!VAR "g_Ffm2CollInd" = "concat($g_Ffm2CollInd, node:when($g_Ffm2CollCount > 0, '|', ''), $_cIdx)"!][!//
      [!VAR "g_Ffm2CollCount" = "num:i($g_Ffm2CollCount + 1)"!][!//
    [!ENDLOOP!][!//
    [!IF "$_numDids > 0"!][!//
      [!VAR "_ffUdsSize" = "num:i($_ffUdsSize + 2 + $_numDids * node:when(string($g_SupportDidLen1904) = 'true' or string($g_SupportDidLen1904) = 'True', 3, 2))"!][!//
    [!ENDIF!][!//
    [!IF "$_ffSize > $g_MaxSizeFFDerived"!][!VAR "g_MaxSizeFFDerived" = "$_ffSize"!][!ENDIF!][!//
    [!VAR "g_FFKeys" = "concat($g_FFKeys, '|', $_ffName)"!][!//
    [!VAR "g_FFIdxMap" = "concat($g_FFIdxMap, '~', $_ffName, '::=', $g_FFCount, '~')"!][!//
    [!VAR "g_FFRecSizeMap" = "concat($g_FFRecSizeMap, '~', $_ffName, '::=', $_ffSize, '~')"!][!//
    [!VAR "g_FFRecSizeUdsMap" = "concat($g_FFRecSizeUdsMap, '~', $_ffName, '::=', $_ffUdsSize, '~')"!][!//
    [!VAR "g_FFStartMap" = "concat($g_FFStartMap, '~', $_ffName, '::=', node:when($_numDids > 0, $_st, 255), '~')"!][!//
    [!VAR "g_FFEndMap" = "concat($g_FFEndMap, '~', $_ffName, '::=', node:when($_numDids > 0, $g_Ffm2CollCount, 255), '~')"!][!//
    [!VAR "g_FFCount" = "num:i($g_FFCount + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 10. Sorted Events (Ascending DemEventId) + Cycle Usage + DTCs + Debounce + Satellites
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_RealEventCount" = "num:i(0)"!][!//
[!VAR "g_EventOrderNames" = "''"!][!//
[!VAR "g_EventAlphaNames" = "''"!][!//
[!VAR "g_EventIdMap" = "''"!][!//
[!VAR "g_CycleRefsPresent" = "''"!][!//
[!VAR "g_CycleUsedForAging" = "''"!][!//
[!IF "string($g_HasRestartCycle) = 'true' or string($g_HasRestartCycle) = 'True'"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CycleTypeMap", "key"="$g_RestartCycleName", "default"="'DEM_OPCYC_OTHER'"!][!//
  [!VAR "g_CycleRefsPresent" = "concat($g_CycleRefsPresent, '~', $g_Ret, '::=1~')"!][!//
[!ENDIF!][!//
[!//
[!VAR "g_AllAvailableInVariant" = "true()"!][!//
[!VAR "g_HasDebounceMonitorInternal" = "false()"!][!//
[!VAR "g_HasDebounceMonitorGetFdc" = "false()"!][!//
[!VAR "g_HasDebounceCounterNvStorage" = "false()"!][!//
[!VAR "g_DebounceStorageCount" = "num:i(0)"!][!//
[!VAR "g_PrestoredEventCount" = "num:i(0)"!][!//
[!VAR "g_MaxHealingThresh" = "num:i(0)"!][!//
[!VAR "g_MaxFailureThresh" = "num:i(0)"!][!//
[!VAR "g_HasIndicators" = "false()"!][!//
[!VAR "g_HasFreezeFrame" = "false()"!][!//
[!VAR "g_HasExtData" = "false()"!][!//
[!VAR "g_HasSrecCalculated" = "false()"!][!//
[!VAR "g_HasSrecCalculatedFifo" = "false()"!][!//
[!VAR "g_HasSrecConfigured" = "false()"!][!//
[!VAR "g_HasCbClearEventAllowed" = "false()"!][!//
[!VAR "g_HasCbEventDataChanged" = "false()"!][!//
[!VAR "g_HasCbEventStatusChanged" = "false()"!][!//
[!VAR "g_HasCbInitMonitor" = "false()"!][!//
[!VAR "g_HasCbInitFunc" = "false()"!][!//
[!VAR "g_HasCbDtcStatusChanged" = "node:exists(DemGeneral/DemCallbackDTCStatusChanged) and count(DemGeneral/DemCallbackDTCStatusChanged/*) > 0"!][!//
[!//
[!VAR "g_SatNames" = "$g_MasterPartition"!][!//
[!VAR "g_SatCount" = "num:i(1)"!][!//
[!//
[!VAR "g_DtcKeys" = "'#NoUdsDtcConfigured'"!][!//
[!VAR "g_DtcIdxMap" = "'~#NoUdsDtcConfigured::=0~'"!][!//
[!VAR "g_DtcCount" = "num:i(1)"!][!//
[!VAR "g_HasImmediateNvDtc" = "false()"!][!//
[!//
[!IF "node:exists(DemConfigSet/DemEventParameter)"!][!//
  [!LOOP "node:order(DemConfigSet/DemEventParameter/*)"!][!//
    [!VAR "g_EventAlphaNames" = "concat($g_EventAlphaNames, node:when($g_EventAlphaNames != '', '|', ''), node:name(.))"!][!//
  [!ENDLOOP!][!//
  [!LOOP "node:order(DemConfigSet/DemEventParameter/*, 'num:i(DemEventId)')"!][!//
    [!VAR "_eName" = "node:name(.)"!][!//
    [!VAR "_eId" = "num:i(DemEventId)"!][!//
    [!VAR "g_RealEventCount" = "num:i($g_RealEventCount + 1)"!][!//
    [!VAR "g_EventOrderNames" = "concat($g_EventOrderNames, node:when($g_EventOrderNames != '', '|', ''), $_eName)"!][!//
    [!VAR "g_EventIdMap" = "concat($g_EventIdMap, '~', $_eName, '::=', $_eId, '~')"!][!//
    [!//
    [!IF "node:exists(DemEventAvailableInVariant) and node:value(DemEventAvailableInVariant) != 'true'"!][!//
      [!VAR "g_AllAvailableInVariant" = "false()"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(DemEventOsApplicationRef) and node:refvalid(DemEventOsApplicationRef)"!][!//
      [!VAR "_satName" = "node:name(node:ref(DemEventOsApplicationRef))"!][!//
      [!IF "not(contains(concat('|', $g_SatNames, '|'), concat('|', $_satName, '|')))"!][!//
        [!VAR "g_SatNames" = "concat($g_SatNames, '|', $_satName)"!][!//
        [!VAR "g_SatCount" = "num:i($g_SatCount + 1)"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!//
    [!IF "node:exists(DemCallbackClearEventAllowed)"!][!VAR "g_HasCbClearEventAllowed" = "true()"!][!ENDIF!][!//
    [!IF "node:exists(DemCallbackEventDataChanged)"!][!VAR "g_HasCbEventDataChanged" = "true()"!][!ENDIF!][!//
    [!IF "node:exists(DemCallbackEventStatusChanged)"!][!VAR "g_HasCbEventStatusChanged" = "true()"!][!ENDIF!][!//
    [!IF "node:exists(DemCallbackInitMForE)"!][!VAR "g_HasCbInitMonitor" = "true()"!][!ENDIF!][!//
    [!//
    [!IF "node:exists(DemExtendedDataClassRef) and node:refvalid(DemExtendedDataClassRef)"!][!//
      [!VAR "g_HasExtData" = "true()"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(DemFreezeFrameClassRef) and node:refvalid(DemFreezeFrameClassRef)"!][!//
      [!VAR "g_HasFreezeFrame" = "true()"!][!//
    [!ENDIF!][!//
    [!//
    [!IF "node:exists(DemDTCClassRef) and node:refvalid(DemDTCClassRef)"!][!//
      [!VAR "_dtcName" = "node:name(node:ref(DemDTCClassRef))"!][!//
      [!IF "not(contains($g_DtcIdxMap, concat('~', $_dtcName, '::=')))"!][!//
        [!VAR "g_DtcKeys" = "concat($g_DtcKeys, '|', $_dtcName)"!][!//
        [!VAR "g_DtcIdxMap" = "concat($g_DtcIdxMap, '~', $_dtcName, '::=', $g_DtcCount, '~')"!][!//
        [!VAR "g_DtcCount" = "num:i($g_DtcCount + 1)"!][!//
        [!IF "node:exists(node:ref(DemDTCClassRef)/DemImmediateNvStorage) and node:value(node:ref(DemDTCClassRef)/DemImmediateNvStorage) = 'true'"!][!//
          [!VAR "g_HasImmediateNvDtc" = "true()"!][!//
        [!ENDIF!][!//
        [!IF "node:exists(node:ref(DemDTCClassRef)/DemCallbackInitMForF)"!][!//
          [!VAR "g_HasCbInitFunc" = "true()"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
      [!IF "$g_PrimaryFFNumType = 'DEM_FF_RECNUM_CALCULATED'"!][!VAR "g_HasSrecCalculated" = "true()"!][!//
      [!ELSEIF "$g_PrimaryFFNumType = 'DEM_FF_RECNUM_CALCULATED_FIFO'"!][!VAR "g_HasSrecCalculated" = "true()"!][!VAR "g_HasSrecCalculatedFifo" = "true()"!][!//
      [!ELSEIF "$g_PrimaryFFNumType = 'DEM_FF_RECNUM_CONFIGURED'"!][!VAR "g_HasSrecConfigured" = "true()"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!//
    [!IF "node:exists(DemEventClass)"!][!//
      [!SELECT "DemEventClass"!][!//
        [!IF "node:exists(DemFFPrestorageSupported) and node:value(DemFFPrestorageSupported) = 'true'"!][!//
          [!VAR "g_PrestoredEventCount" = "num:i($g_PrestoredEventCount + 1)"!][!//
        [!ENDIF!][!//
        [!IF "node:exists(DemEventFailureCycleCounterThreshold)"!][!//
          [!VAR "_fct" = "num:i(DemEventFailureCycleCounterThreshold)"!][!//
          [!IF "$_fct > $g_MaxFailureThresh"!][!VAR "g_MaxFailureThresh" = "$_fct"!][!ENDIF!][!//
        [!ENDIF!][!//
        [!IF "node:exists(DemOperationCycleRef) and node:refvalid(DemOperationCycleRef)"!][!//
          [!VAR "_ocN" = "node:name(node:ref(DemOperationCycleRef))"!][!//
          [!CALL "Dem_MapGetVar", "map"="$g_CycleTypeMap", "key"="$_ocN", "default"="'DEM_OPCYC_OTHER'"!][!//
          [!VAR "g_CycleRefsPresent" = "concat($g_CycleRefsPresent, '~', $g_Ret, '::=1~')"!][!//
        [!ENDIF!][!//
        [!IF "node:exists(DemAgingCycleRef) and node:refvalid(DemAgingCycleRef)"!][!//
          [!VAR "_acN" = "node:name(node:ref(DemAgingCycleRef))"!][!//
          [!CALL "Dem_MapGetVar", "map"="$g_CycleTypeMap", "key"="$_acN", "default"="'DEM_OPCYC_OTHER'"!][!//
          [!VAR "g_CycleRefsPresent" = "concat($g_CycleRefsPresent, '~', $g_Ret, '::=1~')"!][!//
          [!VAR "g_CycleUsedForAging" = "concat($g_CycleUsedForAging, '~', $_acN, '::=1~')"!][!//
        [!ENDIF!][!//
        [!IF "node:exists(DemIndicatorAttribute)"!][!//
          [!LOOP "DemIndicatorAttribute/*"!][!//
            [!VAR "g_HasIndicators" = "true()"!][!//
            [!IF "node:exists(DemIndicatorHealingCycleCounterThreshold)"!][!//
              [!VAR "_ht" = "num:i(DemIndicatorHealingCycleCounterThreshold)"!][!//
              [!IF "$_ht > $g_MaxHealingThresh"!][!VAR "g_MaxHealingThresh" = "$_ht"!][!ENDIF!][!//
            [!ENDIF!][!//
            [!IF "node:exists(DemIndicatorFailureCycleRef) and node:refvalid(DemIndicatorFailureCycleRef)"!][!//
              [!VAR "_icN" = "node:name(node:ref(DemIndicatorFailureCycleRef))"!][!//
              [!CALL "Dem_MapGetVar", "map"="$g_CycleTypeMap", "key"="$_icN", "default"="'DEM_OPCYC_OTHER'"!][!//
              [!VAR "g_CycleRefsPresent" = "concat($g_CycleRefsPresent, '~', $g_Ret, '::=1~')"!][!//
            [!ENDIF!][!//
            [!IF "node:exists(DemIndicatorHealingCycleRef) and node:refvalid(DemIndicatorHealingCycleRef)"!][!//
              [!VAR "_hcN" = "node:name(node:ref(DemIndicatorHealingCycleRef))"!][!//
              [!CALL "Dem_MapGetVar", "map"="$g_CycleTypeMap", "key"="$_hcN", "default"="'DEM_OPCYC_OTHER'"!][!//
              [!VAR "g_CycleRefsPresent" = "concat($g_CycleRefsPresent, '~', $g_Ret, '::=1~')"!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
      [!ENDSELECT!][!//
    [!ENDIF!][!//
    [!//
    [!/* Check DebounceAlgorithmClass directly under EventParameter (or EventClass) */!][!//
    [!IF "node:exists(DemDebounceAlgorithmClass/DemDebounceMonitorInternal) or node:exists(DemEventClass/DemDebounceAlgorithmClass/DemDebounceMonitorInternal)"!][!//
      [!VAR "g_HasDebounceMonitorInternal" = "true()"!][!//
      [!IF "node:exists(DemDebounceAlgorithmClass/DemDebounceMonitorInternal/DemCallbackGetFDC) or node:exists(DemEventClass/DemDebounceAlgorithmClass/DemDebounceMonitorInternal/DemCallbackGetFDC)"!][!//
        [!VAR "g_HasDebounceMonitorGetFdc" = "true()"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "(node:exists(DemDebounceAlgorithmClass/DemDebounceCounterBased/DemDebounceCounterStorage) and node:value(DemDebounceAlgorithmClass/DemDebounceCounterBased/DemDebounceCounterStorage) = 'true') or (node:exists(DemEventClass/DemDebounceAlgorithmClass/DemDebounceCounterBased/DemDebounceCounterStorage) and node:value(DemEventClass/DemDebounceAlgorithmClass/DemDebounceCounterBased/DemDebounceCounterStorage) = 'true')"!][!//
      [!VAR "g_HasDebounceCounterNvStorage" = "true()"!][!//
      [!VAR "g_DebounceStorageCount" = "num:i($g_DebounceStorageCount + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!VAR "g_TotalEventCount" = "num:i($g_RealEventCount + 1)"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 11. Clients, Indicators & NVRAM Blocks
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_ClientCount" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemClient)"!][!VAR "g_ClientCount" = "num:i(count(DemGeneral/DemClient/*))"!][!ENDIF!][!//
[!VAR "g_IndicatorCount" = "num:i(0)"!][!//
[!IF "node:exists(DemGeneral/DemIndicator)"!][!VAR "g_IndicatorCount" = "num:i(count(DemGeneral/DemIndicator/*))"!][!ENDIF!][!//
[!//
[!VAR "g_NvBlockCount" = "num:i(0)"!][!//
[!VAR "g_NvHasAdminBlock" = "false()"!][!//
[!IF "node:exists(DemGeneral/DemNvRamBlockId)"!][!//
  [!LOOP "DemGeneral/DemNvRamBlockId/*"!][!//
    [!IF "node:exists(DemNvRamBlockIdRef) and node:refvalid(DemNvRamBlockIdRef)"!][!//
      [!VAR "g_NvBlockCount" = "num:i($g_NvBlockCount + 1)"!][!//
      [!IF "node:exists(DemNvRamBlockIdType) and node:value(DemNvRamBlockIdType) = 'DEM_NVBLOCK_ADMIN'"!][!//
        [!VAR "g_NvHasAdminBlock" = "true()"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "g_UseNvm" = "$g_NvBlockCount > 0"!][!//
[!IF "node:exists(DemGeneral/DemUseNvm)"!][!//
  [!VAR "g_UseNvm" = "node:value(DemGeneral/DemUseNvm) = 'true'"!][!//
[!ENDIF!][!//
[!//
[!ENDSELECT!][!//
[!ENDNOCODE!][!//
[!ENDIF!][!//
