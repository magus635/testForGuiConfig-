[!/* Dem_Switches.m - Pure EB general switches matching PpmGlobalSettings */!][!//
[!IF "not(var:defined('DEM_SWITCHES_M'))"!][!//
[!VAR "DEM_SWITCHES_M" = "'1'"!][!//
[!INCLUDE "Dem_Model.m"!][!//
[!NOCODE!][!//
[!//
[!VAR "sw_MultipleSatellites" = "num:i($g_SatCount) > 1"!][!//
[!VAR "sw_SupportEventAvailable" = "$g_AvailabilitySupport = 'DEM_EVENT_AVAILABILITY'"!][!//
[!VAR "sw_SupportMultitrip" = "node:when(string($g_MultipleTripSupportExists) = 'true' or string($g_MultipleTripSupportExists) = 'True', $g_MultipleTripSupportVal, ($g_MaxHealingThresh > 1 or $g_MaxFailureThresh > 1 or string($g_IsPostbuildLoadable) = 'true' or string($g_IsPostbuildLoadable) = 'True'))"!][!//
[!VAR "sw_SupportCalibration" = "(string($g_CalibrationSupport) = 'true' or string($g_CalibrationSupport) = 'True') and node:exists(as:modconf('Dem')[1]/DemGeneral/DemGeneralCalibration)"!][!//
[!VAR "sw_SupportStorageConditions" = "$g_StorageConditionSupport"!][!//
[!VAR "sw_HasStorageConditions" = "(string($sw_SupportStorageConditions) = 'true' or string($sw_SupportStorageConditions) = 'True') and $g_StoCondCount > 0 and (not(string($g_IsPrecompile) = 'true' or string($g_IsPrecompile) = 'True') or $g_StoCondGrpCount > 0)"!][!//
[!VAR "sw_SupportEnableConditions" = "$g_EnableConditionSupport"!][!//
[!VAR "sw_SupportUserErecs" = "$g_ExtDataHasUserErec"!][!//
[!VAR "sw_SupportNvmImmediate" = "(string($g_ImmediateNvStorageSupport) = 'true' or string($g_ImmediateNvStorageSupport) = 'True') or (string($g_HasImmediateNvDtc) = 'true' or string($g_HasImmediateNvDtc) = 'True')"!][!//
[!VAR "sw_GlobalClearDtcLimit" = "node:when(string($g_ClearDtcRuntimeLimitExists) = 'true' or string($g_ClearDtcRuntimeLimitExists) = 'True', $g_ClearDtcRuntimeLimit, $g_TotalEventCount)"!][!//
[!VAR "sw_GlobalJ1939ReadLimit" = "node:when(num:i($g_MaxPermanent) > num:i($g_TotalEventCount), $g_MaxPermanent, $g_TotalEventCount)"!][!//
[!VAR "sw_SupportMilGroup" = "node:exists(as:modconf('Dem')[1]/DemConfigSet/DemDTCClass/*[node:exists(DemMILGroupRef) and node:refvalid(DemMILGroupRef)])"!][!//
[!//
[!VAR "_usedInternal" = "concat($g_ActiveInternalKinds, $g_DataElmtInternalDataMap)"!][!//
[!VAR "sw_DataAgingCtr" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_AGINGCTR::=')"!][!//
[!VAR "sw_DataAgingCtrInv" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_AGINGCTR_INVERTED::=')"!][!//
[!VAR "sw_DataOccCtr" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_OCCCTR::=')"!][!//
[!VAR "sw_DataOccCtr2Byte" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_OCCCTR_2BYTE::=')"!][!//
[!VAR "sw_DataOvflind" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_OVFLIND::=')"!][!//
[!VAR "sw_DataSignificance" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_SIGNIFICANCE::=')"!][!//
[!VAR "sw_DataStdEnv" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_STANDARD_ENV_DATA::=')"!][!//
[!VAR "sw_DataExtEnv" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_EXTENDED_ENV_DATA::=')"!][!//
[!VAR "sw_DataPriority" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_PRIORITY::=')"!][!//
[!VAR "sw_DataMaxFdcSlc" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_MAX_FDC_SINCE_LAST_CLEAR::=')"!][!//
[!VAR "sw_DataMaxFdcCurCyc" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_MAX_FDC_DURING_CURRENT_CYCLE::=')"!][!//
[!VAR "sw_DataCycSinceLastFailed" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_CYCLES_SINCE_LAST_FAILED::=')"!][!//
[!VAR "sw_DataCycSinceFirstFailed" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_CYCLES_SINCE_FIRST_FAILED::=')"!][!//
[!VAR "sw_DataFailedCycles" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_FAILED_CYCLES::=')"!][!//
[!VAR "sw_DataConsecFailedCycles" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_CONSECUTIVE_FAILED_CYCLES::=')"!][!//
[!VAR "sw_DataFaultPendCtr" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_FAULT_PENDING_COUNTER::=')"!][!//
[!VAR "sw_DataCurrentFdc" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_CURRENT_FDC::=')"!][!//
[!VAR "sw_DataRootcause" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_ROOTCAUSE_EVENTID::=')"!][!//
[!VAR "sw_DataObdDtc" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_OBDDTC::=')"!][!//
[!VAR "sw_DataObdDtc3Byte" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_OBDDTC_3BYTE::=')"!][!//
[!VAR "sw_DataCycTestedFirstFailed" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_CYCLES_TESTED_SINCE_FIRST_FAILED::=')"!][!//
[!VAR "sw_DataCycTestedLastFailed" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_CYCLES_TESTED_SINCE_LAST_FAILED::=')"!][!//
[!VAR "sw_DataHealingCtrDown" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_HEALINGCTR_DOWNCNT::=')"!][!//
[!VAR "sw_DataAgedCounter" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_AGED_COUNTER::=')"!][!//
[!VAR "sw_DataObdRatio" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_OBD_RATIO::=')"!][!//
[!VAR "sw_DataWucSinceLastFailed" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_WUC_SINCE_LAST_FAILED::=')"!][!//
[!VAR "sw_DataSi30Status" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_SI30_STATUS::=')"!][!//
[!VAR "sw_DataIumpr" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_IUMPR::=')"!][!//
[!VAR "sw_DataDtr" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_DTR::=')"!][!//
[!VAR "sw_DataMonActData" = "contains($_usedInternal, '~DEM_CFG_DATA_FROM_MONITOR_ACTIVITY_DATA::=')"!][!//
[!//
[!VAR "sw_MemIndepCycCounters" = "(string($g_SupportMemIndepCycleCounters) = 'true' or string($g_SupportMemIndepCycleCounters) = 'True') and ((string($sw_DataFailedCycles) = 'true' or string($sw_DataFailedCycles) = 'True') or (string($sw_DataFaultPendCtr) = 'true' or string($sw_DataFaultPendCtr) = 'True'))"!][!//
[!VAR "sw_MemIndepMaxFdcSlc" = "(string($g_SupportMemIndepMaxFdcSlc) = 'true' or string($g_SupportMemIndepMaxFdcSlc) = 'True') and (string($sw_DataMaxFdcSlc) = 'true' or string($sw_DataMaxFdcSlc) = 'True')"!][!//
[!//
[!VAR "_allTriggers" = "$g_PrimaryStorageTrigger"!][!//
[!IF "node:exists(as:modconf('Dem')[1]/DemGeneral/DemEventMemorySet/DemUserDefinedMemory)"!][!//
  [!LOOP "as:modconf('Dem')[1]/DemGeneral/DemEventMemorySet/DemUserDefinedMemory/*"!][!//
    [!IF "node:exists(DemEventMemoryEntryStorageTrigger)"!][!//
      [!VAR "_allTriggers" = "concat($_allTriggers, '|', string(node:value(DemEventMemoryEntryStorageTrigger)))"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!ENDNOCODE!][!//
[!//
[!MACRO "Dem_EmitGeneralSwitchesExact"!][!//
[!VAR "_ab" = "$g_AgingBehavior"!][!//
[!VAR "_ab1" = "$_ab = 'DEM_AGING_TYPE_1' or $_ab = 'DEM_AGING_AT_PASSED'"!][!//
[!VAR "_ab2" = "$_ab = 'DEM_AGING_TYPE_2' or $_ab = 'DEM_AGING_CONT_END_OF_CYCLE'"!][!//
[!VAR "_ab3" = "$_ab = 'DEM_AGING_TYPE_3' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED'"!][!//
[!VAR "_ab4" = "$_ab = 'DEM_AGING_TYPE_4' or $_ab = 'DEM_AGING_AT_PASSED_CONT_NOT_FAILED'"!][!//
[!VAR "_ab5" = "$_ab = 'DEM_AGING_TYPE_5' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED_ZERO_AT_PASSED'"!][!//
[!VAR "_ab6" = "$_ab = 'DEM_AGING_TYPE_6'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_00_START_TESTS_TFTOC'", "cond"="$_ab = 'DEM_AGING_TYPE_2' or $_ab = 'DEM_AGING_CONT_END_OF_CYCLE' or $_ab = 'DEM_AGING_TYPE_3' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED' or $_ab = 'DEM_AGING_TYPE_5' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED_ZERO_AT_PASSED'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_00_START_TRIGGER_PASSED'", "cond"="$_ab = 'DEM_AGING_TYPE_1' or $_ab = 'DEM_AGING_AT_PASSED' or $_ab = 'DEM_AGING_TYPE_4' or $_ab = 'DEM_AGING_AT_PASSED_CONT_NOT_FAILED' or $_ab = 'DEM_AGING_TYPE_5' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED_ZERO_AT_PASSED' or $_ab = 'DEM_AGING_TYPE_6'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_AFTER_HEALING'", "cond"="$g_AgingAfterHealing = 'DEM_AGING_AFTER_HEALING' or $g_AgingAfterHealing = 'DEM_AGING_AFTER_HEALING_ALL_DTC'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_AFTER_HEALING_ALL_DTC'", "cond"="$g_AgingAfterHealing = 'DEM_AGING_AFTER_HEALING_ALL_DTC'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_COUNT_ONLY_AGEABLE'", "cond"="$g_AgingCounterBehavior = 'DEM_AGING_COUNT_ONLY_AGEABLE'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_NEXT_TESTS_TFTOC'", "cond"="$_ab = 'DEM_AGING_TYPE_3' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED' or $_ab = 'DEM_AGING_TYPE_5' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED_ZERO_AT_PASSED' or $_ab = 'DEM_AGING_TYPE_6'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_NEXT_TESTS_TNCTOC'", "cond"="$_ab = 'DEM_AGING_TYPE_3' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED' or $_ab = 'DEM_AGING_TYPE_4' or $_ab = 'DEM_AGING_AT_PASSED_CONT_NOT_FAILED' or $_ab = 'DEM_AGING_TYPE_5' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED_ZERO_AT_PASSED' or $_ab = 'DEM_AGING_TYPE_6'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_REPORT_ZERO_AS_ONE'", "cond"="$g_AgingCounterReporting = 'DEM_AGING_ZERO_AS_ONE_REPORTING'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_RETAIN_MEMORY_ENTRY'", "cond"="$g_AgingRetainEnvData"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_START_TESTS_TFTOC'", "cond"="$_ab = 'DEM_AGING_TYPE_2' or $_ab = 'DEM_AGING_CONT_END_OF_CYCLE' or $_ab = 'DEM_AGING_TYPE_3' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED' or $_ab = 'DEM_AGING_TYPE_5' or $_ab = 'DEM_AGING_CONT_TESTED_PASSED_ZERO_AT_PASSED' or $_ab = 'DEM_AGING_TYPE_6'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_AGING_START_TRIGGER_PASSED'", "cond"="$_ab = 'DEM_AGING_TYPE_1' or $_ab = 'DEM_AGING_AT_PASSED' or $_ab = 'DEM_AGING_TYPE_4' or $_ab = 'DEM_AGING_AT_PASSED_CONT_NOT_FAILED' or $_ab = 'DEM_AGING_TYPE_6'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CAPTURE_EXTDATA_EVENT_STORAGE'", "cond"="$g_ExtendedDataCapture = 'DEM_TRIGGER_EVENT_MEMORY_STORAGE'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CAPTURE_EXTDATA_TESTFAILED'", "cond"="$g_ExtendedDataCapture = 'DEM_TRIGGER_TESTFAILED'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CAPTURE_FREEZEF_EVENT_STORAGE'", "cond"="$g_FreezeFrameCapture = 'DEM_TRIGGER_EVENT_MEMORY_STORAGE'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CAPTURE_FREEZEF_TESTFAILED'", "cond"="$g_FreezeFrameCapture = 'DEM_TRIGGER_TESTFAILED'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_ALL_DTCS'", "cond"="$g_ClearDtcLimitation = 'DEM_ALL_SUPPORTED_DTCS' or $g_ClearDtcLimitation = 'DEM_ONLY_CLEAR_ALL_DTCS'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_EMISSIONS_SYSTEM_GROUP_DTCS'", "cond"="$g_ClearDtcLimitation = 'DEM_ALL_SUPPORTED_DTCS'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_GROUP_DTCS'", "cond"="$g_ClearDtcLimitation = 'DEM_ALL_SUPPORTED_DTCS'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_IMMEDIATE_RESPONSE'", "cond"="$g_ClearDtcBehavior = 'DEM_CLRRESP_VOLATILE'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_NV_END_RESPONSE'", "cond"="$g_ClearDtcBehavior = 'DEM_CLRRESP_NONVOLATILE_FINISH'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_NV_START_RESPONSE'", "cond"="$g_ClearDtcBehavior = 'DEM_CLRRESP_NONVOLATILE_TRIGGER'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_OBDII_GROUP_DTCS'", "cond"="$g_ClearDtcLimitation = 'DEM_ALL_SUPPORTED_DTCS'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_REINIT_BEFORE_RESPONSE'", "cond"="$g_TriggerMonitorInitBeforeClearOk"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_CLEAR_SINGLE_DTCS'", "cond"="$g_ClearDtcLimitation = 'DEM_ALL_SUPPORTED_DTCS'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_AGED_COUNTER'", "cond"="$sw_DataAgedCounter"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_AGINGCTR'", "cond"="$sw_DataAgingCtr"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_AGINGCTR_INVERTED'", "cond"="$sw_DataAgingCtrInv"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_CONSECUTIVE_FAILED_CYCLES'", "cond"="$sw_DataConsecFailedCycles"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_CURRENT_FDC'", "cond"="$sw_DataCurrentFdc"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_CYCLES_SINCE_FIRST_FAILED'", "cond"="$sw_DataCycSinceFirstFailed"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_CYCLES_SINCE_LAST_FAILED'", "cond"="$sw_DataCycSinceLastFailed"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_CYCLES_TESTED_SINCE_FIRST_FAILED'", "cond"="$sw_DataCycTestedFirstFailed"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_CYCLES_TESTED_SINCE_LAST_FAILED'", "cond"="$sw_DataCycTestedLastFailed"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_DTR'", "cond"="$sw_DataDtr"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_EXTENDED_ENV_DATA'", "cond"="$sw_DataExtEnv"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_FAILED_CYCLES'", "cond"="$sw_DataFailedCycles"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_FAULT_PENDING_COUNTER'", "cond"="$sw_DataFaultPendCtr"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_HEALINGCTR_DOWNCNT'", "cond"="$sw_DataHealingCtrDown"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_IUMPR'", "cond"="$sw_DataIumpr"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_MAX_FDC_DURING_CURRENT_CYCLE'", "cond"="$sw_DataMaxFdcCurCyc"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_MAX_FDC_SINCE_LAST_CLEAR'", "cond"="$sw_DataMaxFdcSlc"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_MONITOR_ACTIVITY_DATA'", "cond"="$sw_DataMonActData"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_OBDDTC'", "cond"="$sw_DataObdDtc"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_OBDDTC_3BYTE'", "cond"="$sw_DataObdDtc3Byte"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_OBD_RATIO'", "cond"="$sw_DataObdRatio"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_OCCCTR'", "cond"="$sw_DataOccCtr"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_OCCCTR_2BYTE'", "cond"="$sw_DataOccCtr2Byte"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_OVFLIND'", "cond"="$sw_DataOvflind"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_PRIORITY'", "cond"="$sw_DataPriority"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_ROOTCAUSE_EVENTID'", "cond"="$sw_DataRootcause"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_SI30_STATUS'", "cond"="$sw_DataSi30Status"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_SIGNIFICANCE'", "cond"="$sw_DataSignificance"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_STANDARD_ENV_DATA'", "cond"="$sw_DataStdEnv"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DATA_WUC_SINCE_LAST_FAILED'", "cond"="$sw_DataWucSinceLastFailed"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DISPLACEMENT_FALLBACK_OLDEST'", "cond"="$g_EventDisplacementFallback = 'DEM_FALLBACK_NEW_EVENT'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DISPLACEMENT_PREFER_PASSIVE'", "cond"="$g_EventDisplacementStrategy = 'DEM_DISPLACEMENT_FULL' or $g_EventDisplacementStrategy = 'DEM_DISPLACEMENT_LEGACY_403'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_DISPLACEMENT_TNCTOC_IS_PASSIVE'", "cond"="$g_EventDisplacementStrategy = 'DEM_DISPLACEMENT_FULL'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_FAILURE_CYCLE_COUNTER_THRESHOLD_CALIBRATION'", "cond"="$sw_SupportCalibration"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_HAS_J1939_NODE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_HAS_STORAGE_CONDITIONS'", "cond"="$sw_HasStorageConditions"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_HEALING_COUNTER_THRESHOLD_USED'", "cond"="$g_MaxHealingThresh > 0"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_ISCONST_AVAILABLEINVARIANT'", "cond"="$g_AllAvailableInVariant"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_LATCH_TF_FOR_CONFIRMED_UNTIL_CLEAR'", "cond"="$g_LatchTfBehavior = 'DEM_LATCH_TF_CONFIRMED_AND_THIS_CYCLE'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_CLEAR_ALLOWED'", "cond"="$g_HasCbClearEventAllowed"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_CONTROL_DTC_SETTING'", "cond"="$g_TriggerControlDtcSetting"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_DCM'", "cond"="$g_TriggerDcmReports"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_DLT'", "cond"="$g_TriggerDltReports"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_DTC_STATUS'", "cond"="(string($g_TrigDtcStatusCbkVal) = 'true' or string($g_TrigDtcStatusCbkVal) = 'True') and (string($g_HasCbDtcStatusChanged) = 'true' or string($g_HasCbDtcStatusChanged) = 'True')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_ENABLECONDITION'", "cond"="$g_TriggerMonitorInitForEnCond"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_EVENT_DATA'", "cond"="(string($g_TrigEvtDataCbkVal) = 'true' or string($g_TrigEvtDataCbkVal) = 'True') and (string($g_HasCbEventDataChanged) = 'true' or string($g_HasCbEventDataChanged) = 'True')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_EVENT_STATUS'", "cond"="(string($g_TrigEvtStatusCbkVal) = 'true' or string($g_TrigEvtStatusCbkVal) = 'True') and (string($g_HasCbEventStatusChanged) = 'true' or string($g_HasCbEventStatusChanged) = 'True')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_EVENT_STATUS_FIM'", "cond"="$g_TriggerFimReportsExt"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_GENERAL_DATA'", "cond"="$g_TrigGlobEvtDataCbkVal"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_GENERAL_MONITORSTATUS_CHANGED'", "cond"="$g_GenMonStatusFnc != ''"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_GENERAL_STATUS'", "cond"="$g_TrigGlobEvtStatusCbkVal"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_INIT_FUNC'", "cond"="$g_HasCbInitFunc"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_INIT_MONITOR'", "cond"="$g_HasCbInitMonitor"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NOTIFY_J1939DCM'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NOTIFY_J1939DTC_STATUS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_NOTIFY_MONITOR_STATUS_FIM'", "cond"="$g_TriggerFimReports"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_CDTC_ALL_DTC'", "cond"="not(string($g_ResetConfirmedBitOnOverflow) = 'true' or string($g_ResetConfirmedBitOnOverflow) = 'True')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_CDTC_STOREDONLY'", "cond"="$g_ResetConfirmedBitOnOverflow"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_PROCESS_COMPRESSION_MISFIRE_ALWAYS_COMPLETE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_PROCESS_FUELSYSTEM_ALWAYS_COMPLETE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_OCCTR_CONFIRMED'", "cond"="$g_OccurrenceCounterProcessing = 'DEM_PROCESS_OCCCTR_CDTC'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_OCCTR_TESTFAILED'", "cond"="$g_OccurrenceCounterProcessing = 'DEM_PROCESS_OCCCTR_TF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_PDTC_ALL_DTC'", "cond"="$g_PendingDtcProcessing = 'DEM_PROCESS_PDTC_ALL_DTC'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_PDTC_STOREDONLY'", "cond"="$g_PendingDtcProcessing = 'DEM_PROCESS_PDTC_STOREDONLY'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_PROCESS_PIDF501_COMPREHENSIVE_COMPLETE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_PROCESS_RDY_THIS_DCY_COMPREHENSIVE_COMPLETE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_TFSLC_ALL_DTC'", "cond"="$g_StatusBitTfslc = 'DEM_STATUS_BIT_AGING'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_TFSLC_CLEARONLY'", "cond"="$g_StatusBitTfslc = 'DEM_STATUS_BIT_NORMAL'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_TFSLC_STOREDONLY'", "cond"="$g_StatusBitTfslc = 'DEM_STATUS_BIT_AGING_AND_DISPLACEMENT'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_WIR_ALL_DTC'", "cond"="$g_WirProcessing = 'DEM_PROCESS_WIR_ALL_DTC'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_PROCESS_WIR_STOREDONLY'", "cond"="$g_WirProcessing = 'DEM_PROCESS_WIR_STOREDONLY'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_PTO_STATUS_SUPPORT'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_REPORT_BLINKING_MIL_AS_ACTIVE'", "value"="'STD_ON'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_REPORT_SUPPRESSED_DTCS_IN_19_0A'", "cond"="$g_ReportSuppressedIn190A"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_RESET_DEBOUNCE_ON_DISABLE_ENABLE_CONDITIONS'", "cond"="$g_ResetDebounceBehavior = 'DEM_RESET_DEBOUNCE_ON_DISABLE_ENABLE_CONDITIONS'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_RESET_DEBOUNCE_ON_ENABLE_ENABLE_CONDITIONS'", "cond"="$g_ResetDebounceBehavior = 'DEM_RESET_DEBOUNCE_ON_ENABLE_ENABLE_CONDITIONS'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SAFE_BSW_MODE'", "cond"="$g_SafeBswChecks"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_STORAGE_AT_CONFIRMED'", "cond"="contains($_allTriggers, 'DEM_STORAGE_ON_CONFIRMED')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_STORAGE_AT_FAILED'", "cond"="contains($_allTriggers, 'DEM_STORAGE_ON_TEST_FAILED')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_STORAGE_AT_FDC'", "cond"="contains($_allTriggers, 'DEM_STORAGE_ON_FDC_THRESHOLD')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_STORAGE_AT_PENDING'", "cond"="contains($_allTriggers, 'DEM_STORAGE_ON_PENDING')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_STORE_PRIMARYMEMORY_AT_FAILED'", "cond"="$g_PrimaryStorageTrigger = 'DEM_STORAGE_ON_TEST_FAILED'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_AGING_FOR_ALL_DTCS'", "cond"="$g_SupportAgingForAllDTCs"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_AWL'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CALIBRATION'", "cond"="$sw_SupportCalibration"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CALIBRATION_FOR_COUNTERBASED_DEBOUNCING'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CALIBRATION_FOR_OBD_READINESS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CALIBRATION_FOR_OBD_RELEVANCE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CALIBRATION_OF_INDICATOR'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CLEAR_DTC_RUNTIME_LIMIT'", "cond"="$g_ClearDtcRuntimeLimitExists"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CLEAR_PDTC_NO_PFC'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CLEAR_TESTFAILED_ON_OPCYCLE'", "cond"="$g_ResetTFOnOpCycleStart"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CONFIRMED_STORAGE_FREEZE_FRAME'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CONFIRMED_VISIBLE_FREEZE_FRAME'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CUSTOMTRIGGER_SREC'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_CUSTOMTRIGGER_TSSR'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CYCLE_IGNITION'", "cond"="contains($g_CycleRefsPresent, '~DEM_OPCYC_IGNITION::=')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CYCLE_IGNITION_HYBRID'", "cond"="$g_CycleHasIgnHybrid"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CYCLE_OBD_DCY'", "cond"="contains($g_CycleRefsPresent, '~DEM_OPCYC_OBD_DCY::=')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CYCLE_OTHER'", "cond"="contains($g_CycleRefsPresent, '~DEM_OPCYC_OTHER::=')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CYCLE_POWER'", "cond"="contains($g_CycleRefsPresent, '~DEM_OPCYC_POWER::=')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CYCLE_TIME'", "cond"="contains($g_CycleRefsPresent, '~DEM_OPCYC_TIME::=')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_CYCLE_WARMUP'", "cond"="contains($g_CycleRefsPresent, '~DEM_OPCYC_WARMUP::=')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DCM'", "cond"="$g_DcmSupport"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DEBOUNCE_COUNTER'", "cond"="$g_DebounceCounterSupport"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DEBOUNCE_MONITORINTERNAL'", "cond"="$g_HasDebounceMonitorInternal"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DEBOUNCE_MONITORINTERNAL_GETFDC'", "cond"="$g_HasDebounceMonitorGetFdc"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DEBOUNCE_NV'", "cond"="$g_HasDebounceCounterNvStorage"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DEBOUNCE_TIME'", "cond"="$g_DebounceTimeSupport"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_DEBOUNCE_TIME_HR'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_DEBOUNCE_TIME_LR'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_DELAY_WUC_TO_DCY'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DEV_FREEZEFRAME'", "cond"="$g_SupportDevFreezeFrame"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DID_LENGTH_FOR_SVC19_04'", "cond"="$g_SupportDidLen1904"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_DISABLE_EVENT_MONITORING'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DISPLACEMENT'", "cond"="$g_EventDisplacementStrategy != 'DEM_DISPLACEMENT_NONE'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_DTCSUPPRESSION'", "cond"="$g_SuppressionSupport = 'DEM_DTC_SUPPRESSION'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_DTR'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_ENABLE_CONDITIONS'", "cond"="$sw_SupportEnableConditions"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_ERECS'", "cond"="$g_HasExtData"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_EVENTAVAILABLE'", "cond"="$sw_SupportEventAvailable"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_EVENTAVAILABLE_DEFAULT'", "cond"="$g_EventAvailableDefault"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_EVENTAVAILABLE_NV'", "cond"="$g_AvailabilityStorage"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_EXTENDED_FIM'", "cond"="$g_SupportExtendedFiM"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_FREEZEFRAME'", "cond"="$g_MaxObdFF > 0"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_FREEZE_MAN_WHEN_GENERAL_DENOMINATOR_INHIBITED'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_GLOBAL_SRECS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_IGNITION_COMPRESSION'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_IGNITION_SPARK'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_INDICATORS'", "cond"="$g_HasIndicators"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_IUMPR'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_J1939'", "cond"="$g_J1939Support"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_CLEAR_DTC'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_DM31'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_EXPANDED_FREEZEFRAME'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_EXPANDED_FREEZEFRAME_FOR_OBDII'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_FREEZEFRAME'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_RATIO'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_READINESS1'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_READINESS2'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_READINESS3'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_J1939_READ_DTC'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_MAJOR_MONITORS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_MEM_INDEPENDENT_CYCLE_COUNTERS'", "cond"="$sw_MemIndepCycCounters"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_MEM_INDEPENDENT_MAX_FDC_SLC'", "cond"="$sw_MemIndepMaxFdcSlc"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_MIL'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_MIL_GROUP'", "cond"="$sw_SupportMilGroup"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_MIRROR'", "cond"="$g_MaxMirror > 0"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_MULTIPLE_SATELLITES'", "cond"="$sw_MultipleSatellites"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_MULTIPLE_USERDEFINEDMEMORIES'", "cond"="$g_UserDefinedMemCount > 1"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_MULTITRIP'", "cond"="$sw_SupportMultitrip"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_MULTI_EVENT_TRIGGERING'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_NVM_APPL_SYNCHRONIZE'", "cond"="$g_NvSyncSupport"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_NVM_IMMEDIATE'", "cond"="$sw_SupportNvmImmediate"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_NVM_WRITELIMIT'", "cond"="$g_ExistsImmediateNvLimit"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_OBDII'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_OBDII_FREEZEFRAME_IN_SVC19'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_OBDII_OR_OBDONUDS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_OBDONUDS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_OBD_HIDE_OCCURRENCES'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_OBD_UDS_DTC_SEPARATION'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_OPCYCLE_AUTOMATIC_END'", "cond"="$g_CycleHasAutoEnd"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_OPCYCLE_STORAGE'", "cond"="$g_OpCycleStatusStorage"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_OVFLIND_API'", "cond"="$g_EvMemOverflowIndicationSupport"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PBS_DIFFERENT_OBD_VARIANTS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PENDING_DISPLACE_FREEZE_FRAME'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PENDING_STORAGE_FREEZE_FRAME'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PENDING_UPDATE_FREEZE_FRAME'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_PERMANENT'", "cond"="$g_MaxPermanent > 0"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PERMANENTDTC_ACTIVATION_DISTANCE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PERMANENTDTC_IMMEDIATE_VISIBLE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PERMANENT_CONDITION_DCY'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PERMANENT_MANDATORY_PFC'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID01'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID1C'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID21'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID30'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID31'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID41'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID4D'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID4E'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PID91'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_PL'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_POWERTRAIN'", "cond"="$g_SupportPowertrain"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_PRESTORED_FF'", "cond"="$g_MaxPrestoredFF > 0"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_RESTART_CYCLE'", "cond"="$g_HasRestartCycle"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_RESTART_DCY_ON_CLEAR_DTC'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_RETRY_STORAGE'", "cond"="$g_RetryStorageSupport"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_RSL'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SHAREDCOUNTER_COMBINATION'", "cond"="$g_EventCombinationSupport = 'DEM_EVCOMB_TYPE3'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SI30_STATUS'", "cond"="(string($g_SupportExtendedFiM) = 'true' or string($g_SupportExtendedFiM) = 'True') or (string($sw_DataSi30Status) = 'true' or string($sw_DataSi30Status) = 'True')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_SIMILAR_CONDITIONS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SRECS'", "cond"="$g_HasFreezeFrame"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SRECS_CALCULATED'", "cond"="$g_HasSrecCalculated"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SRECS_CALCULATED_FIFO'", "cond"="$g_HasSrecCalculatedFifo"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SRECS_CONFIGURED'", "cond"="$g_HasSrecConfigured"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_STORAGE_CONDITIONS'", "cond"="$sw_SupportStorageConditions"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SVC19_16'", "cond"="$g_Svc1916"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SVC19_1A'", "cond"="$g_Svc191A"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_SVC19_56'", "cond"="$g_Svc1956"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_TESTFAILED_STORAGE'", "cond"="$g_StatusBitStorageTF"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_TIME_SERIES_FIFO'", "cond"="(string($g_AnyTssrFifo) = 'true' or string($g_AnyTssrFifo) = 'True') and num:i($g_SumTimeSeriesMax) > 0"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_TIME_SERIES_FUTURE'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_TIME_SERIES_PAST'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_TIME_SERIES_POWERTRAIN'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_TRIGGER_FDC'", "cond"="$g_TrigFdcThresh"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_TRIGGER_FDC_FIRST_IN_CYCLE'", "cond"="$g_TrigFdcFirst"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_TRIGGER_PASSED'", "cond"="$g_TrigPassed"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_TYPE1_COMBINATION'", "cond"="$g_EventCombinationSupport = 'DEM_EVCOMB_TYPE1' or $g_EventCombinationSupport = 'DEM_EVCOMB_TYPE3'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_TYPE2_COMBINATION'", "cond"="$g_EventCombinationSupport = 'DEM_EVCOMB_TYPE2'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_USERDEFINEDMEMORY'", "cond"="$g_UserDefinedMemCount > 0"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_USER_CAS'", "cond"="$g_UserDefinedCas"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_USER_CONTROLLED_WIR'", "cond"="$g_UserControlledWirSupport"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_USER_CONTROLLED_WIR_DURING_CDTCS'", "cond"="$g_UserControlledWirBehavior = 'DEM_ENABLED_DURING_CONTROLDTCSETTING'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_USER_ERECS'", "cond"="$sw_SupportUserErecs"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_SUPPORT_VERSION_INFO'", "cond"="$g_VersionInfoApi"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_WWHOBD'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SUPPORT_ZEVONUDS'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_USE_MEMCOPY_MACROS'", "cond"="$g_UseMemcopyMacros"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_USE_MULTI_PARTITION_FIM'", "cond"="$g_UseMultiPartFim"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_USE_NVM'", "cond"="$g_UseNvm"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_USE_OHDS'", "cond"="$g_UseOhds"!][!//
[!ENDMACRO!][!//
[!//
[!ENDIF!][!//
