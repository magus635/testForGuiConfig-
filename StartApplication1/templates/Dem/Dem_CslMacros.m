[!/* Dem_CslMacros.m - Pure EB CSL & DemGen macros for Dem_Lcfg.h */!][!//
[!IF "not(var:defined('DEM_CSL_MACROS_M'))"!][!//
[!VAR "DEM_CSL_MACROS_M" = "'1'"!][!//
[!INCLUDE "Dem_CslTypes.m"!][!//
[!//
[!/* =========================================================================
 * Helper macros for deduplicating Switches+HasMacros and ISDEF+EQ2
 * ========================================================================= */!][!//
[!MACRO "Dem_SwHas", "mode", "camel", "on"!][!//
[!VAR "_swIsOn" = "string($on) = 'true' or string($on) = 'True' or string($on) = 'STD_ON'"!][!//
[!IF "$mode = 'SW'"!][!//
[!IF "$_swIsOn"!][!VAR "_swVal" = "'STD_ON'"!][!ELSE!][!VAR "_swVal" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Dem_Define", "name"="concat('DEM_CFG_', text:toupper($camel))", "value"="$_swVal"!][!//
[!ELSE!][!//
[!IF "$_swIsOn"!][!VAR "_hasVal" = "'(TRUE != FALSE)'"!][!ELSE!][!VAR "_hasVal" = "'(FALSE != FALSE)'"!][!ENDIF!][!//
[!CALL "Dem_Define", "name"="concat('Dem_Cfg_Has', $camel, '()')", "value"="$_hasVal"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "Dem_IsDefEq2", "mode", "upper", "isdef", "eq2"!][!//
[!VAR "_idIsOn" = "string($isdef) = 'true' or string($isdef) = 'True' or string($isdef) = 'STD_ON'"!][!//
[!IF "$mode = 'ISDEF'"!][!//
[!IF "$_idIsOn"!][!VAR "_idVal" = "'STD_ON'"!][!ELSE!][!VAR "_idVal" = "'STD_OFF'"!][!ENDIF!][!//
[!CALL "Dem_Define", "name"="concat('DEM_CFG_ISDEF_', $upper)", "value"="$_idVal"!][!//
[!ELSE!][!//
[!IF "$_idIsOn"!][!//
[!CALL "Dem_Define", "name"="concat('DEM_CFG_EQ2_', $upper)", "value"="$eq2"!][!//
[!ELSE!][!//
#define DEM_CFG_EQ2_[!"$upper"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "Dem_EmitSwitchesAndHasCore", "mode"!][!//
[!VAR "_onAdmin" = "'true'"!][!//
[!VAR "_onInd" = "node:when($g_IndAttrCount > 0, 'true', 'false')"!][!//
[!VAR "_onEvInd" = "node:when($g_EvtIndCount > 0, 'true', 'false')"!][!//
[!VAR "_onCli" = "node:when(num:i($g_ClientCount) > 0, 'true', 'false')"!][!//
[!VAR "_onEnCond" = "node:when(num:i($g_EnableCondAllCount) > 0, 'true', 'false')"!][!//
[!VAR "_onNv" = "node:when(num:i($g_NvTotalCount) > 0, 'true', 'false')"!][!//
[!VAR "_onPrim" = "node:when(num:i($g_PrimaryMemSize) > 0, 'true', 'false')"!][!//
[!VAR "_onIm" = "node:when(num:i($g_InitMonCount) > 0, 'true', 'false')"!][!//
[!VAR "_onEd" = "node:when(num:i($g_ExtDataEdr2CollCount) > 0, 'true', 'false')"!][!//
[!VAR "_onFf" = "node:when(num:i($g_Ffm2CollCount) > 0, 'true', 'false')"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AdminData'", "on"="$_onAdmin"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AgingData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CalibrationObdDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AgingAllowedOfCalibrationObdDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AgingCycleCounterThresholdOfCalibrationObdDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AgingCycleIdOfCalibrationObdDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ImmediateNvStorageOfCalibrationObdDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'OperationCycleIdOfCalibrationObdDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ReadinessGroupOfCalibrationObdDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UseExtendedDataRecord0x93OfCalibrationObdDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CallbackClearEventAllowed'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CallbackDtcStatusChanged'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CallbackGetFdc'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CallbackJ1939DtcStatusChanged'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ClearDTCTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ClearDtcNotificationFinishTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ClearDtcNotificationStartTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ClientTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ClearDTCIndexOfClientTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FilterIndexOfClientTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameIteratorIndexOfClientTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'NmNodeIdOfClientTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ReadoutBufferIndexOfClientTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SelectorIndexOfClientTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CommitBuffer'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ConfigurationId'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CustomTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FirstRecordNumberOfCustomTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'LastRecordNumberOfCustomTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesSamplingProfileTableIdxOfCustomTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UpdateRecordOfCustomTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CustomTriggerEntryIndexToNvBlockIndex'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CustomTriggerEntryPtr'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CycleCounterData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CycleIdTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EndsOnInitOfCycleIdTable'", "on"="$g_HasRestartCycle"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'OpCycleTypeOfCycleIdTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UsedForAgingOfCycleIdTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DTCSelectorTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DTCStatusAvailabilityMaskInVariant'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CollectionSizeOfDataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataElementTableCol2ElmtIndEndIdxOfDataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataElementTableCol2ElmtIndStartIdxOfDataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataElementTableCol2ElmtIndUsedOfDataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventTable_ERec2EventIdIndEndIdxOfDataCollectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventTable_ERec2EventIdIndStartIdxOfDataCollectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventTable_ERec2EventIdIndUsedOfDataCollectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'IdNumberOfDataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageKindOfDataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TriggerOfDataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UpdateOfDataCollectionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableEdr2CollInd'", "on"="$_onEd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableErec2CollInd'", "on"="$_onEd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableFfm2CollInd'", "on"="$_onFf"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableJ19392CollInd'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTablePid2CollInd'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataElementTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataIsStoredInNVOfDataElementTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ElementDataTypeOfDataElementTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ElementKindOfDataElementTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ElementSizeOfDataElementTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ReadDataFuncOfDataElementTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataElementTableCol2ElmtInd'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceHiResTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceIndexTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceTableIdxOfDebounceIndexTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceLoResTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceContinuousOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DecrementStepSizeOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventDebounceAlgorithmOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventDebounceBehaviorOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FailTimerCyclesOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FailedThresholdOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'IncrementStepSizeOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'JumpDownOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'JumpDownValueOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'JumpUpOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'JumpUpValueOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaskedBitsOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PassTimerCyclesOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PassedThresholdOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageThresholdOfDebounceTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageTimerCyclesOfDebounceTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcCalibTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcPriorityOfDtcCalibTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcSeverityOfDtcCalibTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UdsDtcOfDtcCalibTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcFunctionalUnitTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FunctionalUnitOfDtcFunctionalUnitTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcGroupMask'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'GroupMaskOfDtcGroupMask'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UdsGroupDtcOfDtcGroupMask'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FunctionalGroupIdentifierOfDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ImmediateNvStorageOfDtcTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939DtcOfDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939NodeIdIndEndIdxOfDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939NodeIdIndStartIdxOfDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939NodeIdIndUsedOfDtcTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtrData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtrStatus'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtrTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DivisorOfDtrTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventTableIdxOfDtrTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'LinearFactorOfDtrTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'OffsetOfDtrTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UasidOfDtrTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UpdateKindOfDtrTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtrTableInd'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionFulfilled'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionGroupCounter'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionGroupState'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionGroupTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'IndexOfEnableConditionGroupTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionGroupTableInd'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionInitTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FulfilledAtInitOfEnableConditionInitTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionGroupTableIndEndIdxOfEnableConditionTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionGroupTableIndStartIdxOfEnableConditionTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionGroupTableIndUsedOfEnableConditionTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventAvailableData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventAvailableDefault'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventAvailableInVariant'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventCalibTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventFailureCycleCounterThresholdOfEventCalibTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'OperationCycleIdOfEventCalibTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventCycleStatus'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventDataChanged'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventDataCommitNumber'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventEntryIndexToNvBlockIndex'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventEntryPtr'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventIndicatorData'", "on"="$_onEvInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AssignedAttributeBitFieldOfEventIndicatorData'", "on"="$_onEvInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventHealingTargetOfEventIndicatorData'", "on"="$_onEvInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventInternalStatus'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AgingAllowedOfEventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CallbackGetFdcIdxOfEventPrecompileDataTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceCounterStorageOfEventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventConsiderPtoStatusOfEventPrecompileDataTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventKindOfEventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventLatchTFOfEventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventSignificanceOfEventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'InitMonitorForEventIdxOfEventPrecompileDataTable'", "on"="$_onIm"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'InitMonitorForEventUsedOfEventPrecompileDataTable'", "on"="$_onIm"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaskedBitsOfEventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MultiEventTriggeringSlaveEventsTableEndIdxOfEventPrecompileDataTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MultiEventTriggeringSlaveEventsTableStartIdxOfEventPrecompileDataTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MultiEventTriggeringSlaveEventsTableUsedOfEventPrecompileDataTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MultiEventTriggeringSlaveOfEventPrecompileDataTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SatelliteEventIdxOfEventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SatelliteInfoIdxOfEventPrecompileDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventPrecompileDataTableInd'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventStatusChanged'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AgingCycleCounterThresholdOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'AgingCycleIdOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CustomTimeSeriesFreezeFrameTableIdxOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CustomTimeSeriesFreezeFrameTableUsedOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CustomTriggeredSnapshotConfiguredOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CustomTriggeredTimeSeriesSnapshotConfiguredOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcCalibTableIdxOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcFunctionalUnitTableIdxOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtcTableIdxOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtrTableIndEndIdxOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtrTableIndStartIdxOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtrTableIndUsedOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EnableConditionGroupTableIdxOfEventTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventCalibTableIdxOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventDestinationOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventIndicatorDataIdxOfEventTable'", "on"="$_onEvInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventIndicatorDataUsedOfEventTable'", "on"="$_onEvInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventPtoTimerIndexOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ExtendedDataTableIdxOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FailedCycleCounterIndexOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FaultPendingCounterIndexOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameNumTableEndIdxOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameNumTableStartIdxOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameNumTableUsedOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameTableStdFFIdxOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaxFDCSinceLastClearIndexOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MonitorActivityRatioTableIdxOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'OBDVisibilityDelayedUntilDcyQualificationOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ObdCalibTableIdxOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesIndirectionTableEndIdxOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesIndirectionTableStartIdxOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesIndirectionTableUsedOfEventTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventTable_ERec2EventIdInd'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ExtendedDataRecordIteratorTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ExtendedDataRecordTable'", "on"="$_onEd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableErec2CollIndEndIdxOfExtendedDataRecordTable'", "on"="$_onEd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableErec2CollIndStartIdxOfExtendedDataRecordTable'", "on"="$_onEd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableErec2CollIndUsedOfExtendedDataRecordTable'", "on"="$_onEd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ExtendedDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableEdr2CollIndEndIdxOfExtendedDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableEdr2CollIndStartIdxOfExtendedDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableEdr2CollIndUsedOfExtendedDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaxRecordSizeOfExtendedDataTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FilterInfoTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FinalMagicNumber'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameIteratorTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameNumTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FFNumberOfFreezeFrameNumTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FFTriggerOfFreezeFrameNumTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FFUpdateOfFreezeFrameNumTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FreezeFrameTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableFfm2CollIndEndIdxOfFreezeFrameTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableFfm2CollIndStartIdxOfFreezeFrameTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableFfm2CollIndUsedOfFreezeFrameTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PowerTrainTimeSeriesUdsSizeTableEndIdxOfFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PowerTrainTimeSeriesUdsSizeTableStartIdxOfFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PowerTrainTimeSeriesUdsSizeTableUsedOfFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RecordSizeOfFreezeFrameTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RecordSizeUdsOfFreezeFrameTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'GeneralJ1939Table'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableJ19392CollIndEndIdxOfGeneralJ1939Table'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableJ19392CollIndStartIdxOfGeneralJ1939Table'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableJ19392CollIndUsedOfGeneralJ1939Table'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RecordSizeOfGeneralJ1939Table'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'GeneralObdInput'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataElementTableIdxOfGeneralObdInput'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'GlobalObdRequirements'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'GlobalSeverityMask'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'IndicatorAttributeTable'", "on"="$_onInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'BehaviourOfIndicatorAttributeTable'", "on"="$_onInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'IdOfIndicatorAttributeTable'", "on"="$_onInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939NodeIdOfIndicatorAttributeTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'InitDataHashCode'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'InitMonListForFunc'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'InitMonitorForEvent'", "on"="$_onIm"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'InitMonitorsForFunc'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939EventIdsWithRatioTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventIdOfJ1939EventIdsWithRatioTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939NodeId'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939NodeIdInd'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939NodeIndicatorAvailability'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939SpnsInExpandedFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SpnIdOfJ1939SpnsInExpandedFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SpnSizeOfJ1939SpnsInExpandedFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaxNumberEventEntryOBDFreezeFrame'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MemoryCurrentCount'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MemoryEntryInit'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ChronoPtrOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CustomTriggerTranslatedMemoryIdOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventMemoryEntryStorageTriggerOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FirstEntryIndexOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FirstEventOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'LastEventOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaxNumberTimeSeriesSetsOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaxSizeOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SRecNumTypeOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesFifoSupportOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesSetsRecNumOffsetOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesTranslatedMemoryIdOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MemoryStatus'", "on"="$_onNv"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MidTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DtrTableIdxOfMidTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MidOfMidTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TidOfMidTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MirrorData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MonitorActivityRatioTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MARIndexOfMonitorActivityRatioTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SMARIndexOfMonitorActivityRatioTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MultiEventTriggeringSlaveEventsTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventPrecompileDataTableIdxOfMultiEventTriggeringSlaveEventsTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'NvBlockDataPtr'", "on"="$_onNv"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'NvBlockDataSize'", "on"="$_onNv"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'NvBlockId'", "on"="$_onNv"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ObdCalibTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CalibrationObdDtcTableIdxOfObdCalibTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CalibrationObdDtcTableUsedOfObdCalibTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ObdDtc3ByteOfObdCalibTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ObdDtcOfObdCalibTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ReadinessGroupOfObdCalibTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ObdIumprData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ObdIumprUpdatePending'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PermanentData'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PidTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTablePid2CollIndEndIdxOfPidTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTablePid2CollIndStartIdxOfPidTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTablePid2CollIndUsedOfPidTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PowerTrainTimeSeriesUdsSizeTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesSamplingProfileTableIdxOfPowerTrainTimeSeriesUdsSizeTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UdsRecordSizeOfPowerTrainTimeSeriesUdsSizeTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'Prestorage'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PrestorageIndex'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PrimaryChronology'", "on"="$_onPrim"!][!//
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="concat('PrimaryEntry_', $_pi)", "on"="'true'"!][!//
[!ENDFOR!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RatioIdTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ReadoutBuffer'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ReportedEventsOfFilter'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RequestedEventIndicatorBits'", "on"="$_onEvInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RequestedIndicatorAttributes'", "on"="$_onInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RingBuffer'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SamplingProfileDidInfoIndirectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SamplingProfileDidInfoTableEndIdxOfSamplingProfileDidInfoIndirectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SamplingProfileDidInfoTableStartIdxOfSamplingProfileDidInfoIndirectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SamplingProfileDidInfoTableUsedOfSamplingProfileDidInfoIndirectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SamplingProfileDidInfoTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DataCollectionTableIdxOfSamplingProfileDidInfoTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DidRingBufferOffsetOfSamplingProfileDidInfoTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SatelliteInfo'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'ApplicationIdOfSatelliteInfo'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceLoResTimerOfSatelliteInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventCountOfSatelliteInfo'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventPrecompileDataTableIndEndIdxOfSatelliteInfo'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventPrecompileDataTableIndStartIdxOfSatelliteInfo'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EventPrecompileDataTableIndUsedOfSatelliteInfo'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaxDebounceValuesOfSatelliteInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SatelliteDataOfSatelliteInfo'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SatelliteExtendedDataOfSatelliteInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SatelliteStatusOfSatelliteInfo'", "on"="'true'"!][!//
[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="concat('SatelliteInfo', .)", "on"="'true'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SatelliteTimeDebounceInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceHiResTableEndIdxOfSatelliteTimeDebounceInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceHiResTableStartIdxOfSatelliteTimeDebounceInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceHiResTableUsedOfSatelliteTimeDebounceInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceLoResTableEndIdxOfSatelliteTimeDebounceInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceLoResTableStartIdxOfSatelliteTimeDebounceInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'DebounceLoResTableUsedOfSatelliteTimeDebounceInfo'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfCalibrationObdDtcTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfCallbackClearEventAllowed'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfCallbackDtcStatusChanged'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfCallbackGetFdc'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfCallbackJ1939DtcStatusChanged'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfClearDTCTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfClearDtcNotificationFinishTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfClearDtcNotificationStartTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfClientTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfCustomTimeSeriesFreezeFrameTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfCustomTriggerEntryIndexToNvBlockIndex'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfCustomTriggerEntryPtr'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDTCSelectorTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDataElementTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDebounceHiResTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDebounceLoResTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDebounceTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDtcGroupMask'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDtcTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDtrStatus'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfDtrTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEnableConditionFulfilled'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEnableConditionGroupCounter'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEnableConditionGroupState'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEnableConditionGroupTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEnableConditionTable'", "on"="$_onEnCond"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventCycleStatus'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventDataChanged'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventDataCommitNumber'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventEntryIndexToNvBlockIndex'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventEntryPtr'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventIndicatorData'", "on"="$_onEvInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventInternalStatus'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventStatusChanged'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfEventTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfExtendedDataRecordIteratorTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfFilterInfoTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfFreezeFrameIteratorTable'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfIndicatorAttributeTable'", "on"="$_onInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfInitMonitorForEvent'", "on"="$_onIm"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfInitMonitorsForFunc'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfJ1939SpnsInExpandedFreezeFrameTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfMemoryCurrentCount'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfMemoryInfoTable'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfMemoryStatus'", "on"="$_onNv"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfMonitorActivityRatioTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfObdIumprUpdatePending'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfPrestorageIndex'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfPrimaryChronology'", "on"="$_onPrim"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfRatioIdTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfReadoutBuffer'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfReportedEventsOfFilter'", "on"="$_onCli"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfRequestedEventIndicatorBits'", "on"="$_onEvInd"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfSatelliteInfo'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfSpnToEventsWithRatioTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfStartIdx500miDenRatioTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfStorageConditionFulfilled'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfStorageConditionGroupCounter'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfStorageConditionGroupTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfStorageConditionTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfSupportedMidsTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfTimeSeriesEntryIndexToNvBlockIndex'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfTimeSeriesEntryTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SizeOfTimeSeriesSamplingProfileTable'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SpnToEventsWithRatioTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939EventIdsWithRatioTableEndIdxOfSpnToEventsWithRatioTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'J1939EventIdsWithRatioTableStartIdxOfSpnToEventsWithRatioTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SPNOfSpnToEventsWithRatioTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StartIdx500miDenRatioTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StatusData'", "on"="$_onNv"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionFulfilled'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionGroupCounter'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionGroupTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'IndexOfStorageConditionGroupTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionGroupTableInd'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionInitTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FulfilledAtInitOfStorageConditionInitTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionGroupTableIndEndIdxOfStorageConditionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionGroupTableIndStartIdxOfStorageConditionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StorageConditionGroupTableIndUsedOfStorageConditionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SupportedMidsTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'StartIdxMidTableOfSupportedMidsTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesEntryIndexToNvBlockIndex'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesEntryTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'BaseEntryOfTimeSeriesEntryTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'BufferSizeOfTimeSeriesEntryTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'EntryDataOfTimeSeriesEntryTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MaxSnapShotSizeOfTimeSeriesEntryTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FirstRecordNumberOfTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'LastRecordNumberOfTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RecordTriggerOfTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesSamplingProfileTableIdxOfTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UpdateRecordOfTimeSeriesFreezeFrameTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesIndirectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesFreezeFrameTableIdxOfTimeSeriesIndirectionTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'TimeSeriesSamplingProfileTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'CyclesBetweenSamplesOfTimeSeriesSamplingProfileTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'FutureSamplesOfTimeSeriesSamplingProfileTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'PastSamplesOfTimeSeriesSamplingProfileTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'RingBufferPtrOfTimeSeriesSamplingProfileTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SampleSizeOfTimeSeriesSamplingProfileTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SamplingProfileDidInfoIndirectionTableIdxOfTimeSeriesSamplingProfileTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'SequentialDidIdStartOfTimeSeriesSamplingProfileTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UseOBDIIOrOBDonUDSInVariant'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UseOBDonUDSInVariant'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UsePermanentInVariant'", "on"="node:when(num:i($g_MaxPermanent) > 0, 'true', 'false')"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UseWWHOBDInVariant'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UseZEVonUDSInVariant'", "on"="'true'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'UserDefinedOriginTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MemoryInfoTableIdxOfUserDefinedOriginTable'", "on"="'false'"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="'MemoryInfoTableUsedOfUserDefinedOriginTable'", "on"="'false'"!][!//
[!IF "$mode = 'SW'"!][!//
[!CALL "Dem_Define", "name"="'DEM_PCCONFIG'", "value"="'STD_ON'"!][!//
[!ELSE!][!//
[!CALL "Dem_Define", "name"="'Dem_HasPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!ENDIF!][!//
[!//
[!/* *OfPCConfig mirrors */!][!//
[!VAR "_pcList" = "'AdminData:true|AgingData:false|CalibrationObdDtcTable:false|CallbackClearEventAllowed:false|CallbackDtcStatusChanged:false|CallbackGetFdc:false|CallbackJ1939DtcStatusChanged:false|ClearDTCTable:true|ClearDtcNotificationFinishTable:false|ClearDtcNotificationStartTable:false|ClientTable:true|CommitBuffer:true|ConfigurationId:true|CustomTimeSeriesFreezeFrameTable:false|CustomTriggerEntryIndexToNvBlockIndex:false|CustomTriggerEntryPtr:false|CycleCounterData:false|CycleIdTable:true|DTCSelectorTable:true|DTCStatusAvailabilityMaskInVariant:true|DataCollectionTableEdr2CollInd:true|DataCollectionTableErec2CollInd:true|DataCollectionTableFfm2CollInd:true|DataCollectionTableJ19392CollInd:false|DataCollectionTable:true|DataCollectionTablePid2CollInd:false|DataElementTableCol2ElmtInd:true|DataElementTable:true|DebounceData:false|DebounceHiResTable:false|DebounceIndexTable:true|DebounceLoResTable:false|DebounceTable:true|DtcCalibTable:true|DtcFunctionalUnitTable:true|DtcGroupMask:false|DtcTable:true|DtrData:false|DtrStatus:false|DtrTableInd:false|DtrTable:false|EnableConditionFulfilled:true|EnableConditionGroupCounter:true|EnableConditionGroupState:true|EnableConditionGroupTableInd:true|EnableConditionGroupTable:true|EnableConditionInitTable:true|EnableConditionTable:true|EventAvailableData:false|EventAvailableDefault:true|EventAvailableInVariant:true|EventCalibTable:true|EventCycleStatus:false|EventDataChanged:false|EventDataCommitNumber:true|EventEntryIndexToNvBlockIndex:true|EventEntryPtr:true|EventIndicatorData:true|EventInternalStatus:true|EventPrecompileDataTableInd:true|EventPrecompileDataTable:true|EventStatusChanged:false|EventTable:true|EventTable_ERec2EventIdInd:false|ExtendedDataRecordIteratorTable:true|ExtendedDataRecordTable:true|ExtendedDataTable:true|FilterInfoTable:true|FinalMagicNumber:false|FreezeFrameData:false|FreezeFrameIteratorTable:true|FreezeFrameNumTable:true|FreezeFrameTable:true|GeneralJ1939Table:false|GeneralObdInput:true|GlobalObdRequirements:false|GlobalSeverityMask:true|IndicatorAttributeTable:true|InitDataHashCode:false|InitMonListForFunc:false|InitMonitorForEvent:true|InitMonitorsForFunc:false|J1939EventIdsWithRatioTable:false|J1939NodeIdInd:false|J1939NodeId:false|J1939NodeIndicatorAvailability:false|J1939SpnsInExpandedFreezeFrameTable:false|MaxNumberEventEntryOBDFreezeFrame:false|MemoryCurrentCount:true|MemoryEntryInit:true|MemoryInfoTable:true|MemoryStatus:true|MidTable:false|MirrorData:false|MonitorActivityRatioTable:true|MultiEventTriggeringSlaveEventsTable:false|NvBlockDataPtr:true|NvBlockDataSize:true|NvBlockId:true|ObdCalibTable:false|ObdIumprData:false|ObdIumprUpdatePending:false|PermanentData:false|PidTable:false|PowerTrainTimeSeriesUdsSizeTable:false|PrestorageIndex:false|Prestorage:false|PrimaryChronology:true'"!][!//
[!LOOP "text:split($_pcList, '|')"!][!//
  [!VAR "_pcN" = "substring-before(., ':')"!][!//
  [!VAR "_pcV" = "substring-after(., ':')"!][!//
  [!CALL "Dem_SwHas", "mode"="$mode", "camel"="concat($_pcN, 'OfPCConfig')", "on"="$_pcV"!][!//
[!ENDLOOP!][!//
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="concat('PrimaryEntry_', $_pi, 'OfPCConfig')", "on"="'true'"!][!//
[!ENDFOR!][!//
[!VAR "_pcList2" = "'RatioIdTable:false|ReadoutBuffer:true|ReportedEventsOfFilter:true|RequestedEventIndicatorBits:true|RequestedIndicatorAttributes:true|RingBuffer:false|SamplingProfileDidInfoIndirectionTable:false|SamplingProfileDidInfoTable:false|SatelliteInfo:true|SatelliteTimeDebounceInfo:false'"!][!//
[!LOOP "text:split($_pcList2, '|')"!][!//
  [!VAR "_pcN" = "substring-before(., ':')"!][!//
  [!VAR "_pcV" = "substring-after(., ':')"!][!//
  [!CALL "Dem_SwHas", "mode"="$mode", "camel"="concat($_pcN, 'OfPCConfig')", "on"="$_pcV"!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
[!CALL "Dem_SwHas", "mode"="$mode", "camel"="concat('SatelliteInfo', ., 'OfPCConfig')", "on"="'true'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_pcList3" = "'SizeOfCalibrationObdDtcTable:true|SizeOfCallbackClearEventAllowed:true|SizeOfCallbackDtcStatusChanged:true|SizeOfCallbackGetFdc:true|SizeOfCallbackJ1939DtcStatusChanged:true|SizeOfClearDTCTable:true|SizeOfClearDtcNotificationFinishTable:true|SizeOfClearDtcNotificationStartTable:true|SizeOfClientTable:true|SizeOfCustomTimeSeriesFreezeFrameTable:true|SizeOfCustomTriggerEntryIndexToNvBlockIndex:true|SizeOfCustomTriggerEntryPtr:true|SizeOfDTCSelectorTable:true|SizeOfDataElementTable:true|SizeOfDebounceHiResTable:true|SizeOfDebounceLoResTable:true|SizeOfDebounceTable:true|SizeOfDtcGroupMask:true|SizeOfDtcTable:true|SizeOfDtrStatus:true|SizeOfDtrTable:true|SizeOfEnableConditionFulfilled:true|SizeOfEnableConditionGroupCounter:true|SizeOfEnableConditionGroupState:true|SizeOfEnableConditionGroupTable:true|SizeOfEnableConditionTable:true|SizeOfEventCycleStatus:true|SizeOfEventDataChanged:true|SizeOfEventDataCommitNumber:true|SizeOfEventEntryIndexToNvBlockIndex:true|SizeOfEventEntryPtr:true|SizeOfEventIndicatorData:true|SizeOfEventInternalStatus:true|SizeOfEventStatusChanged:true|SizeOfEventTable:true|SizeOfExtendedDataRecordIteratorTable:true|SizeOfFilterInfoTable:true|SizeOfFreezeFrameIteratorTable:true|SizeOfIndicatorAttributeTable:true|SizeOfInitMonitorForEvent:true|SizeOfInitMonitorsForFunc:true|SizeOfJ1939SpnsInExpandedFreezeFrameTable:true|SizeOfMemoryCurrentCount:true|SizeOfMemoryInfoTable:true|SizeOfMemoryStatus:true|SizeOfMonitorActivityRatioTable:true|SizeOfObdIumprUpdatePending:true|SizeOfPrestorageIndex:true|SizeOfPrimaryChronology:true|SizeOfRatioIdTable:true|SizeOfReadoutBuffer:true|SizeOfReportedEventsOfFilter:true|SizeOfRequestedEventIndicatorBits:true|SizeOfSatelliteInfo:true|SizeOfSpnToEventsWithRatioTable:true|SizeOfStartIdx500miDenRatioTable:true|SizeOfStorageConditionFulfilled:true|SizeOfStorageConditionGroupCounter:true|SizeOfStorageConditionGroupTable:true|SizeOfStorageConditionTable:true|SizeOfSupportedMidsTable:true|SizeOfTimeSeriesEntryIndexToNvBlockIndex:true|SizeOfTimeSeriesEntryTable:true|SizeOfTimeSeriesSamplingProfileTable:true|SpnToEventsWithRatioTable:false|StartIdx500miDenRatioTable:false|StatusData:true|StorageConditionFulfilled:false|StorageConditionGroupCounter:false|StorageConditionGroupTableInd:false|StorageConditionGroupTable:false|StorageConditionInitTable:false|StorageConditionTable:false|SupportedMidsTable:false|TimeSeriesEntryIndexToNvBlockIndex:false|TimeSeriesEntryTable:false|TimeSeriesFreezeFrameTable:false|TimeSeriesIndirectionTable:false|TimeSeriesSamplingProfileTable:false|UseOBDIIOrOBDonUDSInVariant:true|UseOBDonUDSInVariant:true|UsePermanentInVariant:false|UseWWHOBDInVariant:true|UseZEVonUDSInVariant:true|UserDefinedOriginTable:false'"!][!//
[!LOOP "text:split($_pcList3, '|')"!][!//
  [!VAR "_pcN" = "substring-before(., ':')"!][!//
  [!VAR "_pcV" = "substring-after(., ':')"!][!//
  [!CALL "Dem_SwHas", "mode"="$mode", "camel"="concat($_pcN, 'OfPCConfig')", "on"="$_pcV"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!/* =========================================================================
 * Emit ISDEF / EQ2 constant defines cleanly from a single driver
 * ========================================================================= */!][!//
[!MACRO "Dem_EmitAllIsDefEq2", "mode"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'AGINGALLOWEDOFCALIBRATIONOBDDTCTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'AGINGCYCLECOUNTERTHRESHOLDOFCALIBRATIONOBDDTCTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'AGINGCYCLEIDOFCALIBRATIONOBDDTCTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'IMMEDIATENVSTORAGEOFCALIBRATIONOBDDTCTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'OPERATIONCYCLEIDOFCALIBRATIONOBDDTCTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'READINESSGROUPOFCALIBRATIONOBDDTCTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'USEEXTENDEDDATARECORD0X93OFCALIBRATIONOBDDTCTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CALLBACKCLEAREVENTALLOWED'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CALLBACKDTCSTATUSCHANGED'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CALLBACKGETFDC'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CALLBACKJ1939DTCSTATUSCHANGED'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CLEARDTCNOTIFICATIONFINISHTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CLEARDTCNOTIFICATIONSTARTTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!VAR "_cliIsDef" = "node:when(num:i($g_ClientCount) <= 1, 'true', 'false')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CLEARDTCINDEXOFCLIENTTABLE'", "isdef"="$_cliIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FILTERINDEXOFCLIENTTABLE'", "isdef"="$_cliIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FREEZEFRAMEITERATORINDEXOFCLIENTTABLE'", "isdef"="$_cliIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'NMNODEIDOFCLIENTTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'READOUTBUFFERINDEXOFCLIENTTABLE'", "isdef"="$_cliIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'SELECTORINDEXOFCLIENTTABLE'", "isdef"="$_cliIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FIRSTRECORDNUMBEROFCUSTOMTIMESERIESFREEZEFRAMETABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'LASTRECORDNUMBEROFCUSTOMTIMESERIESFREEZEFRAMETABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'TIMESERIESSAMPLINGPROFILETABLEIDXOFCUSTOMTIMESERIESFREEZEFRAMETABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'UPDATERECORDOFCUSTOMTIMESERIESFREEZEFRAMETABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CUSTOMTRIGGERENTRYINDEXTONVBLOCKINDEX'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CUSTOMTRIGGERENTRYPTR'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ENDSONINITOFCYCLEIDTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'OPCYCLETYPEOFCYCLEIDTABLE'", "isdef"="$g_CycIsDef_OpType", "eq2"="$g_CycEq2_OpType"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'USEDFORAGINGOFCYCLEIDTABLE'", "isdef"="$g_CycIsDef_UsedForAging", "eq2"="$g_CycEq2_UsedForAging"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'COLLECTIONSIZEOFDATACOLLECTIONTABLE'", "isdef"="$g_DcIsDef_Size", "eq2"="$g_DcEq2_Size"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATAELEMENTTABLECOL2ELMTINDENDIDXOFDATACOLLECTIONTABLE'", "isdef"="$g_DcIsDef_End", "eq2"="$g_DcEq2_End"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATAELEMENTTABLECOL2ELMTINDSTARTIDXOFDATACOLLECTIONTABLE'", "isdef"="$g_DcIsDef_Start", "eq2"="$g_DcEq2_Start"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATAELEMENTTABLECOL2ELMTINDUSEDOFDATACOLLECTIONTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTTABLE_EREC2EVENTIDINDENDIDXOFDATACOLLECTIONTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTTABLE_EREC2EVENTIDINDSTARTIDXOFDATACOLLECTIONTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTTABLE_EREC2EVENTIDINDUSEDOFDATACOLLECTIONTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'IDNUMBEROFDATACOLLECTIONTABLE'", "isdef"="$g_DcIsDef_Id", "eq2"="$g_DcEq2_Id"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'STORAGEKINDOFDATACOLLECTIONTABLE'", "isdef"="$g_DcIsDef_StoKind", "eq2"="$g_DcEq2_StoKind"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'TRIGGEROFDATACOLLECTIONTABLE'", "isdef"="$g_DcIsDef_Trig", "eq2"="$g_DcEq2_Trig"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'UPDATEOFDATACOLLECTIONTABLE'", "isdef"="$g_DcIsDef_Upd", "eq2"="$g_DcEq2_Upd"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEEDR2COLLIND'", "isdef"="$g_Edr2CollIsDef", "eq2"="concat($g_Edr2CollEq2, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEEREC2COLLIND'", "isdef"="$g_Edr2CollIsDef", "eq2"="concat($g_Edr2CollEq2, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEFFM2COLLIND'", "isdef"="$g_Ffm2CollIsDef", "eq2"="concat($g_Ffm2CollEq2, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEJ19392COLLIND'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEPID2COLLIND'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATAISSTOREDINNVOFDATAELEMENTTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ELEMENTDATATYPEOFDATAELEMENTTABLE'", "isdef"="$g_DeIsDef_Type", "eq2"="$g_DeEq2_Type"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ELEMENTKINDOFDATAELEMENTTABLE'", "isdef"="$g_DeIsDef_Kind", "eq2"="$g_DeEq2_Kind"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ELEMENTSIZEOFDATAELEMENTTABLE'", "isdef"="$g_DeIsDef_Size", "eq2"="$g_DeEq2_Size"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'READDATAFUNCOFDATAELEMENTTABLE'", "isdef"="$g_DeIsDef_Func", "eq2"="$g_DeEq2_Func"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATAELEMENTTABLECOL2ELMTIND'", "isdef"="$g_Col2ElmtIsDef", "eq2"="concat($g_Col2ElmtEq2, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DEBOUNCEHIRESTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DEBOUNCETABLEIDXOFDEBOUNCEINDEXTABLE'", "isdef"="$g_DebIsDef_Idx", "eq2"="$g_DebEq2_Idx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DEBOUNCELORESTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DEBOUNCECONTINUOUSOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_Cont", "eq2"="$g_DebEq2_Cont"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DECREMENTSTEPSIZEOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_Dec", "eq2"="$g_DebEq2_Dec"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_Algo", "eq2"="concat('DEM_CFG_', $g_DebEq2_Algo, '_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTDEBOUNCEBEHAVIOROFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_Behav", "eq2"="$g_DebEq2_Behav"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FAILTIMERCYCLESOFDEBOUNCETABLE'", "isdef"="'true'", "eq2"="'0'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FAILEDTHRESHOLDOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_Fail", "eq2"="$g_DebEq2_Fail"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'INCREMENTSTEPSIZEOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_Inc", "eq2"="$g_DebEq2_Inc"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'JUMPDOWNOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_JDown", "eq2"="$g_DebEq2_JDown"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'JUMPDOWNVALUEOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_JDownVal", "eq2"="$g_DebEq2_JDownVal"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'JUMPUPOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_JUp", "eq2"="$g_DebEq2_JUp"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'JUMPUPVALUEOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_JUpVal", "eq2"="$g_DebEq2_JUpVal"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MASKEDBITSOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_Mask", "eq2"="$g_DebEq2_Mask"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'PASSTIMERCYCLESOFDEBOUNCETABLE'", "isdef"="'true'", "eq2"="'0'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'PASSEDTHRESHOLDOFDEBOUNCETABLE'", "isdef"="$g_DebIsDef_Pass", "eq2"="$g_DebEq2_Pass"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'STORAGETHRESHOLDOFDEBOUNCETABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'STORAGETIMERCYCLESOFDEBOUNCETABLE'", "isdef"="'false'", "eq2"="'0'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTCPRIORITYOFDTCCALIBTABLE'", "isdef"="$g_DtcCalIsDef_Prio", "eq2"="$g_DtcCalEq2_Prio"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTCSEVERITYOFDTCCALIBTABLE'", "isdef"="$g_DtcCalIsDef_Sev", "eq2"="$g_DtcCalEq2_Sev"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'UDSDTCOFDTCCALIBTABLE'", "isdef"="$g_DtcCalIsDef_Uds", "eq2"="$g_DtcCalEq2_Uds"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FUNCTIONALUNITOFDTCFUNCTIONALUNITTABLE'", "isdef"="$g_DtcFuIsDef", "eq2"="$g_DtcFuEq2"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'GROUPMASKOFDTCGROUPMASK'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'UDSGROUPDTCOFDTCGROUPMASK'", "isdef"="'false'", "eq2"="'0x00u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FUNCTIONALGROUPIDENTIFIEROFDTCTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'IMMEDIATENVSTORAGEOFDTCTABLE'", "isdef"="$g_DtcIsDef_ImmNv", "eq2"="$g_DtcEq2_ImmNv"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'J1939DTCOFDTCTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'J1939NODEIDINDENDIDXOFDTCTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'J1939NODEIDINDSTARTIDXOFDTCTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'J1939NODEIDINDUSEDOFDTCTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DIVISOROFDTRTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTTABLEIDXOFDTRTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'LINEARFACTOROFDTRTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'OFFSETOFDTRTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'UASIDOFDTRTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'UPDATEKINDOFDTRTABLE'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTRTABLEIND'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!VAR "_ecIsDef" = "node:when(num:i($g_EnableCondAllCount) <= 1, 'true', 'false')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'INDEXOFENABLECONDITIONGROUPTABLE'", "isdef"="$_ecIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ENABLECONDITIONGROUPTABLEIND'", "isdef"="$_ecIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FULFILLEDATINITOFENABLECONDITIONINITTABLE'", "isdef"="$_ecIsDef", "eq2"="'TRUE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ENABLECONDITIONGROUPTABLEINDENDIDXOFENABLECONDITIONTABLE'", "isdef"="$_ecIsDef", "eq2"="'1u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ENABLECONDITIONGROUPTABLEINDSTARTIDXOFENABLECONDITIONTABLE'", "isdef"="$_ecIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ENABLECONDITIONGROUPTABLEINDUSEDOFENABLECONDITIONTABLE'", "isdef"="$_ecIsDef", "eq2"="'TRUE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTAVAILABLEDEFAULT'", "isdef"="$g_AllAvailableInVariant", "eq2"="'TRUE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTAVAILABLEINVARIANT'", "isdef"="$g_AllAvailableInVariant", "eq2"="'TRUE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTFAILURECYCLECOUNTERTHRESHOLDOFEVENTCALIBTABLE'", "isdef"="$g_EvCalIsDef_FailThresh", "eq2"="$g_EvCalEq2_FailThresh"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'OPERATIONCYCLEIDOFEVENTCALIBTABLE'", "isdef"="$g_EvCalIsDef_OpCycle", "eq2"="$g_EvCalEq2_OpCycle"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTDATACHANGED'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTENTRYINDEXTONVBLOCKINDEX'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTENTRYPTR'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ASSIGNEDATTRIBUTEBITFIELDOFEVENTINDICATORDATA'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTHEALINGTARGETOFEVENTINDICATORDATA'", "isdef"="$g_EvIndIsDef_Heal", "eq2"="$g_EvIndEq2_Heal"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'AGINGALLOWEDOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_AgingAllowed", "eq2"="$g_EvEq2_AgingAllowed"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CALLBACKGETFDCIDXOFEVENTPRECOMPILEDATATABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DEBOUNCECOUNTERSTORAGEOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_DebNvSto", "eq2"="$g_EvEq2_DebNvSto"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTCONSIDERPTOSTATUSOFEVENTPRECOMPILEDATATABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTKINDOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_Kind", "eq2"="concat($g_EvEq2_Kind, '_EVENTKINDOFEVENTPRECOMPILEDATATABLE')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTLATCHTFOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_LatchTf", "eq2"="$g_EvEq2_LatchTf"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTSIGNIFICANCEOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_Sig", "eq2"="concat($g_EvEq2_Sig, '_EVENTSIGNIFICANCEOFEVENTPRECOMPILEDATATABLE')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'INITMONITORFOREVENTIDXOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_InitMonIdx", "eq2"="$g_EvEq2_InitMonIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'INITMONITORFOREVENTUSEDOFEVENTPRECOMPILEDATATABLE'", "isdef"="'true'", "eq2"="'TRUE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MASKEDBITSOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_PcMask", "eq2"="$g_EvEq2_PcMask"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MULTIEVENTTRIGGERINGSLAVEEVENTSTABLEENDIDXOFEVENTPRECOMPILEDATATABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MULTIEVENTTRIGGERINGSLAVEEVENTSTABLESTARTIDXOFEVENTPRECOMPILEDATATABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MULTIEVENTTRIGGERINGSLAVEEVENTSTABLEUSEDOFEVENTPRECOMPILEDATATABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MULTIEVENTTRIGGERINGSLAVEOFEVENTPRECOMPILEDATATABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'SATELLITEEVENTIDXOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_SatEventIdx", "eq2"="$g_EvEq2_SatEventIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'SATELLITEINFOIDXOFEVENTPRECOMPILEDATATABLE'", "isdef"="$g_EvIsDef_SatInfoIdx", "eq2"="$g_EvEq2_SatInfoIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTPRECOMPILEDATATABLEIND'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTSTATUSCHANGED'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'AGINGCYCLECOUNTERTHRESHOLDOFEVENTTABLE'", "isdef"="$g_EvIsDef_AgingThresh", "eq2"="$g_EvEq2_AgingThresh"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'AGINGCYCLEIDOFEVENTTABLE'", "isdef"="$g_EvIsDef_AgingCycle", "eq2"="$g_EvEq2_AgingCycle"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CUSTOMTIMESERIESFREEZEFRAMETABLEIDXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CUSTOMTIMESERIESFREEZEFRAMETABLEUSEDOFEVENTTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CUSTOMTRIGGEREDSNAPSHOTCONFIGUREDOFEVENTTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CUSTOMTRIGGEREDTIMESERIESSNAPSHOTCONFIGUREDOFEVENTTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTCCALIBTABLEIDXOFEVENTTABLE'", "isdef"="$g_EvIsDef_DtcCalibIdx", "eq2"="$g_EvEq2_DtcCalibIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTCFUNCTIONALUNITTABLEIDXOFEVENTTABLE'", "isdef"="$g_EvIsDef_DtcFuIdx", "eq2"="$g_EvEq2_DtcFuIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTCTABLEIDXOFEVENTTABLE'", "isdef"="$g_EvIsDef_DtcTableIdx", "eq2"="$g_EvEq2_DtcTableIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTRTABLEINDENDIDXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTRTABLEINDSTARTIDXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DTRTABLEINDUSEDOFEVENTTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'ENABLECONDITIONGROUPTABLEIDXOFEVENTTABLE'", "isdef"="$g_EvIsDef_EnCondGrpIdx", "eq2"="$g_EvEq2_EnCondGrpIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTCALIBTABLEIDXOFEVENTTABLE'", "isdef"="$g_EvIsDef_EvCalibIdx", "eq2"="$g_EvEq2_EvCalibIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTDESTINATIONOFEVENTTABLE'", "isdef"="$g_EvIsDef_EvDest", "eq2"="$g_EvEq2_EvDest"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTINDICATORDATAIDXOFEVENTTABLE'", "isdef"="$g_EvIsDef_EvIndIdx", "eq2"="$g_EvEq2_EvIndIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTINDICATORDATAUSEDOFEVENTTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTPTOTIMERINDEXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EXTENDEDDATATABLEIDXOFEVENTTABLE'", "isdef"="$g_EvIsDef_ExtDataIdx", "eq2"="$g_EvEq2_ExtDataIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FAILEDCYCLECOUNTERINDEXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FAULTPENDINGCOUNTERINDEXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FREEZEFRAMENUMTABLEENDIDXOFEVENTTABLE'", "isdef"="'true'", "eq2"="'1u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FREEZEFRAMENUMTABLESTARTIDXOFEVENTTABLE'", "isdef"="'true'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FREEZEFRAMENUMTABLEUSEDOFEVENTTABLE'", "isdef"="'true'", "eq2"="'TRUE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FREEZEFRAMETABLESTDFFIDXOFEVENTTABLE'", "isdef"="$g_EvIsDef_FfStdIdx", "eq2"="$g_EvEq2_FfStdIdx"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MAXFDCSINCELASTCLEARINDEXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MONITORACTIVITYRATIOTABLEIDXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'OBDVISIBILITYDELAYEDUNTILDCYQUALIFICATIONOFEVENTTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'OBDCALIBTABLEIDXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'TIMESERIESINDIRECTIONTABLEENDIDXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'TIMESERIESINDIRECTIONTABLESTARTIDXOFEVENTTABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'TIMESERIESINDIRECTIONTABLEUSEDOFEVENTTABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTTABLE_EREC2EVENTIDIND'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEEREC2COLLINDENDIDXOFEXTENDEDDATARECORDTABLE'", "isdef"="'true'", "eq2"="'1u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEEREC2COLLINDSTARTIDXOFEXTENDEDDATARECORDTABLE'", "isdef"="'true'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEEREC2COLLINDUSEDOFEXTENDEDDATARECORDTABLE'", "isdef"="'true'", "eq2"="'TRUE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEEDR2COLLINDENDIDXOFEXTENDEDDATATABLE'", "isdef"="$g_EdIsDef_End", "eq2"="$g_EdEq2_End"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEEDR2COLLINDSTARTIDXOFEXTENDEDDATATABLE'", "isdef"="$g_EdIsDef_Start", "eq2"="$g_EdEq2_Start"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEEDR2COLLINDUSEDOFEXTENDEDDATATABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MAXRECORDSIZEOFEXTENDEDDATATABLE'", "isdef"="$g_EdIsDef_MaxSize", "eq2"="$g_EdEq2_MaxSize"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FFNUMBEROFFREEZEFRAMENUMTABLE'", "isdef"="'true'", "eq2"="'1u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FFTRIGGEROFFREEZEFRAMENUMTABLE'", "isdef"="'true'", "eq2"="'DEM_CFG_TRIGGER_TESTFAILED'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FFUPDATEOFFREEZEFRAMENUMTABLE'", "isdef"="'true'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEFFM2COLLINDENDIDXOFFREEZEFRAMETABLE'", "isdef"="$g_FfIsDef_End", "eq2"="$g_FfEq2_End"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEFFM2COLLINDSTARTIDXOFFREEZEFRAMETABLE'", "isdef"="$g_FfIsDef_Start", "eq2"="$g_FfEq2_Start"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATACOLLECTIONTABLEFFM2COLLINDUSEDOFFREEZEFRAMETABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'POWERTRAINTIMESERIESUDSSIZETABLEENDIDXOFFREEZEFRAMETABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'POWERTRAINTIMESERIESUDSSIZETABLESTARTIDXOFFREEZEFRAMETABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'POWERTRAINTIMESERIESUDSSIZETABLEUSEDOFFREEZEFRAMETABLE'", "isdef"="'false'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'RECORDSIZEOFFREEZEFRAMETABLE'", "isdef"="$g_FfIsDef_RecSize", "eq2"="$g_FfEq2_RecSize"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'RECORDSIZEUDSOFFREEZEFRAMETABLE'", "isdef"="$g_FfIsDef_RecSizeUds", "eq2"="$g_FfEq2_RecSizeUds"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'DATAELEMENTTABLEIDXOFGENERALOBDINPUT'", "isdef"="'true'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'BEHAVIOUROFINDICATORATTRIBUTETABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'IDOFINDICATORATTRIBUTETABLE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'INITMONITORFOREVENT'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CHRONOPTROFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'&Dem_Cfg_PrimaryChronology[0]'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'CUSTOMTRIGGERTRANSLATEDMEMORYIDOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'DEM_CFG_MEMORYID_INVALID'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTMEMORYENTRYSTORAGETRIGGEROFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'DEM_MEMORY_STORAGE_TRIGGER_FAILED'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FIRSTENTRYINDEXOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'DEM_CFG_ENTRY_PRIMARY_START_INDEX'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'FIRSTEVENTOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="concat($g_GlobalPrimaryFirst, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'LASTEVENTOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="concat($g_GlobalPrimaryLast, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MAXNUMBERTIMESERIESSETSOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MAXSIZEOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="concat($g_PrimaryMemSize, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'SRECNUMTYPEOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'DEM_CFG_MEMORY_FF_RECNUM_CALCULATED'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'TIMESERIESFIFOSUPPORTOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'FALSE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'TIMESERIESSETSRECNUMOFFSETOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'TIMESERIESTRANSLATEDMEMORYIDOFMEMORYINFOTABLE'", "isdef"="'true'", "eq2"="'DEM_CFG_MEMORYID_INVALID'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'MARINDEXOFMONITORACTIVITYRATIOTABLE'", "isdef"="'true'", "eq2"="'65535u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'SMARINDEXOFMONITORACTIVITYRATIOTABLE'", "isdef"="'true'", "eq2"="'65535u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'NVBLOCKDATAPTR'", "isdef"="'false'", "eq2"="'NULL_PTR'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'NVBLOCKDATASIZE'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'NVBLOCKID'", "isdef"="'false'", "eq2"="'0u'"!][!//
[!VAR "_satIsDef" = "node:when(num:i($g_SatCount) <= 1, 'true', 'false')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'APPLICATIONIDOFSATELLITEINFO'", "isdef"="$_satIsDef", "eq2"="'INVALID_OSAPPLICATION'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTCOUNTOFSATELLITEINFO'", "isdef"="$_satIsDef", "eq2"="concat($g_TotalEventCount, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTPRECOMPILEDATATABLEINDENDIDXOFSATELLITEINFO'", "isdef"="$_satIsDef", "eq2"="concat($g_TotalEventCount, 'u')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTPRECOMPILEDATATABLEINDSTARTIDXOFSATELLITEINFO'", "isdef"="$_satIsDef", "eq2"="'0u'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'EVENTPRECOMPILEDATATABLEINDUSEDOFSATELLITEINFO'", "isdef"="$_satIsDef", "eq2"="'TRUE'"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'SATELLITEDATAOFSATELLITEINFO'", "isdef"="$_satIsDef", "eq2"="concat('&Dem_Cfg_SatelliteInfo', $g_MasterPartition, '.SatelliteData[0]')"!][!//
[!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="'SATELLITESTATUSOFSATELLITEINFO'", "isdef"="$_satIsDef", "eq2"="concat('&Dem_Cfg_SatelliteInfo', $g_MasterPartition, '.SatelliteStatus')"!][!//
[!VAR "_extraOffCols" = "'BASEENTRYOFTIMESERIESENTRYTABLE|BUFFERSIZEOFTIMESERIESENTRYTABLE|CALIBRATIONOBDDTCTABLEIDXOFOBDCALIBTABLE|CALIBRATIONOBDDTCTABLEUSEDOFOBDCALIBTABLE|CYCLESBETWEENSAMPLESOFTIMESERIESSAMPLINGPROFILETABLE|DATACOLLECTIONTABLEIDXOFSAMPLINGPROFILEDIDINFOTABLE|DATACOLLECTIONTABLEJ19392COLLINDENDIDXOFGENERALJ1939TABLE|DATACOLLECTIONTABLEJ19392COLLINDSTARTIDXOFGENERALJ1939TABLE|DATACOLLECTIONTABLEJ19392COLLINDUSEDOFGENERALJ1939TABLE|DATACOLLECTIONTABLEPID2COLLINDENDIDXOFPIDTABLE|DATACOLLECTIONTABLEPID2COLLINDSTARTIDXOFPIDTABLE|DATACOLLECTIONTABLEPID2COLLINDUSEDOFPIDTABLE|DEBOUNCEHIRESTABLEENDIDXOFSATELLITETIMEDEBOUNCEINFO|DEBOUNCEHIRESTABLESTARTIDXOFSATELLITETIMEDEBOUNCEINFO|DEBOUNCEHIRESTABLEUSEDOFSATELLITETIMEDEBOUNCEINFO|DEBOUNCELORESTABLEENDIDXOFSATELLITETIMEDEBOUNCEINFO|DEBOUNCELORESTABLESTARTIDXOFSATELLITETIMEDEBOUNCEINFO|DEBOUNCELORESTABLEUSEDOFSATELLITETIMEDEBOUNCEINFO|DEBOUNCELORESTIMEROFSATELLITEINFO|DIDRINGBUFFEROFFSETOFSAMPLINGPROFILEDIDINFOTABLE|DTRTABLEIDXOFMIDTABLE|ENTRYDATAOFTIMESERIESENTRYTABLE|EVENTIDOFJ1939EVENTIDSWITHRATIOTABLE|EVENTPRECOMPILEDATATABLEIDXOFMULTIEVENTTRIGGERINGSLAVEEVENTSTABLE|FIRSTRECORDNUMBEROFTIMESERIESFREEZEFRAMETABLE|FULFILLEDATINITOFSTORAGECONDITIONINITTABLE|FUTURESAMPLESOFTIMESERIESSAMPLINGPROFILETABLE|INDEXOFSTORAGECONDITIONGROUPTABLE|INITMONITORSFORFUNC|J1939EVENTIDSWITHRATIOTABLEENDIDXOFSPNTOEVENTSWITHRATIOTABLE|J1939EVENTIDSWITHRATIOTABLESTARTIDXOFSPNTOEVENTSWITHRATIOTABLE|J1939NODEID|J1939NODEIDIND|J1939NODEIDOFINDICATORATTRIBUTETABLE|J1939NODEINDICATORAVAILABILITY|LASTRECORDNUMBEROFTIMESERIESFREEZEFRAMETABLE|MAXDEBOUNCEVALUESOFSATELLITEINFO|MAXSNAPSHOTSIZEOFTIMESERIESENTRYTABLE|MEMORYINFOTABLEIDXOFUSERDEFINEDORIGINTABLE|MEMORYINFOTABLEUSEDOFUSERDEFINEDORIGINTABLE|MIDOFMIDTABLE|OBDDTC3BYTEOFOBDCALIBTABLE|OBDDTCOFOBDCALIBTABLE|PASTSAMPLESOFTIMESERIESSAMPLINGPROFILETABLE|READINESSGROUPOFOBDCALIBTABLE|RECORDSIZEOFGENERALJ1939TABLE|RECORDTRIGGEROFTIMESERIESFREEZEFRAMETABLE|RINGBUFFERPTROFTIMESERIESSAMPLINGPROFILETABLE|SAMPLESIZEOFTIMESERIESSAMPLINGPROFILETABLE|SAMPLINGPROFILEDIDINFOINDIRECTIONTABLEIDXOFTIMESERIESSAMPLINGPROFILETABLE|SAMPLINGPROFILEDIDINFOTABLEENDIDXOFSAMPLINGPROFILEDIDINFOINDIRECTIONTABLE|SAMPLINGPROFILEDIDINFOTABLESTARTIDXOFSAMPLINGPROFILEDIDINFOINDIRECTIONTABLE|SAMPLINGPROFILEDIDINFOTABLEUSEDOFSAMPLINGPROFILEDIDINFOINDIRECTIONTABLE|SATELLITEEXTENDEDDATAOFSATELLITEINFO|SEQUENTIALDIDIDSTARTOFTIMESERIESSAMPLINGPROFILETABLE|SPNIDOFJ1939SPNSINEXPANDEDFREEZEFRAMETABLE|SPNOFSPNTOEVENTSWITHRATIOTABLE|SPNSIZEOFJ1939SPNSINEXPANDEDFREEZEFRAMETABLE|STARTIDXMIDTABLEOFSUPPORTEDMIDSTABLE|STORAGECONDITIONGROUPTABLEIND|STORAGECONDITIONGROUPTABLEINDENDIDXOFSTORAGECONDITIONTABLE|STORAGECONDITIONGROUPTABLEINDSTARTIDXOFSTORAGECONDITIONTABLE|STORAGECONDITIONGROUPTABLEINDUSEDOFSTORAGECONDITIONTABLE|TIDOFMIDTABLE|TIMESERIESENTRYINDEXTONVBLOCKINDEX|TIMESERIESFREEZEFRAMETABLEIDXOFTIMESERIESINDIRECTIONTABLE|TIMESERIESSAMPLINGPROFILETABLEIDXOFPOWERTRAINTIMESERIESUDSSIZETABLE|TIMESERIESSAMPLINGPROFILETABLEIDXOFTIMESERIESFREEZEFRAMETABLE|UDSRECORDSIZEOFPOWERTRAINTIMESERIESUDSSIZETABLE|UPDATERECORDOFTIMESERIESFREEZEFRAMETABLE'"!][!//
[!LOOP "text:split($_extraOffCols, '|')"!][!//
  [!IF ". != ''"!][!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"=".", "isdef"="'false'", "eq2"="''"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_pcEq2Pairs" = "'ADMINDATA:(&(Dem_Cfg_AdminData))|AGINGDATA:(&(Dem_Cfg_AgingData))|CALIBRATIONOBDDTCTABLE:Dem_Cfg_CalibrationObdDtcTable|CALLBACKCLEAREVENTALLOWED:Dem_Cfg_CallbackClearEventAllowed|CALLBACKDTCSTATUSCHANGED:Dem_Cfg_CallbackDtcStatusChanged|CALLBACKGETFDC:Dem_Cfg_CallbackGetFdc|CALLBACKJ1939DTCSTATUSCHANGED:Dem_Cfg_CallbackJ1939DtcStatusChanged|CLEARDTCTABLE:Dem_Cfg_ClearDTCTable|CLEARDTCNOTIFICATIONFINISHTABLE:Dem_Cfg_ClearDtcNotificationFinishTable|CLEARDTCNOTIFICATIONSTARTTABLE:Dem_Cfg_ClearDtcNotificationStartTable|CLIENTTABLE:Dem_Cfg_ClientTable|COMMITBUFFER:(&(Dem_Cfg_CommitBuffer))|CUSTOMTIMESERIESFREEZEFRAMETABLE:Dem_Cfg_CustomTimeSeriesFreezeFrameTable|CUSTOMTRIGGERENTRYINDEXTONVBLOCKINDEX:Dem_Cfg_CustomTriggerEntryIndexToNvBlockIndex|CUSTOMTRIGGERENTRYPTR:Dem_Cfg_CustomTriggerEntryPtr|CYCLECOUNTERDATA:(&(Dem_Cfg_CycleCounterData))|CYCLEIDTABLE:Dem_Cfg_CycleIdTable|DTCSELECTORTABLE:Dem_Cfg_DTCSelectorTable|DATACOLLECTIONTABLEEDR2COLLIND:Dem_Cfg_DataCollectionTableEdr2CollInd|DATACOLLECTIONTABLEEREC2COLLIND:Dem_Cfg_DataCollectionTableErec2CollInd|DATACOLLECTIONTABLEFFM2COLLIND:Dem_Cfg_DataCollectionTableFfm2CollInd|DATACOLLECTIONTABLEJ19392COLLIND:Dem_Cfg_DataCollectionTableJ19392CollInd|DATACOLLECTIONTABLE:Dem_Cfg_DataCollectionTable|DATACOLLECTIONTABLEPID2COLLIND:Dem_Cfg_DataCollectionTablePid2CollInd|DATAELEMENTTABLECOL2ELMTIND:Dem_Cfg_DataElementTableCol2ElmtInd|DATAELEMENTTABLE:Dem_Cfg_DataElementTable|DEBOUNCEDATA:(&(Dem_Cfg_DebounceData))|DEBOUNCEHIRESTABLE:Dem_Cfg_DebounceHiResTable|DEBOUNCEINDEXTABLE:Dem_Cfg_DebounceIndexTable|DEBOUNCELORESTABLE:Dem_Cfg_DebounceLoResTable|DEBOUNCETABLE:Dem_Cfg_DebounceTable|DTCCALIBTABLE:Dem_Cfg_DtcCalibTable|DTCFUNCTIONALUNITTABLE:Dem_Cfg_DtcFunctionalUnitTable|DTCGROUPMASK:Dem_Cfg_DtcGroupMask|DTCTABLE:Dem_Cfg_DtcTable|DTRDATA:(&(Dem_Cfg_DtrData))|DTRSTATUS:Dem_Cfg_DtrStatus|DTRTABLEIND:Dem_Cfg_DtrTableInd|DTRTABLE:Dem_Cfg_DtrTable|ENABLECONDITIONFULFILLED:Dem_Cfg_EnableConditionFulfilled|ENABLECONDITIONGROUPCOUNTER:Dem_Cfg_EnableConditionGroupCounter|ENABLECONDITIONGROUPSTATE:Dem_Cfg_EnableConditionGroupState|ENABLECONDITIONGROUPTABLEIND:Dem_Cfg_EnableConditionGroupTableInd|ENABLECONDITIONGROUPTABLE:Dem_Cfg_EnableConditionGroupTable|ENABLECONDITIONINITTABLE:Dem_Cfg_EnableConditionInitTable|ENABLECONDITIONTABLE:Dem_Cfg_EnableConditionTable|EVENTAVAILABLEDATA:(&(Dem_Cfg_EventAvailableData))|EVENTAVAILABLEDEFAULT:Dem_Cfg_EventAvailableDefault|EVENTAVAILABLEINVARIANT:Dem_Cfg_EventAvailableInVariant|EVENTCALIBTABLE:Dem_Cfg_EventCalibTable|EVENTCYCLESTATUS:Dem_Cfg_EventCycleStatus|EVENTDATACHANGED:Dem_Cfg_EventDataChanged|EVENTDATACOMMITNUMBER:Dem_Cfg_EventDataCommitNumber|EVENTENTRYINDEXTONVBLOCKINDEX:Dem_Cfg_EventEntryIndexToNvBlockIndex|EVENTENTRYPTR:Dem_Cfg_EventEntryPtr|EVENTINDICATORDATA:Dem_Cfg_EventIndicatorData|EVENTINTERNALSTATUS:Dem_Cfg_EventInternalStatus|EVENTPRECOMPILEDATATABLEIND:Dem_Cfg_EventPrecompileDataTableInd|EVENTPRECOMPILEDATATABLE:Dem_Cfg_EventPrecompileDataTable|EVENTSTATUSCHANGED:Dem_Cfg_EventStatusChanged|EVENTTABLE:Dem_Cfg_EventTable|EVENTTABLE_EREC2EVENTIDIND:Dem_Cfg_EventTable_ERec2EventIdInd|EXTENDEDDATARECORDITERATORTABLE:Dem_Cfg_ExtendedDataRecordIteratorTable|EXTENDEDDATARECORDTABLE:Dem_Cfg_ExtendedDataRecordTable|EXTENDEDDATATABLE:Dem_Cfg_ExtendedDataTable|FILTERINFOTABLE:Dem_Cfg_FilterInfoTable|FREEZEFRAMEDATA:(&(Dem_Cfg_FreezeFrameData))|FREEZEFRAMEITERATORTABLE:Dem_Cfg_FreezeFrameIteratorTable|FREEZEFRAMENUMTABLE:Dem_Cfg_FreezeFrameNumTable|FREEZEFRAMETABLE:Dem_Cfg_FreezeFrameTable|GENERALJ1939TABLE:Dem_Cfg_GeneralJ1939Table|GENERALOBDINPUT:Dem_Cfg_GeneralObdInput|INDICATORATTRIBUTETABLE:Dem_Cfg_IndicatorAttributeTable|INITMONLISTFORFUNC:Dem_Cfg_InitMonListForFunc|INITMONITORFOREVENT:Dem_Cfg_InitMonitorForEvent|INITMONITORSFORFUNC:Dem_Cfg_InitMonitorsForFunc|J1939EVENTIDSWITHRATIOTABLE:Dem_Cfg_J1939EventIdsWithRatioTable|J1939NODEIDIND:Dem_Cfg_J1939NodeIdInd|J1939NODEID:Dem_Cfg_J1939NodeId|J1939NODEINDICATORAVAILABILITY:Dem_Cfg_J1939NodeIndicatorAvailability|J1939SPNSINEXPANDEDFREEZEFRAMETABLE:Dem_Cfg_J1939SpnsInExpandedFreezeFrameTable|MEMORYCURRENTCOUNT:Dem_Cfg_MemoryCurrentCount|MEMORYENTRYINIT:(&(Dem_Cfg_MemoryEntryInit))|MEMORYINFOTABLE:Dem_Cfg_MemoryInfoTable|MEMORYSTATUS:Dem_Cfg_MemoryStatus|MIDTABLE:Dem_Cfg_MidTable|MIRRORDATA:(&(Dem_Cfg_MirrorData))|MONITORACTIVITYRATIOTABLE:Dem_Cfg_MonitorActivityRatioTable|MULTIEVENTTRIGGERINGSLAVEEVENTSTABLE:Dem_Cfg_MultiEventTriggeringSlaveEventsTable|NVBLOCKDATAPTR:Dem_Cfg_NvBlockDataPtr|NVBLOCKDATASIZE:Dem_Cfg_NvBlockDataSize|NVBLOCKID:Dem_Cfg_NvBlockId|OBDCALIBTABLE:Dem_Cfg_ObdCalibTable|OBDIUMPRDATA:(&(Dem_Cfg_ObdIumprData))|OBDIUMPRUPDATEPENDING:Dem_Cfg_ObdIumprUpdatePending|PERMANENTDATA:(&(Dem_Cfg_PermanentData))|PIDTABLE:Dem_Cfg_PidTable|POWERTRAINTIMESERIESUDSSIZETABLE:Dem_Cfg_PowerTrainTimeSeriesUdsSizeTable|PRESTORAGEINDEX:Dem_Cfg_PrestorageIndex|PRESTORAGE:(&(Dem_Cfg_Prestorage))|PRIMARYCHRONOLOGY:Dem_Cfg_PrimaryChronology'"!][!//
[!LOOP "text:split($_pcEq2Pairs, '|')"!][!//
  [!IF ". != ''"!][!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="concat(substring-before(., ':'), 'OFPCCONFIG')", "isdef"="'true'", "eq2"="substring-after(., ':')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
  [!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="concat('PRIMARYENTRY_', $_pi, 'OFPCCONFIG')", "isdef"="'true'", "eq2"="concat('(&(Dem_Cfg_PrimaryEntry_', $_pi, '))')"!][!//
[!ENDFOR!][!//
[!VAR "_pcEq2Pairs2" = "'RATIOIDTABLE:Dem_Cfg_RatioIdTable|READOUTBUFFER:Dem_Cfg_ReadoutBuffer|REPORTEDEVENTSOFFILTER:Dem_Cfg_ReportedEventsOfFilter|REQUESTEDEVENTINDICATORBITS:Dem_Cfg_RequestedEventIndicatorBits|REQUESTEDINDICATORATTRIBUTES:(&(Dem_Cfg_RequestedIndicatorAttributes))|RINGBUFFER:(&(Dem_Cfg_RingBuffer))|SAMPLINGPROFILEDIDINFOINDIRECTIONTABLE:Dem_Cfg_SamplingProfileDidInfoIndirectionTable|SAMPLINGPROFILEDIDINFOTABLE:Dem_Cfg_SamplingProfileDidInfoTable'"!][!//
[!LOOP "text:split($_pcEq2Pairs2, '|')"!][!//
  [!IF ". != ''"!][!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="concat(substring-before(., ':'), 'OFPCCONFIG')", "isdef"="'true'", "eq2"="substring-after(., ':')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($g_SatNames, '|')"!][!//
  [!IF ". != ''"!][!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="concat('SATELLITEINFO', text:toupper(.), 'OFPCCONFIG')", "isdef"="'true'", "eq2"="concat('(&(Dem_Cfg_SatelliteInfo', ., '))')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_pcEq2Pairs3" = "'SATELLITEINFO:Dem_Cfg_SatelliteInfo|SATELLITETIMEDEBOUNCEINFO:Dem_Cfg_SatelliteTimeDebounceInfo|SPNTOEVENTSWITHRATIOTABLE:Dem_Cfg_SpnToEventsWithRatioTable|STARTIDX500MIDENRATIOTABLE:Dem_Cfg_StartIdx500miDenRatioTable|STATUSDATA:(&(Dem_Cfg_StatusData))|STORAGECONDITIONFULFILLED:Dem_Cfg_StorageConditionFulfilled|STORAGECONDITIONGROUPCOUNTER:Dem_Cfg_StorageConditionGroupCounter|STORAGECONDITIONGROUPTABLEIND:Dem_Cfg_StorageConditionGroupTableInd|STORAGECONDITIONGROUPTABLE:Dem_Cfg_StorageConditionGroupTable|STORAGECONDITIONINITTABLE:Dem_Cfg_StorageConditionInitTable|STORAGECONDITIONTABLE:Dem_Cfg_StorageConditionTable|SUPPORTEDMIDSTABLE:Dem_Cfg_SupportedMidsTable|TIMESERIESENTRYINDEXTONVBLOCKINDEX:Dem_Cfg_TimeSeriesEntryIndexToNvBlockIndex|TIMESERIESENTRYTABLE:Dem_Cfg_TimeSeriesEntryTable|TIMESERIESFREEZEFRAMETABLE:Dem_Cfg_TimeSeriesFreezeFrameTable|TIMESERIESINDIRECTIONTABLE:Dem_Cfg_TimeSeriesIndirectionTable|TIMESERIESSAMPLINGPROFILETABLE:Dem_Cfg_TimeSeriesSamplingProfileTable|USERDEFINEDORIGINTABLE:Dem_Cfg_UserDefinedOriginTable'"!][!//
[!LOOP "text:split($_pcEq2Pairs3, '|')"!][!//
  [!IF ". != ''"!][!CALL "Dem_IsDefEq2", "mode"="$mode", "upper"="concat(substring-before(., ':'), 'OFPCCONFIG')", "isdef"="'true'", "eq2"="substring-after(., ':')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!/* =========================================================================
 * Emit ALL GLOBAL CONSTANT MACROS for Dem_Lcfg.h
 * ========================================================================= */!][!//
[!MACRO "Dem_EmitCslConstantMacros"!][!//
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  Dem_CfgPCDataSwitches  Dem_Cfg Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!CALL "Dem_EmitSwitchesAndHasCore", "mode"="'SW'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCMinNumericValueDefines  Dem_Cfg Min Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the minimum value in numerical based data.
  \{
*/ 
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_ENABLECONDITIONGROUPCOUNTER'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_ENABLECONDITIONGROUPSTATE'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_EVENTCYCLESTATUS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_EVENTDATACOMMITNUMBER'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_MEMORYCURRENTCOUNT'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_MEMORYSTATUS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_MIRRORDATA'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_REQUESTEDEVENTINDICATORBITS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MIN_STORAGECONDITIONGROUPCOUNTER'", "value"="'0u'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCMaxNumericValueDefines  Dem_Cfg Max Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the maximum value in numerical based data.
  \{
*/ 
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_ENABLECONDITIONGROUPCOUNTER'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_ENABLECONDITIONGROUPSTATE'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_EVENTCYCLESTATUS'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_EVENTDATACOMMITNUMBER'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_MEMORYCURRENTCOUNT'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_MEMORYSTATUS'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_MIRRORDATA'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_REQUESTEDEVENTINDICATORBITS'", "value"="'4294967295u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_STORAGECONDITIONGROUPCOUNTER'", "value"="'255u'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCNoReferenceDefines  Dem_Cfg No Reference Defines (PRE_COMPILE)
  \brief  These defines are used to indicate unused indexes in data relations.
  \{
*/ 
[!VAR "_noRefs" = "'DEM_CFG_NO_DATAELEMENTTABLECOL2ELMTINDENDIDXOFDATACOLLECTIONTABLE|DEM_CFG_NO_DATAELEMENTTABLECOL2ELMTINDSTARTIDXOFDATACOLLECTIONTABLE|DEM_CFG_NO_EVENTTABLE_EREC2EVENTIDINDENDIDXOFDATACOLLECTIONTABLE|DEM_CFG_NO_EVENTTABLE_EREC2EVENTIDINDSTARTIDXOFDATACOLLECTIONTABLE|DEM_CFG_NO_J1939NODEIDINDENDIDXOFDTCTABLE|DEM_CFG_NO_J1939NODEIDINDSTARTIDXOFDTCTABLE|DEM_CFG_NO_ENABLECONDITIONGROUPTABLEINDENDIDXOFENABLECONDITIONTABLE|DEM_CFG_NO_ENABLECONDITIONGROUPTABLEINDSTARTIDXOFENABLECONDITIONTABLE|DEM_CFG_NO_INITMONITORFOREVENTIDXOFEVENTPRECOMPILEDATATABLE|DEM_CFG_NO_MULTIEVENTTRIGGERINGSLAVEEVENTSTABLEENDIDXOFEVENTPRECOMPILEDATATABLE|DEM_CFG_NO_MULTIEVENTTRIGGERINGSLAVEEVENTSTABLESTARTIDXOFEVENTPRECOMPILEDATATABLE|DEM_CFG_NO_CUSTOMTIMESERIESFREEZEFRAMETABLEIDXOFEVENTTABLE|DEM_CFG_NO_DTRTABLEINDENDIDXOFEVENTTABLE|DEM_CFG_NO_DTRTABLEINDSTARTIDXOFEVENTTABLE|DEM_CFG_NO_EVENTINDICATORDATAIDXOFEVENTTABLE|DEM_CFG_NO_FREEZEFRAMENUMTABLEENDIDXOFEVENTTABLE|DEM_CFG_NO_FREEZEFRAMENUMTABLESTARTIDXOFEVENTTABLE|DEM_CFG_NO_TIMESERIESINDIRECTIONTABLEENDIDXOFEVENTTABLE|DEM_CFG_NO_TIMESERIESINDIRECTIONTABLESTARTIDXOFEVENTTABLE|DEM_CFG_NO_DATACOLLECTIONTABLEEREC2COLLINDENDIDXOFEXTENDEDDATARECORDTABLE|DEM_CFG_NO_DATACOLLECTIONTABLEEREC2COLLINDSTARTIDXOFEXTENDEDDATARECORDTABLE|DEM_CFG_NO_DATACOLLECTIONTABLEEDR2COLLINDENDIDXOFEXTENDEDDATATABLE|DEM_CFG_NO_DATACOLLECTIONTABLEEDR2COLLINDSTARTIDXOFEXTENDEDDATATABLE|DEM_CFG_NO_DATACOLLECTIONTABLEFFM2COLLINDENDIDXOFFREEZEFRAMETABLE|DEM_CFG_NO_DATACOLLECTIONTABLEFFM2COLLINDSTARTIDXOFFREEZEFRAMETABLE|DEM_CFG_NO_POWERTRAINTIMESERIESUDSSIZETABLEENDIDXOFFREEZEFRAMETABLE|DEM_CFG_NO_POWERTRAINTIMESERIESUDSSIZETABLESTARTIDXOFFREEZEFRAMETABLE|DEM_CFG_NO_DATACOLLECTIONTABLEJ19392COLLINDENDIDXOFGENERALJ1939TABLE|DEM_CFG_NO_DATACOLLECTIONTABLEJ19392COLLINDSTARTIDXOFGENERALJ1939TABLE|DEM_CFG_NO_CALIBRATIONOBDDTCTABLEIDXOFOBDCALIBTABLE|DEM_CFG_NO_DATACOLLECTIONTABLEPID2COLLINDENDIDXOFPIDTABLE|DEM_CFG_NO_DATACOLLECTIONTABLEPID2COLLINDSTARTIDXOFPIDTABLE|DEM_CFG_NO_SAMPLINGPROFILEDIDINFOTABLEENDIDXOFSAMPLINGPROFILEDIDINFOINDIRECTIONTABLE|DEM_CFG_NO_SAMPLINGPROFILEDIDINFOTABLESTARTIDXOFSAMPLINGPROFILEDIDINFOINDIRECTIONTABLE|DEM_CFG_NO_EVENTPRECOMPILEDATATABLEINDENDIDXOFSATELLITEINFO|DEM_CFG_NO_EVENTPRECOMPILEDATATABLEINDSTARTIDXOFSATELLITEINFO|DEM_CFG_NO_DEBOUNCEHIRESTABLEENDIDXOFSATELLITETIMEDEBOUNCEINFO|DEM_CFG_NO_DEBOUNCEHIRESTABLESTARTIDXOFSATELLITETIMEDEBOUNCEINFO|DEM_CFG_NO_DEBOUNCELORESTABLEENDIDXOFSATELLITETIMEDEBOUNCEINFO|DEM_CFG_NO_DEBOUNCELORESTABLESTARTIDXOFSATELLITETIMEDEBOUNCEINFO|DEM_CFG_NO_STORAGECONDITIONGROUPTABLEINDENDIDXOFSTORAGECONDITIONTABLE|DEM_CFG_NO_STORAGECONDITIONGROUPTABLEINDSTARTIDXOFSTORAGECONDITIONTABLE|DEM_CFG_NO_MEMORYINFOTABLEIDXOFUSERDEFINEDORIGINTABLE'"!][!//
[!LOOP "text:split($_noRefs, '|')"!][!//
[!CALL "Dem_Define", "name"=".", "value"="'255u'"!][!//
[!ENDLOOP!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCEnumExistsDefines  Dem_Cfg Enum Exists Defines (PRE_COMPILE)
  \brief  These defines can be used to deactivate enumeration based code sequences if the enumeration value does not exist in the configuration data.
  \{
*/ 
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_EXISTS_DEM_CFG_DEBOUNCETYPE_COUNTER_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "cond"="contains($g_DebCol_Algo, 'DEM_CFG_DEBOUNCETYPE_COUNTER')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_EXISTS_DEM_CFG_DEBOUNCETYPE_TIMER_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "cond"="contains($g_DebCol_Algo, 'DEM_CFG_DEBOUNCETYPE_TIMER')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_EXISTS_DEM_CFG_DEBOUNCETYPE_EXTERNAL_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "cond"="contains($g_DebCol_Algo, 'DEM_CFG_DEBOUNCETYPE_EXTERNAL')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_EXISTS_DEM_CFG_DEBOUNCETYPE_INVALID_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "cond"="contains($g_DebCol_Algo, 'DEM_CFG_DEBOUNCETYPE_INVALID')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_EXISTS_DEM_EVENT_KIND_BSW_EVENTKINDOFEVENTPRECOMPILEDATATABLE'", "cond"="contains($g_EvCol_Kind, 'DEM_CFG_DEM_EVENT_KIND_BSW')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_EXISTS_DEM_EVENT_KIND_SWC_EVENTKINDOFEVENTPRECOMPILEDATATABLE'", "cond"="contains($g_EvCol_Kind, 'DEM_CFG_DEM_EVENT_KIND_SWC')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_EXISTS_DEM_EVENT_SIGNIFICANCE_OCCURRENCE_EVENTSIGNIFICANCEOFEVENTPRECOMPILEDATATABLE'", "cond"="contains($g_EvCol_Sig, 'DEM_CFG_DEM_EVENT_SIGNIFICANCE_OCCURRENCE')"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_EXISTS_DEM_EVENT_SIGNIFICANCE_FAULT_EVENTSIGNIFICANCEOFEVENTPRECOMPILEDATATABLE'", "cond"="contains($g_EvCol_Sig, 'DEM_CFG_DEM_EVENT_SIGNIFICANCE_FAULT')"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCEnumDefines  Dem_Cfg Enum Defines (PRE_COMPILE)
  \brief  These defines are the enumeration values of enumeration based CONST and VAR data.
  \{
*/ 
[!CALL "Dem_Define", "name"="'DEM_CFG_DEM_CFG_DEBOUNCETYPE_COUNTER_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "value"="'0x00u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEM_CFG_DEBOUNCETYPE_TIMER_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "value"="'0x01u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEM_CFG_DEBOUNCETYPE_EXTERNAL_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "value"="'0x02u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEM_CFG_DEBOUNCETYPE_INVALID_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE'", "value"="'0x03u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEM_EVENT_KIND_BSW_EVENTKINDOFEVENTPRECOMPILEDATATABLE'", "value"="'0x00u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEM_EVENT_KIND_SWC_EVENTKINDOFEVENTPRECOMPILEDATATABLE'", "value"="'0x01u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEM_EVENT_SIGNIFICANCE_OCCURRENCE_EVENTSIGNIFICANCEOFEVENTPRECOMPILEDATATABLE'", "value"="'0x00u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEM_EVENT_SIGNIFICANCE_FAULT_EVENTSIGNIFICANCEOFEVENTPRECOMPILEDATATABLE'", "value"="'0x01u'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCMaskedBitDefines  Dem_Cfg Masked Bit Defines (PRE_COMPILE)
  \brief  These defines are masks to extract packed boolean data.
  \{
*/ 
[!CALL "Dem_Define", "name"="'DEM_CFG_DEBOUNCECONTINUOUSOFDEBOUNCETABLE_MASK'", "value"="'0x08u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_EVENTDEBOUNCEBEHAVIOROFDEBOUNCETABLE_MASK'", "value"="'0x04u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_JUMPDOWNOFDEBOUNCETABLE_MASK'", "value"="'0x02u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_JUMPUPOFDEBOUNCETABLE_MASK'", "value"="'0x01u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_AGINGALLOWEDOFEVENTPRECOMPILEDATATABLE_MASK'", "value"="'0x04u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEBOUNCECOUNTERSTORAGEOFEVENTPRECOMPILEDATATABLE_MASK'", "value"="'0x02u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_EVENTLATCHTFOFEVENTPRECOMPILEDATATABLE_MASK'", "value"="'0x01u'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCIsReducedToDefineDefines  Dem_Cfg Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
[!CALL "Dem_EmitAllIsDefEq2", "mode"="'ISDEF'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCEqualsAlwaysToDefines  Dem_Cfg Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/ 
[!CALL "Dem_EmitAllIsDefEq2", "mode"="'EQ2'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCSymbolicNonDereferenciateablePointers  Dem_Cfg Symbolic Non Dereferenciateable Pointers (PRE_COMPILE)
  \brief  Symbolic pointers to non dereferenciateable data are defined as NULL_PTR.
  \{
*/ 
[!VAR "_nullPtrs" = "'AgingData|CalibrationObdDtcTable|CallbackClearEventAllowed|CallbackDtcStatusChanged|CallbackGetFdc|CallbackJ1939DtcStatusChanged|ClearDtcNotificationFinishTable|ClearDtcNotificationStartTable|CustomTimeSeriesFreezeFrameTable|CustomTriggerEntryIndexToNvBlockIndex|CustomTriggerEntryPtr|CycleCounterData|DataCollectionTableJ19392CollInd|DataCollectionTablePid2CollInd|DebounceData|DebounceHiResTable|DebounceLoResTable|DtcGroupMask|DtrData|DtrStatus|DtrTable|DtrTableInd|EventAvailableData|EventCycleStatus|EventDataChanged|EventStatusChanged|EventTable_ERec2EventIdInd|FreezeFrameData|GeneralJ1939Table|InitMonListForFunc|InitMonitorsForFunc|J1939EventIdsWithRatioTable|J1939NodeId|J1939NodeIdInd|J1939NodeIndicatorAvailability|J1939SpnsInExpandedFreezeFrameTable|MidTable|MirrorData|MultiEventTriggeringSlaveEventsTable|ObdCalibTable|ObdIumprData|ObdIumprUpdatePending|PermanentData|PidTable|PowerTrainTimeSeriesUdsSizeTable|Prestorage|PrestorageIndex|RatioIdTable|RingBuffer|SamplingProfileDidInfoIndirectionTable|SamplingProfileDidInfoTable|SatelliteTimeDebounceInfo|SpnToEventsWithRatioTable|StartIdx500miDenRatioTable|StorageConditionFulfilled|StorageConditionGroupCounter|StorageConditionGroupTable|StorageConditionGroupTableInd|StorageConditionInitTable|StorageConditionTable|SupportedMidsTable|TimeSeriesEntryIndexToNvBlockIndex|TimeSeriesEntryTable|TimeSeriesFreezeFrameTable|TimeSeriesIndirectionTable|TimeSeriesSamplingProfileTable|UserDefinedOriginTable'"!][!//
[!LOOP "text:split($_nullPtrs, '|')"!][!//
[!CALL "Dem_Define", "name"="concat('Dem_Cfg_', .)", "value"="concat('((Dem_Cfg_', ., 'PtrType)(NULL_PTR))')"!][!//
[!ENDLOOP!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCSymbolicInitializationPointers  Dem_Cfg Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
[!CALL "Dem_Define", "name"="'Dem_Config_Ptr'", "value"="'NULL_PTR'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCInitializationSymbols  Dem_Cfg Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
[!CALL "Dem_Define", "name"="'Dem_Config'", "value"="'NULL_PTR'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCGeneral  Dem_Cfg General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
[!CALL "Dem_Define", "name"="'DEM_CFG_CHECK_INIT_POINTER'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_FINAL_MAGIC_NUMBER'", "value"="'0x361Eu'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_INDIVIDUAL_POSTBUILD'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_INIT_DATA'", "value"="'DEM_CONST'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_INIT_DATA_HASH_CODE'", "value"="'-504453132'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_USE_ECUM_BSW_ERROR_HOOK'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_USE_INIT_POINTER'", "value"="'STD_OFF'"!][!//
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  Dem_CfgLTDataSwitches  Dem_Cfg Data Switches  (LINK)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!CALL "Dem_Define", "name"="'DEM_LTCONFIG'", "value"="'STD_OFF'"!][!//
/** 
  \}
*/ 

/*********************************************************************************************************************/
[!/* DemGen Constant Macros (Cycles, Global settings, Indicators, Events, NV, MemoryIds, Clients) */!][!//
[!VAR "_cyi" = "num:i(0)"!][!//
[!LOOP "text:split($g_CycleNames, '~')"!][!//
  [!IF ". != ''"!][!//
[!CALL "Dem_Define", "name"="concat('DemConf_DemOperationCycle_', .)", "value"="concat($_cyi, 'u')"!][!//
    [!VAR "_cyi" = "num:i($_cyi + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_CYCLE_COUNT'", "value"="concat($g_CycleCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_OBD_DRIVING_CYCLE_ID'", "value"="concat($g_GlobalObdDcyId, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_WARMUP_CYCLE_ID'", "value"="concat($g_GlobalWucId, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_CLEAR_EVENTS_WITHOUT_DTC_EVENT_MEMORY_ID'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBALCBKCONTROLDTCSETTING_FUNC'", "value"="'NULL_PTR'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBALCBKDATA_FUNC'", "value"="'NULL_PTR'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBALCBKSTATUS_FUNC'", "value"="'NULL_PTR'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBALTRIGGERONMONITORSTATUS_FUNC'", "value"="'NULL_PTR'"!][!//
[!IF "string($g_ClearDtcRuntimeLimitExists) = 'true' or string($g_ClearDtcRuntimeLimitExists) = 'True'"!][!VAR "_clrLimitVal" = "$g_ClearDtcRuntimeLimit"!][!ELSE!][!VAR "_clrLimitVal" = "$g_TotalEventCount"!][!ENDIF!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_CLEAR_DTC_RUNTIME_LIMIT'", "value"="concat($_clrLimitVal, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_CUSTOM_TRIGGERED_SNAPSHOTS_SIZE'", "value"="concat($g_SumCustomTrigMax, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_DEBOUNCE_STORAGE_EVENT_COUNT'", "value"="concat($g_DebounceStorageCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_DTC_FORMAT'", "value"="$g_TypeOfDTCSupported"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_FREEZEFRAME_SIZE'", "value"="concat($g_MaxObdFF, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_J1939_READING_DTC_RUNTIME_LIMIT'", "value"="concat($g_TotalEventCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_MIRROR_SIZE'", "value"="concat($g_MaxMirror, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_NV_STORAGE_LIMIT'", "value"="concat($g_ImmediateNvLimit, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PERMANENT_SIZE'", "value"="concat($g_MaxPermanent, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PRESTORED_FF_SIZE'", "value"="concat($g_MaxPrestoredFF, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PRIMARY_SIZE'", "value"="concat($g_PrimaryMemSize, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_TASK_MS'", "value"="concat($g_TaskMs, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_TIMESERIES_SNAPSHOTS_SIZE'", "value"="concat($g_SumTimeSeriesMax, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_J1939_NODE_INVALID'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_16BIT_ARRAY_SIZE'", "value"="concat($g_Max16BitArray, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_32BIT_ARRAY_SIZE'", "value"="concat($g_Max32BitArray, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_PERMANENT_CHRONOLOGY'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OEMCBKGETCURRENTODOMETER_FUNC'", "value"="'NULL_PTR'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OEMCBKGETEXTERNALTESTERSTATUS_FUNC'", "value"="'NULL_PTR'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_RATIOINDEX_INVALID'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_SIZEOF_MAX_DATA_VALUE_TYPE'", "value"="concat($g_MaxDataValueBytes, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_TASK_TIME'", "value"="concat($g_TaskMs, '.0')"!][!//
[!CALL "Dem_Define", "name"="'DEM_G_GLOBAL_PRESTORED_EVENT_COUNT'", "value"="concat($g_PrestoredEventCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_G_MAX_NUMBER_J1939_NODES'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_G_NUMBER_OF_EVENTS'", "value"="concat($g_TotalEventCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_G_NUMBER_OF_RATIO_IDS'", "value"="'0u'"!][!//
[!LOOP "text:split($g_IndicatorNames, '|')"!][!//
  [!IF ". != ''"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_IndicatorIdMap", "key"=".", "default"="'0'"!][!//
[!CALL "Dem_Define", "name"="concat('DemConf_DemIndicator_', .)", "value"="concat($g_Ret, 'u')"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_INDICATOR_COUNT'", "value"="concat($g_IndicatorCount, 'u')"!][!//
[!VAR "_numExtRecId" = "num:i(0)"!][!//
[!VAR "_extRecHexList" = "''"!][!//
[!LOOP "text:split($g_ExtDataRecNums, '~')"!][!//
  [!IF ". != ''"!][!//
    [!VAR "_numExtRecId" = "num:i($_numExtRecId + 1)"!][!//
    [!IF "$_numExtRecId > 1"!][!VAR "_extRecHexList" = "concat($_extRecHexList, ', ')"!][!ENDIF!][!//
    [!VAR "_extRecHexList" = "concat($_extRecHexList, '0x', text:toupper(substring-after(num:inttohex(num:i(.), 2), '0x')), 'u')"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_numExtRecId > 0"!][!//
[!CALL "Dem_Define", "name"="'DEM_DCM_NUM_EXTDATA_RECID'", "value"="concat($_numExtRecId, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_DCM_LST_EXTDATA_RECID'", "value"="$_extRecHexList"!][!//
[!ENDIF!][!//
[!LOOP "text:split($g_EventAlphaNames, '|')"!][!//
  [!IF ". != ''"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_EventIdMap", "key"=".", "default"="'0'"!][!//
[!CALL "Dem_Define", "name"="concat('DemConf_DemEventParameter_', .)", "value"="concat($g_Ret, 'u')"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_HAVEITER_DEBOUNCEHIRES'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_HAVEITER_DEBOUNCELORES'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_HAVEITER_EVENTOBDDID'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_HAVEITER_EVENTSPN'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_HAVEITER_OBDFIMFID'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_HAVEITER_OBDRATIOID'", "value"="'STD_OFF'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_EVENTINDICATORATTRIBUTEBITFIELDBLOCKSIZE'", "value"="'8u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_EVENTINDICATORATTRIBUTEBITFIELDSIZE'", "value"="concat($g_IndAttrBitFieldBits, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_FAILEDCYCLECOUNTER_INDEX_INVALID'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_FAULTPENDINGCOUNTER_INDEX_INVALID'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_DTC_COUNT'", "value"="concat($g_DtcCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_INTERNAL_EVENT_FIRST'", "value"="concat($g_GlobalInternalFirst, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_INTERNAL_EVENT_LAST'", "value"="concat($g_GlobalInternalLast, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_MIRROR_FIRST'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_MIRROR_LAST'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PERMANENT_FIRST'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PERMANENT_LAST'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PRIMARY_FIRST'", "value"="concat($g_GlobalPrimaryFirst, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PRIMARY_LAST'", "value"="concat($g_GlobalPrimaryLast, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAXFDCSINCELASTCLEAR_INDEX_INVALID'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MONITOR_ACTIVITY_RATIO_INDEX_INVALID'", "value"="'65535u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_PTO_TIMER_INDEX_INVALID'", "value"="'65535u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_REQUESTEDEVENTINDICATORSSBLOCKSIZE'", "value"="'32u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DEBOUNCE_LO_RES_TIMER_VALUE'", "value"="concat($g_DebounceLoResTicks, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_TIMESERIES_MAX_NUMBER_OF_SERIES'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_TIMESERIES_MAX_NUMBER_OF_SETS'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_TIMESERIES_NUMBER_OF_SAMPLING_PROFILES'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_STORAGE_COND_COUNT'", "value"="concat($g_StoCondCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PARTITION_COUNT'", "value"="concat($g_SatCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MASTER_APPLICATION_ID'", "value"="node:when($g_MasterPartition = 'Invalid_OsApplication', 'INVALID_OSAPPLICATION', $g_MasterPartition)"!][!//
[!VAR "_si" = "num:i(0)"!][!//
[!LOOP "text:split($g_SatNames, '|')"!][!//
  [!IF ". != ''"!][!//
[!CALL "Dem_Define", "name"="concat('DEM_SATELLITEINFO_', .)", "value"="concat('0x', text:toupper(substring-after(num:inttohex($_si, 2), '0x')), 'u')"!][!//
    [!VAR "_si" = "num:i($_si + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_OBD_IIFFRAW_SIZE'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_OBD_IIFFUDS_SIZE'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_A2L_MAX_NUMBER_PRIMEM_SNAPSHOTS'", "value"="concat($g_PrimaryNumSrecs, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_A2L_MAX_SIZE_PRIMEM_SNAPSHOTS'", "value"="concat($g_PrimaryMaxSrecSize, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_A2L_NUMBER_OF_EVENTS'", "value"="concat($g_TotalEventCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_A2L_NUMBER_OF_MIL_GROUPS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_A2L_MAX_SIZE_STDENV_RECORD'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_ENTRYINDEX_INVALID'", "value"="'0xFFFFFFFFu'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_ENTRY_PRIMARY_START_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_EVENTAVAILABLEDATATYPE_SIZE'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_NV_BLOCK_COUNT'", "value"="concat($g_NvTotalCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_PROCESSORWORDS_PER_REPORTEDEVENTSTYPE'", "value"="concat($g_ReportedEventsWords, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_INVALID_NVBLOCK_INDEX'", "value"="concat($g_NvTotalCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_J1939_EXP_FF_SIZE'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_J1939_FF_SIZE'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_AGED_DTCS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_AGING_DTCS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_CONFIGURABLE_DTRS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_EVENTS_WITH_PTO_TIMER'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_FAILED_CYCLE_DTCS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_FAULT_PENDING_DTCS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_MAX_FDC_SLC_DTCS'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_OF_EVENTS_WITH_MAR'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_OF_MAN_TO_BE_INCREMENTED_ENTRIES'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUMBER_OF_STORED_MONITOR_ACTIVITY_RATIO'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUM_EXT_RECORDS'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUM_OBDFREEZEFRAME'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUM_SNAPSHOTS'", "value"="concat($g_PrimaryNumSrecs, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_SAMPLES_CUSTOM_TRIGGERED_TIMESERIESSNAPSHOT'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_SIZE_CUSTOM_TRIGGERED_RECORD'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_SIZE_EXT_RECORD'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_SIZE_GLOBAL_SNAPSHOT'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_SIZE_OBDFREEZEFRAME'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_SIZE_OVERFLOWINDICATOR'", "value"="concat($g_AdminOverflowCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_SIZE_SNAPSHOT'", "value"="concat($g_PrimaryMaxSrecSize, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_SIZE_WWHFREEZEFRAME'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MEMORYENTRY_HANDLE_READOUTBUFFER'", "value"="concat($g_PrimaryMemSize, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NUMBER_OF_SUBEVENT_DATA_READOUTBUFFERS'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NVBLOCKINDEX_MAX'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NVBLOCK_ADMIN_INDEX'", "value"="concat($g_NvAdminBlockIdx, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NVBLOCK_PRIMARY_INDEX'", "value"="concat($g_NvFirstPrimaryIdx, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NVBLOCK_STATUS_INDEX'", "value"="concat($g_NvStatusBlockIdx, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_PROCESSEDCOMBINEDDTCGROUP_SIZE'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDACCELERATORPEDALINFORMATION_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDAMBIENTPRESSURE_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDAMBIENTTEMPERATURE_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDDISTANCEINFORMATION_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDENGINERUNTIMESECONDS_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDENGINERUNTIME_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDENGINESPEED_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDENGINETEMPERATURE_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDPROGRAMMINGEVENT_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_OBDVEHICLESPEED_INDEX'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MEMORYID_PRIMARY'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MEMORYID_PERMANENT'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_FIRST_MEMORYID_TIMESERIES'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUM_TIMESERIES_MEMORIES'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_FIRST_MEMORYID_CUSTOMTRIGGER'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUM_CUSTOMTRIGGER_MEMORIES'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MEMORYID_INVALID'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MAX_NUM_USER_DEFINED_MEMORIES'", "value"="concat($g_UserDefinedMemCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MEMORY_FF_RECNUM_CALCULATED'", "value"="'0u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MEMORY_FF_RECNUM_CONFIGURED'", "value"="'1u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MEMORY_FF_RECNUM_CALCULATED_FIFO'", "value"="'2u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_MEMORY_FF_RECNUM_INVALID'", "value"="'3u'"!][!//
[!IF "string($g_DcmSupport) = 'true' or string($g_DcmSupport) = 'True'"!][!//
[!CALL "Dem_Define", "name"="'DemConf_DemEnableCondition___Internal_ControlDtcSetting'", "value"="'0u'"!][!//
[!ENDIF!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_ENABLE_COND_COUNT'", "value"="concat($g_EnableCondAllCount, 'u')"!][!//
[!VAR "_cliI" = "num:i(0)"!][!//
[!SELECT "as:modconf('Dem')[1]"!][!//
[!IF "node:exists(DemGeneral/DemClient)"!][!//
  [!LOOP "node:order(DemGeneral/DemClient/*)"!][!//
[!CALL "Dem_Define", "name"="concat('DemConf_DemClient_', node:name(.))", "value"="concat($_cliI, 'u')"!][!//
    [!VAR "_cliI" = "num:i($_cliI + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_CLEARDTC_INVALID'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_DTCSELECTOR_INVALID'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_FILTER_INVALID'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_FREEZEFRAMEITERATOR_INVALID'", "value"="'255u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_GLOBAL_CLIENT_COUNT'", "value"="concat($g_ClientCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NMNODEID_INVALID'", "value"="'65535u'"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NUMBER_OF_CLEARDTCS'", "value"="concat($g_ClientCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NUMBER_OF_DTCSELECTORS'", "value"="concat($g_ClientCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NUMBER_OF_FILTER'", "value"="concat($g_ClientCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NUMBER_OF_FREEZEFRAMEITERATORS'", "value"="concat($g_ClientCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_NUMBER_OF_READOUTBUFFERS'", "value"="concat($g_ClientCount, 'u')"!][!//
[!CALL "Dem_Define", "name"="'DEM_CFG_READOUTBUFFER_INVALID'", "value"="'255u'"!][!//
[!ENDMACRO!][!//
[!//
[!/* =========================================================================
 * Emit ALL GLOBAL FUNCTION MACROS for Dem_Lcfg.h
 * ========================================================================= */!][!//
[!MACRO "Dem_EmitCslFunctionMacros"!][!//
/**********************************************************************************************************************
  GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  Dem_CfgPCGetConstantDuplicatedRootDataMacros  Dem_Cfg Get Constant Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated by constance root data elements.
  \{
*/ 
#define Dem_Cfg_GetAdminDataOfPCConfig()                                                            (&(Dem_Cfg_AdminData))
#define Dem_Cfg_GetAgingDataOfPCConfig()                                                            (&(Dem_Cfg_AgingData))
#define Dem_Cfg_GetCalibrationObdDtcTableOfPCConfig()                                               Dem_Cfg_CalibrationObdDtcTable
#define Dem_Cfg_GetCallbackClearEventAllowedOfPCConfig()                                            Dem_Cfg_CallbackClearEventAllowed
#define Dem_Cfg_GetCallbackDtcStatusChangedOfPCConfig()                                             Dem_Cfg_CallbackDtcStatusChanged
#define Dem_Cfg_GetCallbackGetFdcOfPCConfig()                                                       Dem_Cfg_CallbackGetFdc
#define Dem_Cfg_GetCallbackJ1939DtcStatusChangedOfPCConfig()                                        Dem_Cfg_CallbackJ1939DtcStatusChanged
#define Dem_Cfg_GetClearDTCTableOfPCConfig()                                                        Dem_Cfg_ClearDTCTable
#define Dem_Cfg_GetClearDtcNotificationFinishTableOfPCConfig()                                      Dem_Cfg_ClearDtcNotificationFinishTable
#define Dem_Cfg_GetClearDtcNotificationStartTableOfPCConfig()                                       Dem_Cfg_ClearDtcNotificationStartTable
#define Dem_Cfg_GetClientTableOfPCConfig()                                                          Dem_Cfg_ClientTable
#define Dem_Cfg_GetCommitBufferOfPCConfig()                                                         (&(Dem_Cfg_CommitBuffer))
#define Dem_Cfg_GetConfigurationIdOfPCConfig()                                                      [!"$g_CslConfigurationId"!]
#define Dem_Cfg_GetCustomTimeSeriesFreezeFrameTableOfPCConfig()                                     Dem_Cfg_CustomTimeSeriesFreezeFrameTable
#define Dem_Cfg_GetCustomTriggerEntryIndexToNvBlockIndexOfPCConfig()                                Dem_Cfg_CustomTriggerEntryIndexToNvBlockIndex
#define Dem_Cfg_GetCustomTriggerEntryPtrOfPCConfig()                                                Dem_Cfg_CustomTriggerEntryPtr
#define Dem_Cfg_GetCycleCounterDataOfPCConfig()                                                     (&(Dem_Cfg_CycleCounterData))
#define Dem_Cfg_GetCycleIdTableOfPCConfig()                                                         Dem_Cfg_CycleIdTable
#define Dem_Cfg_GetDTCSelectorTableOfPCConfig()                                                     Dem_Cfg_DTCSelectorTable
#define Dem_Cfg_GetDTCStatusAvailabilityMaskInVariantOfPCConfig()                                   [!"$g_DtcStatusAvailabilityMaskHex"!]
#define Dem_Cfg_GetDataCollectionTableEdr2CollIndOfPCConfig()                                       Dem_Cfg_DataCollectionTableEdr2CollInd
#define Dem_Cfg_GetDataCollectionTableErec2CollIndOfPCConfig()                                      Dem_Cfg_DataCollectionTableErec2CollInd
#define Dem_Cfg_GetDataCollectionTableFfm2CollIndOfPCConfig()                                       Dem_Cfg_DataCollectionTableFfm2CollInd
#define Dem_Cfg_GetDataCollectionTableJ19392CollIndOfPCConfig()                                     Dem_Cfg_DataCollectionTableJ19392CollInd
#define Dem_Cfg_GetDataCollectionTableOfPCConfig()                                                  Dem_Cfg_DataCollectionTable
#define Dem_Cfg_GetDataCollectionTablePid2CollIndOfPCConfig()                                       Dem_Cfg_DataCollectionTablePid2CollInd
#define Dem_Cfg_GetDataElementTableCol2ElmtIndOfPCConfig()                                          Dem_Cfg_DataElementTableCol2ElmtInd
#define Dem_Cfg_GetDataElementTableOfPCConfig()                                                     Dem_Cfg_DataElementTable
#define Dem_Cfg_GetDebounceDataOfPCConfig()                                                         (&(Dem_Cfg_DebounceData))
#define Dem_Cfg_GetDebounceHiResTableOfPCConfig()                                                   Dem_Cfg_DebounceHiResTable
#define Dem_Cfg_GetDebounceIndexTableOfPCConfig()                                                   Dem_Cfg_DebounceIndexTable
#define Dem_Cfg_GetDebounceLoResTableOfPCConfig()                                                   Dem_Cfg_DebounceLoResTable
#define Dem_Cfg_GetDebounceTableOfPCConfig()                                                        Dem_Cfg_DebounceTable
#define Dem_Cfg_GetDtcCalibTableOfPCConfig()                                                        Dem_Cfg_DtcCalibTable
#define Dem_Cfg_GetDtcFunctionalUnitTableOfPCConfig()                                               Dem_Cfg_DtcFunctionalUnitTable
#define Dem_Cfg_GetDtcGroupMaskOfPCConfig()                                                         Dem_Cfg_DtcGroupMask
#define Dem_Cfg_GetDtcTableOfPCConfig()                                                             Dem_Cfg_DtcTable
#define Dem_Cfg_GetDtrDataOfPCConfig()                                                              (&(Dem_Cfg_DtrData))
#define Dem_Cfg_GetDtrStatusOfPCConfig()                                                            Dem_Cfg_DtrStatus
#define Dem_Cfg_GetDtrTableIndOfPCConfig()                                                          Dem_Cfg_DtrTableInd
#define Dem_Cfg_GetDtrTableOfPCConfig()                                                             Dem_Cfg_DtrTable
#define Dem_Cfg_GetEnableConditionFulfilledOfPCConfig()                                             Dem_Cfg_EnableConditionFulfilled
#define Dem_Cfg_GetEnableConditionGroupCounterOfPCConfig()                                          Dem_Cfg_EnableConditionGroupCounter
#define Dem_Cfg_GetEnableConditionGroupStateOfPCConfig()                                            Dem_Cfg_EnableConditionGroupState
#define Dem_Cfg_GetEnableConditionGroupTableIndOfPCConfig()                                         Dem_Cfg_EnableConditionGroupTableInd
#define Dem_Cfg_GetEnableConditionGroupTableOfPCConfig()                                            Dem_Cfg_EnableConditionGroupTable
#define Dem_Cfg_GetEnableConditionInitTableOfPCConfig()                                             Dem_Cfg_EnableConditionInitTable
#define Dem_Cfg_GetEnableConditionTableOfPCConfig()                                                 Dem_Cfg_EnableConditionTable
#define Dem_Cfg_GetEventAvailableDataOfPCConfig()                                                   (&(Dem_Cfg_EventAvailableData))
#define Dem_Cfg_GetEventAvailableDefaultOfPCConfig()                                                Dem_Cfg_EventAvailableDefault
#define Dem_Cfg_GetEventAvailableInVariantOfPCConfig()                                              Dem_Cfg_EventAvailableInVariant
#define Dem_Cfg_GetEventCalibTableOfPCConfig()                                                      Dem_Cfg_EventCalibTable
#define Dem_Cfg_GetEventCycleStatusOfPCConfig()                                                     Dem_Cfg_EventCycleStatus
#define Dem_Cfg_GetEventDataChangedOfPCConfig()                                                     Dem_Cfg_EventDataChanged
#define Dem_Cfg_GetEventDataCommitNumberOfPCConfig()                                                Dem_Cfg_EventDataCommitNumber
#define Dem_Cfg_GetEventEntryIndexToNvBlockIndexOfPCConfig()                                        Dem_Cfg_EventEntryIndexToNvBlockIndex
#define Dem_Cfg_GetEventEntryPtrOfPCConfig()                                                        Dem_Cfg_EventEntryPtr
#define Dem_Cfg_GetEventIndicatorDataOfPCConfig()                                                   Dem_Cfg_EventIndicatorData
#define Dem_Cfg_GetEventInternalStatusOfPCConfig()                                                  Dem_Cfg_EventInternalStatus
#define Dem_Cfg_GetEventPrecompileDataTableIndOfPCConfig()                                          Dem_Cfg_EventPrecompileDataTableInd
#define Dem_Cfg_GetEventPrecompileDataTableOfPCConfig()                                             Dem_Cfg_EventPrecompileDataTable
#define Dem_Cfg_GetEventStatusChangedOfPCConfig()                                                   Dem_Cfg_EventStatusChanged
#define Dem_Cfg_GetEventTableOfPCConfig()                                                           Dem_Cfg_EventTable
#define Dem_Cfg_GetEventTable_ERec2EventIdIndOfPCConfig()                                           Dem_Cfg_EventTable_ERec2EventIdInd
#define Dem_Cfg_GetExtendedDataRecordIteratorTableOfPCConfig()                                      Dem_Cfg_ExtendedDataRecordIteratorTable
#define Dem_Cfg_GetExtendedDataRecordTableOfPCConfig()                                              Dem_Cfg_ExtendedDataRecordTable
#define Dem_Cfg_GetExtendedDataTableOfPCConfig()                                                    Dem_Cfg_ExtendedDataTable
#define Dem_Cfg_GetFilterInfoTableOfPCConfig()                                                      Dem_Cfg_FilterInfoTable
#define Dem_Cfg_GetFinalMagicNumberOfPCConfig(ConfigDataPtr)                                        0x361Eu
#define Dem_Cfg_GetFreezeFrameDataOfPCConfig()                                                      (&(Dem_Cfg_FreezeFrameData))
#define Dem_Cfg_GetFreezeFrameIteratorTableOfPCConfig()                                             Dem_Cfg_FreezeFrameIteratorTable
#define Dem_Cfg_GetFreezeFrameNumTableOfPCConfig()                                                  Dem_Cfg_FreezeFrameNumTable
#define Dem_Cfg_GetFreezeFrameTableOfPCConfig()                                                     Dem_Cfg_FreezeFrameTable
#define Dem_Cfg_GetGeneralJ1939TableOfPCConfig()                                                    Dem_Cfg_GeneralJ1939Table
#define Dem_Cfg_GetGeneralObdInputOfPCConfig()                                                      Dem_Cfg_GeneralObdInput
#define Dem_Cfg_GetGlobalObdRequirementsOfPCConfig()                                                1u
#define Dem_Cfg_GetGlobalSeverityMaskOfPCConfig()                                                   [!"$g_GlobalSeverityMaskHex"!]
#define Dem_Cfg_GetIndicatorAttributeTableOfPCConfig()                                              Dem_Cfg_IndicatorAttributeTable
#define Dem_Cfg_GetInitDataHashCodeOfPCConfig(ConfigDataPtr)                                        641320936
#define Dem_Cfg_GetInitMonListForFuncOfPCConfig()                                                   Dem_Cfg_InitMonListForFunc
#define Dem_Cfg_GetInitMonitorForEventOfPCConfig()                                                  Dem_Cfg_InitMonitorForEvent
#define Dem_Cfg_GetInitMonitorsForFuncOfPCConfig()                                                  Dem_Cfg_InitMonitorsForFunc
#define Dem_Cfg_GetJ1939EventIdsWithRatioTableOfPCConfig()                                          Dem_Cfg_J1939EventIdsWithRatioTable
#define Dem_Cfg_GetJ1939NodeIdIndOfPCConfig()                                                       Dem_Cfg_J1939NodeIdInd
#define Dem_Cfg_GetJ1939NodeIdOfPCConfig()                                                          Dem_Cfg_J1939NodeId
#define Dem_Cfg_GetJ1939NodeIndicatorAvailabilityOfPCConfig()                                       Dem_Cfg_J1939NodeIndicatorAvailability
#define Dem_Cfg_GetJ1939SpnsInExpandedFreezeFrameTableOfPCConfig()                                  Dem_Cfg_J1939SpnsInExpandedFreezeFrameTable
#define Dem_Cfg_GetMaxNumberEventEntryOBDFreezeFrameOfPCConfig()                                    [!"$g_MaxObdFF"!]u
#define Dem_Cfg_GetMemoryCurrentCountOfPCConfig()                                                   Dem_Cfg_MemoryCurrentCount
#define Dem_Cfg_GetMemoryEntryInitOfPCConfig()                                                      (&(Dem_Cfg_MemoryEntryInit))
#define Dem_Cfg_GetMemoryInfoTableOfPCConfig()                                                      Dem_Cfg_MemoryInfoTable
#define Dem_Cfg_GetMemoryStatusOfPCConfig()                                                         Dem_Cfg_MemoryStatus
#define Dem_Cfg_GetMidTableOfPCConfig()                                                             Dem_Cfg_MidTable
#define Dem_Cfg_GetMirrorDataOfPCConfig()                                                           (&(Dem_Cfg_MirrorData))
#define Dem_Cfg_GetMonitorActivityRatioTableOfPCConfig()                                            Dem_Cfg_MonitorActivityRatioTable
#define Dem_Cfg_GetMultiEventTriggeringSlaveEventsTableOfPCConfig()                                 Dem_Cfg_MultiEventTriggeringSlaveEventsTable
#define Dem_Cfg_GetNvBlockDataPtrOfPCConfig()                                                       Dem_Cfg_NvBlockDataPtr
#define Dem_Cfg_GetNvBlockDataSizeOfPCConfig()                                                      Dem_Cfg_NvBlockDataSize
#define Dem_Cfg_GetNvBlockIdOfPCConfig()                                                            Dem_Cfg_NvBlockId
#define Dem_Cfg_GetObdCalibTableOfPCConfig()                                                        Dem_Cfg_ObdCalibTable
#define Dem_Cfg_GetObdIumprDataOfPCConfig()                                                         (&(Dem_Cfg_ObdIumprData))
#define Dem_Cfg_GetObdIumprUpdatePendingOfPCConfig()                                                Dem_Cfg_ObdIumprUpdatePending
#define Dem_Cfg_GetPermanentDataOfPCConfig()                                                        (&(Dem_Cfg_PermanentData))
#define Dem_Cfg_GetPidTableOfPCConfig()                                                             Dem_Cfg_PidTable
#define Dem_Cfg_GetPowerTrainTimeSeriesUdsSizeTableOfPCConfig()                                     Dem_Cfg_PowerTrainTimeSeriesUdsSizeTable
#define Dem_Cfg_GetPrestorageIndexOfPCConfig()                                                      Dem_Cfg_PrestorageIndex
#define Dem_Cfg_GetPrestorageOfPCConfig()                                                           (&(Dem_Cfg_Prestorage))
#define Dem_Cfg_GetPrimaryChronologyOfPCConfig()                                                    Dem_Cfg_PrimaryChronology
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
#define Dem_Cfg_GetPrimaryEntry_[!"$_pi"!]OfPCConfig()                                                       (&(Dem_Cfg_PrimaryEntry_[!"$_pi"!]))
[!ENDFOR!][!//
#define Dem_Cfg_GetRatioIdTableOfPCConfig()                                                         Dem_Cfg_RatioIdTable
#define Dem_Cfg_GetReadoutBufferOfPCConfig()                                                        Dem_Cfg_ReadoutBuffer
#define Dem_Cfg_GetReportedEventsOfFilterOfPCConfig()                                               Dem_Cfg_ReportedEventsOfFilter
#define Dem_Cfg_GetRequestedEventIndicatorBitsOfPCConfig()                                          Dem_Cfg_RequestedEventIndicatorBits
#define Dem_Cfg_GetRequestedIndicatorAttributesOfPCConfig()                                         (&(Dem_Cfg_RequestedIndicatorAttributes))
#define Dem_Cfg_GetRingBufferOfPCConfig()                                                           (&(Dem_Cfg_RingBuffer))
#define Dem_Cfg_GetSamplingProfileDidInfoIndirectionTableOfPCConfig()                               Dem_Cfg_SamplingProfileDidInfoIndirectionTable
#define Dem_Cfg_GetSamplingProfileDidInfoTableOfPCConfig()                                          Dem_Cfg_SamplingProfileDidInfoTable
[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
#define Dem_Cfg_GetSatelliteInfo[!"."!]OfPCConfig()                                   (&(Dem_Cfg_SatelliteInfo[!"."!]))
[!ENDIF!][!//
[!ENDLOOP!][!//
#define Dem_Cfg_GetSatelliteInfoOfPCConfig()                                                        Dem_Cfg_SatelliteInfo
#define Dem_Cfg_GetSatelliteTimeDebounceInfoOfPCConfig()                                            Dem_Cfg_SatelliteTimeDebounceInfo
#define Dem_Cfg_GetSizeOfCalibrationObdDtcTableOfPCConfig()                                         0u
#define Dem_Cfg_GetSizeOfCallbackClearEventAllowedOfPCConfig()                                      0u
#define Dem_Cfg_GetSizeOfCallbackDtcStatusChangedOfPCConfig()                                       0u
#define Dem_Cfg_GetSizeOfCallbackGetFdcOfPCConfig()                                                 0u
#define Dem_Cfg_GetSizeOfCallbackJ1939DtcStatusChangedOfPCConfig()                                  0u
#define Dem_Cfg_GetSizeOfClearDTCTableOfPCConfig()                                                  [!"$g_ClientCount"!]u
#define Dem_Cfg_GetSizeOfClearDtcNotificationFinishTableOfPCConfig()                                0u
#define Dem_Cfg_GetSizeOfClearDtcNotificationStartTableOfPCConfig()                                 0u
#define Dem_Cfg_GetSizeOfClientTableOfPCConfig()                                                    [!"$g_ClientCount"!]u
#define Dem_Cfg_GetSizeOfCustomTimeSeriesFreezeFrameTableOfPCConfig()                               0u
#define Dem_Cfg_GetSizeOfCustomTriggerEntryIndexToNvBlockIndexOfPCConfig()                          0u
#define Dem_Cfg_GetSizeOfCustomTriggerEntryPtrOfPCConfig()                                          0u
#define Dem_Cfg_GetSizeOfDTCSelectorTableOfPCConfig()                                               [!"$g_ClientCount"!]u
#define Dem_Cfg_GetSizeOfDataElementTableOfPCConfig()                                               [!"$g_DataElmtCount"!]u
#define Dem_Cfg_GetSizeOfDebounceHiResTableOfPCConfig()                                             0u
#define Dem_Cfg_GetSizeOfDebounceLoResTableOfPCConfig()                                             0u
#define Dem_Cfg_GetSizeOfDebounceTableOfPCConfig()                                                  [!"$g_DebCount"!]u
#define Dem_Cfg_GetSizeOfDtcGroupMaskOfPCConfig()                                                   0u
#define Dem_Cfg_GetSizeOfDtcTableOfPCConfig()                                                       [!"$g_DtcCount"!]u
#define Dem_Cfg_GetSizeOfDtrStatusOfPCConfig()                                                      0u
#define Dem_Cfg_GetSizeOfDtrTableOfPCConfig()                                                       0u
#define Dem_Cfg_GetSizeOfEnableConditionGroupTableOfPCConfig()                                      [!"num:i($g_EnCondGrpCount + 1)"!]u
#define Dem_Cfg_GetSizeOfEnableConditionTableOfPCConfig()                                           [!"$g_EnableCondAllCount"!]u
#define Dem_Cfg_GetSizeOfEventCycleStatusOfPCConfig()                                               0u
#define Dem_Cfg_GetSizeOfEventDataChangedOfPCConfig()                                               0u
#define Dem_Cfg_GetSizeOfEventDataCommitNumberOfPCConfig()                                          [!"$g_TotalEventCount"!]u
#define Dem_Cfg_GetSizeOfEventEntryIndexToNvBlockIndexOfPCConfig()                                  [!"$g_EventEntryCount"!]u
#define Dem_Cfg_GetSizeOfEventEntryPtrOfPCConfig()                                                  [!"$g_EventEntryCount"!]u
#define Dem_Cfg_GetSizeOfEventIndicatorDataOfPCConfig()                                             [!"$g_EvtIndCount"!]u
#define Dem_Cfg_GetSizeOfEventStatusChangedOfPCConfig()                                             0u
#define Dem_Cfg_GetSizeOfEventTableOfPCConfig()                                                     [!"$g_TotalEventCount"!]u
#define Dem_Cfg_GetSizeOfExtendedDataRecordIteratorTableOfPCConfig()                                [!"$g_ClientCount"!]u
#define Dem_Cfg_GetSizeOfFilterInfoTableOfPCConfig()                                                [!"$g_ClientCount"!]u
#define Dem_Cfg_GetSizeOfFreezeFrameIteratorTableOfPCConfig()                                       [!"$g_ClientCount"!]u
#define Dem_Cfg_GetSizeOfIndicatorAttributeTableOfPCConfig()                                        [!"$g_IndAttrCount"!]u
#define Dem_Cfg_GetSizeOfInitMonitorForEventOfPCConfig()                                            [!"$g_InitMonCount"!]u
#define Dem_Cfg_GetSizeOfInitMonitorsForFuncOfPCConfig()                                            0u
#define Dem_Cfg_GetSizeOfJ1939SpnsInExpandedFreezeFrameTableOfPCConfig()                            0u
#define Dem_Cfg_GetSizeOfMemoryCurrentCountOfPCConfig()                                             1u
#define Dem_Cfg_GetSizeOfMemoryInfoTableOfPCConfig()                                                1u
#define Dem_Cfg_GetSizeOfMemoryStatusOfPCConfig()                                                   [!"$g_MemStatusCount"!]u
#define Dem_Cfg_GetSizeOfMonitorActivityRatioTableOfPCConfig()                                      1u
#define Dem_Cfg_GetSizeOfObdIumprUpdatePendingOfPCConfig()                                          0u
#define Dem_Cfg_GetSizeOfPrestorageIndexOfPCConfig()                                                0u
#define Dem_Cfg_GetSizeOfPrimaryChronologyOfPCConfig()                                              [!"$g_PrimaryChronoCount"!]u
#define Dem_Cfg_GetSizeOfRatioIdTableOfPCConfig()                                                   0u
#define Dem_Cfg_GetSizeOfReadoutBufferOfPCConfig()                                                  [!"$g_ClientCount"!]u
#define Dem_Cfg_GetSizeOfReportedEventsOfFilterOfPCConfig()                                         [!"$g_ClientCount"!]u
#define Dem_Cfg_GetSizeOfRequestedEventIndicatorBitsOfPCConfig()                                    [!"$g_RequestedIndBitsWords"!]u
#define Dem_Cfg_GetSizeOfSatelliteInfoOfPCConfig()                                                  [!"$g_SatCount"!]u
#define Dem_Cfg_GetSizeOfSpnToEventsWithRatioTableOfPCConfig()                                      0u
#define Dem_Cfg_GetSizeOfStartIdx500miDenRatioTableOfPCConfig()                                     0u
#define Dem_Cfg_GetSizeOfStorageConditionFulfilledOfPCConfig()                                      0u
#define Dem_Cfg_GetSizeOfStorageConditionGroupCounterOfPCConfig()                                   0u
#define Dem_Cfg_GetSizeOfStorageConditionGroupTableOfPCConfig()                                     0u
#define Dem_Cfg_GetSizeOfStorageConditionTableOfPCConfig()                                          0u
#define Dem_Cfg_GetSizeOfSupportedMidsTableOfPCConfig()                                             0u
#define Dem_Cfg_GetSizeOfTimeSeriesEntryIndexToNvBlockIndexOfPCConfig()                             0u
#define Dem_Cfg_GetSizeOfTimeSeriesEntryTableOfPCConfig()                                           0u
#define Dem_Cfg_GetSizeOfTimeSeriesSamplingProfileTableOfPCConfig()                                 0u
#define Dem_Cfg_GetSpnToEventsWithRatioTableOfPCConfig()                                            Dem_Cfg_SpnToEventsWithRatioTable
#define Dem_Cfg_GetStartIdx500miDenRatioTableOfPCConfig()                                           Dem_Cfg_StartIdx500miDenRatioTable
#define Dem_Cfg_GetStatusDataOfPCConfig()                                                           (&(Dem_Cfg_StatusData))
#define Dem_Cfg_GetStorageConditionFulfilledOfPCConfig()                                            Dem_Cfg_StorageConditionFulfilled
#define Dem_Cfg_GetStorageConditionGroupCounterOfPCConfig()                                         Dem_Cfg_StorageConditionGroupCounter
#define Dem_Cfg_GetStorageConditionGroupTableIndOfPCConfig()                                        Dem_Cfg_StorageConditionGroupTableInd
#define Dem_Cfg_GetStorageConditionGroupTableOfPCConfig()                                           Dem_Cfg_StorageConditionGroupTable
#define Dem_Cfg_GetStorageConditionInitTableOfPCConfig()                                            Dem_Cfg_StorageConditionInitTable
#define Dem_Cfg_GetStorageConditionTableOfPCConfig()                                                Dem_Cfg_StorageConditionTable
#define Dem_Cfg_GetSupportedMidsTableOfPCConfig()                                                   Dem_Cfg_SupportedMidsTable
#define Dem_Cfg_GetTimeSeriesEntryIndexToNvBlockIndexOfPCConfig()                                   Dem_Cfg_TimeSeriesEntryIndexToNvBlockIndex
#define Dem_Cfg_GetTimeSeriesEntryTableOfPCConfig()                                                 Dem_Cfg_TimeSeriesEntryTable
#define Dem_Cfg_GetTimeSeriesFreezeFrameTableOfPCConfig()                                          Dem_Cfg_TimeSeriesFreezeFrameTable
#define Dem_Cfg_GetTimeSeriesIndirectionTableOfPCConfig()                                           Dem_Cfg_TimeSeriesIndirectionTable
#define Dem_Cfg_GetTimeSeriesSamplingProfileTableOfPCConfig()                                       Dem_Cfg_TimeSeriesSamplingProfileTable
#define Dem_Cfg_IsUseOBDIIOrOBDonUDSInVariantOfPCConfig()                                           (((FALSE)) != FALSE)
#define Dem_Cfg_IsUseOBDonUDSInVariantOfPCConfig()                                                  (((FALSE)) != FALSE)
#define Dem_Cfg_IsUsePermanentInVariantOfPCConfig()                                                 ((([!"node:when(num:i($g_MaxPermanent) > 0, 'TRUE', 'FALSE')"!])) != FALSE)
#define Dem_Cfg_IsUseWWHOBDInVariantOfPCConfig()                                                    (((FALSE)) != FALSE)
#define Dem_Cfg_IsUseZEVonUDSInVariantOfPCConfig()                                                  (((FALSE)) != FALSE)
#define Dem_Cfg_GetUserDefinedOriginTableOfPCConfig()                                               Dem_Cfg_UserDefinedOriginTable
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCGetDuplicatedRootDataMacros  Dem_Cfg Get Duplicated Root Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_GetSizeOfEnableConditionFulfilledOfPCConfig()                                       Dem_Cfg_GetSizeOfEnableConditionTableOfPCConfig()
#define Dem_Cfg_GetSizeOfEnableConditionGroupCounterOfPCConfig()                                    Dem_Cfg_GetSizeOfEnableConditionGroupTableOfPCConfig()
#define Dem_Cfg_GetSizeOfEnableConditionGroupStateOfPCConfig()                                      Dem_Cfg_GetSizeOfEnableConditionGroupTableOfPCConfig()
#define Dem_Cfg_GetSizeOfEventInternalStatusOfPCConfig()                                            Dem_Cfg_GetSizeOfEventTableOfPCConfig()
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCGetDataMacros  Dem_Cfg Get Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_GetAdminData()                                                                      ((*(Dem_Cfg_GetAdminDataOfPCConfig())))
#define Dem_Cfg_GetAgingData()                                                                      (NULL_PTR)
#define Dem_Cfg_IsAgingAllowedOfCalibrationObdDtcTable(Index)                                       ((FALSE) != FALSE)
#define Dem_Cfg_GetAgingCycleCounterThresholdOfCalibrationObdDtcTable(Index)                        (0u)
#define Dem_Cfg_GetAgingCycleIdOfCalibrationObdDtcTable(Index)                                      (NULL_PTR)
#define Dem_Cfg_IsImmediateNvStorageOfCalibrationObdDtcTable(Index)                                 ((FALSE) != FALSE)
#define Dem_Cfg_GetOperationCycleIdOfCalibrationObdDtcTable(Index)                                  (NULL_PTR)
#define Dem_Cfg_GetReadinessGroupOfCalibrationObdDtcTable(Index)                                    (NULL_PTR)
#define Dem_Cfg_IsUseExtendedDataRecord0x93OfCalibrationObdDtcTable(Index)                          ((FALSE) != FALSE)
#define Dem_Cfg_GetCallbackClearEventAllowed(Index)                                                 (NULL_PTR)
#define Dem_Cfg_GetCallbackDtcStatusChanged(Index)                                                  (NULL_PTR)
#define Dem_Cfg_GetCallbackGetFdc(Index)                                                            (NULL_PTR)
#define Dem_Cfg_GetCallbackJ1939DtcStatusChanged(Index)                                             (NULL_PTR)
#define Dem_Cfg_GetClearDTCTable(Index)                                                             (Dem_Cfg_GetClearDTCTableOfPCConfig()[(Index)])
#define Dem_Cfg_GetClearDtcNotificationFinishTable(Index)                                           (NULL_PTR)
#define Dem_Cfg_GetClearDtcNotificationStartTable(Index)                                            (NULL_PTR)
#define Dem_Cfg_GetNmNodeIdOfClientTable(Index)                                                     (NULL_PTR)
#define Dem_Cfg_GetCommitBuffer()                                                                   ((*(Dem_Cfg_GetCommitBufferOfPCConfig())))
#define Dem_Cfg_GetFirstRecordNumberOfCustomTimeSeriesFreezeFrameTable(Index)                       (0u)
#define Dem_Cfg_GetLastRecordNumberOfCustomTimeSeriesFreezeFrameTable(Index)                        (0u)
#define Dem_Cfg_GetTimeSeriesSamplingProfileTableIdxOfCustomTimeSeriesFreezeFrameTable(Index)       (0u)
#define Dem_Cfg_IsUpdateRecordOfCustomTimeSeriesFreezeFrameTable(Index)                             ((FALSE) != FALSE)
#define Dem_Cfg_GetCustomTriggerEntryIndexToNvBlockIndex(Index)                                     (NULL_PTR)
#define Dem_Cfg_GetCustomTriggerEntryPtr(Index)                                                     (NULL_PTR)
#define Dem_Cfg_GetCycleCounterData()                                                               (NULL_PTR)
#define Dem_Cfg_IsEndsOnInitOfCycleIdTable(Index)                                                   ((FALSE) != FALSE)
#define Dem_Cfg_GetOpCycleTypeOfCycleIdTable(Index)                                                 [!"node:when($g_CycIsDef_OpType = 'true', $g_CycEq2_OpType, '(Dem_Cfg_GetCycleIdTableOfPCConfig()[(Index)].OpCycleTypeOfCycleIdTable)')"!]
#define Dem_Cfg_IsUsedForAgingOfCycleIdTable(Index)                                                 [!"node:when($g_CycIsDef_UsedForAging = 'true', concat('(((', $g_CycEq2_UsedForAging, ')) != FALSE)'), '((Dem_Cfg_GetCycleIdTableOfPCConfig()[(Index)].UsedForAgingOfCycleIdTable) != FALSE)')"!]
#define Dem_Cfg_GetDTCSelectorTable(Index)                                                          (Dem_Cfg_GetDTCSelectorTableOfPCConfig()[(Index)])
#define Dem_Cfg_GetCollectionSizeOfDataCollectionTable(Index)                                       [!"node:when($g_DcIsDef_Size = 'true', $g_DcEq2_Size, '(Dem_Cfg_GetDataCollectionTableOfPCConfig()[(Index)].CollectionSizeOfDataCollectionTable)')"!]
#define Dem_Cfg_GetDataElementTableCol2ElmtIndEndIdxOfDataCollectionTable(Index)                    [!"node:when($g_DcIsDef_End = 'true', $g_DcEq2_End, '(Dem_Cfg_GetDataCollectionTableOfPCConfig()[(Index)].DataElementTableCol2ElmtIndEndIdxOfDataCollectionTable)')"!]
#define Dem_Cfg_GetDataElementTableCol2ElmtIndStartIdxOfDataCollectionTable(Index)                  [!"node:when($g_DcIsDef_Start = 'true', $g_DcEq2_Start, '(Dem_Cfg_GetDataCollectionTableOfPCConfig()[(Index)].DataElementTableCol2ElmtIndStartIdxOfDataCollectionTable)')"!]
#define Dem_Cfg_GetEventTable_ERec2EventIdIndEndIdxOfDataCollectionTable(Index)                     (0u)
#define Dem_Cfg_GetEventTable_ERec2EventIdIndStartIdxOfDataCollectionTable(Index)                   (0u)
#define Dem_Cfg_IsEventTable_ERec2EventIdIndUsedOfDataCollectionTable(Index)                        ((FALSE) != FALSE)
#define Dem_Cfg_GetIdNumberOfDataCollectionTable(Index)                                             [!"node:when($g_DcIsDef_Id = 'true', $g_DcEq2_Id, '(Dem_Cfg_GetDataCollectionTableOfPCConfig()[(Index)].IdNumberOfDataCollectionTable)')"!]
#define Dem_Cfg_GetStorageKindOfDataCollectionTable(Index)                                          [!"node:when($g_DcIsDef_StoKind = 'true', $g_DcEq2_StoKind, '(Dem_Cfg_GetDataCollectionTableOfPCConfig()[(Index)].StorageKindOfDataCollectionTable)')"!]
#define Dem_Cfg_GetDataCollectionTableFfm2CollInd(Index)                                            [!"node:when($g_Ffm2CollIsDef = 'true', concat($g_Ffm2CollEq2, 'u'), '(Dem_Cfg_GetDataCollectionTableFfm2CollIndOfPCConfig()[(Index)])')"!]
#define Dem_Cfg_GetDataCollectionTableJ19392CollInd(Index)                                          (0u)
#define Dem_Cfg_GetDataCollectionTablePid2CollInd(Index)                                            (0u)
#define Dem_Cfg_GetElementDataTypeOfDataElementTable(Index)                                         [!"node:when($g_DeIsDef_Type = 'true', $g_DeEq2_Type, '(Dem_Cfg_GetDataElementTableOfPCConfig()[(Index)].ElementDataTypeOfDataElementTable)')"!]
#define Dem_Cfg_GetElementKindOfDataElementTable(Index)                                             [!"node:when($g_DeIsDef_Kind = 'true', $g_DeEq2_Kind, '(Dem_Cfg_GetDataElementTableOfPCConfig()[(Index)].ElementKindOfDataElementTable)')"!]
#define Dem_Cfg_GetElementSizeOfDataElementTable(Index)                                             [!"node:when($g_DeIsDef_Size = 'true', $g_DeEq2_Size, '(Dem_Cfg_GetDataElementTableOfPCConfig()[(Index)].ElementSizeOfDataElementTable)')"!]
#define Dem_Cfg_GetReadDataFuncOfDataElementTable(Index)                                            [!"node:when($g_DeIsDef_Func = 'true', $g_DeEq2_Func, '(Dem_Cfg_GetDataElementTableOfPCConfig()[(Index)].ReadDataFuncOfDataElementTable)')"!]
#define Dem_Cfg_GetDataElementTableCol2ElmtInd(Index)                                               [!"node:when($g_Col2ElmtIsDef = 'true', concat($g_Col2ElmtEq2, 'u'), '(Dem_Cfg_GetDataElementTableCol2ElmtIndOfPCConfig()[(Index)])')"!]
#define Dem_Cfg_GetDebounceData()                                                                   (NULL_PTR)
#define Dem_Cfg_GetDebounceHiResTable(Index)                                                        (0u)
#define Dem_Cfg_GetDebounceTableIdxOfDebounceIndexTable(Index)                                      [!"node:when($g_DebIsDef_Idx = 'true', $g_DebEq2_Idx, '(Dem_Cfg_GetDebounceIndexTableOfPCConfig()[(Index)].DebounceTableIdxOfDebounceIndexTable)')"!]
#define Dem_Cfg_GetDebounceLoResTable(Index)                                                        (0u)
#define Dem_Cfg_GetMaskedBitsOfDebounceTable(Index)                                                 [!"node:when($g_DebIsDef_Mask = 'true', $g_DebEq2_Mask, '(Dem_Cfg_GetDebounceTableOfPCConfig()[(Index)].MaskedBitsOfDebounceTable)')"!]
#define Dem_Cfg_GetStorageThresholdOfDebounceTable(Index)                                           (0u)
#define Dem_Cfg_GetStorageTimerCyclesOfDebounceTable(Index)                                         (0)
#define Dem_Cfg_GetDtcPriorityOfDtcCalibTable(Index)                                                [!"node:when($g_DtcCalIsDef_Prio = 'true', $g_DtcCalEq2_Prio, '(Dem_Cfg_GetDtcCalibTableOfPCConfig()[(Index)].DtcPriorityOfDtcCalibTable)')"!]
#define Dem_Cfg_GetUdsDtcOfDtcCalibTable(Index)                                                     [!"node:when($g_DtcCalIsDef_Uds = 'true', $g_DtcCalEq2_Uds, '(Dem_Cfg_GetDtcCalibTableOfPCConfig()[(Index)].UdsDtcOfDtcCalibTable)')"!]
#define Dem_Cfg_GetFunctionalUnitOfDtcFunctionalUnitTable(Index)                                    [!"node:when($g_DtcFuIsDef = 'true', $g_DtcFuEq2, '(Dem_Cfg_GetDtcFunctionalUnitTableOfPCConfig()[(Index)].FunctionalUnitOfDtcFunctionalUnitTable)')"!]
#define Dem_Cfg_GetGroupMaskOfDtcGroupMask(Index)                                                   (0u)
#define Dem_Cfg_GetUdsGroupDtcOfDtcGroupMask(Index)                                                 (0x00u)
#define Dem_Cfg_GetFunctionalGroupIdentifierOfDtcTable(Index)                                       (0u)
#define Dem_Cfg_GetJ1939DtcOfDtcTable(Index)                                                        (0u)
#define Dem_Cfg_GetJ1939NodeIdIndEndIdxOfDtcTable(Index)                                            (0u)
#define Dem_Cfg_GetJ1939NodeIdIndStartIdxOfDtcTable(Index)                                          (0u)
#define Dem_Cfg_IsJ1939NodeIdIndUsedOfDtcTable(Index)                                               ((FALSE) != FALSE)
#define Dem_Cfg_GetDtrData()                                                                        (NULL_PTR)
#define Dem_Cfg_GetDtrStatus(Index)                                                                 ()
#define Dem_Cfg_GetDivisorOfDtrTable(Index)                                                         (NULL_PTR)
#define Dem_Cfg_GetEventTableIdxOfDtrTable(Index)                                                   (0u)
#define Dem_Cfg_GetLinearFactorOfDtrTable(Index)                                                    (NULL_PTR)
#define Dem_Cfg_GetOffsetOfDtrTable(Index)                                                          (NULL_PTR)
#define Dem_Cfg_GetUasidOfDtrTable(Index)                                                           (0u)
#define Dem_Cfg_GetUpdateKindOfDtrTable(Index)                                                      (NULL_PTR)
#define Dem_Cfg_GetDtrTableInd(Index)                                                               (0u)
#define Dem_Cfg_IsEnableConditionFulfilled(Index)                                                   ((Dem_Cfg_GetEnableConditionFulfilledOfPCConfig()[(Index)]) != FALSE)
#define Dem_Cfg_GetEnableConditionGroupCounter(Index)                                               (Dem_Cfg_GetEnableConditionGroupCounterOfPCConfig()[(Index)])
#define Dem_Cfg_GetEnableConditionGroupState(Index)                                                 (Dem_Cfg_GetEnableConditionGroupStateOfPCConfig()[(Index)])
#define Dem_Cfg_GetEventAvailableData()                                                             (NULL_PTR)
#define Dem_Cfg_GetEventFailureCycleCounterThresholdOfEventCalibTable(Index)                        [!"node:when($g_EvCalIsDef_FailThresh = 'true', $g_EvCalEq2_FailThresh, '(Dem_Cfg_GetEventCalibTableOfPCConfig()[(Index)].EventFailureCycleCounterThresholdOfEventCalibTable)')"!]
#define Dem_Cfg_GetOperationCycleIdOfEventCalibTable(Index)                                         [!"node:when($g_EvCalIsDef_OpCycle = 'true', $g_EvCalEq2_OpCycle, '(Dem_Cfg_GetEventCalibTableOfPCConfig()[(Index)].OperationCycleIdOfEventCalibTable)')"!]
#define Dem_Cfg_GetEventCycleStatus(Index)                                                          (0u)
#define Dem_Cfg_GetEventDataChanged(Index)                                                          (NULL_PTR)
#define Dem_Cfg_GetEventDataCommitNumber(Index)                                                     (Dem_Cfg_GetEventDataCommitNumberOfPCConfig()[(Index)])
#define Dem_Cfg_GetEventEntryIndexToNvBlockIndex(Index)                                             (Dem_Cfg_GetEventEntryIndexToNvBlockIndexOfPCConfig()[(Index)])
#define Dem_Cfg_GetEventEntryPtr(Index)                                                             (Dem_Cfg_GetEventEntryPtrOfPCConfig()[(Index)])
#define Dem_Cfg_GetAssignedAttributeBitFieldOfEventIndicatorData(Index)                             (Dem_Cfg_GetEventIndicatorDataOfPCConfig()[(Index)].AssignedAttributeBitFieldOfEventIndicatorData)
#define Dem_Cfg_GetEventInternalStatus(Index)                                                       (Dem_Cfg_GetEventInternalStatusOfPCConfig()[(Index)])
#define Dem_Cfg_GetCallbackGetFdcIdxOfEventPrecompileDataTable(Index)                               (0u)
#define Dem_Cfg_IsEventConsiderPtoStatusOfEventPrecompileDataTable(Index)                           ((FALSE) != FALSE)
#define Dem_Cfg_GetInitMonitorForEventIdxOfEventPrecompileDataTable(Index)                          [!"node:when($g_EvIsDef_InitMonIdx = 'true', $g_EvEq2_InitMonIdx, '(Dem_Cfg_GetEventPrecompileDataTableOfPCConfig()[(Index)].InitMonitorForEventIdxOfEventPrecompileDataTable)')"!]
#define Dem_Cfg_GetMaskedBitsOfEventPrecompileDataTable(Index)                                      [!"node:when($g_EvIsDef_PcMask = 'true', $g_EvEq2_PcMask, '(Dem_Cfg_GetEventPrecompileDataTableOfPCConfig()[(Index)].MaskedBitsOfEventPrecompileDataTable)')"!]
#define Dem_Cfg_GetMultiEventTriggeringSlaveEventsTableEndIdxOfEventPrecompileDataTable(Index)      (0u)
#define Dem_Cfg_GetMultiEventTriggeringSlaveEventsTableStartIdxOfEventPrecompileDataTable(Index)    (0u)
#define Dem_Cfg_IsMultiEventTriggeringSlaveEventsTableUsedOfEventPrecompileDataTable(Index)         ((FALSE) != FALSE)
#define Dem_Cfg_IsMultiEventTriggeringSlaveOfEventPrecompileDataTable(Index)                        ((FALSE) != FALSE)
#define Dem_Cfg_GetEventStatusChanged(Index)                                                        (NULL_PTR)
#define Dem_Cfg_GetAgingCycleCounterThresholdOfEventTable(Index)                                    [!"node:when($g_EvIsDef_AgingThresh = 'true', $g_EvEq2_AgingThresh, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].AgingCycleCounterThresholdOfEventTable)')"!]
#define Dem_Cfg_GetAgingCycleIdOfEventTable(Index)                                                  [!"node:when($g_EvIsDef_AgingCycle = 'true', $g_EvEq2_AgingCycle, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].AgingCycleIdOfEventTable)')"!]
#define Dem_Cfg_GetCustomTimeSeriesFreezeFrameTableIdxOfEventTable(Index)                           (0u)
#define Dem_Cfg_IsCustomTimeSeriesFreezeFrameTableUsedOfEventTable(Index)                           ((FALSE) != FALSE)
#define Dem_Cfg_IsCustomTriggeredSnapshotConfiguredOfEventTable(Index)                              ((FALSE) != FALSE)
#define Dem_Cfg_IsCustomTriggeredTimeSeriesSnapshotConfiguredOfEventTable(Index)                    ((FALSE) != FALSE)
#define Dem_Cfg_GetDtcTableIdxOfEventTable(Index)                                                   [!"node:when($g_EvIsDef_DtcTableIdx = 'true', $g_EvEq2_DtcTableIdx, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].DtcTableIdxOfEventTable)')"!]
#define Dem_Cfg_GetDtrTableIndEndIdxOfEventTable(Index)                                             (0u)
#define Dem_Cfg_GetDtrTableIndStartIdxOfEventTable(Index)                                           (0u)
#define Dem_Cfg_IsDtrTableIndUsedOfEventTable(Index)                                                ((FALSE) != FALSE)
#define Dem_Cfg_GetEventCalibTableIdxOfEventTable(Index)                                            [!"node:when($g_EvIsDef_EvCalibIdx = 'true', $g_EvEq2_EvCalibIdx, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].EventCalibTableIdxOfEventTable)')"!]
#define Dem_Cfg_GetEventIndicatorDataIdxOfEventTable(Index)                                         [!"node:when($g_EvIsDef_EvIndIdx = 'true', $g_EvEq2_EvIndIdx, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].EventIndicatorDataIdxOfEventTable)')"!]
#define Dem_Cfg_GetEventPtoTimerIndexOfEventTable(Index)                                            (0u)
#define Dem_Cfg_GetExtendedDataTableIdxOfEventTable(Index)                                          [!"node:when($g_EvIsDef_ExtDataIdx = 'true', $g_EvEq2_ExtDataIdx, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].ExtendedDataTableIdxOfEventTable)')"!]
#define Dem_Cfg_GetFailedCycleCounterIndexOfEventTable(Index)                                       (0u)
#define Dem_Cfg_GetFaultPendingCounterIndexOfEventTable(Index)                                      (0u)
#define Dem_Cfg_GetFreezeFrameTableStdFFIdxOfEventTable(Index)                                      [!"node:when($g_EvIsDef_FfStdIdx = 'true', $g_EvEq2_FfStdIdx, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].FreezeFrameTableStdFFIdxOfEventTable)')"!]
#define Dem_Cfg_GetMaxFDCSinceLastClearIndexOfEventTable(Index)                                     (0u)
#define Dem_Cfg_GetMonitorActivityRatioTableIdxOfEventTable(Index)                                  (0u)
#define Dem_Cfg_GetObdCalibTableIdxOfEventTable(Index)                                              (0u)
#define Dem_Cfg_GetTimeSeriesIndirectionTableEndIdxOfEventTable(Index)                              (0u)
#define Dem_Cfg_GetTimeSeriesIndirectionTableStartIdxOfEventTable(Index)                            (0u)
#define Dem_Cfg_IsTimeSeriesIndirectionTableUsedOfEventTable(Index)                                 ((FALSE) != FALSE)
#define Dem_Cfg_GetEventTable_ERec2EventIdInd(Index)                                                (0u)
#define Dem_Cfg_GetExtendedDataRecordIteratorTable(Index)                                           (Dem_Cfg_GetExtendedDataRecordIteratorTableOfPCConfig()[(Index)])
#define Dem_Cfg_GetDataCollectionTableEdr2CollIndEndIdxOfExtendedDataTable(Index)                   [!"node:when($g_EdIsDef_End = 'true', $g_EdEq2_End, '(Dem_Cfg_GetExtendedDataTableOfPCConfig()[(Index)].DataCollectionTableEdr2CollIndEndIdxOfExtendedDataTable)')"!]
#define Dem_Cfg_GetDataCollectionTableEdr2CollIndStartIdxOfExtendedDataTable(Index)                 [!"node:when($g_EdIsDef_Start = 'true', $g_EdEq2_Start, '(Dem_Cfg_GetExtendedDataTableOfPCConfig()[(Index)].DataCollectionTableEdr2CollIndStartIdxOfExtendedDataTable)')"!]
#define Dem_Cfg_GetFilterInfoTable(Index)                                                           (Dem_Cfg_GetFilterInfoTableOfPCConfig()[(Index)])
#define Dem_Cfg_GetFreezeFrameData()                                                                (NULL_PTR)
#define Dem_Cfg_GetFreezeFrameIteratorTable(Index)                                                  (Dem_Cfg_GetFreezeFrameIteratorTableOfPCConfig()[(Index)])
#define Dem_Cfg_GetDataCollectionTableFfm2CollIndEndIdxOfFreezeFrameTable(Index)                    [!"node:when($g_FfIsDef_End = 'true', $g_FfEq2_End, '(Dem_Cfg_GetFreezeFrameTableOfPCConfig()[(Index)].DataCollectionTableFfm2CollIndEndIdxOfFreezeFrameTable)')"!]
#define Dem_Cfg_GetDataCollectionTableFfm2CollIndStartIdxOfFreezeFrameTable(Index)                  [!"node:when($g_FfIsDef_Start = 'true', $g_FfEq2_Start, '(Dem_Cfg_GetFreezeFrameTableOfPCConfig()[(Index)].DataCollectionTableFfm2CollIndStartIdxOfFreezeFrameTable)')"!]
#define Dem_Cfg_GetPowerTrainTimeSeriesUdsSizeTableEndIdxOfFreezeFrameTable(Index)                  (0u)
#define Dem_Cfg_GetPowerTrainTimeSeriesUdsSizeTableStartIdxOfFreezeFrameTable(Index)                (0u)
#define Dem_Cfg_IsPowerTrainTimeSeriesUdsSizeTableUsedOfFreezeFrameTable(Index)                     ((FALSE) != FALSE)
#define Dem_Cfg_GetRecordSizeOfFreezeFrameTable(Index)                                              [!"node:when($g_FfIsDef_RecSize = 'true', $g_FfEq2_RecSize, '(Dem_Cfg_GetFreezeFrameTableOfPCConfig()[(Index)].RecordSizeOfFreezeFrameTable)')"!]
#define Dem_Cfg_GetRecordSizeUdsOfFreezeFrameTable(Index)                                           [!"node:when($g_FfIsDef_RecSizeUds = 'true', $g_FfEq2_RecSizeUds, '(Dem_Cfg_GetFreezeFrameTableOfPCConfig()[(Index)].RecordSizeUdsOfFreezeFrameTable)')"!]
#define Dem_Cfg_GetDataCollectionTableJ19392CollIndEndIdxOfGeneralJ1939Table(Index)                 (0u)
#define Dem_Cfg_GetDataCollectionTableJ19392CollIndStartIdxOfGeneralJ1939Table(Index)               (0u)
#define Dem_Cfg_IsDataCollectionTableJ19392CollIndUsedOfGeneralJ1939Table(Index)                    ((FALSE) != FALSE)
#define Dem_Cfg_GetRecordSizeOfGeneralJ1939Table(Index)                                             (0u)
#define Dem_Cfg_GetBehaviourOfIndicatorAttributeTable(Index)                                        (Dem_Cfg_GetIndicatorAttributeTableOfPCConfig()[(Index)].BehaviourOfIndicatorAttributeTable)
#define Dem_Cfg_GetIdOfIndicatorAttributeTable(Index)                                               (Dem_Cfg_GetIndicatorAttributeTableOfPCConfig()[(Index)].IdOfIndicatorAttributeTable)
#define Dem_Cfg_GetJ1939NodeIdOfIndicatorAttributeTable(Index)                                      (0)
#define Dem_Cfg_GetInitMonitorForEvent(Index)                                                       (Dem_Cfg_GetInitMonitorForEventOfPCConfig()[(Index)])
#define Dem_Cfg_GetInitMonitorsForFunc(Index)                                                       (NULL_PTR)
#define Dem_Cfg_GetEventIdOfJ1939EventIdsWithRatioTable(Index)                                      (0u)
#define Dem_Cfg_GetJ1939NodeId(Index)                                                               (NULL_PTR)
#define Dem_Cfg_GetJ1939NodeIdInd(Index)                                                            (0u)
#define Dem_Cfg_GetJ1939NodeIndicatorAvailability(Index)                                            (0x00u)
#define Dem_Cfg_GetSpnIdOfJ1939SpnsInExpandedFreezeFrameTable(Index)                                (0u)
#define Dem_Cfg_GetSpnSizeOfJ1939SpnsInExpandedFreezeFrameTable(Index)                              (0u)
#define Dem_Cfg_GetMemoryCurrentCount(Index)                                                        (Dem_Cfg_GetMemoryCurrentCountOfPCConfig()[(Index)])
#define Dem_Cfg_GetMemoryEntryInit()                                                                ((*(Dem_Cfg_GetMemoryEntryInitOfPCConfig())))
#define Dem_Cfg_GetMemoryStatus(Index)                                                              (Dem_Cfg_GetMemoryStatusOfPCConfig()[(Index)])
#define Dem_Cfg_GetDtrTableIdxOfMidTable(Index)                                                     (0u)
#define Dem_Cfg_GetMidOfMidTable(Index)                                                             (0x00u)
#define Dem_Cfg_GetTidOfMidTable(Index)                                                             (0x00u)
#define Dem_Cfg_GetMirrorData()                                                                     (0u)
#define Dem_Cfg_GetEventPrecompileDataTableIdxOfMultiEventTriggeringSlaveEventsTable(Index)         (0u)
#define Dem_Cfg_GetNvBlockDataPtr(Index)                                                            (Dem_Cfg_GetNvBlockDataPtrOfPCConfig()[(Index)])
#define Dem_Cfg_GetNvBlockDataSize(Index)                                                           (Dem_Cfg_GetNvBlockDataSizeOfPCConfig()[(Index)])
#define Dem_Cfg_GetNvBlockId(Index)                                                                 (Dem_Cfg_GetNvBlockIdOfPCConfig()[(Index)])
#define Dem_Cfg_GetCalibrationObdDtcTableIdxOfObdCalibTable(Index)                                  (0u)
#define Dem_Cfg_IsCalibrationObdDtcTableUsedOfObdCalibTable(Index)                                  ((FALSE) != FALSE)
#define Dem_Cfg_GetObdDtc3ByteOfObdCalibTable(Index)                                                (0u)
#define Dem_Cfg_GetObdDtcOfObdCalibTable(Index)                                                     (0u)
#define Dem_Cfg_GetReadinessGroupOfObdCalibTable(Index)                                             (NULL_PTR)
#define Dem_Cfg_GetObdIumprData()                                                                   (NULL_PTR)
#define Dem_Cfg_IsObdIumprUpdatePending(Index)                                                      ((FALSE) != FALSE)
#define Dem_Cfg_GetPermanentData()                                                                  (NULL_PTR)
#define Dem_Cfg_GetDataCollectionTablePid2CollIndEndIdxOfPidTable(Index)                            (0u)
#define Dem_Cfg_GetDataCollectionTablePid2CollIndStartIdxOfPidTable(Index)                          (0u)
#define Dem_Cfg_IsDataCollectionTablePid2CollIndUsedOfPidTable(Index)                               ((FALSE) != FALSE)
#define Dem_Cfg_GetTimeSeriesSamplingProfileTableIdxOfPowerTrainTimeSeriesUdsSizeTable(Index)       (0u)
#define Dem_Cfg_GetUdsRecordSizeOfPowerTrainTimeSeriesUdsSizeTable(Index)                           (0u)
#define Dem_Cfg_GetPrestorage()                                                                     (NULL_PTR)
#define Dem_Cfg_GetPrestorageIndex(Index)                                                           ()
#define Dem_Cfg_GetPrimaryChronology(Index)                                                         (Dem_Cfg_GetPrimaryChronologyOfPCConfig()[(Index)])
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
#define Dem_Cfg_GetPrimaryEntry_[!"$_pi"!]()                                                                 ((*(Dem_Cfg_GetPrimaryEntry_[!"$_pi"!]OfPCConfig())))
[!ENDFOR!][!//
#define Dem_Cfg_GetReadoutBuffer(Index)                                                             (Dem_Cfg_GetReadoutBufferOfPCConfig()[(Index)])
#define Dem_Cfg_GetReportedEventsOfFilter(Index)                                                    (Dem_Cfg_GetReportedEventsOfFilterOfPCConfig()[(Index)])
#define Dem_Cfg_GetRequestedEventIndicatorBits(Index)                                               (Dem_Cfg_GetRequestedEventIndicatorBitsOfPCConfig()[(Index)])
#define Dem_Cfg_GetRequestedIndicatorAttributes()                                                   ((*(Dem_Cfg_GetRequestedIndicatorAttributesOfPCConfig())))
#define Dem_Cfg_GetRingBuffer()                                                                     ()
#define Dem_Cfg_GetSamplingProfileDidInfoTableEndIdxOfSamplingProfileDidInfoIndirectionTable(Index) (0u)
#define Dem_Cfg_GetSamplingProfileDidInfoTableStartIdxOfSamplingProfileDidInfoIndirectionTable(Index) (0u)
#define Dem_Cfg_IsSamplingProfileDidInfoTableUsedOfSamplingProfileDidInfoIndirectionTable(Index)    ((FALSE) != FALSE)
#define Dem_Cfg_GetDataCollectionTableIdxOfSamplingProfileDidInfoTable(Index)                       (0u)
#define Dem_Cfg_GetDidRingBufferOffsetOfSamplingProfileDidInfoTable(Index)                          (0u)
#define Dem_Cfg_GetDebounceLoResTimerOfSatelliteInfo(Index)                                         (NULL_PTR)
#define Dem_Cfg_GetMaxDebounceValuesOfSatelliteInfo(Index)                                          (NULL_PTR)
#define Dem_Cfg_GetSatelliteExtendedDataOfSatelliteInfo(Index)                                      (NULL_PTR)
[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
#define Dem_Cfg_GetSatelliteInfo[!"."!]()                                             ((*(Dem_Cfg_GetSatelliteInfo[!"."!]OfPCConfig())))
[!ENDIF!][!//
[!ENDLOOP!][!//
#define Dem_Cfg_GetDebounceHiResTableEndIdxOfSatelliteTimeDebounceInfo(Index)                       (0u)
#define Dem_Cfg_GetDebounceHiResTableStartIdxOfSatelliteTimeDebounceInfo(Index)                     (0u)
#define Dem_Cfg_IsDebounceHiResTableUsedOfSatelliteTimeDebounceInfo(Index)                          ((FALSE) != FALSE)
#define Dem_Cfg_GetDebounceLoResTableEndIdxOfSatelliteTimeDebounceInfo(Index)                       (0u)
#define Dem_Cfg_GetDebounceLoResTableStartIdxOfSatelliteTimeDebounceInfo(Index)                     (0u)
#define Dem_Cfg_IsDebounceLoResTableUsedOfSatelliteTimeDebounceInfo(Index)                          ((FALSE) != FALSE)
#define Dem_Cfg_GetJ1939EventIdsWithRatioTableEndIdxOfSpnToEventsWithRatioTable(Index)              (0u)
#define Dem_Cfg_GetJ1939EventIdsWithRatioTableStartIdxOfSpnToEventsWithRatioTable(Index)            (0u)
#define Dem_Cfg_GetSPNOfSpnToEventsWithRatioTable(Index)                                            (0u)
#define Dem_Cfg_GetStatusData()                                                                     ((*(Dem_Cfg_GetStatusDataOfPCConfig())))
#define Dem_Cfg_IsStorageConditionFulfilled(Index)                                                  ((FALSE) != FALSE)
#define Dem_Cfg_GetStorageConditionGroupCounter(Index)                                              (0u)
#define Dem_Cfg_GetIndexOfStorageConditionGroupTable(Index)                                         (0u)
#define Dem_Cfg_GetStorageConditionGroupTableInd(Index)                                             (0u)
#define Dem_Cfg_IsFulfilledAtInitOfStorageConditionInitTable(Index)                                 ((FALSE) != FALSE)
#define Dem_Cfg_GetStorageConditionGroupTableIndEndIdxOfStorageConditionTable(Index)                (0u)
#define Dem_Cfg_GetStorageConditionGroupTableIndStartIdxOfStorageConditionTable(Index)              (0u)
#define Dem_Cfg_IsStorageConditionGroupTableIndUsedOfStorageConditionTable(Index)                   ((FALSE) != FALSE)
#define Dem_Cfg_GetStartIdxMidTableOfSupportedMidsTable(Index)                                      (0u)
#define Dem_Cfg_GetTimeSeriesEntryIndexToNvBlockIndex(Index)                                        (NULL_PTR)
#define Dem_Cfg_GetBaseEntryOfTimeSeriesEntryTable(Index)                                           (NULL_PTR)
#define Dem_Cfg_GetBufferSizeOfTimeSeriesEntryTable(Index)                                          (0u)
#define Dem_Cfg_GetEntryDataOfTimeSeriesEntryTable(Index)                                           (NULL_PTR)
#define Dem_Cfg_GetMaxSnapShotSizeOfTimeSeriesEntryTable(Index)                                     (0u)
#define Dem_Cfg_GetFirstRecordNumberOfTimeSeriesFreezeFrameTable(Index)                             (0u)
#define Dem_Cfg_GetLastRecordNumberOfTimeSeriesFreezeFrameTable(Index)                              (0u)
#define Dem_Cfg_GetRecordTriggerOfTimeSeriesFreezeFrameTable(Index)                                 (NULL_PTR)
#define Dem_Cfg_GetTimeSeriesSamplingProfileTableIdxOfTimeSeriesFreezeFrameTable(Index)             (0u)
#define Dem_Cfg_IsUpdateRecordOfTimeSeriesFreezeFrameTable(Index)                                   ((FALSE) != FALSE)
#define Dem_Cfg_GetTimeSeriesFreezeFrameTableIdxOfTimeSeriesIndirectionTable(Index)                 (0u)
#define Dem_Cfg_GetCyclesBetweenSamplesOfTimeSeriesSamplingProfileTable(Index)                      (0u)
#define Dem_Cfg_GetFutureSamplesOfTimeSeriesSamplingProfileTable(Index)                             (0u)
#define Dem_Cfg_GetPastSamplesOfTimeSeriesSamplingProfileTable(Index)                               (0u)
#define Dem_Cfg_GetRingBufferPtrOfTimeSeriesSamplingProfileTable(Index)                             (NULL_PTR)
#define Dem_Cfg_GetSampleSizeOfTimeSeriesSamplingProfileTable(Index)                                (0u)
#define Dem_Cfg_GetSamplingProfileDidInfoIndirectionTableIdxOfTimeSeriesSamplingProfileTable(Index) (0u)
#define Dem_Cfg_GetSequentialDidIdStartOfTimeSeriesSamplingProfileTable(Index)                      (0u)
#define Dem_Cfg_GetMemoryInfoTableIdxOfUserDefinedOriginTable(Index)                                (0u)
#define Dem_Cfg_IsMemoryInfoTableUsedOfUserDefinedOriginTable(Index)                                ((FALSE) != FALSE)
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCGetDeduplicatedDataMacros  Dem_Cfg Get Deduplicated Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_GetClearDTCIndexOfClientTable(Index)                                                0u
#define Dem_Cfg_GetFilterIndexOfClientTable(Index)                                                  0u
#define Dem_Cfg_GetFreezeFrameIteratorIndexOfClientTable(Index)                                     0u
#define Dem_Cfg_GetReadoutBufferIndexOfClientTable(Index)                                           0u
#define Dem_Cfg_GetSelectorIndexOfClientTable(Index)                                                0u
#define Dem_Cfg_GetConfigurationId()                                                                Dem_Cfg_GetConfigurationIdOfPCConfig()
#define Dem_Cfg_GetDTCStatusAvailabilityMaskInVariant()                                             Dem_Cfg_GetDTCStatusAvailabilityMaskInVariantOfPCConfig()
#define Dem_Cfg_IsDataElementTableCol2ElmtIndUsedOfDataCollectionTable(Index)                       (((boolean)(Dem_Cfg_GetDataElementTableCol2ElmtIndStartIdxOfDataCollectionTable(Index) != DEM_CFG_NO_DATAELEMENTTABLECOL2ELMTINDSTARTIDXOFDATACOLLECTIONTABLE)) != FALSE)
#define Dem_Cfg_GetTriggerOfDataCollectionTable(Index)                                              [!"node:when($g_DcIsDef_Trig = 'true', $g_DcEq2_Trig, '(Dem_Cfg_GetDataCollectionTableOfPCConfig()[(Index)].TriggerOfDataCollectionTable)')"!]
#define Dem_Cfg_IsUpdateOfDataCollectionTable(Index)                                                [!"node:when($g_DcIsDef_Upd = 'true', concat('(((', $g_DcEq2_Upd, ')) != FALSE)'), '((Dem_Cfg_GetDataCollectionTableOfPCConfig()[(Index)].UpdateOfDataCollectionTable) != FALSE)')"!]
#define Dem_Cfg_GetDataCollectionTableEdr2CollInd(Index)                                            [!"node:when($g_Edr2CollIsDef = 'true', concat($g_Edr2CollEq2, 'u'), '(Dem_Cfg_GetDataCollectionTableEdr2CollIndOfPCConfig()[(Index)])')"!]
#define Dem_Cfg_GetDataCollectionTableErec2CollInd(Index)                                           [!"node:when($g_Edr2CollIsDef = 'true', concat($g_Edr2CollEq2, 'u'), '(Dem_Cfg_GetDataCollectionTableEdr2CollIndOfPCConfig()[(Index)])')"!]
#define Dem_Cfg_IsDataIsStoredInNVOfDataElementTable(Index)                                         (((boolean)(Dem_Cfg_GetElementSizeOfDataElementTable(Index) != 0u)) != FALSE)
#define Dem_Cfg_IsDebounceContinuousOfDebounceTable(Index)                                          [!"$g_DebBitExpr_Cont"!]
#define Dem_Cfg_GetDecrementStepSizeOfDebounceTable(Index)                                          [!"node:when($g_DebIsDef_Dec = 'true', $g_DebEq2_Dec, '(Dem_Cfg_GetDebounceTableOfPCConfig()[(Index)].DecrementStepSizeOfDebounceTable)')"!]
#define Dem_Cfg_GetEventDebounceAlgorithmOfDebounceTable(Index)                                     DEM_CFG_DEM_CFG_DEBOUNCETYPE_COUNTER_EVENTDEBOUNCEALGORITHMOFDEBOUNCETABLE
#define Dem_Cfg_IsEventDebounceBehaviorOfDebounceTable(Index)                                       [!"$g_DebBitExpr_Behav"!]
#define Dem_Cfg_GetFailTimerCyclesOfDebounceTable(Index)                                            0
#define Dem_Cfg_GetFailedThresholdOfDebounceTable(Index)                                            [!"node:when($g_DebIsDef_Fail = 'true', $g_DebEq2_Fail, '(Dem_Cfg_GetDebounceTableOfPCConfig()[(Index)].FailedThresholdOfDebounceTable)')"!]
#define Dem_Cfg_GetIncrementStepSizeOfDebounceTable(Index)                                          [!"node:when($g_DebIsDef_Inc = 'true', $g_DebEq2_Inc, '(Dem_Cfg_GetDebounceTableOfPCConfig()[(Index)].IncrementStepSizeOfDebounceTable)')"!]
#define Dem_Cfg_IsJumpDownOfDebounceTable(Index)                                                    [!"$g_DebBitExpr_JDown"!]
#define Dem_Cfg_GetJumpDownValueOfDebounceTable(Index)                                              [!"node:when($g_DebIsDef_JDownVal = 'true', $g_DebEq2_JDownVal, '(Dem_Cfg_GetDebounceTableOfPCConfig()[(Index)].JumpDownValueOfDebounceTable)')"!]
#define Dem_Cfg_IsJumpUpOfDebounceTable(Index)                                                      [!"$g_DebBitExpr_JUp"!]
#define Dem_Cfg_GetJumpUpValueOfDebounceTable(Index)                                                [!"node:when($g_DebIsDef_JUpVal = 'true', $g_DebEq2_JUpVal, '(Dem_Cfg_GetDebounceTableOfPCConfig()[(Index)].JumpUpValueOfDebounceTable)')"!]
#define Dem_Cfg_GetPassTimerCyclesOfDebounceTable(Index)                                            0
#define Dem_Cfg_GetPassedThresholdOfDebounceTable(Index)                                            [!"node:when($g_DebIsDef_Pass = 'true', $g_DebEq2_Pass, '(Dem_Cfg_GetDebounceTableOfPCConfig()[(Index)].PassedThresholdOfDebounceTable)')"!]
#define Dem_Cfg_GetDtcSeverityOfDtcCalibTable(Index)                                                [!"node:when($g_DtcCalIsDef_Sev = 'true', $g_DtcCalEq2_Sev, '(Dem_Cfg_GetDtcCalibTableOfPCConfig()[(Index)].DtcSeverityOfDtcCalibTable)')"!]
#define Dem_Cfg_IsImmediateNvStorageOfDtcTable(Index)                                               [!"node:when($g_DtcIsDef_ImmNv = 'true', concat('(((', $g_DtcEq2_ImmNv, ')) != FALSE)'), '((Dem_Cfg_GetDtcTableOfPCConfig()[(Index)].ImmediateNvStorageOfDtcTable) != FALSE)')"!]
#define Dem_Cfg_GetIndexOfEnableConditionGroupTable(Index)                                          0u
#define Dem_Cfg_GetEnableConditionGroupTableInd(Index)                                              0u
#define Dem_Cfg_IsFulfilledAtInitOfEnableConditionInitTable(Index)                                  (((TRUE)) != FALSE)
#define Dem_Cfg_GetEnableConditionGroupTableIndEndIdxOfEnableConditionTable(Index)                  1u
#define Dem_Cfg_GetEnableConditionGroupTableIndStartIdxOfEnableConditionTable(Index)                0u
#define Dem_Cfg_IsEnableConditionGroupTableIndUsedOfEnableConditionTable(Index)                     (((TRUE)) != FALSE)
#define Dem_Cfg_IsEventAvailableDefault(Index)                                                      (((TRUE)) != FALSE)
#define Dem_Cfg_IsEventAvailableInVariant(Index)                                                    (((TRUE)) != FALSE)
#define Dem_Cfg_GetEventHealingTargetOfEventIndicatorData(Index)                                    [!"node:when($g_EvIndIsDef_Heal = 'true', $g_EvIndEq2_Heal, '(Dem_Cfg_GetEventIndicatorDataOfPCConfig()[(Index)].EventHealingTargetOfEventIndicatorData)')"!]
#define Dem_Cfg_IsAgingAllowedOfEventPrecompileDataTable(Index)                                     [!"$g_EvBitExpr_AgingAllowed"!]
#define Dem_Cfg_IsDebounceCounterStorageOfEventPrecompileDataTable(Index)                           [!"$g_EvBitExpr_DebNvSto"!]
#define Dem_Cfg_GetEventKindOfEventPrecompileDataTable(Index)                                       [!"node:when($g_EvIsDef_Kind = 'true', concat($g_EvEq2_Kind, '_EVENTKINDOFEVENTPRECOMPILEDATATABLE'), '0u')"!]
#define Dem_Cfg_IsEventLatchTFOfEventPrecompileDataTable(Index)                                     [!"$g_EvBitExpr_LatchTf"!]
#define Dem_Cfg_GetEventSignificanceOfEventPrecompileDataTable(Index)                               [!"node:when($g_EvIsDef_Sig = 'true', concat($g_EvEq2_Sig, '_EVENTSIGNIFICANCEOFEVENTPRECOMPILEDATATABLE'), '0u')"!]
#define Dem_Cfg_IsInitMonitorForEventUsedOfEventPrecompileDataTable(Index)                          (((TRUE)) != FALSE)
#define Dem_Cfg_GetSatelliteEventIdxOfEventPrecompileDataTable(Index)                               ((Dem_Cfg_SatelliteEventIdxOfEventPrecompileDataTableType)((Index)))
#define Dem_Cfg_GetSatelliteInfoIdxOfEventPrecompileDataTable(Index)                                [!"node:when($g_EvIsDef_SatInfoIdx = 'true', $g_EvEq2_SatInfoIdx, '(Dem_Cfg_GetEventPrecompileDataTableOfPCConfig()[(Index)].SatelliteInfoIdxOfEventPrecompileDataTable)')"!]
#define Dem_Cfg_GetEventPrecompileDataTableInd(Index)                                               ((Dem_Cfg_EventPrecompileDataTableIndType)((Index)))
#define Dem_Cfg_GetDtcCalibTableIdxOfEventTable(Index)                                              Dem_Cfg_GetDtcTableIdxOfEventTable(Index)
#define Dem_Cfg_GetDtcFunctionalUnitTableIdxOfEventTable(Index)                                     [!"node:when($g_EvIsDef_DtcFuIdx = 'true', $g_EvEq2_DtcFuIdx, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].DtcFunctionalUnitTableIdxOfEventTable)')"!]
#define Dem_Cfg_GetEnableConditionGroupTableIdxOfEventTable(Index)                                  0u
#define Dem_Cfg_GetEventDestinationOfEventTable(Index)                                              [!"node:when($g_EvIsDef_EvDest = 'true', $g_EvEq2_EvDest, '(Dem_Cfg_GetEventTableOfPCConfig()[(Index)].EventDestinationOfEventTable)')"!]
#define Dem_Cfg_IsEventIndicatorDataUsedOfEventTable(Index)                                         (((boolean)(Dem_Cfg_GetEventIndicatorDataIdxOfEventTable(Index) != DEM_CFG_NO_EVENTINDICATORDATAIDXOFEVENTTABLE)) != FALSE)
#define Dem_Cfg_GetFreezeFrameNumTableEndIdxOfEventTable(Index)                                     1u
#define Dem_Cfg_GetFreezeFrameNumTableStartIdxOfEventTable(Index)                                   0u
#define Dem_Cfg_IsFreezeFrameNumTableUsedOfEventTable(Index)                                        (((TRUE)) != FALSE)
#define Dem_Cfg_IsOBDVisibilityDelayedUntilDcyQualificationOfEventTable(Index)                      [!"$g_EvObdDelayExpr"!]
#define Dem_Cfg_GetDataCollectionTableErec2CollIndEndIdxOfExtendedDataRecordTable(Index)            1u
#define Dem_Cfg_GetDataCollectionTableErec2CollIndStartIdxOfExtendedDataRecordTable(Index)          0u
#define Dem_Cfg_IsDataCollectionTableErec2CollIndUsedOfExtendedDataRecordTable(Index)               (((TRUE)) != FALSE)
#define Dem_Cfg_IsDataCollectionTableEdr2CollIndUsedOfExtendedDataTable(Index)                      (((boolean)(Dem_Cfg_GetDataCollectionTableEdr2CollIndStartIdxOfExtendedDataTable(Index) != DEM_CFG_NO_DATACOLLECTIONTABLEEDR2COLLINDSTARTIDXOFEXTENDEDDATATABLE)) != FALSE)
[!IF "$g_EdMaxSizeIsId = 'true'"!][!//
#define Dem_Cfg_GetMaxRecordSizeOfExtendedDataTable(Index)                                          ((Dem_Cfg_MaxRecordSizeOfExtendedDataTableType)((Index)))
[!ELSE!][!//
#define Dem_Cfg_GetMaxRecordSizeOfExtendedDataTable(Index)                                          [!"node:when($g_EdIsDef_MaxSize = 'true', $g_EdEq2_MaxSize, '(Dem_Cfg_GetExtendedDataTableOfPCConfig()[(Index)].MaxRecordSizeOfExtendedDataTable)')"!]
[!ENDIF!][!//
#define Dem_Cfg_GetFinalMagicNumber(ConfigDataPtr)                                                  Dem_Cfg_GetFinalMagicNumberOfPCConfig(ConfigDataPtr)
#define Dem_Cfg_GetFFNumberOfFreezeFrameNumTable(Index)                                             1u
#define Dem_Cfg_GetFFTriggerOfFreezeFrameNumTable(Index)                                            DEM_CFG_TRIGGER_TESTFAILED
#define Dem_Cfg_IsFFUpdateOfFreezeFrameNumTable(Index)                                              (((FALSE)) != FALSE)
#define Dem_Cfg_IsDataCollectionTableFfm2CollIndUsedOfFreezeFrameTable(Index)                       (((boolean)(Dem_Cfg_GetDataCollectionTableFfm2CollIndStartIdxOfFreezeFrameTable(Index) != DEM_CFG_NO_DATACOLLECTIONTABLEFFM2COLLINDSTARTIDXOFFREEZEFRAMETABLE)) != FALSE)
#define Dem_Cfg_GetDataElementTableIdxOfGeneralObdInput(Index)                                      0u
#define Dem_Cfg_GetGlobalObdRequirements()                                                          Dem_Cfg_GetGlobalObdRequirementsOfPCConfig()
#define Dem_Cfg_GetGlobalSeverityMask()                                                             Dem_Cfg_GetGlobalSeverityMaskOfPCConfig()
#define Dem_Cfg_GetInitDataHashCode(ConfigDataPtr)                                                  Dem_Cfg_GetInitDataHashCodeOfPCConfig(ConfigDataPtr)
#define Dem_Cfg_GetMaxNumberEventEntryOBDFreezeFrame()                                              Dem_Cfg_GetMaxNumberEventEntryOBDFreezeFrameOfPCConfig()
#define Dem_Cfg_GetChronoPtrOfMemoryInfoTable(Index)                                                &Dem_Cfg_PrimaryChronology[0]
#define Dem_Cfg_GetCustomTriggerTranslatedMemoryIdOfMemoryInfoTable(Index)                          DEM_CFG_MEMORYID_INVALID
#define Dem_Cfg_GetEventMemoryEntryStorageTriggerOfMemoryInfoTable(Index)                           DEM_MEMORY_STORAGE_TRIGGER_FAILED
#define Dem_Cfg_GetFirstEntryIndexOfMemoryInfoTable(Index)                                          DEM_CFG_ENTRY_PRIMARY_START_INDEX
#define Dem_Cfg_GetFirstEventOfMemoryInfoTable(Index)                                               [!"$g_GlobalPrimaryFirst"!]u
#define Dem_Cfg_GetLastEventOfMemoryInfoTable(Index)                                                [!"$g_GlobalPrimaryLast"!]u
#define Dem_Cfg_GetMaxNumberTimeSeriesSetsOfMemoryInfoTable(Index)                                  0u
#define Dem_Cfg_GetMaxSizeOfMemoryInfoTable(Index)                                                  [!"$g_PrimaryMemSize"!]u
#define Dem_Cfg_GetSRecNumTypeOfMemoryInfoTable(Index)                                              DEM_CFG_MEMORY_FF_RECNUM_CALCULATED
#define Dem_Cfg_IsTimeSeriesFifoSupportOfMemoryInfoTable(Index)                                     (((FALSE)) != FALSE)
#define Dem_Cfg_GetTimeSeriesSetsRecNumOffsetOfMemoryInfoTable(Index)                               0u
#define Dem_Cfg_GetTimeSeriesTranslatedMemoryIdOfMemoryInfoTable(Index)                             DEM_CFG_MEMORYID_INVALID
#define Dem_Cfg_GetMARIndexOfMonitorActivityRatioTable(Index)                                       65535u
#define Dem_Cfg_GetSMARIndexOfMonitorActivityRatioTable(Index)                                      65535u
#define Dem_Cfg_GetApplicationIdOfSatelliteInfo(Index)                                              INVALID_OSAPPLICATION
#define Dem_Cfg_GetEventCountOfSatelliteInfo(Index)                                                 [!"$g_TotalEventCount"!]u
#define Dem_Cfg_GetEventPrecompileDataTableIndEndIdxOfSatelliteInfo(Index)                          [!"$g_TotalEventCount"!]u
#define Dem_Cfg_GetEventPrecompileDataTableIndStartIdxOfSatelliteInfo(Index)                        0u
#define Dem_Cfg_IsEventPrecompileDataTableIndUsedOfSatelliteInfo(Index)                             (((TRUE)) != FALSE)
#define Dem_Cfg_GetSatelliteDataOfSatelliteInfo(Index)                                              &Dem_Cfg_SatelliteInfo[!"$g_MasterPartition"!].SatelliteData[0]
#define Dem_Cfg_GetSatelliteStatusOfSatelliteInfo(Index)                                            &Dem_Cfg_SatelliteInfo[!"$g_MasterPartition"!].SatelliteStatus
[!VAR "_sizeGetters" = "'CalibrationObdDtcTable|CallbackClearEventAllowed|CallbackDtcStatusChanged|CallbackGetFdc|CallbackJ1939DtcStatusChanged|ClearDTCTable|ClearDtcNotificationFinishTable|ClearDtcNotificationStartTable|ClientTable|CustomTimeSeriesFreezeFrameTable|CustomTriggerEntryIndexToNvBlockIndex|CustomTriggerEntryPtr|DTCSelectorTable|DataElementTable|DebounceHiResTable|DebounceLoResTable|DebounceTable|DtcGroupMask|DtcTable|DtrStatus|DtrTable|EnableConditionFulfilled|EnableConditionGroupCounter|EnableConditionGroupState|EnableConditionGroupTable|EnableConditionTable|EventCycleStatus|EventDataChanged|EventDataCommitNumber|EventEntryIndexToNvBlockIndex|EventEntryPtr|EventIndicatorData|EventInternalStatus|EventStatusChanged|EventTable|ExtendedDataRecordIteratorTable|FilterInfoTable|FreezeFrameIteratorTable|IndicatorAttributeTable|InitMonitorForEvent|InitMonitorsForFunc|J1939SpnsInExpandedFreezeFrameTable|MemoryCurrentCount|MemoryInfoTable|MemoryStatus|MonitorActivityRatioTable|ObdIumprUpdatePending|PrestorageIndex|PrimaryChronology|RatioIdTable|ReadoutBuffer|ReportedEventsOfFilter|RequestedEventIndicatorBits|SatelliteInfo|SpnToEventsWithRatioTable|StartIdx500miDenRatioTable|StorageConditionFulfilled|StorageConditionGroupCounter|StorageConditionGroupTable|StorageConditionTable|SupportedMidsTable|TimeSeriesEntryIndexToNvBlockIndex|TimeSeriesEntryTable|TimeSeriesSamplingProfileTable'"!][!//
[!LOOP "text:split($_sizeGetters, '|')"!][!//
#define Dem_Cfg_GetSizeOf[!"."!]()                                               Dem_Cfg_GetSizeOf[!"."!]OfPCConfig()
[!ENDLOOP!][!//
#define Dem_Cfg_IsUseOBDIIOrOBDonUDSInVariant()                                                     Dem_Cfg_IsUseOBDIIOrOBDonUDSInVariantOfPCConfig()
#define Dem_Cfg_IsUseOBDonUDSInVariant()                                                            Dem_Cfg_IsUseOBDonUDSInVariantOfPCConfig()
#define Dem_Cfg_IsUsePermanentInVariant()                                                           Dem_Cfg_IsUsePermanentInVariantOfPCConfig()
#define Dem_Cfg_IsUseWWHOBDInVariant()                                                              Dem_Cfg_IsUseWWHOBDInVariantOfPCConfig()
#define Dem_Cfg_IsUseZEVonUDSInVariant()                                                            Dem_Cfg_IsUseZEVonUDSInVariantOfPCConfig()
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCSetDataMacros  Dem_Cfg Set Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_SetAdminData(Value)                                                                 (*(Dem_Cfg_GetAdminDataOfPCConfig())) = (Value)
#define Dem_Cfg_SetAgingData(Value)                                                                 
#define Dem_Cfg_SetClearDTCTable(Index, Value)                                                      Dem_Cfg_GetClearDTCTableOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetCommitBuffer(Value)                                                              (*(Dem_Cfg_GetCommitBufferOfPCConfig())) = (Value)
#define Dem_Cfg_SetCycleCounterData(Value)                                                          
#define Dem_Cfg_SetDTCSelectorTable(Index, Value)                                                   Dem_Cfg_GetDTCSelectorTableOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetDebounceData(Value)                                                              
#define Dem_Cfg_SetDtrData(Value)                                                                   
#define Dem_Cfg_SetDtrStatus(Index, Value)                                                          
#define Dem_Cfg_SetEnableConditionFulfilled(Index, Value)                                           Dem_Cfg_GetEnableConditionFulfilledOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetEnableConditionGroupCounter(Index, Value)                                        Dem_Cfg_GetEnableConditionGroupCounterOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetEnableConditionGroupState(Index, Value)                                          Dem_Cfg_GetEnableConditionGroupStateOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetEventAvailableData(Value)                                                        
#define Dem_Cfg_SetEventCycleStatus(Index, Value)                                                   
#define Dem_Cfg_SetEventDataCommitNumber(Index, Value)                                              Dem_Cfg_GetEventDataCommitNumberOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetEventInternalStatus(Index, Value)                                                Dem_Cfg_GetEventInternalStatusOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetExtendedDataRecordIteratorTable(Index, Value)                                    Dem_Cfg_GetExtendedDataRecordIteratorTableOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetFilterInfoTable(Index, Value)                                                    Dem_Cfg_GetFilterInfoTableOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetFreezeFrameData(Value)                                                           
#define Dem_Cfg_SetFreezeFrameIteratorTable(Index, Value)                                           Dem_Cfg_GetFreezeFrameIteratorTableOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetMemoryCurrentCount(Index, Value)                                                 Dem_Cfg_GetMemoryCurrentCountOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetMemoryStatus(Index, Value)                                                       Dem_Cfg_GetMemoryStatusOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetMirrorData(Value)                                                                
#define Dem_Cfg_SetObdIumprData(Value)                                                              
#define Dem_Cfg_SetObdIumprUpdatePending(Index, Value)                                              
#define Dem_Cfg_SetPermanentData(Value)                                                             
#define Dem_Cfg_SetPrestorage(Value)                                                                
#define Dem_Cfg_SetPrestorageIndex(Index, Value)                                                    
#define Dem_Cfg_SetPrimaryChronology(Index, Value)                                                  Dem_Cfg_GetPrimaryChronologyOfPCConfig()[(Index)] = (Value)
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
#define Dem_Cfg_SetPrimaryEntry_[!"$_pi"!](Value)                                                            (*(Dem_Cfg_GetPrimaryEntry_[!"$_pi"!]OfPCConfig())) = (Value)
[!ENDFOR!][!//
#define Dem_Cfg_SetReadoutBuffer(Index, Value)                                                      Dem_Cfg_GetReadoutBufferOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetReportedEventsOfFilter(Index, Value)                                             Dem_Cfg_GetReportedEventsOfFilterOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetRequestedEventIndicatorBits(Index, Value)                                        Dem_Cfg_GetRequestedEventIndicatorBitsOfPCConfig()[(Index)] = (Value)
#define Dem_Cfg_SetRequestedIndicatorAttributes(Value)                                              (*(Dem_Cfg_GetRequestedIndicatorAttributesOfPCConfig())) = (Value)
#define Dem_Cfg_SetRingBuffer(Value)                                                                
[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
#define Dem_Cfg_SetSatelliteInfo[!"."!](Value)                                        (*(Dem_Cfg_GetSatelliteInfo[!"."!]OfPCConfig())) = (Value)
[!ENDIF!][!//
[!ENDLOOP!][!//
#define Dem_Cfg_SetStatusData(Value)                                                                (*(Dem_Cfg_GetStatusDataOfPCConfig())) = (Value)
#define Dem_Cfg_SetStorageConditionFulfilled(Index, Value)                                          
#define Dem_Cfg_SetStorageConditionGroupCounter(Index, Value)                                       
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCGetAddressOfDataMacros  Dem_Cfg Get Address Of Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_GetAddrAdminData()                                                                  (&Dem_Cfg_GetAdminData())
#define Dem_Cfg_GetAddrAgingData()                                                                  ((Dem_Cfg_AgingDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrCallbackClearEventAllowed(Index)                                             ((Dem_Cfg_CallbackClearEventAllowedPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrCallbackDtcStatusChanged(Index)                                              ((Dem_Cfg_CallbackDtcStatusChangedPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrCallbackGetFdc(Index)                                                        ((Dem_Cfg_CallbackGetFdcPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrCallbackJ1939DtcStatusChanged(Index)                                         ((Dem_Cfg_CallbackJ1939DtcStatusChangedPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrClearDTCTable(Index)                                                         (&Dem_Cfg_GetClearDTCTable(Index))
#define Dem_Cfg_GetAddrClearDtcNotificationFinishTable(Index)                                       ((Dem_Cfg_ClearDtcNotificationFinishTablePtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrClearDtcNotificationStartTable(Index)                                        ((Dem_Cfg_ClearDtcNotificationStartTablePtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrCommitBuffer()                                                               (&Dem_Cfg_GetCommitBuffer())
#define Dem_Cfg_GetAddrCycleCounterData()                                                           ((Dem_Cfg_CycleCounterDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrDTCSelectorTable(Index)                                                      (&Dem_Cfg_GetDTCSelectorTable(Index))
#define Dem_Cfg_GetAddrReadDataFuncOfDataElementTable(Index)                                        (&Dem_Cfg_GetReadDataFuncOfDataElementTable(Index))
#define Dem_Cfg_GetAddrDebounceData()                                                               ((Dem_Cfg_DebounceDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrDtrData()                                                                    ((Dem_Cfg_DtrDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrDtrStatus(Index)                                                             ((Dem_Cfg_DtrStatusPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrEnableConditionFulfilled(Index)                                              (&(Dem_Cfg_GetEnableConditionFulfilledOfPCConfig()[(Index)]))
#define Dem_Cfg_GetAddrEnableConditionGroupCounter(Index)                                           (&Dem_Cfg_GetEnableConditionGroupCounter(Index))
#define Dem_Cfg_GetAddrEnableConditionGroupState(Index)                                             (&Dem_Cfg_GetEnableConditionGroupState(Index))
#define Dem_Cfg_GetAddrEventAvailableData()                                                         ((Dem_Cfg_EventAvailableDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrEventCycleStatus(Index)                                                      ((Dem_Cfg_EventCycleStatusPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrEventDataChanged(Index)                                                      ((Dem_Cfg_EventDataChangedPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrEventDataCommitNumber(Index)                                                 (&Dem_Cfg_GetEventDataCommitNumber(Index))
#define Dem_Cfg_GetAddrEventInternalStatus(Index)                                                   (&Dem_Cfg_GetEventInternalStatus(Index))
#define Dem_Cfg_GetAddrEventStatusChanged(Index)                                                    ((Dem_Cfg_EventStatusChangedPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrExtendedDataRecordIteratorTable(Index)                                       (&Dem_Cfg_GetExtendedDataRecordIteratorTable(Index))
#define Dem_Cfg_GetAddrFilterInfoTable(Index)                                                       (&Dem_Cfg_GetFilterInfoTable(Index))
#define Dem_Cfg_GetAddrFreezeFrameData()                                                            ((Dem_Cfg_FreezeFrameDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrFreezeFrameIteratorTable(Index)                                              (&Dem_Cfg_GetFreezeFrameIteratorTable(Index))
#define Dem_Cfg_GetAddrInitMonitorForEvent(Index)                                                   (&Dem_Cfg_GetInitMonitorForEvent(Index))
#define Dem_Cfg_GetAddrInitMonitorsForFunc(Index)                                                   ((Dem_Cfg_InitMonitorsForFuncPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrMemoryCurrentCount(Index)                                                    (&Dem_Cfg_GetMemoryCurrentCount(Index))
#define Dem_Cfg_GetAddrMemoryStatus(Index)                                                          (&Dem_Cfg_GetMemoryStatus(Index))
#define Dem_Cfg_GetAddrMirrorData()                                                                 ((Dem_Cfg_MirrorDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrObdIumprData()                                                               ((Dem_Cfg_ObdIumprDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrObdIumprUpdatePending(Index)                                                 ((Dem_Cfg_ObdIumprUpdatePendingPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrPermanentData()                                                              ((Dem_Cfg_PermanentDataPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrPrestorage()                                                                 ((Dem_Cfg_PrestoragePtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrPrestorageIndex(Index)                                                       ((Dem_Cfg_PrestorageIndexPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrPrimaryChronology(Index)                                                     (&Dem_Cfg_GetPrimaryChronology(Index))
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
#define Dem_Cfg_GetAddrPrimaryEntry_[!"$_pi"!]()                                                             (&Dem_Cfg_GetPrimaryEntry_[!"$_pi"!]())
[!ENDFOR!][!//
#define Dem_Cfg_GetAddrReadoutBuffer(Index)                                                         (&Dem_Cfg_GetReadoutBuffer(Index))
#define Dem_Cfg_GetAddrReportedEventsOfFilter(Index)                                                (&Dem_Cfg_GetReportedEventsOfFilter(Index))
[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
#define Dem_Cfg_GetAddrSatelliteInfo[!"."!]()                                         (&Dem_Cfg_GetSatelliteInfo[!"."!]())
[!ENDIF!][!//
[!ENDLOOP!][!//
#define Dem_Cfg_GetAddrStatusData()                                                                 (&Dem_Cfg_GetStatusData())
#define Dem_Cfg_GetAddrStorageConditionFulfilled(Index)                                             ((Dem_Cfg_StorageConditionFulfilledPtrType)(NULL_PTR))
#define Dem_Cfg_GetAddrStorageConditionGroupCounter(Index)                                          ((Dem_Cfg_StorageConditionGroupCounterPtrType)(NULL_PTR))
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCHasMacros  Dem_Cfg Has Macros (PRE_COMPILE)
  \{
*/ 
[!CALL "Dem_EmitSwitchesAndHasCore", "mode"="'HAS'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCExistsEnumMacros  Dem_Cfg Exists Enum Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_ExistsDEM_CFG_DEBOUNCETYPE_COUNTEREventDebounceAlgorithmOfDebounceTable()           [!"node:when(contains($g_DebCol_Algo, 'DEM_CFG_DEBOUNCETYPE_COUNTER'), '(TRUE != FALSE)', '(FALSE != FALSE)')"!]
#define Dem_Cfg_ExistsDEM_CFG_DEBOUNCETYPE_TIMEREventDebounceAlgorithmOfDebounceTable()             [!"node:when(contains($g_DebCol_Algo, 'DEM_CFG_DEBOUNCETYPE_TIMER'), '(TRUE != FALSE)', '(FALSE != FALSE)')"!]
#define Dem_Cfg_ExistsDEM_CFG_DEBOUNCETYPE_EXTERNALEventDebounceAlgorithmOfDebounceTable()          [!"node:when(contains($g_DebCol_Algo, 'DEM_CFG_DEBOUNCETYPE_EXTERNAL'), '(TRUE != FALSE)', '(FALSE != FALSE)')"!]
#define Dem_Cfg_ExistsDEM_CFG_DEBOUNCETYPE_INVALIDEventDebounceAlgorithmOfDebounceTable()           [!"node:when(contains($g_DebCol_Algo, 'DEM_CFG_DEBOUNCETYPE_INVALID'), '(TRUE != FALSE)', '(FALSE != FALSE)')"!]
#define Dem_Cfg_ExistsDEM_EVENT_KIND_BSWEventKindOfEventPrecompileDataTable()                       [!"node:when(contains($g_EvCol_Kind, 'DEM_CFG_DEM_EVENT_KIND_BSW'), '(TRUE != FALSE)', '(FALSE != FALSE)')"!]
#define Dem_Cfg_ExistsDEM_EVENT_KIND_SWCEventKindOfEventPrecompileDataTable()                       [!"node:when(contains($g_EvCol_Kind, 'DEM_CFG_DEM_EVENT_KIND_SWC'), '(TRUE != FALSE)', '(FALSE != FALSE)')"!]
#define Dem_Cfg_ExistsDEM_EVENT_SIGNIFICANCE_OCCURRENCEEventSignificanceOfEventPrecompileDataTable() [!"node:when(contains($g_EvCol_Sig, 'DEM_CFG_DEM_EVENT_SIGNIFICANCE_OCCURRENCE'), '(TRUE != FALSE)', '(FALSE != FALSE)')"!]
#define Dem_Cfg_ExistsDEM_EVENT_SIGNIFICANCE_FAULTEventSignificanceOfEventPrecompileDataTable()     [!"node:when(contains($g_EvCol_Sig, 'DEM_CFG_DEM_EVENT_SIGNIFICANCE_FAULT'), '(TRUE != FALSE)', '(FALSE != FALSE)')"!]
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCIncrementDataMacros  Dem_Cfg Increment Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_IncClearDTCTable(Index)                                                             Dem_Cfg_GetClearDTCTable(Index)++
#define Dem_Cfg_IncDTCSelectorTable(Index)                                                          Dem_Cfg_GetDTCSelectorTable(Index)++
#define Dem_Cfg_IncDtrStatus(Index)                                                                 
#define Dem_Cfg_IncEnableConditionGroupCounter(Index)                                               Dem_Cfg_GetEnableConditionGroupCounter(Index)++
#define Dem_Cfg_IncEnableConditionGroupState(Index)                                                 Dem_Cfg_GetEnableConditionGroupState(Index)++
#define Dem_Cfg_IncEventCycleStatus(Index)                                                          
#define Dem_Cfg_IncEventDataCommitNumber(Index)                                                     Dem_Cfg_GetEventDataCommitNumber(Index)++
#define Dem_Cfg_IncEventInternalStatus(Index)                                                       Dem_Cfg_GetEventInternalStatus(Index)++
#define Dem_Cfg_IncMemoryCurrentCount(Index)                                                        Dem_Cfg_GetMemoryCurrentCount(Index)++
#define Dem_Cfg_IncMemoryStatus(Index)                                                              Dem_Cfg_GetMemoryStatus(Index)++
#define Dem_Cfg_IncMirrorData()                                                                     
#define Dem_Cfg_IncPrestorageIndex(Index)                                                           
#define Dem_Cfg_IncPrimaryChronology(Index)                                                         Dem_Cfg_GetPrimaryChronology(Index)++
#define Dem_Cfg_IncRequestedEventIndicatorBits(Index)                                               Dem_Cfg_GetRequestedEventIndicatorBits(Index)++
#define Dem_Cfg_IncRequestedIndicatorAttributes()                                                   Dem_Cfg_GetRequestedIndicatorAttributes()++
#define Dem_Cfg_IncRingBuffer()                                                                     
#define Dem_Cfg_IncStorageConditionGroupCounter(Index)                                              
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCDecrementDataMacros  Dem_Cfg Decrement Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_DecClearDTCTable(Index)                                                             Dem_Cfg_GetClearDTCTable(Index)--
#define Dem_Cfg_DecDTCSelectorTable(Index)                                                          Dem_Cfg_GetDTCSelectorTable(Index)--
#define Dem_Cfg_DecDtrStatus(Index)                                                                 
#define Dem_Cfg_DecEnableConditionGroupCounter(Index)                                               Dem_Cfg_GetEnableConditionGroupCounter(Index)--
#define Dem_Cfg_DecEnableConditionGroupState(Index)                                                 Dem_Cfg_GetEnableConditionGroupState(Index)--
#define Dem_Cfg_DecEventCycleStatus(Index)                                                          
#define Dem_Cfg_DecEventDataCommitNumber(Index)                                                     Dem_Cfg_GetEventDataCommitNumber(Index)--
#define Dem_Cfg_DecEventInternalStatus(Index)                                                       Dem_Cfg_GetEventInternalStatus(Index)--
#define Dem_Cfg_DecMemoryCurrentCount(Index)                                                        Dem_Cfg_GetMemoryCurrentCount(Index)--
#define Dem_Cfg_DecMemoryStatus(Index)                                                              Dem_Cfg_GetMemoryStatus(Index)--
#define Dem_Cfg_DecMirrorData()                                                                     
#define Dem_Cfg_DecPrestorageIndex(Index)                                                           
#define Dem_Cfg_DecPrimaryChronology(Index)                                                         Dem_Cfg_GetPrimaryChronology(Index)--
#define Dem_Cfg_DecRequestedEventIndicatorBits(Index)                                               Dem_Cfg_GetRequestedEventIndicatorBits(Index)--
#define Dem_Cfg_DecRequestedIndicatorAttributes()                                                   Dem_Cfg_GetRequestedIndicatorAttributes()--
#define Dem_Cfg_DecRingBuffer()                                                                     
#define Dem_Cfg_DecStorageConditionGroupCounter(Index)                                              
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCAddDataMacros  Dem_Cfg Add Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_AddClearDTCTable(Index, Value)                                                      Dem_Cfg_SetClearDTCTable(Index, (Dem_Cfg_GetClearDTCTable(Index) + Value))
#define Dem_Cfg_AddDTCSelectorTable(Index, Value)                                                   Dem_Cfg_SetDTCSelectorTable(Index, (Dem_Cfg_GetDTCSelectorTable(Index) + Value))
#define Dem_Cfg_AddDtrStatus(Index, Value)                                                          
#define Dem_Cfg_AddEnableConditionGroupCounter(Index, Value)                                        Dem_Cfg_SetEnableConditionGroupCounter(Index, (Dem_Cfg_GetEnableConditionGroupCounter(Index) + Value))
#define Dem_Cfg_AddEnableConditionGroupState(Index, Value)                                          Dem_Cfg_SetEnableConditionGroupState(Index, (Dem_Cfg_GetEnableConditionGroupState(Index) + Value))
#define Dem_Cfg_AddEventCycleStatus(Index, Value)                                                   
#define Dem_Cfg_AddEventDataCommitNumber(Index, Value)                                              Dem_Cfg_SetEventDataCommitNumber(Index, (Dem_Cfg_GetEventDataCommitNumber(Index) + Value))
#define Dem_Cfg_AddEventInternalStatus(Index, Value)                                                Dem_Cfg_SetEventInternalStatus(Index, (Dem_Cfg_GetEventInternalStatus(Index) + Value))
#define Dem_Cfg_AddMemoryCurrentCount(Index, Value)                                                 Dem_Cfg_SetMemoryCurrentCount(Index, (Dem_Cfg_GetMemoryCurrentCount(Index) + Value))
#define Dem_Cfg_AddMemoryStatus(Index, Value)                                                       Dem_Cfg_SetMemoryStatus(Index, (Dem_Cfg_GetMemoryStatus(Index) + Value))
#define Dem_Cfg_AddMirrorData(Value)                                                                
#define Dem_Cfg_AddPrestorageIndex(Index, Value)                                                    
#define Dem_Cfg_AddPrimaryChronology(Index, Value)                                                  Dem_Cfg_SetPrimaryChronology(Index, (Dem_Cfg_GetPrimaryChronology(Index) + Value))
#define Dem_Cfg_AddRequestedEventIndicatorBits(Index, Value)                                        Dem_Cfg_SetRequestedEventIndicatorBits(Index, (Dem_Cfg_GetRequestedEventIndicatorBits(Index) + Value))
#define Dem_Cfg_AddRequestedIndicatorAttributes(Value)                                              Dem_Cfg_SetRequestedIndicatorAttributes((Dem_Cfg_GetRequestedIndicatorAttributes() + Value))
#define Dem_Cfg_AddRingBuffer(Value)                                                                
#define Dem_Cfg_AddStorageConditionGroupCounter(Index, Value)                                       
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCSubstractDataMacros  Dem_Cfg Substract Data Macros (PRE_COMPILE)
  \{
*/ 
#define Dem_Cfg_SubClearDTCTable(Index, Value)                                                      Dem_Cfg_SetClearDTCTable(Index, (Dem_Cfg_GetClearDTCTable(Index) - Value))
#define Dem_Cfg_SubDTCSelectorTable(Index, Value)                                                   Dem_Cfg_SetDTCSelectorTable(Index, (Dem_Cfg_GetDTCSelectorTable(Index) - Value))
#define Dem_Cfg_SubDtrStatus(Index, Value)                                                          
#define Dem_Cfg_SubEnableConditionGroupCounter(Index, Value)                                        Dem_Cfg_SetEnableConditionGroupCounter(Index, (Dem_Cfg_GetEnableConditionGroupCounter(Index) - Value))
#define Dem_Cfg_SubEnableConditionGroupState(Index, Value)                                          Dem_Cfg_SetEnableConditionGroupState(Index, (Dem_Cfg_GetEnableConditionGroupState(Index) - Value))
#define Dem_Cfg_SubEventCycleStatus(Index, Value)                                                   
#define Dem_Cfg_SubEventDataCommitNumber(Index, Value)                                              Dem_Cfg_SetEventDataCommitNumber(Index, (Dem_Cfg_GetEventDataCommitNumber(Index) - Value))
#define Dem_Cfg_SubEventInternalStatus(Index, Value)                                                Dem_Cfg_SetEventInternalStatus(Index, (Dem_Cfg_GetEventInternalStatus(Index) - Value))
#define Dem_Cfg_SubMemoryCurrentCount(Index, Value)                                                 Dem_Cfg_SetMemoryCurrentCount(Index, (Dem_Cfg_GetMemoryCurrentCount(Index) - Value))
#define Dem_Cfg_SubMemoryStatus(Index, Value)                                                       Dem_Cfg_SetMemoryStatus(Index, (Dem_Cfg_GetMemoryStatus(Index) - Value))
#define Dem_Cfg_SubMirrorData(Value)                                                                
#define Dem_Cfg_SubPrestorageIndex(Index, Value)                                                    
#define Dem_Cfg_SubPrimaryChronology(Index, Value)                                                  Dem_Cfg_SetPrimaryChronology(Index, (Dem_Cfg_GetPrimaryChronology(Index) - Value))
#define Dem_Cfg_SubRequestedEventIndicatorBits(Index, Value)                                        Dem_Cfg_SetRequestedEventIndicatorBits(Index, (Dem_Cfg_GetRequestedEventIndicatorBits(Index) - Value))
#define Dem_Cfg_SubRequestedIndicatorAttributes(Value)                                              Dem_Cfg_SetRequestedIndicatorAttributes((Dem_Cfg_GetRequestedIndicatorAttributes() - Value))
#define Dem_Cfg_SubRingBuffer(Value)                                                                
#define Dem_Cfg_SubStorageConditionGroupCounter(Index, Value)                                       
/** 
  \}
*/ 

/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  Dem_CfgLTHasMacros  Dem_Cfg Has Macros (LINK)
  \{
*/ 
#define Dem_HasLTConfig()                                                                           (FALSE != FALSE)
/** 
  \}
*/ 

/** 
  \}
*/ 
[!ENDMACRO!][!//
[!//
[!ENDIF!][!//
