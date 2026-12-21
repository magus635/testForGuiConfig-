[!/* Dem_CslTypes.m - Pure EB DemGen + CSL data types & structs for Dem_Lcfg.h */!][!//
[!IF "not(var:defined('DEM_CSL_TYPES_M'))"!][!//
[!VAR "DEM_CSL_TYPES_M" = "'1'"!][!//
[!INCLUDE "Dem_CslTables.m"!][!//
[!//
[!/* =========================================================================
 * DemGen Data Types & Structures (emitted BEFORE CSL typedefs per DemLcfgHJet)
 * ========================================================================= */!][!//
[!MACRO "Dem_EmitDemGenTypes"!][!//
[!VAR "_indBitsArraySize" = "$g_IndAttrBitFieldBlocks"!][!//
[!VAR "_maxSrec" = "num:i($g_PrimaryMaxSrecSize)"!][!//
[!VAR "_numSrecs" = "num:i($g_PrimaryNumSrecs)"!][!//
[!VAR "_ovflSize" = "num:i($g_AdminOverflowCount)"!][!//
[!VAR "_cycCntSize" = "num:i($g_CycleCount)"!][!//
[!VAR "_evtCntSize" = "num:i($g_TotalEventCount)"!][!//
[!VAR "_repEvtWords" = "num:i($g_ReportedEventsWords)"!][!//
[!VAR "_prestoCnt" = "num:i($g_MaxPrestoredFF + 1)"!][!//
typedef uint8                                                         Dem_Cfg_EventIndicatorAttributeBitFieldType[[!"$_indBitsArraySize"!]];    /* An indicator attribute is assigned to the event referencing this bitfield if the bit with bit position equal to its id in the IndicatorAttributeTable is set. */ 

typedef struct Dem_Cfg_TimeSeriesEntryCompanionType_s {
  uint8 ClientCounter;
  uint8 ReadoutStatus;
}                                                                     Dem_Cfg_TimeSeriesEntryCompanionType; 

typedef P2VAR(uint8, TYPEDEF, DEM_SHARED_DATA)                        Dem_Cfg_TimeSeriesRingBufferDataPtrType; 

typedef struct Dem_Cfg_RingBufferType_s {
  uint8 CurrentIndex[ 1 /*unused*/];
  uint8 SampleCount[ 1 /*unused*/];
}                                                                     Dem_Cfg_RingBufferType; 

typedef uint16                                                        Dem_Cfg_MaxDebounceValuesType; 

typedef uint8                                                         Dem_Cfg_DebounceLoResTimerType; 

typedef volatile P2VAR(Dem_Com_ProcessorWordType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ProcessorWordPtrType; 

typedef volatile P2VAR(Dem_SatelliteData_DataType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_SatelliteDataPtrType; 

typedef volatile P2VAR(Dem_SatelliteData_ExtendedDataType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_SatelliteExtendedDataPtrType; 

typedef volatile P2CONST(Dem_SatelliteData_ExtendedDataType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_SatelliteExtendedDataConstPtrType; 

typedef volatile P2VAR(Dem_Cfg_MaxDebounceValuesType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_MaxDebounceValuesPtrType; 

typedef volatile P2CONST(Dem_Cfg_MaxDebounceValuesType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_MaxDebounceValuesConstPtrType; 

typedef P2VAR(Dem_Cfg_DebounceLoResTimerType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_DebounceLoResTimerPtrType; 

typedef P2CONST(Dem_Cfg_DebounceLoResTimerType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_DebounceLoResTimerConstPtrType; 

[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
typedef struct Dem_Cfg_SatelliteInfoType[!"."!]_s {
  volatile Dem_SatelliteData_DataType SatelliteData[ [!"$_evtCntSize"!] ];
  volatile Dem_Com_ProcessorWordType  SatelliteStatus;
}                                                                     Dem_Cfg_SatelliteInfoType[!"."!];    /* Data structure for DEM satellite on partition "[!"."!]" */ 

[!ENDIF!][!//
[!ENDLOOP!][!//

typedef uint8                                                         Dem_RatioIdIndexType; 

typedef struct Dem_Cfg_AdminDataType_s {
  uint16                    ImplementationVersion;
  uint16                    ConfigurationId;
  Dem_Com_ProcessorWordType MemoryOverflow[ [!"$_ovflSize"!] /*DEM_CFG_MAX_SIZE_OVERFLOWINDICATOR*/];  /* (DEM_CFG_DATA_OVFLIND == STD_ON) || (DEM_CFG_SUPPORT_OVFLIND_API == STD_ON) */
  uint16                    CycleCounter[ [!"$_cycCntSize"!] /*DEM_CFG_GLOBAL_CYCLE_COUNT*/];
}                                                                     Dem_Cfg_AdminDataType; 

typedef struct Dem_Cfg_StatusDataType_s {
  uint16         FirstFailedEvent;
  uint16         FirstConfirmedEvent;
  uint16         MostRecentFailedEvent;
  uint16         MostRecentConfmdEvent;
  uint8          TripCount[ [!"$_evtCntSize"!] /*DEM_G_NUMBER_OF_EVENTS (incl. #0)*/];           /* (DEM_CFG_SUPPORT_MULTITRIP == STD_ON) || use HealingCycleCounter */
  volatile uint8 EventStatus[ [!"$_evtCntSize"!] /*DEM_G_NUMBER_OF_EVENTS (incl. #0)*/];
}                                                                     Dem_Cfg_StatusDataType; 

typedef struct Dem_Cfg_PrimaryEntryType_s {
  uint32 Timestamp;
  uint16 AgingTargetCycle;
  uint16 EventId;
  uint8  SnapshotData[ [!"$_numSrecs"!] /*DEM_CFG_MAX_NUM_SNAPSHOTS*/][ [!"$_maxSrec"!] /*DEM_CFG_MAX_SIZE_SNAPSHOT*/];  /* (DEM_CFG_SUPPORT_SRECS == STD_ON) */
  uint8  OccurrenceCounter;
  uint8  SnapshotHeader;                                                                     /* (DEM_CFG_SUPPORT_SRECS == STD_ON) */
  uint8  SnapshotHeaderFifo;                                                                 /* (DEM_CFG_SUPPORT_SRECS == STD_ON) */
}                                                                     Dem_Cfg_PrimaryEntryType; 

typedef P2VAR(Dem_Cfg_PrimaryEntryType, TYPEDEF, DEM_SHARED_DATA)     Dem_Cfg_SharedEventEntryPtrType; 

typedef P2CONST(Dem_Cfg_PrimaryEntryType, TYPEDEF, DEM_SHARED_DATA)   Dem_Cfg_ConstSharedEventEntryPtrType; 

typedef struct Dem_Cfg_TimeSeriesEntryBaseType_s {
  uint32  Timestamp;
  uint16  EventId;
  boolean AllSetsStored[ 1 /*DEM_CFG_TIMESERIES_MAX_NUMBER_OF_SERIES*/];        /* Indicates whether all sets are stored. */
  uint8   NextSetId[ 1 /*DEM_CFG_TIMESERIES_MAX_NUMBER_OF_SERIES*/];            /* The next set index to be stored/updated. */
}                                                                     Dem_Cfg_TimeSeriesEntryBaseType; 

typedef P2VAR(Dem_Cfg_TimeSeriesEntryBaseType, TYPEDEF, DEM_NVM_DATA) Dem_Cfg_TimeSeriesEntryBasePtrType; 

typedef P2VAR(uint8, TYPEDEF, DEM_SHARED_DATA)                        Dem_Cfg_SharedTimeSeriesSnapshotDataPtrType; 

typedef struct Dem_Cfg_PermanentDataEntryType_s { /* Unused typedef, as DEM_CFG_GLOBAL_PERMANENT_SIZE= [!"$g_MaxPermanent"!] */
  uint16 EventId;
  uint8  Status;
}                                                                     Dem_Cfg_PermanentDataEntryType; 

typedef struct Dem_Cfg_PermanentDataType_s { /* Unused typedef, as DEM_CFG_GLOBAL_PERMANENT_SIZE= [!"$g_MaxPermanent"!] */
  Dem_Cfg_PermanentDataEntryType PermanentDataEntry[ [!"node:when($g_MaxPermanent > 0, $g_MaxPermanent, '1 /*unused*/')"!] ];
  uint16                         InitPattern;
}                                                                     Dem_Cfg_PermanentDataType; 

typedef struct Dem_Cfg_FreezeFrameDataEntryType_s { /* Unused typedef, as DEM_CFG_GLOBAL_FREEZEFRAME_SIZE= [!"$g_MaxObdFF"!] */
  volatile uint16 EventId;
  uint8           FreezeFrameData[ 1 /*DEM_CFG_MAX_NUM_OBDFREEZEFRAME*/][ 1 /*unused*/];
}                                                                     Dem_Cfg_FreezeFrameDataEntryType; 

typedef Dem_Cfg_FreezeFrameDataEntryType                              Dem_Cfg_FreezeFrameDataType[[!"node:when($g_MaxObdFF > 0, $g_MaxObdFF, 1)"!]];        /* size: [unused] Unused typedef, as ((DEM_CFG_HAS_OBDII_ENABLED == STD_OFF) && (DEM_CFG_SUPPORT_OBDONUDS == STD_OFF)) */ 

typedef sint16                                                        Dem_Cfg_DebounceDataType[[!"node:when($g_DebounceStorageCount > 0, $g_DebounceStorageCount, 1)"!]];           /* size: [unused] Unused typedef, as DEM_CFG_GLOBAL_DEBOUNCE_STORAGE_EVENT_COUNT= [!"$g_DebounceStorageCount"!] */ 

typedef uint8                                                         Dem_Cfg_EventAvailableDataType[[!"num:i((($g_TotalEventCount - 1) div 8) + 1)"!]];     /* size: [ceiling( DEM_G_NUMBER_OF_EVENTS / 8 )] Unused typedef, as DEM_CFG_SUPPORT_EVENTAVAILABLE_NV==STD_OFF */ 

typedef struct Dem_Cfg_ObdIumprDataType_s { /* Unused typedef, as DEM_G_NUMBER_OF_RATIO_IDS = 0 && DEM_MONITOR_ACTIVITY_DATA is not used */
  uint16 GeneralDenominator;
  uint8  DenominatorConditionStatusReached;
  uint8  DenominatorConditionStatusInhibited;
  uint8  GlobalHybridStatus;
  uint8  GlobalNumeratorsLocked;
}                                                                     Dem_Cfg_ObdIumprDataType; 

typedef struct Dem_Cfg_DtrDataType_s { /* Unused typedef, as DEM_CFG_MAX_NUMBER_CONFIGURABLE_DTRS = 0 */
  uint16 TestValue[ 1 /*unused*/];
  uint16 LowLimValue[ 1 /*unused*/];
  uint16 UppLimValue[ 1 /*unused*/];
}                                                                     Dem_Cfg_DtrDataType; 

typedef struct Dem_Cfg_AgingDataType_s { /* Unused typedef, as DEM_CFG_SUPPORT_AGING_FOR_ALL_DTCS==STD_OFF && DEM_CFG_DATA_AGED_COUNTER==STD_OFF */
  uint8 AgedCounter[ 1 /*unused*/];
}                                                                     Dem_Cfg_AgingDataType; 

typedef struct Dem_Cfg_CycleCounterDataType_s { /* Unused typedef, as DEM_CFG_SUPPORT_MEM_INDEPENDENT_CYCLE_COUNTERS==STD_OFF */
  uint8 FaultPendingCounter[ 1 /*unused*/];
}                                                                     Dem_Cfg_CycleCounterDataType; 

typedef struct Dem_Cfg_PrestorageEntryType_s { /* Unused typedef, as DEM_CFG_GLOBAL_PRESTORED_FF_SIZE= [!"$g_MaxPrestoredFF"!] */
  uint16 EventId;                                                               /* An allocated buffer element holds here the EventId. When this buffer element is part of the free list, it is the index of next free buffer. */
  uint8  SnapshotData[ [!"$_maxSrec"!] /*DEM_CFG_MAX_SIZE_SNAPSHOT*/];                       /* (DEM_CFG_SUPPORT_SRECS == STD_ON) */
  uint8  State;
}                                                                     Dem_Cfg_PrestorageEntryType; 

typedef Dem_Cfg_PrestorageEntryType                                   Dem_Cfg_PrestorageType[[!"$_prestoCnt"!]];             /* size: [1 + DEM_CFG_GLOBAL_PRESTORED_FF_SIZE] */ 

typedef struct Dem_Cfg_CustomTriggerEntryType_s { /* Unused typedef, as DEM_CFG_SUPPORT_CUSTOMTRIGGER_SREC ==STD_OFF || DEM_CFG_SUPPORT_CUSTOMTRIGGER_TSSR == STD_OFF */
  uint32 Timestamp;
  uint16 EventId;
}                                                                     Dem_Cfg_CustomTriggerEntryType; 

typedef P2VAR(Dem_Cfg_CustomTriggerEntryType, TYPEDEF, DEM_SHARED_DATA) Dem_Cfg_CustomTriggerEntryPtrType; 

typedef uint8                                                         Dem_Cfg_NvBlockIndexType;              /* Datatype used to access Dem_Cfg_NvBlockId[], Dem_Cfg_NvBlockDataSize[], Dem_Cfg_NvBlockDataPtr[] and other Nv*[] arrays. */ 

typedef uint32                                                        Dem_Cfg_EntryIndexType;                /* Datatype used to access all types of entries (Dem_Cfg_EventEntry[], Dem_Cfg_TimeSeriesEntry[]) */ 

typedef uint8                                                         Dem_Cfg_DtrStatusType; 


typedef union Dem_Cfg_Union_ChronoIterType_u { /* PRQA S 0750 */ /* MD_MSR_Union */
  Dem_Cfg_EntryIndexType  ChronoIter;                                           /* chronology iterator for chronological order filtering */
  uint16                  EventIndex;                                           /* Event Id used for linear order filtering */
  uint8                   PermanentIndex;                                       /* permanent entry iterator for permanent filtering */
  Dem_ERec_EventIterType  ERecIterator;                                         /* Iterator for events referencing a specific extended data record */
  Dem_Cfg_ComplexIterType SpnIterator;                                          /* Suspect Parameter Number iterator */
}                                                                     Dem_Cfg_Union_ChronoIterType; 


typedef union Dem_Cfg_Union_TableIndexType_u { /* PRQA S 0750 */ /* MD_MSR_Union */
  uint8                 ReadinessGroupId;                                       /* Readiness Group Id */
  Dem_Cfg_ERecIndexType DataCollectionTableIdx;                                 /* Data collection table index of extended data record */
}                                                                     Dem_Cfg_Union_TableIndexType; 

typedef Dem_Com_ProcessorWordType                                     Dem_Cfg_ProcessedCombinedDTCGroupType[1];    /* size: [1] (DEM_CFG_SUPPORT_TYPE2_COMBINATION == STD_OFF) */ 


typedef struct Dem_Cfg_FilterData_InfoType_s {
  Dem_Cfg_Union_ChronoIterType            Iterator;                             /* Chronology Iterator */
  Dem_FilterData_DTCFilteringStrategyType FilterDtcStrategy;                    /* Active DTC filtering strategy */
  uint16                                  EventId;                              /* Event Id for J1939 Freeze Frame filtering */
  uint16                                  MemoryId;                             /* Filtered event memory */
  uint16                                  NumberOfDTCsTested;                   /* Counter for limiting number of tested DTCs during J1939Dcm DTC filtering */
  Dem_Cfg_Union_TableIndexType            TableIndex;                           /* Table Index for filtering */
  Dem_DTCSeverityType                     SeverityMask;                         /* Severity mask filter */
  Dem_FilterData_FilterType               FilterState;                          /* Filter state */
  Dem_J1939DcmDTCStatusFilterType         DTCStatusFilterType;                  /* J1939Dcm DTC status filter type */
  sint8                                   FaultDetectionCounter;                /* FaultDetectionCounter for FDC filter */
  uint8                                   StatusMask;                           /* Status mask filter */
  uint8                                   FilterFlags;                          /* Filter flags */
  uint8                                   NodeIndex;                            /* Node Index */
}                                                                     Dem_Cfg_FilterData_InfoType; 


typedef struct Dem_Cfg_SnapshotEntry_Handle_s {
  Dem_Cfg_EntryIndexType EventEntryIndex;                                       /* Event entry handle */
  uint16                 EventId;                                               /* Event ID */
  Dem_Cfg_SRecIndexType  SnapshotIteratorIndex;                                 /* snapshot record index */
  uint8                  SnapshotEntryIndex;                                    /* Snapshot entry index */
  uint8                  SnapshotFifoEntryIndex;                                /* Snapshot Fifo entry index */
}                                                                     Dem_Cfg_SnapshotEntry_IterType; 

typedef P2VAR(Dem_Cfg_SnapshotEntry_IterType, TYPEDEF, AUTOMATIC)     Dem_Cfg_SnapshotEntry_IterPtrType;     /* PRQA S 0779 */ /* MD_MSR_Rule5.2 */ 


typedef struct Dem_Cfg_FreezeFrameIterator_FilterType_s {
  Dem_Cfg_SnapshotEntry_IterType        SnapshotEntryIter;                      /* Iterator for the snapshot entries */
  Dem_Cfg_EntryIndexType                EventEntryIndex;                        /* Index of current event entry used for reading out freeze frames */
  Dem_Cfg_EntryIndexType                TimeSeriesEntryIndex;                   /* Index of current time series entry used for reading out time series freeze frames */
  Dem_Cfg_EntryIndexType                CustomTriggerEntryIndex;                /* Index of current custom trigger entry used for reading out custom triggered freeze frames */
  Dem_Cfg_ComplexIterType               CustomTriggerTssrIter;                  /* Custom triggered time series iterator position */
  Dem_Cfg_ComplexIterType               SpnIter;                                /* Iterator for the SPNs in the J1939 expanded Freeze Frame */
  uint16                                EventId;                                /* Event Id for J1939 Freeze Frame filtering */
  Dem_FreezeFrameIterator_DTCFormatType FilterDTCFormat;                        /*  DTCFormat: UDS, OBD, J1939, INIT (no filter)  */
  Dem_J1939DcmSetFreezeFrameFilterType  FreezeFrameKind;                        /* Freeze Frame Kind for J1939 Freeze Frame filtering */
  boolean                               CustomTriggerEntryReadStatus;           /* Flag to indicate whether the readout of the current custom trigger entry has been started */
  uint8                                 TimeSeriesRecordNumber;                 /* time series iterator position */
  uint8                                 NodeIndex;                              /* Node Index for J1939 Freeze Frame filtering */
  uint8                                 FilterState;                            /* Filter state for J1939 Freeze Frame filtering */
}                                                                     Dem_Cfg_FreezeFrameIterator_FilterType; 


typedef struct Dem_Cfg_ExtendedDataRecordIterator_FilterType_s {
  Dem_ERec_EventIterType ERecIterator;                                          /* Iterator for events of extended data record */
  Dem_Cfg_EntryIndexType StoredEventEntryIndex;                                 /* Index to next event entry */
  Dem_DTCOriginType      DTCOrigin;                                             /* Dtc origin */
  Dem_Cfg_ERecIndexType  DataCollectionTableIdx;                                /* Data collection table index of extended data record */
  Dem_DTCFormatType      DTCFormat;                                             /* Dtc format */
}                                                                     Dem_Cfg_ExtendedDataRecordIterator_FilterType; 

typedef Dem_Com_ProcessorWordType                                     Dem_Cfg_ReportedEventsType[[!"$_repEvtWords"!]];         /* size: [ceiling( DEM_G_NUMBER_OF_EVENTS / 32 )] */ 

typedef uint8                                                         Dem_Cfg_PrestorageIndexType;           /* Span the index values of buffer slots in Dem_Cfg_Prestorage[] */ 


typedef union Dem_Cfg_CommitBufferType_u { /* PRQA S 0750 */ /* MD_MSR_Union */
  uint8                    mRaw[ 1 ];
  Dem_Cfg_AdminDataType    mAdmin;
  Dem_Cfg_StatusDataType   mStatus;
  Dem_Cfg_PrimaryEntryType mPrimary;
}                                                                     Dem_Cfg_CommitBufferType; 


typedef struct Dem_Cfg_DTCReadoutBuffer_ExtendedDataIteratorType_s {
  Dem_ERec_RecordIterType ExtendedRecordIter;                                   /* Iterator for the extended entries */
  uint8                   ExtendedEntryIndex;                                   /* Extended entry index */
}                                                                     Dem_Cfg_DTCReadoutBuffer_ExtendedDataIteratorType; 

typedef P2VAR(Dem_Cfg_DTCReadoutBuffer_ExtendedDataIteratorType, TYPEDEF, AUTOMATIC) Dem_Cfg_DTCReadoutBuffer_ExtendedDataIteratorPtrType;    /* PRQA S 0779 */ /* MD_MSR_Rule5.2 */ 

typedef P2CONST(Dem_Cfg_DTCReadoutBuffer_ExtendedDataIteratorType, TYPEDEF, AUTOMATIC) Dem_Cfg_DTCReadoutBuffer_ExtendedDataIteratorConstPtrType;    /* PRQA S 0779 */ /* MD_MSR_Rule5.2 */ 


typedef struct Dem_Cfg_DTCReadoutBuffer_SnapshotDataIteratorType_s {
  Dem_Cfg_SnapshotEntry_IterType SnapshotEntryIter;                             /* Iterator for the snapshot entries */
  Dem_Cfg_ComplexIterType        SourceIterator;                                /* Iterator for the different sources */
}                                                                     Dem_Cfg_DTCReadoutBuffer_SnapshotDataIteratorType; 

typedef P2VAR(Dem_Cfg_DTCReadoutBuffer_SnapshotDataIteratorType, TYPEDEF, AUTOMATIC) Dem_Cfg_DTCReadoutBuffer_SnapshotDataIteratorPtrType;    /* PRQA S 0779 */ /* MD_MSR_Rule5.2 */ 

typedef P2CONST(Dem_Cfg_DTCReadoutBuffer_SnapshotDataIteratorType, TYPEDEF, AUTOMATIC) Dem_Cfg_DTCReadoutBuffer_SnapshotDataIteratorConstPtrType;    /* PRQA S 0779 */ /* MD_MSR_Rule5.2 */ 


typedef struct Dem_Cfg_ReadOutBufferFreezeFrameDataEntryType_s {
  uint8   ObdFreezeFrame[ 1 /*DEM_CFG_MAX_NUM_OBDFREEZEFRAME*/][ 1 /*unused*/];
  boolean IsStored;                                                              /* TRUE if event has stored OBD Freeze Frame */
}                                                                     Dem_Cfg_ReadOutBufferFreezeFrameDataEntryType; 

typedef P2VAR(Dem_Cfg_ReadOutBufferFreezeFrameDataEntryType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ReadOutBufferFreezeFrameDataEntryPtrType; 


typedef struct Dem_Cfg_ReadoutBufferDataType_s {
  Dem_Cfg_PrimaryEntryType                          Data;                       /* Backed event data */
  Dem_Cfg_DTCReadoutBuffer_ExtendedDataIteratorType ExtendedIterator;           /* Internal state for reporting ExtendedData record(s) */
  Dem_Cfg_DTCReadoutBuffer_SnapshotDataIteratorType SnapshotIterator;           /* Internal state for reporting SnapshotData record(s) */
  uint16                                            EventId;                    /* Subevent ID */
}                                                                     Dem_Cfg_ReadoutBufferDataType; 

typedef P2VAR(Dem_Cfg_ReadoutBufferDataType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ReadoutBufferDataPtrType; 


typedef struct Dem_Cfg_ReadoutMemIndeCounterType_s { /* Unused typedef, as DEM_CFG_SUPPORT_MEM_INDEPENDENT_CYCLE_COUNTERS==STD_OFF */
  uint8 FaultPendingCounter;
}                                                                     Dem_Cfg_ReadoutMemIndeCounterType; 

typedef P2CONST(Dem_Cfg_ReadoutMemIndeCounterType, TYPEDEF, AUTOMATIC) Dem_Cfg_ReadoutMemIndeCounterConstPtrType;    /* PRQA S 0779 */ /* MD_MSR_Rule5.2 */ 


typedef struct Dem_Cfg_ReadoutBufferEntryType_s {
  Dem_Cfg_ReadoutBufferDataType                 ReadOutBufferData[ 1 ];         /* General: Backed (sub-)event data */
  Dem_DTCReadoutBuffer_SnapshotSourceType       Source;                         /* Data record selection: The source of a selected snapshot */
  uint16                                        MemoryId;                       /* General: MemoryId of this request */
  uint8                                         State;                          /* General: Internal state of this buffer, see Dem_DTCReadoutBuffer_StatusType */
  Dem_Cfg_ReadOutBufferFreezeFrameDataEntryType OBDFreezeFrameData;             /* General: Backed OBD freeze frame data */
  uint8                                         SelectedSnapshotRecordNumber;   /* Data record selection: Selected FreezeFrame Record Number */
  boolean                                       SnapshotSelected;               /* Data record selection: Specifies whether a snapshot is selected or not  */
  uint8                                         SelectedExtendedDataNumber;     /* Data record selection: Selected Extended Data Record Number */
  boolean                                       ExtendedRecordSelected;         /* Data record selection: Specifies whether an extended data record is selected or not  */
}                                                                     Dem_Cfg_ReadoutBufferEntryType; 

typedef P2VAR(Dem_Cfg_ReadoutBufferEntryType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ReadoutBufferEntryPtrType; 

typedef P2VAR(Dem_Cfg_EntryIndexType, TYPEDEF, DEM_VAR_NO_INIT)       Dem_Cfg_ChronoStackPtrType; 

typedef uint8                                                         Dem_Cfg_SRecNumerationType; 

typedef uint16                                                        Dem_Cfg_EventMemoryStorageTriggerType; 
[!ENDMACRO!][!//
[!//
[!/* =========================================================================
 * Complete CSL Data Types (PRE_COMPILE)
 * ========================================================================= */!][!//
[!MACRO "Dem_EmitCslTypes"!][!//
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
/** 
  \defgroup  Dem_CfgPCSizeOfTypes  Dem_Cfg SizeOf Types (PRE_COMPILE)
  \brief  These type definitions are used for the SizeOf information.
  \{
*/ 
typedef uint8 Dem_Cfg_SizeOfCalibrationObdDtcTableType;
typedef uint8 Dem_Cfg_SizeOfCallbackClearEventAllowedType;
typedef uint8 Dem_Cfg_SizeOfCallbackDtcStatusChangedType;
typedef uint8 Dem_Cfg_SizeOfCallbackGetFdcType;
typedef uint8 Dem_Cfg_SizeOfCallbackJ1939DtcStatusChangedType;
typedef uint8 Dem_Cfg_SizeOfClearDTCTableType;
typedef uint8 Dem_Cfg_SizeOfClearDtcNotificationFinishTableType;
typedef uint8 Dem_Cfg_SizeOfClearDtcNotificationStartTableType;
typedef uint8 Dem_Cfg_SizeOfClientTableType;
typedef uint8 Dem_Cfg_SizeOfCustomTimeSeriesFreezeFrameTableType;
typedef uint8 Dem_Cfg_SizeOfCustomTriggerEntryIndexToNvBlockIndexType;
typedef uint8 Dem_Cfg_SizeOfCustomTriggerEntryPtrType;
typedef uint8 Dem_Cfg_SizeOfDTCSelectorTableType;
typedef uint8 Dem_Cfg_SizeOfDataElementTableType;
typedef uint8 Dem_Cfg_SizeOfDebounceHiResTableType;
typedef uint8 Dem_Cfg_SizeOfDebounceLoResTableType;
typedef uint8 Dem_Cfg_SizeOfDebounceTableType;
typedef uint8 Dem_Cfg_SizeOfDtcGroupMaskType;
typedef uint8 Dem_Cfg_SizeOfDtcTableType;
typedef uint8 Dem_Cfg_SizeOfDtrStatusType;
typedef uint8 Dem_Cfg_SizeOfDtrTableType;
typedef uint8 Dem_Cfg_SizeOfEnableConditionFulfilledType;
typedef uint8 Dem_Cfg_SizeOfEnableConditionGroupCounterType;
typedef uint8 Dem_Cfg_SizeOfEnableConditionGroupStateType;
typedef uint8 Dem_Cfg_SizeOfEnableConditionGroupTableType;
typedef uint8 Dem_Cfg_SizeOfEnableConditionTableType;
typedef uint8 Dem_Cfg_SizeOfEventCycleStatusType;
typedef uint8 Dem_Cfg_SizeOfEventDataChangedType;
typedef uint8 Dem_Cfg_SizeOfEventDataCommitNumberType;
typedef uint8 Dem_Cfg_SizeOfEventEntryIndexToNvBlockIndexType;
typedef uint8 Dem_Cfg_SizeOfEventEntryPtrType;
typedef uint8 Dem_Cfg_SizeOfEventIndicatorDataType;
typedef uint8 Dem_Cfg_SizeOfEventInternalStatusType;
typedef uint8 Dem_Cfg_SizeOfEventStatusChangedType;
typedef uint8 Dem_Cfg_SizeOfEventTableType;
typedef uint8 Dem_Cfg_SizeOfExtendedDataRecordIteratorTableType;
typedef uint8 Dem_Cfg_SizeOfFilterInfoTableType;
typedef uint8 Dem_Cfg_SizeOfFreezeFrameIteratorTableType;
typedef uint8 Dem_Cfg_SizeOfIndicatorAttributeTableType;
typedef uint8 Dem_Cfg_SizeOfInitMonitorForEventType;
typedef uint8 Dem_Cfg_SizeOfInitMonitorsForFuncType;
typedef uint8 Dem_Cfg_SizeOfJ1939SpnsInExpandedFreezeFrameTableType;
typedef uint8 Dem_Cfg_SizeOfMemoryCurrentCountType;
typedef uint8 Dem_Cfg_SizeOfMemoryInfoTableType;
typedef uint8 Dem_Cfg_SizeOfMemoryStatusType;
typedef uint8 Dem_Cfg_SizeOfMonitorActivityRatioTableType;
typedef uint8 Dem_Cfg_SizeOfObdIumprUpdatePendingType;
typedef uint8 Dem_Cfg_SizeOfPrestorageIndexType;
typedef uint8 Dem_Cfg_SizeOfPrimaryChronologyType;
typedef uint8 Dem_Cfg_SizeOfRatioIdTableType;
typedef uint8 Dem_Cfg_SizeOfReadoutBufferType;
typedef uint8 Dem_Cfg_SizeOfReportedEventsOfFilterType;
typedef uint8 Dem_Cfg_SizeOfRequestedEventIndicatorBitsType;
typedef uint8 Dem_Cfg_SizeOfSatelliteInfoType;
typedef uint8 Dem_Cfg_SizeOfSpnToEventsWithRatioTableType;
typedef uint8 Dem_Cfg_SizeOfStartIdx500miDenRatioTableType;
typedef uint8 Dem_Cfg_SizeOfStorageConditionFulfilledType;
typedef uint8 Dem_Cfg_SizeOfStorageConditionGroupCounterType;
typedef uint8 Dem_Cfg_SizeOfStorageConditionGroupTableType;
typedef uint8 Dem_Cfg_SizeOfStorageConditionTableType;
typedef uint8 Dem_Cfg_SizeOfSupportedMidsTableType;
typedef uint8 Dem_Cfg_SizeOfTimeSeriesEntryIndexToNvBlockIndexType;
typedef uint8 Dem_Cfg_SizeOfTimeSeriesEntryTableType;
typedef uint8 Dem_Cfg_SizeOfTimeSeriesSamplingProfileTableType;
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  Dem_CfgPCIterableTypes  Dem_Cfg Iterable Types (PRE_COMPILE)
  \brief  These type definitions are used to iterate over an array with least type or for use as array size.
  \{
*/ 
typedef uint8_least Dem_Cfg_CalibrationObdDtcTableIterType;
typedef uint8_least Dem_Cfg_CallbackClearEventAllowedIterType;
typedef uint8_least Dem_Cfg_CallbackDtcStatusChangedIterType;
typedef uint8_least Dem_Cfg_CallbackGetFdcIterType;
typedef uint8_least Dem_Cfg_CallbackJ1939DtcStatusChangedIterType;
typedef uint8_least Dem_Cfg_ClearDTCTableIterType;
typedef uint8_least Dem_Cfg_ClearDtcNotificationFinishTableIterType;
typedef uint8_least Dem_Cfg_ClearDtcNotificationStartTableIterType;
typedef uint8_least Dem_Cfg_ClientTableIterType;
typedef uint8_least Dem_Cfg_CustomTimeSeriesFreezeFrameTableIterType;
typedef uint8_least Dem_Cfg_CustomTriggerEntryIndexToNvBlockIndexIterType;
typedef uint8_least Dem_Cfg_CustomTriggerEntryPtrIterType;
typedef uint8_least Dem_Cfg_CycleIdTableIterType;
typedef uint8_least Dem_Cfg_DTCSelectorTableIterType;
typedef uint8_least Dem_Cfg_DataCollectionTableIterType;
typedef uint8_least Dem_Cfg_DataCollectionTableEdr2CollIndIterType;
typedef uint8_least Dem_Cfg_DataCollectionTableErec2CollIndIterType;
typedef uint8_least Dem_Cfg_DataCollectionTableFfm2CollIndIterType;
typedef uint8_least Dem_Cfg_DataCollectionTableJ19392CollIndIterType;
typedef uint8_least Dem_Cfg_DataCollectionTablePid2CollIndIterType;
typedef uint8_least Dem_Cfg_DataElementTableIterType;
typedef uint8_least Dem_Cfg_DataElementTableCol2ElmtIndIterType;
typedef uint8_least Dem_Cfg_DebounceHiResTableIterType;
typedef uint8_least Dem_Cfg_DebounceIndexTableIterType;
typedef uint8_least Dem_Cfg_DebounceLoResTableIterType;
typedef uint8_least Dem_Cfg_DebounceTableIterType;
typedef uint8_least Dem_Cfg_DtcCalibTableIterType;
typedef uint8_least Dem_Cfg_DtcFunctionalUnitTableIterType;
typedef uint8_least Dem_Cfg_DtcGroupMaskIterType;
typedef uint8_least Dem_Cfg_DtcTableIterType;
typedef uint8_least Dem_Cfg_DtrStatusIterType;
typedef uint8_least Dem_Cfg_DtrTableIterType;
typedef uint8_least Dem_Cfg_DtrTableIndIterType;
typedef uint8_least Dem_Cfg_EnableConditionGroupTableIterType;
typedef uint8_least Dem_Cfg_EnableConditionGroupTableIndIterType;
typedef uint8_least Dem_Cfg_EnableConditionInitTableIterType;
typedef uint8_least Dem_Cfg_EnableConditionTableIterType;
typedef uint8_least Dem_Cfg_EventAvailableDefaultIterType;
typedef uint8_least Dem_Cfg_EventAvailableInVariantIterType;
typedef uint8_least Dem_Cfg_EventCalibTableIterType;
typedef uint8_least Dem_Cfg_EventDataChangedIterType;
typedef uint8_least Dem_Cfg_EventDataCommitNumberIterType;
typedef uint8_least Dem_Cfg_EventEntryIndexToNvBlockIndexIterType;
typedef uint8_least Dem_Cfg_EventEntryPtrIterType;
typedef uint8_least Dem_Cfg_EventIndicatorDataIterType;
typedef uint8_least Dem_Cfg_EventPrecompileDataTableIterType;
typedef uint8_least Dem_Cfg_EventPrecompileDataTableIndIterType;
typedef uint8_least Dem_Cfg_EventStatusChangedIterType;
typedef uint8_least Dem_Cfg_EventTableIterType;
typedef uint8_least Dem_Cfg_EventTable_ERec2EventIdIndIterType;
typedef uint8_least Dem_Cfg_ExtendedDataRecordIteratorTableIterType;
typedef uint8_least Dem_Cfg_ExtendedDataRecordTableIterType;
typedef uint8_least Dem_Cfg_ExtendedDataTableIterType;
typedef uint8_least Dem_Cfg_FilterInfoTableIterType;
typedef uint8_least Dem_Cfg_FreezeFrameIteratorTableIterType;
typedef uint8_least Dem_Cfg_FreezeFrameNumTableIterType;
typedef uint8_least Dem_Cfg_FreezeFrameTableIterType;
typedef uint8_least Dem_Cfg_GeneralJ1939TableIterType;
typedef uint8_least Dem_Cfg_GeneralObdInputIterType;
typedef uint8_least Dem_Cfg_IndicatorAttributeTableIterType;
typedef uint8_least Dem_Cfg_InitMonListForFuncIterType;
typedef uint8_least Dem_Cfg_InitMonitorForEventIterType;
typedef uint8_least Dem_Cfg_InitMonitorsForFuncIterType;
typedef uint8_least Dem_Cfg_J1939EventIdsWithRatioTableIterType;
typedef uint8_least Dem_Cfg_J1939NodeIdIterType;
typedef uint8_least Dem_Cfg_J1939NodeIdIndIterType;
typedef uint8_least Dem_Cfg_J1939NodeIndicatorAvailabilityIterType;
typedef uint8_least Dem_Cfg_J1939SpnsInExpandedFreezeFrameTableIterType;
typedef uint8_least Dem_Cfg_MemoryCurrentCountIterType;
typedef uint8_least Dem_Cfg_MemoryInfoTableIterType;
typedef uint8_least Dem_Cfg_MemoryStatusIterType;
typedef uint8_least Dem_Cfg_MidTableIterType;
typedef uint8_least Dem_Cfg_MonitorActivityRatioTableIterType;
typedef uint8_least Dem_Cfg_MultiEventTriggeringSlaveEventsTableIterType;
typedef uint8_least Dem_Cfg_NvBlockDataPtrIterType;
typedef uint8_least Dem_Cfg_NvBlockDataSizeIterType;
typedef uint8_least Dem_Cfg_NvBlockIdIterType;
typedef uint8_least Dem_Cfg_ObdCalibTableIterType;
typedef uint8_least Dem_Cfg_ObdIumprUpdatePendingIterType;
typedef uint8_least Dem_Cfg_PidTableIterType;
typedef uint8_least Dem_Cfg_PowerTrainTimeSeriesUdsSizeTableIterType;
typedef uint8_least Dem_Cfg_PrestorageIndexIterType;
typedef uint8_least Dem_Cfg_PrimaryChronologyIterType;
typedef uint8_least Dem_Cfg_RatioIdTableIterType;
typedef uint8_least Dem_Cfg_ReadoutBufferIterType;
typedef uint8_least Dem_Cfg_ReportedEventsOfFilterIterType;
typedef uint8_least Dem_Cfg_RequestedEventIndicatorBitsIterType;
typedef uint8_least Dem_Cfg_SamplingProfileDidInfoIndirectionTableIterType;
typedef uint8_least Dem_Cfg_SamplingProfileDidInfoTableIterType;
typedef uint8_least Dem_Cfg_SatelliteInfoIterType;
typedef uint8_least Dem_Cfg_SatelliteTimeDebounceInfoIterType;
typedef uint8_least Dem_Cfg_SpnToEventsWithRatioTableIterType;
typedef uint8_least Dem_Cfg_StartIdx500miDenRatioTableIterType;
typedef uint8_least Dem_Cfg_StorageConditionGroupTableIterType;
typedef uint8_least Dem_Cfg_StorageConditionGroupTableIndIterType;
typedef uint8_least Dem_Cfg_StorageConditionInitTableIterType;
typedef uint8_least Dem_Cfg_StorageConditionTableIterType;
typedef uint8_least Dem_Cfg_SupportedMidsTableIterType;
typedef uint8_least Dem_Cfg_TimeSeriesEntryIndexToNvBlockIndexIterType;
typedef uint8_least Dem_Cfg_TimeSeriesEntryTableIterType;
typedef uint8_least Dem_Cfg_TimeSeriesFreezeFrameTableIterType;
typedef uint8_least Dem_Cfg_TimeSeriesIndirectionTableIterType;
typedef uint8_least Dem_Cfg_TimeSeriesSamplingProfileTableIterType;
typedef uint16_least Dem_Cfg_UserDefinedOriginTableIterType;
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCIterableTypesWithSizeRelations  Dem_Cfg Iterable Types With Size Relations (PRE_COMPILE)
  \brief  These type definitions are used to iterate over a table with size relations.
  \{
*/ 
typedef Dem_Cfg_EnableConditionTableIterType Dem_Cfg_EnableConditionFulfilledIterType;
typedef Dem_Cfg_EnableConditionGroupTableIterType Dem_Cfg_EnableConditionGroupCounterIterType;
typedef Dem_Cfg_EnableConditionGroupTableIterType Dem_Cfg_EnableConditionGroupStateIterType;
typedef Dem_Cfg_EventTableIterType Dem_Cfg_EventCycleStatusIterType;
typedef Dem_Cfg_EventTableIterType Dem_Cfg_EventInternalStatusIterType;
typedef Dem_Cfg_StorageConditionTableIterType Dem_Cfg_StorageConditionFulfilledIterType;
typedef Dem_Cfg_StorageConditionGroupTableIterType Dem_Cfg_StorageConditionGroupCounterIterType;
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCValueTypes  Dem_Cfg Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
typedef boolean Dem_Cfg_AgingAllowedOfCalibrationObdDtcTableType;
typedef uint8 Dem_Cfg_AgingCycleCounterThresholdOfCalibrationObdDtcTableType;
typedef uint8 Dem_Cfg_AgingCycleIdOfCalibrationObdDtcTableType;
typedef boolean Dem_Cfg_ImmediateNvStorageOfCalibrationObdDtcTableType;
typedef uint8 Dem_Cfg_OperationCycleIdOfCalibrationObdDtcTableType;
typedef uint8 Dem_Cfg_ReadinessGroupOfCalibrationObdDtcTableType;
typedef boolean Dem_Cfg_UseExtendedDataRecord0x93OfCalibrationObdDtcTableType;
typedef uint8 Dem_Cfg_ClearDTCIndexOfClientTableType;
typedef uint8 Dem_Cfg_FilterIndexOfClientTableType;
typedef uint8 Dem_Cfg_FreezeFrameIteratorIndexOfClientTableType;
typedef uint16 Dem_Cfg_NmNodeIdOfClientTableType;
typedef uint8 Dem_Cfg_ReadoutBufferIndexOfClientTableType;
typedef uint8 Dem_Cfg_SelectorIndexOfClientTableType;
typedef uint16 Dem_Cfg_ConfigurationIdType;
typedef uint8 Dem_Cfg_FirstRecordNumberOfCustomTimeSeriesFreezeFrameTableType;
typedef uint8 Dem_Cfg_LastRecordNumberOfCustomTimeSeriesFreezeFrameTableType;
typedef uint8 Dem_Cfg_TimeSeriesSamplingProfileTableIdxOfCustomTimeSeriesFreezeFrameTableType;
typedef boolean Dem_Cfg_UpdateRecordOfCustomTimeSeriesFreezeFrameTableType;
typedef boolean Dem_Cfg_EndsOnInitOfCycleIdTableType;
typedef uint8 Dem_Cfg_OpCycleTypeOfCycleIdTableType;
typedef boolean Dem_Cfg_UsedForAgingOfCycleIdTableType;
typedef uint8 Dem_Cfg_DTCStatusAvailabilityMaskInVariantType;
typedef uint8 Dem_Cfg_CollectionSizeOfDataCollectionTableType;
typedef uint8 Dem_Cfg_DataElementTableCol2ElmtIndEndIdxOfDataCollectionTableType;
typedef uint8 Dem_Cfg_DataElementTableCol2ElmtIndStartIdxOfDataCollectionTableType;
typedef boolean Dem_Cfg_DataElementTableCol2ElmtIndUsedOfDataCollectionTableType;
typedef uint8 Dem_Cfg_EventTable_ERec2EventIdIndEndIdxOfDataCollectionTableType;
typedef uint8 Dem_Cfg_EventTable_ERec2EventIdIndStartIdxOfDataCollectionTableType;
typedef boolean Dem_Cfg_EventTable_ERec2EventIdIndUsedOfDataCollectionTableType;
typedef uint16 Dem_Cfg_IdNumberOfDataCollectionTableType;
typedef uint8 Dem_Cfg_StorageKindOfDataCollectionTableType;
typedef uint16 Dem_Cfg_TriggerOfDataCollectionTableType;
typedef boolean Dem_Cfg_UpdateOfDataCollectionTableType;
typedef uint8 Dem_Cfg_DataCollectionTableEdr2CollIndType;
typedef uint8 Dem_Cfg_DataCollectionTableErec2CollIndType;
typedef uint8 Dem_Cfg_DataCollectionTableFfm2CollIndType;
typedef uint8 Dem_Cfg_DataCollectionTableJ19392CollIndType;
typedef uint8 Dem_Cfg_DataCollectionTablePid2CollIndType;
typedef boolean Dem_Cfg_DataIsStoredInNVOfDataElementTableType;
typedef uint8 Dem_Cfg_ElementDataTypeOfDataElementTableType;
typedef uint8 Dem_Cfg_ElementKindOfDataElementTableType;
typedef uint8 Dem_Cfg_ElementSizeOfDataElementTableType;
typedef uint8 Dem_Cfg_DataElementTableCol2ElmtIndType;
typedef uint8 Dem_Cfg_DebounceHiResTableType;
typedef uint8 Dem_Cfg_DebounceTableIdxOfDebounceIndexTableType;
typedef uint8 Dem_Cfg_DebounceLoResTableType;
typedef boolean Dem_Cfg_DebounceContinuousOfDebounceTableType;
typedef sint8 Dem_Cfg_DecrementStepSizeOfDebounceTableType;
typedef uint8 Dem_Cfg_EventDebounceAlgorithmOfDebounceTableType;
typedef boolean Dem_Cfg_EventDebounceBehaviorOfDebounceTableType;
typedef sint8 Dem_Cfg_FailTimerCyclesOfDebounceTableType;
typedef sint8 Dem_Cfg_FailedThresholdOfDebounceTableType;
typedef sint8 Dem_Cfg_IncrementStepSizeOfDebounceTableType;
typedef boolean Dem_Cfg_JumpDownOfDebounceTableType;
typedef sint8 Dem_Cfg_JumpDownValueOfDebounceTableType;
typedef boolean Dem_Cfg_JumpUpOfDebounceTableType;
typedef sint8 Dem_Cfg_JumpUpValueOfDebounceTableType;
typedef uint8 Dem_Cfg_MaskedBitsOfDebounceTableType;
typedef sint8 Dem_Cfg_PassTimerCyclesOfDebounceTableType;
typedef sint8 Dem_Cfg_PassedThresholdOfDebounceTableType;
typedef uint8 Dem_Cfg_StorageThresholdOfDebounceTableType;
typedef sint8 Dem_Cfg_StorageTimerCyclesOfDebounceTableType;
typedef uint8 Dem_Cfg_DtcPriorityOfDtcCalibTableType;
typedef uint8 Dem_Cfg_DtcSeverityOfDtcCalibTableType;
typedef uint32 Dem_Cfg_UdsDtcOfDtcCalibTableType;
typedef uint8 Dem_Cfg_FunctionalUnitOfDtcFunctionalUnitTableType;
typedef uint8 Dem_Cfg_GroupMaskOfDtcGroupMaskType;
typedef uint8 Dem_Cfg_UdsGroupDtcOfDtcGroupMaskType;
typedef uint8 Dem_Cfg_FunctionalGroupIdentifierOfDtcTableType;
typedef boolean Dem_Cfg_ImmediateNvStorageOfDtcTableType;
typedef uint8 Dem_Cfg_J1939DtcOfDtcTableType;
typedef uint8 Dem_Cfg_J1939NodeIdIndEndIdxOfDtcTableType;
typedef uint8 Dem_Cfg_J1939NodeIdIndStartIdxOfDtcTableType;
typedef boolean Dem_Cfg_J1939NodeIdIndUsedOfDtcTableType;
typedef float32 Dem_Cfg_DivisorOfDtrTableType;
typedef uint8 Dem_Cfg_EventTableIdxOfDtrTableType;
typedef float32 Dem_Cfg_LinearFactorOfDtrTableType;
typedef float32 Dem_Cfg_OffsetOfDtrTableType;
typedef uint8 Dem_Cfg_UasidOfDtrTableType;
typedef uint8 Dem_Cfg_UpdateKindOfDtrTableType;
typedef uint8 Dem_Cfg_DtrTableIndType;
typedef boolean Dem_Cfg_EnableConditionFulfilledType;
typedef uint8 Dem_Cfg_EnableConditionGroupCounterType;
typedef uint8 Dem_Cfg_EnableConditionGroupStateType;
typedef uint8 Dem_Cfg_IndexOfEnableConditionGroupTableType;
typedef uint8 Dem_Cfg_EnableConditionGroupTableIndType;
typedef boolean Dem_Cfg_FulfilledAtInitOfEnableConditionInitTableType;
typedef uint8 Dem_Cfg_EnableConditionGroupTableIndEndIdxOfEnableConditionTableType;
typedef uint8 Dem_Cfg_EnableConditionGroupTableIndStartIdxOfEnableConditionTableType;
typedef boolean Dem_Cfg_EnableConditionGroupTableIndUsedOfEnableConditionTableType;
typedef boolean Dem_Cfg_EventAvailableDefaultType;
typedef boolean Dem_Cfg_EventAvailableInVariantType;
typedef uint8 Dem_Cfg_EventFailureCycleCounterThresholdOfEventCalibTableType;
typedef uint8 Dem_Cfg_OperationCycleIdOfEventCalibTableType;
typedef uint8 Dem_Cfg_EventCycleStatusType;
typedef uint8 Dem_Cfg_EventDataCommitNumberType;
typedef uint8 Dem_Cfg_EventHealingTargetOfEventIndicatorDataType;
typedef boolean Dem_Cfg_AgingAllowedOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_CallbackGetFdcIdxOfEventPrecompileDataTableType;
typedef boolean Dem_Cfg_DebounceCounterStorageOfEventPrecompileDataTableType;
typedef boolean Dem_Cfg_EventConsiderPtoStatusOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_EventKindOfEventPrecompileDataTableType;
typedef boolean Dem_Cfg_EventLatchTFOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_EventSignificanceOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_InitMonitorForEventIdxOfEventPrecompileDataTableType;
typedef boolean Dem_Cfg_InitMonitorForEventUsedOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_MaskedBitsOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_MultiEventTriggeringSlaveEventsTableEndIdxOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_MultiEventTriggeringSlaveEventsTableStartIdxOfEventPrecompileDataTableType;
typedef boolean Dem_Cfg_MultiEventTriggeringSlaveEventsTableUsedOfEventPrecompileDataTableType;
typedef boolean Dem_Cfg_MultiEventTriggeringSlaveOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_SatelliteEventIdxOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_SatelliteInfoIdxOfEventPrecompileDataTableType;
typedef uint8 Dem_Cfg_EventPrecompileDataTableIndType;
typedef uint8 Dem_Cfg_AgingCycleCounterThresholdOfEventTableType;
typedef uint8 Dem_Cfg_AgingCycleIdOfEventTableType;
typedef uint8 Dem_Cfg_CustomTimeSeriesFreezeFrameTableIdxOfEventTableType;
typedef boolean Dem_Cfg_CustomTimeSeriesFreezeFrameTableUsedOfEventTableType;
typedef boolean Dem_Cfg_CustomTriggeredSnapshotConfiguredOfEventTableType;
typedef boolean Dem_Cfg_CustomTriggeredTimeSeriesSnapshotConfiguredOfEventTableType;
typedef uint8 Dem_Cfg_DtcCalibTableIdxOfEventTableType;
typedef uint8 Dem_Cfg_DtcFunctionalUnitTableIdxOfEventTableType;
typedef uint8 Dem_Cfg_DtcTableIdxOfEventTableType;
typedef uint8 Dem_Cfg_DtrTableIndEndIdxOfEventTableType;
typedef uint8 Dem_Cfg_DtrTableIndStartIdxOfEventTableType;
typedef boolean Dem_Cfg_DtrTableIndUsedOfEventTableType;
typedef uint8 Dem_Cfg_EnableConditionGroupTableIdxOfEventTableType;
typedef uint8 Dem_Cfg_EventCalibTableIdxOfEventTableType;
typedef uint8 Dem_Cfg_EventDestinationOfEventTableType;
typedef uint8 Dem_Cfg_EventIndicatorDataIdxOfEventTableType;
typedef boolean Dem_Cfg_EventIndicatorDataUsedOfEventTableType;
typedef uint16 Dem_Cfg_EventPtoTimerIndexOfEventTableType;
typedef uint8 Dem_Cfg_ExtendedDataTableIdxOfEventTableType;
typedef uint8 Dem_Cfg_FailedCycleCounterIndexOfEventTableType;
typedef uint8 Dem_Cfg_FaultPendingCounterIndexOfEventTableType;
typedef uint8 Dem_Cfg_FreezeFrameNumTableEndIdxOfEventTableType;
typedef uint8 Dem_Cfg_FreezeFrameNumTableStartIdxOfEventTableType;
typedef boolean Dem_Cfg_FreezeFrameNumTableUsedOfEventTableType;
typedef uint8 Dem_Cfg_FreezeFrameTableStdFFIdxOfEventTableType;
typedef uint8 Dem_Cfg_MaxFDCSinceLastClearIndexOfEventTableType;
typedef uint8 Dem_Cfg_MonitorActivityRatioTableIdxOfEventTableType;
typedef boolean Dem_Cfg_OBDVisibilityDelayedUntilDcyQualificationOfEventTableType;
typedef uint8 Dem_Cfg_ObdCalibTableIdxOfEventTableType;
typedef uint8 Dem_Cfg_TimeSeriesIndirectionTableEndIdxOfEventTableType;
typedef uint8 Dem_Cfg_TimeSeriesIndirectionTableStartIdxOfEventTableType;
typedef boolean Dem_Cfg_TimeSeriesIndirectionTableUsedOfEventTableType;
typedef uint8 Dem_Cfg_EventTable_ERec2EventIdIndType;
typedef uint8 Dem_Cfg_DataCollectionTableErec2CollIndEndIdxOfExtendedDataRecordTableType;
typedef uint8 Dem_Cfg_DataCollectionTableErec2CollIndStartIdxOfExtendedDataRecordTableType;
typedef boolean Dem_Cfg_DataCollectionTableErec2CollIndUsedOfExtendedDataRecordTableType;
typedef uint8 Dem_Cfg_DataCollectionTableEdr2CollIndEndIdxOfExtendedDataTableType;
typedef uint8 Dem_Cfg_DataCollectionTableEdr2CollIndStartIdxOfExtendedDataTableType;
typedef boolean Dem_Cfg_DataCollectionTableEdr2CollIndUsedOfExtendedDataTableType;
typedef uint8 Dem_Cfg_MaxRecordSizeOfExtendedDataTableType;
typedef uint16 Dem_Cfg_FinalMagicNumberType;
typedef uint8 Dem_Cfg_FFNumberOfFreezeFrameNumTableType;
typedef uint16 Dem_Cfg_FFTriggerOfFreezeFrameNumTableType;
typedef boolean Dem_Cfg_FFUpdateOfFreezeFrameNumTableType;
typedef uint8 Dem_Cfg_DataCollectionTableFfm2CollIndEndIdxOfFreezeFrameTableType;
typedef uint8 Dem_Cfg_DataCollectionTableFfm2CollIndStartIdxOfFreezeFrameTableType;
typedef boolean Dem_Cfg_DataCollectionTableFfm2CollIndUsedOfFreezeFrameTableType;
typedef uint8 Dem_Cfg_PowerTrainTimeSeriesUdsSizeTableEndIdxOfFreezeFrameTableType;
typedef uint8 Dem_Cfg_PowerTrainTimeSeriesUdsSizeTableStartIdxOfFreezeFrameTableType;
typedef boolean Dem_Cfg_PowerTrainTimeSeriesUdsSizeTableUsedOfFreezeFrameTableType;
typedef uint8 Dem_Cfg_RecordSizeOfFreezeFrameTableType;
typedef uint8 Dem_Cfg_RecordSizeUdsOfFreezeFrameTableType;
typedef uint8 Dem_Cfg_DataCollectionTableJ19392CollIndEndIdxOfGeneralJ1939TableType;
typedef uint8 Dem_Cfg_DataCollectionTableJ19392CollIndStartIdxOfGeneralJ1939TableType;
typedef boolean Dem_Cfg_DataCollectionTableJ19392CollIndUsedOfGeneralJ1939TableType;
typedef uint8 Dem_Cfg_RecordSizeOfGeneralJ1939TableType;
typedef uint8 Dem_Cfg_DataElementTableIdxOfGeneralObdInputType;
typedef uint8 Dem_Cfg_GlobalObdRequirementsType;
typedef uint8 Dem_Cfg_GlobalSeverityMaskType;
typedef uint8 Dem_Cfg_BehaviourOfIndicatorAttributeTableType;
typedef uint8 Dem_Cfg_IdOfIndicatorAttributeTableType;
typedef uint8 Dem_Cfg_J1939NodeIdOfIndicatorAttributeTableType;
typedef sint32 Dem_Cfg_InitDataHashCodeType;
typedef uint8 Dem_Cfg_EventIdOfJ1939EventIdsWithRatioTableType;
typedef uint8 Dem_Cfg_J1939NodeIdType;
typedef uint8 Dem_Cfg_J1939NodeIdIndType;
typedef uint8 Dem_Cfg_J1939NodeIndicatorAvailabilityType;
typedef uint8 Dem_Cfg_SpnIdOfJ1939SpnsInExpandedFreezeFrameTableType;
typedef uint8 Dem_Cfg_SpnSizeOfJ1939SpnsInExpandedFreezeFrameTableType;
typedef uint8 Dem_Cfg_MaxNumberEventEntryOBDFreezeFrameType;
typedef uint8 Dem_Cfg_MemoryCurrentCountType;
typedef uint16 Dem_Cfg_CustomTriggerTranslatedMemoryIdOfMemoryInfoTableType;
typedef uint8 Dem_Cfg_FirstEventOfMemoryInfoTableType;
typedef uint8 Dem_Cfg_LastEventOfMemoryInfoTableType;
typedef uint8 Dem_Cfg_MaxNumberTimeSeriesSetsOfMemoryInfoTableType;
typedef uint8 Dem_Cfg_MaxSizeOfMemoryInfoTableType;
typedef boolean Dem_Cfg_TimeSeriesFifoSupportOfMemoryInfoTableType;
typedef uint8 Dem_Cfg_TimeSeriesSetsRecNumOffsetOfMemoryInfoTableType;
typedef uint16 Dem_Cfg_TimeSeriesTranslatedMemoryIdOfMemoryInfoTableType;
typedef uint8 Dem_Cfg_MemoryStatusType;
typedef uint8 Dem_Cfg_DtrTableIdxOfMidTableType;
typedef uint8 Dem_Cfg_MidOfMidTableType;
typedef uint8 Dem_Cfg_TidOfMidTableType;
typedef uint8 Dem_Cfg_MirrorDataType;
typedef uint16 Dem_Cfg_MARIndexOfMonitorActivityRatioTableType;
typedef uint16 Dem_Cfg_SMARIndexOfMonitorActivityRatioTableType;
typedef uint8 Dem_Cfg_EventPrecompileDataTableIdxOfMultiEventTriggeringSlaveEventsTableType;
typedef uint16 Dem_Cfg_NvBlockDataSizeType;
typedef uint16 Dem_Cfg_NvBlockIdType;
typedef uint8 Dem_Cfg_CalibrationObdDtcTableIdxOfObdCalibTableType;
typedef boolean Dem_Cfg_CalibrationObdDtcTableUsedOfObdCalibTableType;
typedef uint8 Dem_Cfg_ObdDtc3ByteOfObdCalibTableType;
typedef uint8 Dem_Cfg_ObdDtcOfObdCalibTableType;
typedef uint8 Dem_Cfg_ReadinessGroupOfObdCalibTableType;
typedef boolean Dem_Cfg_ObdIumprUpdatePendingType;
typedef uint8 Dem_Cfg_DataCollectionTablePid2CollIndEndIdxOfPidTableType;
typedef uint8 Dem_Cfg_DataCollectionTablePid2CollIndStartIdxOfPidTableType;
typedef boolean Dem_Cfg_DataCollectionTablePid2CollIndUsedOfPidTableType;
typedef uint8 Dem_Cfg_TimeSeriesSamplingProfileTableIdxOfPowerTrainTimeSeriesUdsSizeTableType;
typedef uint8 Dem_Cfg_UdsRecordSizeOfPowerTrainTimeSeriesUdsSizeTableType;
typedef uint32 Dem_Cfg_RequestedEventIndicatorBitsType;
typedef uint8 Dem_Cfg_SamplingProfileDidInfoTableEndIdxOfSamplingProfileDidInfoIndirectionTableType;
typedef uint8 Dem_Cfg_SamplingProfileDidInfoTableStartIdxOfSamplingProfileDidInfoIndirectionTableType;
typedef boolean Dem_Cfg_SamplingProfileDidInfoTableUsedOfSamplingProfileDidInfoIndirectionTableType;
typedef uint8 Dem_Cfg_DataCollectionTableIdxOfSamplingProfileDidInfoTableType;
typedef uint8 Dem_Cfg_DidRingBufferOffsetOfSamplingProfileDidInfoTableType;
typedef uint8 Dem_Cfg_EventCountOfSatelliteInfoType;
typedef uint8 Dem_Cfg_EventPrecompileDataTableIndEndIdxOfSatelliteInfoType;
typedef uint8 Dem_Cfg_EventPrecompileDataTableIndStartIdxOfSatelliteInfoType;
typedef boolean Dem_Cfg_EventPrecompileDataTableIndUsedOfSatelliteInfoType;
typedef uint8 Dem_Cfg_DebounceHiResTableEndIdxOfSatelliteTimeDebounceInfoType;
typedef uint8 Dem_Cfg_DebounceHiResTableStartIdxOfSatelliteTimeDebounceInfoType;
typedef boolean Dem_Cfg_DebounceHiResTableUsedOfSatelliteTimeDebounceInfoType;
typedef uint8 Dem_Cfg_DebounceLoResTableEndIdxOfSatelliteTimeDebounceInfoType;
typedef uint8 Dem_Cfg_DebounceLoResTableStartIdxOfSatelliteTimeDebounceInfoType;
typedef boolean Dem_Cfg_DebounceLoResTableUsedOfSatelliteTimeDebounceInfoType;
typedef uint8 Dem_Cfg_J1939EventIdsWithRatioTableEndIdxOfSpnToEventsWithRatioTableType;
typedef uint8 Dem_Cfg_J1939EventIdsWithRatioTableStartIdxOfSpnToEventsWithRatioTableType;
typedef uint8 Dem_Cfg_SPNOfSpnToEventsWithRatioTableType;
typedef boolean Dem_Cfg_StorageConditionFulfilledType;
typedef uint8 Dem_Cfg_StorageConditionGroupCounterType;
typedef uint8 Dem_Cfg_IndexOfStorageConditionGroupTableType;
typedef uint8 Dem_Cfg_StorageConditionGroupTableIndType;
typedef boolean Dem_Cfg_FulfilledAtInitOfStorageConditionInitTableType;
typedef uint8 Dem_Cfg_StorageConditionGroupTableIndEndIdxOfStorageConditionTableType;
typedef uint8 Dem_Cfg_StorageConditionGroupTableIndStartIdxOfStorageConditionTableType;
typedef boolean Dem_Cfg_StorageConditionGroupTableIndUsedOfStorageConditionTableType;
typedef uint8 Dem_Cfg_StartIdxMidTableOfSupportedMidsTableType;
typedef uint16 Dem_Cfg_BufferSizeOfTimeSeriesEntryTableType;
typedef uint16 Dem_Cfg_MaxSnapShotSizeOfTimeSeriesEntryTableType;
typedef uint8 Dem_Cfg_FirstRecordNumberOfTimeSeriesFreezeFrameTableType;
typedef uint8 Dem_Cfg_LastRecordNumberOfTimeSeriesFreezeFrameTableType;
typedef uint8 Dem_Cfg_RecordTriggerOfTimeSeriesFreezeFrameTableType;
typedef uint8 Dem_Cfg_TimeSeriesSamplingProfileTableIdxOfTimeSeriesFreezeFrameTableType;
typedef boolean Dem_Cfg_UpdateRecordOfTimeSeriesFreezeFrameTableType;
typedef uint8 Dem_Cfg_TimeSeriesFreezeFrameTableIdxOfTimeSeriesIndirectionTableType;
typedef uint8 Dem_Cfg_CyclesBetweenSamplesOfTimeSeriesSamplingProfileTableType;
typedef uint8 Dem_Cfg_FutureSamplesOfTimeSeriesSamplingProfileTableType;
typedef uint8 Dem_Cfg_PastSamplesOfTimeSeriesSamplingProfileTableType;
typedef uint16 Dem_Cfg_SampleSizeOfTimeSeriesSamplingProfileTableType;
typedef uint8 Dem_Cfg_SamplingProfileDidInfoIndirectionTableIdxOfTimeSeriesSamplingProfileTableType;
typedef uint8 Dem_Cfg_SequentialDidIdStartOfTimeSeriesSamplingProfileTableType;
typedef boolean Dem_Cfg_UseOBDIIOrOBDonUDSInVariantType;
typedef boolean Dem_Cfg_UseOBDonUDSInVariantType;
typedef boolean Dem_Cfg_UsePermanentInVariantType;
typedef boolean Dem_Cfg_UseWWHOBDInVariantType;
typedef boolean Dem_Cfg_UseZEVonUDSInVariantType;
typedef uint8 Dem_Cfg_MemoryInfoTableIdxOfUserDefinedOriginTableType;
typedef boolean Dem_Cfg_MemoryInfoTableUsedOfUserDefinedOriginTableType;
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  Dem_CfgPCStructTypes  Dem_Cfg Struct Types (PRE_COMPILE)
  \brief  These type definitions are used for structured data representations.
  \{
*/ 
typedef struct sDem_Cfg_CalibrationObdDtcTableType
{
  uint8 Dem_Cfg_CalibrationObdDtcTableNeverUsed;
} Dem_Cfg_CalibrationObdDtcTableType;

typedef struct sDem_Cfg_ClientTableType
{
[!IF "num:i($g_ClientCount) > 1"!][!//
  Dem_Cfg_ClearDTCIndexOfClientTableType ClearDTCIndexOfClientTable;
  Dem_Cfg_FilterIndexOfClientTableType FilterIndexOfClientTable;
  Dem_Cfg_FreezeFrameIteratorIndexOfClientTableType FreezeFrameIteratorIndexOfClientTable;
  Dem_Cfg_ReadoutBufferIndexOfClientTableType ReadoutBufferIndexOfClientTable;
  Dem_Cfg_SelectorIndexOfClientTableType SelectorIndexOfClientTable;
[!ELSE!][!//
  uint8 Dem_Cfg_ClientTableNeverUsed;
[!ENDIF!][!//
} Dem_Cfg_ClientTableType;

typedef struct sDem_Cfg_CustomTimeSeriesFreezeFrameTableType
{
  uint8 Dem_Cfg_CustomTimeSeriesFreezeFrameTableNeverUsed;
} Dem_Cfg_CustomTimeSeriesFreezeFrameTableType;

typedef struct sDem_Cfg_CycleIdTableType
{
[!IF "$g_CycIsDef_UsedForAging != 'true'"!][!//
  Dem_Cfg_UsedForAgingOfCycleIdTableType UsedForAgingOfCycleIdTable;
[!ENDIF!][!//
[!IF "$g_CycIsDef_EndsOnInit != 'true'"!][!//
  Dem_Cfg_EndsOnInitOfCycleIdTableType EndsOnInitOfCycleIdTable;
[!ENDIF!][!//
[!IF "$g_CycIsDef_OpType != 'true'"!][!//
  Dem_Cfg_OpCycleTypeOfCycleIdTableType OpCycleTypeOfCycleIdTable;
[!ENDIF!][!//
[!IF "$g_CycIsDef_UsedForAging = 'true' and $g_CycIsDef_EndsOnInit = 'true' and $g_CycIsDef_OpType = 'true'"!][!//
  uint8 Dem_Cfg_CycleIdTableNeverUsed;
[!ENDIF!][!//
} Dem_Cfg_CycleIdTableType;

typedef struct sDem_Cfg_DataCollectionTableType
{
[!IF "$g_DcIsDef_Id != 'true'"!][!//
  Dem_Cfg_IdNumberOfDataCollectionTableType IdNumberOfDataCollectionTable;
[!ENDIF!][!//
[!IF "$g_DcIsDef_Size != 'true'"!][!//
  Dem_Cfg_CollectionSizeOfDataCollectionTableType CollectionSizeOfDataCollectionTable;
[!ENDIF!][!//
[!IF "$g_DcIsDef_End != 'true'"!][!//
  Dem_Cfg_DataElementTableCol2ElmtIndEndIdxOfDataCollectionTableType DataElementTableCol2ElmtIndEndIdxOfDataCollectionTable;
[!ENDIF!][!//
[!IF "$g_DcIsDef_Start != 'true'"!][!//
  Dem_Cfg_DataElementTableCol2ElmtIndStartIdxOfDataCollectionTableType DataElementTableCol2ElmtIndStartIdxOfDataCollectionTable;
[!ENDIF!][!//
[!IF "$g_DcIsDef_StoKind != 'true'"!][!//
  Dem_Cfg_StorageKindOfDataCollectionTableType StorageKindOfDataCollectionTable;
[!ENDIF!][!//
[!IF "$g_DcIsDef_Trig != 'true'"!][!//
  Dem_Cfg_TriggerOfDataCollectionTableType TriggerOfDataCollectionTable;
[!ENDIF!][!//
[!IF "$g_DcIsDef_Upd != 'true'"!][!//
  Dem_Cfg_UpdateOfDataCollectionTableType UpdateOfDataCollectionTable;
[!ENDIF!][!//
} Dem_Cfg_DataCollectionTableType;

typedef struct sDem_Cfg_DataElementTableType
{
[!IF "$g_DeIsDef_Type != 'true'"!][!//
  Dem_Cfg_ElementDataTypeOfDataElementTableType ElementDataTypeOfDataElementTable;
[!ENDIF!][!//
[!IF "$g_DeIsDef_Kind != 'true'"!][!//
  Dem_Cfg_ElementKindOfDataElementTableType ElementKindOfDataElementTable;
[!ENDIF!][!//
[!IF "$g_DeIsDef_Size != 'true'"!][!//
  Dem_Cfg_ElementSizeOfDataElementTableType ElementSizeOfDataElementTable;
[!ENDIF!][!//
[!IF "$g_DeIsDef_Func != 'true'"!][!//
  Dem_ReadDataFPtrType ReadDataFuncOfDataElementTable;
[!ENDIF!][!//
} Dem_Cfg_DataElementTableType;

typedef struct sDem_Cfg_DebounceIndexTableType
{
[!IF "$g_DebIsDef_Idx = 'true'"!][!//
  uint8 Dem_Cfg_DebounceIndexTableNeverUsed;
[!ELSE!][!//
  Dem_Cfg_DebounceTableIdxOfDebounceIndexTableType DebounceTableIdxOfDebounceIndexTable;
[!ENDIF!][!//
} Dem_Cfg_DebounceIndexTableType;

typedef struct sDem_Cfg_DebounceTableType
{
[!IF "$g_DebIsDef_Mask != 'true'"!][!//
  Dem_Cfg_MaskedBitsOfDebounceTableType MaskedBitsOfDebounceTable;
[!ENDIF!][!//
[!IF "$g_DebIsDef_Dec != 'true'"!][!//
  Dem_Cfg_DecrementStepSizeOfDebounceTableType DecrementStepSizeOfDebounceTable;
[!ENDIF!][!//
[!IF "$g_DebIsDef_Fail != 'true'"!][!//
  Dem_Cfg_FailedThresholdOfDebounceTableType FailedThresholdOfDebounceTable;
[!ENDIF!][!//
[!IF "$g_DebIsDef_Inc != 'true'"!][!//
  Dem_Cfg_IncrementStepSizeOfDebounceTableType IncrementStepSizeOfDebounceTable;
[!ENDIF!][!//
[!IF "$g_DebIsDef_JDownVal != 'true'"!][!//
  Dem_Cfg_JumpDownValueOfDebounceTableType JumpDownValueOfDebounceTable;
[!ENDIF!][!//
[!IF "$g_DebIsDef_Pass != 'true'"!][!//
  Dem_Cfg_PassedThresholdOfDebounceTableType PassedThresholdOfDebounceTable;
[!ENDIF!][!//
[!IF "$g_DebIsDef_JUpVal != 'true'"!][!//
  Dem_Cfg_JumpUpValueOfDebounceTableType JumpUpValueOfDebounceTable;
[!ENDIF!][!//
[!IF "$g_DebIsDef_Mask = 'true' and $g_DebIsDef_Dec = 'true' and $g_DebIsDef_Fail = 'true' and $g_DebIsDef_Inc = 'true' and $g_DebIsDef_JDownVal = 'true' and $g_DebIsDef_Pass = 'true' and $g_DebIsDef_JUpVal = 'true'"!][!//
  uint8 Dem_Cfg_DebounceTableNeverUsed;
[!ENDIF!][!//
} Dem_Cfg_DebounceTableType;

typedef struct sDem_Cfg_DtcCalibTableType
{
[!IF "$g_DtcCalIsDef_Uds != 'true'"!][!//
  Dem_Cfg_UdsDtcOfDtcCalibTableType UdsDtcOfDtcCalibTable;
[!ENDIF!][!//
[!IF "$g_DtcCalIsDef_Prio != 'true'"!][!//
  Dem_Cfg_DtcPriorityOfDtcCalibTableType DtcPriorityOfDtcCalibTable;
[!ENDIF!][!//
[!IF "$g_DtcCalIsDef_Sev != 'true'"!][!//
  Dem_Cfg_DtcSeverityOfDtcCalibTableType DtcSeverityOfDtcCalibTable;
[!ENDIF!][!//
[!IF "$g_DtcCalIsDef_Uds = 'true' and $g_DtcCalIsDef_Prio = 'true' and $g_DtcCalIsDef_Sev = 'true'"!][!//
  uint8 Dem_Cfg_DtcCalibTableNeverUsed;
[!ENDIF!][!//
} Dem_Cfg_DtcCalibTableType;

typedef struct sDem_Cfg_DtcFunctionalUnitTableType
{
[!IF "$g_DtcFuIsDef != 'true'"!][!//
  Dem_Cfg_FunctionalUnitOfDtcFunctionalUnitTableType FunctionalUnitOfDtcFunctionalUnitTable;
[!ELSE!][!//
  uint8 Dem_Cfg_DtcFunctionalUnitTableNeverUsed;
[!ENDIF!][!//
} Dem_Cfg_DtcFunctionalUnitTableType;

typedef struct sDem_Cfg_DtcGroupMaskType
{
  uint8 Dem_Cfg_DtcGroupMaskNeverUsed;
} Dem_Cfg_DtcGroupMaskType;

typedef struct sDem_Cfg_DtcTableType
{
[!IF "$g_DtcIsDef_ImmNv != 'true'"!][!//
  Dem_Cfg_ImmediateNvStorageOfDtcTableType ImmediateNvStorageOfDtcTable;
[!ELSE!][!//
  uint8 Dem_Cfg_DtcTableNeverUsed;
[!ENDIF!][!//
} Dem_Cfg_DtcTableType;

typedef struct sDem_Cfg_DtrTableType
{
  uint8 Dem_Cfg_DtrTableNeverUsed;
} Dem_Cfg_DtrTableType;

typedef struct sDem_Cfg_EnableConditionGroupTableType
{
  uint8 Dem_Cfg_EnableConditionGroupTableNeverUsed;
} Dem_Cfg_EnableConditionGroupTableType;

typedef struct sDem_Cfg_EnableConditionInitTableType
{
  uint8 Dem_Cfg_EnableConditionInitTableNeverUsed;
} Dem_Cfg_EnableConditionInitTableType;

typedef struct sDem_Cfg_EnableConditionTableType
{
  uint8 Dem_Cfg_EnableConditionTableNeverUsed;
} Dem_Cfg_EnableConditionTableType;

typedef struct sDem_Cfg_EventCalibTableType
{
[!IF "$g_EvCalIsDef_FailThresh != 'true'"!][!//
  Dem_Cfg_EventFailureCycleCounterThresholdOfEventCalibTableType EventFailureCycleCounterThresholdOfEventCalibTable;
[!ENDIF!][!//
[!IF "$g_EvCalIsDef_OpCycle != 'true'"!][!//
  Dem_Cfg_OperationCycleIdOfEventCalibTableType OperationCycleIdOfEventCalibTable;
[!ENDIF!][!//
[!IF "$g_EvCalIsDef_FailThresh = 'true' and $g_EvCalIsDef_OpCycle = 'true'"!][!//
  uint8 Dem_Cfg_EventCalibTableNeverUsed;
[!ENDIF!][!//
} Dem_Cfg_EventCalibTableType;

typedef struct sDem_Cfg_EventIndicatorDataType
{
[!IF "$g_EvIndIsDef_Heal != 'true'"!][!//
  Dem_Cfg_EventHealingTargetOfEventIndicatorDataType EventHealingTargetOfEventIndicatorData;
[!ENDIF!][!//
  Dem_Cfg_EventIndicatorAttributeBitFieldType AssignedAttributeBitFieldOfEventIndicatorData;
} Dem_Cfg_EventIndicatorDataType;

typedef struct sDem_Cfg_EventPrecompileDataTableType
{
[!IF "$g_EvIsDef_InitMonIdx != 'true'"!][!//
  Dem_Cfg_InitMonitorForEventIdxOfEventPrecompileDataTableType InitMonitorForEventIdxOfEventPrecompileDataTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_PcMask != 'true'"!][!//
  Dem_Cfg_MaskedBitsOfEventPrecompileDataTableType MaskedBitsOfEventPrecompileDataTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_SatInfoIdx != 'true'"!][!//
  Dem_Cfg_SatelliteInfoIdxOfEventPrecompileDataTableType SatelliteInfoIdxOfEventPrecompileDataTable;
[!ENDIF!][!//
} Dem_Cfg_EventPrecompileDataTableType;

typedef struct sDem_Cfg_EventTableType
{
[!IF "$g_EvIsDef_AgingThresh != 'true'"!][!//
  Dem_Cfg_AgingCycleCounterThresholdOfEventTableType AgingCycleCounterThresholdOfEventTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_AgingCycle != 'true'"!][!//
  Dem_Cfg_AgingCycleIdOfEventTableType AgingCycleIdOfEventTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_DtcFuIdx != 'true'"!][!//
  Dem_Cfg_DtcFunctionalUnitTableIdxOfEventTableType DtcFunctionalUnitTableIdxOfEventTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_DtcTableIdx != 'true'"!][!//
  Dem_Cfg_DtcTableIdxOfEventTableType DtcTableIdxOfEventTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_EvCalibIdx != 'true'"!][!//
  Dem_Cfg_EventCalibTableIdxOfEventTableType EventCalibTableIdxOfEventTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_EvDest != 'true'"!][!//
  Dem_Cfg_EventDestinationOfEventTableType EventDestinationOfEventTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_EvIndIdx != 'true'"!][!//
  Dem_Cfg_EventIndicatorDataIdxOfEventTableType EventIndicatorDataIdxOfEventTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_ExtDataIdx != 'true'"!][!//
  Dem_Cfg_ExtendedDataTableIdxOfEventTableType ExtendedDataTableIdxOfEventTable;
[!ENDIF!][!//
[!IF "$g_EvIsDef_FfStdIdx != 'true'"!][!//
  Dem_Cfg_FreezeFrameTableStdFFIdxOfEventTableType FreezeFrameTableStdFFIdxOfEventTable;
[!ENDIF!][!//
} Dem_Cfg_EventTableType;

typedef struct sDem_Cfg_ExtendedDataRecordTableType
{
  uint8 Dem_Cfg_ExtendedDataRecordTableNeverUsed;
} Dem_Cfg_ExtendedDataRecordTableType;

typedef struct sDem_Cfg_ExtendedDataTableType
{
[!IF "$g_EdIsDef_End != 'true'"!][!//
  Dem_Cfg_DataCollectionTableEdr2CollIndEndIdxOfExtendedDataTableType DataCollectionTableEdr2CollIndEndIdxOfExtendedDataTable;
[!ENDIF!][!//
[!IF "$g_EdIsDef_Start != 'true'"!][!//
  Dem_Cfg_DataCollectionTableEdr2CollIndStartIdxOfExtendedDataTableType DataCollectionTableEdr2CollIndStartIdxOfExtendedDataTable;
[!ENDIF!][!//
[!IF "$g_EdIsDef_MaxSize != 'true' and $g_EdMaxSizeIsId != 'true'"!][!//
  Dem_Cfg_MaxRecordSizeOfExtendedDataTableType MaxRecordSizeOfExtendedDataTable;
[!ENDIF!][!//
} Dem_Cfg_ExtendedDataTableType;

typedef struct sDem_Cfg_FreezeFrameNumTableType
{
  uint8 Dem_Cfg_FreezeFrameNumTableNeverUsed;
} Dem_Cfg_FreezeFrameNumTableType;

typedef struct sDem_Cfg_FreezeFrameTableType
{
[!IF "$g_FfIsDef_End != 'true'"!][!//
  Dem_Cfg_DataCollectionTableFfm2CollIndEndIdxOfFreezeFrameTableType DataCollectionTableFfm2CollIndEndIdxOfFreezeFrameTable;
[!ENDIF!][!//
[!IF "$g_FfIsDef_Start != 'true'"!][!//
  Dem_Cfg_DataCollectionTableFfm2CollIndStartIdxOfFreezeFrameTableType DataCollectionTableFfm2CollIndStartIdxOfFreezeFrameTable;
[!ENDIF!][!//
[!IF "$g_FfIsDef_RecSize != 'true'"!][!//
  Dem_Cfg_RecordSizeOfFreezeFrameTableType RecordSizeOfFreezeFrameTable;
[!ENDIF!][!//
[!IF "$g_FfIsDef_RecSizeUds != 'true'"!][!//
  Dem_Cfg_RecordSizeUdsOfFreezeFrameTableType RecordSizeUdsOfFreezeFrameTable;
[!ENDIF!][!//
} Dem_Cfg_FreezeFrameTableType;

typedef struct sDem_Cfg_GeneralJ1939TableType
{
  uint8 Dem_Cfg_GeneralJ1939TableNeverUsed;
} Dem_Cfg_GeneralJ1939TableType;

typedef struct sDem_Cfg_GeneralObdInputType
{
  uint8 Dem_Cfg_GeneralObdInputNeverUsed;
} Dem_Cfg_GeneralObdInputType;

typedef struct sDem_Cfg_IndicatorAttributeTableType
{
[!IF "$g_IndAttrCount > 0"!][!//
  Dem_Cfg_BehaviourOfIndicatorAttributeTableType BehaviourOfIndicatorAttributeTable;
  Dem_Cfg_IdOfIndicatorAttributeTableType IdOfIndicatorAttributeTable;
[!ELSE!][!//
  uint8 Dem_Cfg_IndicatorAttributeTableNeverUsed;
[!ENDIF!][!//
} Dem_Cfg_IndicatorAttributeTableType;

typedef struct sDem_Cfg_InitMonListForFuncType
{
  uint8 Dem_Cfg_InitMonListForFuncNeverUsed;
} Dem_Cfg_InitMonListForFuncType;

typedef struct sDem_Cfg_J1939EventIdsWithRatioTableType
{
  uint8 Dem_Cfg_J1939EventIdsWithRatioTableNeverUsed;
} Dem_Cfg_J1939EventIdsWithRatioTableType;

typedef struct sDem_Cfg_J1939SpnsInExpandedFreezeFrameTableType
{
  uint8 Dem_Cfg_J1939SpnsInExpandedFreezeFrameTableNeverUsed;
} Dem_Cfg_J1939SpnsInExpandedFreezeFrameTableType;

typedef struct sDem_Cfg_MemoryInfoTableType
{
  uint8 Dem_Cfg_MemoryInfoTableNeverUsed;
} Dem_Cfg_MemoryInfoTableType;

typedef struct sDem_Cfg_MidTableType
{
  uint8 Dem_Cfg_MidTableNeverUsed;
} Dem_Cfg_MidTableType;

typedef struct sDem_Cfg_MonitorActivityRatioTableType
{
  uint8 Dem_Cfg_MonitorActivityRatioTableNeverUsed;
} Dem_Cfg_MonitorActivityRatioTableType;

typedef struct sDem_Cfg_MultiEventTriggeringSlaveEventsTableType
{
  uint8 Dem_Cfg_MultiEventTriggeringSlaveEventsTableNeverUsed;
} Dem_Cfg_MultiEventTriggeringSlaveEventsTableType;

typedef struct sDem_Cfg_ObdCalibTableType
{
  uint8 Dem_Cfg_ObdCalibTableNeverUsed;
} Dem_Cfg_ObdCalibTableType;

typedef struct sDem_Cfg_PidTableType
{
  uint8 Dem_Cfg_PidTableNeverUsed;
} Dem_Cfg_PidTableType;

typedef struct sDem_Cfg_PowerTrainTimeSeriesUdsSizeTableType
{
  uint8 Dem_Cfg_PowerTrainTimeSeriesUdsSizeTableNeverUsed;
} Dem_Cfg_PowerTrainTimeSeriesUdsSizeTableType;

typedef struct sDem_Cfg_RatioIdTableType
{
  uint8 Dem_Cfg_RatioIdTableNeverUsed;
} Dem_Cfg_RatioIdTableType;

typedef struct sDem_Cfg_SamplingProfileDidInfoIndirectionTableType
{
  uint8 Dem_Cfg_SamplingProfileDidInfoIndirectionTableNeverUsed;
} Dem_Cfg_SamplingProfileDidInfoIndirectionTableType;

typedef struct sDem_Cfg_SamplingProfileDidInfoTableType
{
  uint8 Dem_Cfg_SamplingProfileDidInfoTableNeverUsed;
} Dem_Cfg_SamplingProfileDidInfoTableType;

typedef struct sDem_Cfg_SatelliteInfoType
{
  uint8 Dem_Cfg_SatelliteInfoNeverUsed;
} Dem_Cfg_SatelliteInfoType;

typedef struct sDem_Cfg_SatelliteTimeDebounceInfoType
{
  uint8 Dem_Cfg_SatelliteTimeDebounceInfoNeverUsed;
} Dem_Cfg_SatelliteTimeDebounceInfoType;

typedef struct sDem_Cfg_SpnToEventsWithRatioTableType
{
  uint8 Dem_Cfg_SpnToEventsWithRatioTableNeverUsed;
} Dem_Cfg_SpnToEventsWithRatioTableType;

typedef struct sDem_Cfg_StartIdx500miDenRatioTableType
{
  uint8 Dem_Cfg_StartIdx500miDenRatioTableNeverUsed;
} Dem_Cfg_StartIdx500miDenRatioTableType;

typedef struct sDem_Cfg_StorageConditionGroupTableType
{
  uint8 Dem_Cfg_StorageConditionGroupTableNeverUsed;
} Dem_Cfg_StorageConditionGroupTableType;

typedef struct sDem_Cfg_StorageConditionInitTableType
{
  uint8 Dem_Cfg_StorageConditionInitTableNeverUsed;
} Dem_Cfg_StorageConditionInitTableType;

typedef struct sDem_Cfg_StorageConditionTableType
{
  uint8 Dem_Cfg_StorageConditionTableNeverUsed;
} Dem_Cfg_StorageConditionTableType;

typedef struct sDem_Cfg_SupportedMidsTableType
{
  uint8 Dem_Cfg_SupportedMidsTableNeverUsed;
} Dem_Cfg_SupportedMidsTableType;

typedef struct sDem_Cfg_TimeSeriesEntryTableType
{
  uint8 Dem_Cfg_TimeSeriesEntryTableNeverUsed;
} Dem_Cfg_TimeSeriesEntryTableType;

typedef struct sDem_Cfg_TimeSeriesFreezeFrameTableType
{
  uint8 Dem_Cfg_TimeSeriesFreezeFrameTableNeverUsed;
} Dem_Cfg_TimeSeriesFreezeFrameTableType;

typedef struct sDem_Cfg_TimeSeriesIndirectionTableType
{
  uint8 Dem_Cfg_TimeSeriesIndirectionTableNeverUsed;
} Dem_Cfg_TimeSeriesIndirectionTableType;

typedef struct sDem_Cfg_TimeSeriesSamplingProfileTableType
{
  uint8 Dem_Cfg_TimeSeriesSamplingProfileTableNeverUsed;
} Dem_Cfg_TimeSeriesSamplingProfileTableType;

typedef struct sDem_Cfg_UserDefinedOriginTableType
{
  uint8 Dem_Cfg_UserDefinedOriginTableNeverUsed;
} Dem_Cfg_UserDefinedOriginTableType;
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCRootPointerTypes  Dem_Cfg Root Pointer Types (PRE_COMPILE)
  \brief  These type definitions are used to point from the config root to symbol instances.
  \{
*/ 
typedef P2VAR(Dem_Cfg_AdminDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_AdminDataPtrType;
typedef P2VAR(Dem_Cfg_AgingDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_AgingDataPtrType;
typedef P2CONST(Dem_Cfg_CalibrationObdDtcTableType, TYPEDEF, DEM_CONST) Dem_Cfg_CalibrationObdDtcTablePtrType;
typedef P2CONST(Dem_ClearEventAllowedFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_CallbackClearEventAllowedPtrType;
typedef P2CONST(Dem_DtcStatusChangedFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_CallbackDtcStatusChangedPtrType;
typedef P2CONST(Dem_GetFDCFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_CallbackGetFdcPtrType;
typedef P2CONST(Dem_DtcStatusChangedFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_CallbackJ1939DtcStatusChangedPtrType;
typedef P2VAR(Dem_ClearDTC_DataType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ClearDTCTablePtrType;
typedef P2CONST(Dem_ClearDtcNotificationFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_ClearDtcNotificationFinishTablePtrType;
typedef P2CONST(Dem_ClearDtcNotificationFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_ClearDtcNotificationStartTablePtrType;
typedef P2CONST(Dem_Cfg_ClientTableType, TYPEDEF, DEM_CONST) Dem_Cfg_ClientTablePtrType;
typedef P2VAR(Dem_Cfg_CommitBufferType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_CommitBufferPtrType;
typedef P2CONST(Dem_Cfg_CustomTimeSeriesFreezeFrameTableType, TYPEDEF, DEM_CONST) Dem_Cfg_CustomTimeSeriesFreezeFrameTablePtrType;
typedef P2CONST(Dem_Cfg_NvBlockIndexType, TYPEDEF, DEM_CONST) Dem_Cfg_CustomTriggerEntryIndexToNvBlockIndexPtrType;
typedef P2CONST(Dem_Cfg_CustomTriggerEntryPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_CustomTriggerEntryPtrPtrType;
typedef P2VAR(Dem_Cfg_CycleCounterDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_CycleCounterDataPtrType;
typedef P2CONST(Dem_Cfg_CycleIdTableType, TYPEDEF, DEM_CONST) Dem_Cfg_CycleIdTablePtrType;
typedef P2VAR(Dem_DTCSelector_DataType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_DTCSelectorTablePtrType;
typedef P2CONST(Dem_Cfg_DataCollectionTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DataCollectionTablePtrType;
typedef P2CONST(Dem_Cfg_DataCollectionTableEdr2CollIndType, TYPEDEF, DEM_CONST) Dem_Cfg_DataCollectionTableEdr2CollIndPtrType;
typedef P2CONST(Dem_Cfg_DataCollectionTableErec2CollIndType, TYPEDEF, DEM_CONST) Dem_Cfg_DataCollectionTableErec2CollIndPtrType;
typedef P2CONST(Dem_Cfg_DataCollectionTableFfm2CollIndType, TYPEDEF, DEM_CONST) Dem_Cfg_DataCollectionTableFfm2CollIndPtrType;
typedef P2CONST(Dem_Cfg_DataCollectionTableJ19392CollIndType, TYPEDEF, DEM_CONST) Dem_Cfg_DataCollectionTableJ19392CollIndPtrType;
typedef P2CONST(Dem_Cfg_DataCollectionTablePid2CollIndType, TYPEDEF, DEM_CONST) Dem_Cfg_DataCollectionTablePid2CollIndPtrType;
typedef P2CONST(Dem_ReadDataFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_ReadDataFuncOfDataElementTablePtrType;
typedef P2CONST(Dem_Cfg_DataElementTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DataElementTablePtrType;
typedef P2CONST(Dem_Cfg_DataElementTableCol2ElmtIndType, TYPEDEF, DEM_CONST) Dem_Cfg_DataElementTableCol2ElmtIndPtrType;
typedef P2VAR(Dem_Cfg_DebounceDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_DebounceDataPtrType;
typedef P2CONST(Dem_Cfg_DebounceHiResTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DebounceHiResTablePtrType;
typedef P2CONST(Dem_Cfg_DebounceIndexTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DebounceIndexTablePtrType;
typedef P2CONST(Dem_Cfg_DebounceLoResTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DebounceLoResTablePtrType;
typedef P2CONST(Dem_Cfg_DebounceTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DebounceTablePtrType;
typedef P2CONST(Dem_Cfg_DtcCalibTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DtcCalibTablePtrType;
typedef P2CONST(Dem_Cfg_DtcFunctionalUnitTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DtcFunctionalUnitTablePtrType;
typedef P2CONST(Dem_Cfg_DtcGroupMaskType, TYPEDEF, DEM_CONST) Dem_Cfg_DtcGroupMaskPtrType;
typedef P2CONST(Dem_Cfg_DtcTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DtcTablePtrType;
typedef P2VAR(Dem_Cfg_DtrDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_DtrDataPtrType;
typedef P2VAR(volatile Dem_Cfg_DtrStatusType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_DtrStatusPtrType;
typedef P2CONST(Dem_Cfg_DtrTableType, TYPEDEF, DEM_CONST) Dem_Cfg_DtrTablePtrType;
typedef P2CONST(Dem_Cfg_DtrTableIndType, TYPEDEF, DEM_CONST) Dem_Cfg_DtrTableIndPtrType;
typedef P2VAR(Dem_Cfg_EnableConditionFulfilledType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_EnableConditionFulfilledPtrType;
typedef P2VAR(Dem_Cfg_EnableConditionGroupCounterType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_EnableConditionGroupCounterPtrType;
typedef P2VAR(volatile Dem_Cfg_EnableConditionGroupStateType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_EnableConditionGroupStatePtrType;
typedef P2CONST(Dem_Cfg_EnableConditionGroupTableType, TYPEDEF, DEM_CONST) Dem_Cfg_EnableConditionGroupTablePtrType;
typedef P2CONST(Dem_Cfg_EnableConditionGroupTableIndType, TYPEDEF, DEM_CONST) Dem_Cfg_EnableConditionGroupTableIndPtrType;
typedef P2CONST(Dem_Cfg_EnableConditionInitTableType, TYPEDEF, DEM_CONST) Dem_Cfg_EnableConditionInitTablePtrType;
typedef P2CONST(Dem_Cfg_EnableConditionTableType, TYPEDEF, DEM_CONST) Dem_Cfg_EnableConditionTablePtrType;
typedef P2VAR(Dem_Cfg_EventAvailableDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_EventAvailableDataPtrType;
typedef P2CONST(Dem_Cfg_EventAvailableDefaultType, TYPEDEF, DEM_CONST) Dem_Cfg_EventAvailableDefaultPtrType;
typedef P2CONST(Dem_Cfg_EventAvailableInVariantType, TYPEDEF, DEM_CONST) Dem_Cfg_EventAvailableInVariantPtrType;
typedef P2CONST(Dem_Cfg_EventCalibTableType, TYPEDEF, DEM_CONST) Dem_Cfg_EventCalibTablePtrType;
typedef P2VAR(volatile Dem_Cfg_EventCycleStatusType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_EventCycleStatusPtrType;
typedef P2CONST(Dem_EventDataChangedFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_EventDataChangedPtrType;
typedef P2VAR(volatile Dem_Cfg_EventDataCommitNumberType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_EventDataCommitNumberPtrType;
typedef P2CONST(Dem_Cfg_NvBlockIndexType, TYPEDEF, DEM_CONST) Dem_Cfg_EventEntryIndexToNvBlockIndexPtrType;
typedef P2CONST(Dem_Cfg_SharedEventEntryPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_EventEntryPtrPtrType;
typedef P2CONST(Dem_Cfg_EventIndicatorDataType, TYPEDEF, DEM_CONST) Dem_Cfg_EventIndicatorDataPtrType;
typedef P2VAR(volatile Dem_Event_InternalStatusType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_EventInternalStatusPtrType;
typedef P2CONST(Dem_Cfg_EventPrecompileDataTableType, TYPEDEF, DEM_CONST) Dem_Cfg_EventPrecompileDataTablePtrType;
typedef P2CONST(Dem_Cfg_EventPrecompileDataTableIndType, TYPEDEF, DEM_CONST) Dem_Cfg_EventPrecompileDataTableIndPtrType;
typedef P2CONST(Dem_EventStatusChangedFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_EventStatusChangedPtrType;
typedef P2CONST(Dem_Cfg_EventTableType, TYPEDEF, DEM_CONST) Dem_Cfg_EventTablePtrType;
typedef P2CONST(Dem_Cfg_EventTable_ERec2EventIdIndType, TYPEDEF, DEM_CONST) Dem_Cfg_EventTable_ERec2EventIdIndPtrType;
typedef P2VAR(Dem_Cfg_ExtendedDataRecordIterator_FilterType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ExtendedDataRecordIteratorTablePtrType;
typedef P2CONST(Dem_Cfg_ExtendedDataRecordTableType, TYPEDEF, DEM_CONST) Dem_Cfg_ExtendedDataRecordTablePtrType;
typedef P2CONST(Dem_Cfg_ExtendedDataTableType, TYPEDEF, DEM_CONST) Dem_Cfg_ExtendedDataTablePtrType;
typedef P2VAR(Dem_Cfg_FilterData_InfoType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_FilterInfoTablePtrType;
typedef P2VAR(Dem_Cfg_FreezeFrameDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_FreezeFrameDataPtrType;
typedef P2VAR(Dem_Cfg_FreezeFrameIterator_FilterType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_FreezeFrameIteratorTablePtrType;
typedef P2CONST(Dem_Cfg_FreezeFrameNumTableType, TYPEDEF, DEM_CONST) Dem_Cfg_FreezeFrameNumTablePtrType;
typedef P2CONST(Dem_Cfg_FreezeFrameTableType, TYPEDEF, DEM_CONST) Dem_Cfg_FreezeFrameTablePtrType;
typedef P2CONST(Dem_Cfg_GeneralJ1939TableType, TYPEDEF, DEM_CONST) Dem_Cfg_GeneralJ1939TablePtrType;
typedef P2CONST(Dem_Cfg_GeneralObdInputType, TYPEDEF, DEM_CONST) Dem_Cfg_GeneralObdInputPtrType;
typedef P2CONST(Dem_Cfg_IndicatorAttributeTableType, TYPEDEF, DEM_CONST) Dem_Cfg_IndicatorAttributeTablePtrType;
typedef P2CONST(Dem_Cfg_InitMonListForFuncType, TYPEDEF, DEM_CONST) Dem_Cfg_InitMonListForFuncPtrType;
typedef P2CONST(Dem_InitMonitorForEventFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_InitMonitorForEventPtrType;
typedef P2CONST(Dem_InitMonitorForFuncFPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_InitMonitorsForFuncPtrType;
typedef P2CONST(Dem_Cfg_J1939EventIdsWithRatioTableType, TYPEDEF, DEM_CONST) Dem_Cfg_J1939EventIdsWithRatioTablePtrType;
typedef P2CONST(Dem_Cfg_J1939NodeIdType, TYPEDEF, DEM_CONST) Dem_Cfg_J1939NodeIdPtrType;
typedef P2CONST(Dem_Cfg_J1939NodeIdIndType, TYPEDEF, DEM_CONST) Dem_Cfg_J1939NodeIdIndPtrType;
typedef P2CONST(Dem_Cfg_J1939NodeIndicatorAvailabilityType, TYPEDEF, DEM_CONST) Dem_Cfg_J1939NodeIndicatorAvailabilityPtrType;
typedef P2CONST(Dem_Cfg_J1939SpnsInExpandedFreezeFrameTableType, TYPEDEF, DEM_CONST) Dem_Cfg_J1939SpnsInExpandedFreezeFrameTablePtrType;
typedef P2VAR(Dem_Cfg_MemoryCurrentCountType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_MemoryCurrentCountPtrType;
typedef P2CONST(Dem_Cfg_PrimaryEntryType, TYPEDEF, DEM_CONST) Dem_Cfg_MemoryEntryInitPtrType;
typedef P2CONST(Dem_Cfg_MemoryInfoTableType, TYPEDEF, DEM_CONST) Dem_Cfg_MemoryInfoTablePtrType;
typedef P2VAR(Dem_Cfg_MemoryStatusType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_MemoryStatusPtrType;
typedef P2CONST(Dem_Cfg_MidTableType, TYPEDEF, DEM_CONST) Dem_Cfg_MidTablePtrType;
typedef P2VAR(Dem_Cfg_MirrorDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_MirrorDataPtrType;
typedef P2CONST(Dem_Cfg_MonitorActivityRatioTableType, TYPEDEF, DEM_CONST) Dem_Cfg_MonitorActivityRatioTablePtrType;
typedef P2CONST(Dem_Cfg_MultiEventTriggeringSlaveEventsTableType, TYPEDEF, DEM_CONST) Dem_Cfg_MultiEventTriggeringSlaveEventsTablePtrType;
typedef P2CONST(Dem_NvDataPtrType, TYPEDEF, DEM_CONST) Dem_Cfg_NvBlockDataPtrPtrType;
typedef P2CONST(Dem_Cfg_NvBlockDataSizeType, TYPEDEF, DEM_CONST) Dem_Cfg_NvBlockDataSizePtrType;
typedef P2CONST(Dem_Cfg_NvBlockIdType, TYPEDEF, DEM_CONST) Dem_Cfg_NvBlockIdPtrType;
typedef P2CONST(Dem_Cfg_ObdCalibTableType, TYPEDEF, DEM_CONST) Dem_Cfg_ObdCalibTablePtrType;
typedef P2VAR(Dem_Cfg_ObdIumprDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_ObdIumprDataPtrType;
typedef P2VAR(Dem_Cfg_ObdIumprUpdatePendingType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ObdIumprUpdatePendingPtrType;
typedef P2VAR(Dem_Cfg_PermanentDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_PermanentDataPtrType;
typedef P2CONST(Dem_Cfg_PidTableType, TYPEDEF, DEM_CONST) Dem_Cfg_PidTablePtrType;
typedef P2CONST(Dem_Cfg_PowerTrainTimeSeriesUdsSizeTableType, TYPEDEF, DEM_CONST) Dem_Cfg_PowerTrainTimeSeriesUdsSizeTablePtrType;
typedef P2VAR(Dem_Cfg_PrestorageType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_PrestoragePtrType;
typedef P2VAR(Dem_Cfg_PrestorageIndexType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_PrestorageIndexPtrType;
typedef P2VAR(Dem_Cfg_EntryIndexType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_PrimaryChronologyPtrType;
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
typedef P2VAR(Dem_Cfg_PrimaryEntryType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_PrimaryEntry_[!"$_pi"!]PtrType;
[!ENDFOR!][!//
typedef P2CONST(Dem_Cfg_RatioIdTableType, TYPEDEF, DEM_CONST) Dem_Cfg_RatioIdTablePtrType;
typedef P2VAR(Dem_Cfg_ReadoutBufferEntryType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ReadoutBufferPtrType;
typedef P2VAR(Dem_Cfg_ReportedEventsType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_ReportedEventsOfFilterPtrType;
typedef P2VAR(Dem_Cfg_RequestedEventIndicatorBitsType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_RequestedEventIndicatorBitsPtrType;
typedef P2VAR(Dem_Cfg_EventIndicatorAttributeBitFieldType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_RequestedIndicatorAttributesPtrType;
typedef P2VAR(Dem_Cfg_RingBufferType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_RingBufferPtrType;
typedef P2CONST(Dem_Cfg_SamplingProfileDidInfoIndirectionTableType, TYPEDEF, DEM_CONST) Dem_Cfg_SamplingProfileDidInfoIndirectionTablePtrType;
typedef P2CONST(Dem_Cfg_SamplingProfileDidInfoTableType, TYPEDEF, DEM_CONST) Dem_Cfg_SamplingProfileDidInfoTablePtrType;
typedef P2CONST(Dem_Cfg_SatelliteInfoType, TYPEDEF, DEM_CONST) Dem_Cfg_SatelliteInfoPtrType;
[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
typedef P2VAR(Dem_Cfg_SatelliteInfoType[!"."!], TYPEDEF, DEM_VAR_CLEARED) Dem_Cfg_SatelliteInfo[!"."!]PtrType;
[!ENDIF!][!//
[!ENDLOOP!][!//
typedef P2CONST(Dem_Cfg_SatelliteTimeDebounceInfoType, TYPEDEF, DEM_CONST) Dem_Cfg_SatelliteTimeDebounceInfoPtrType;
typedef P2CONST(Dem_Cfg_SpnToEventsWithRatioTableType, TYPEDEF, DEM_CONST) Dem_Cfg_SpnToEventsWithRatioTablePtrType;
typedef P2CONST(Dem_Cfg_StartIdx500miDenRatioTableType, TYPEDEF, DEM_CONST) Dem_Cfg_StartIdx500miDenRatioTablePtrType;
typedef P2VAR(Dem_Cfg_StatusDataType, TYPEDEF, DEM_NVM_DATA_NO_INIT) Dem_Cfg_StatusDataPtrType;
typedef P2VAR(Dem_Cfg_StorageConditionFulfilledType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_StorageConditionFulfilledPtrType;
typedef P2VAR(Dem_Cfg_StorageConditionGroupCounterType, TYPEDEF, DEM_VAR_NO_INIT) Dem_Cfg_StorageConditionGroupCounterPtrType;
typedef P2CONST(Dem_Cfg_StorageConditionGroupTableType, TYPEDEF, DEM_CONST) Dem_Cfg_StorageConditionGroupTablePtrType;
typedef P2CONST(Dem_Cfg_StorageConditionGroupTableIndType, TYPEDEF, DEM_CONST) Dem_Cfg_StorageConditionGroupTableIndPtrType;
typedef P2CONST(Dem_Cfg_StorageConditionInitTableType, TYPEDEF, DEM_CONST) Dem_Cfg_StorageConditionInitTablePtrType;
typedef P2CONST(Dem_Cfg_StorageConditionTableType, TYPEDEF, DEM_CONST) Dem_Cfg_StorageConditionTablePtrType;
typedef P2CONST(Dem_Cfg_SupportedMidsTableType, TYPEDEF, DEM_CONST) Dem_Cfg_SupportedMidsTablePtrType;
typedef P2CONST(Dem_Cfg_NvBlockIndexType, TYPEDEF, DEM_CONST) Dem_Cfg_TimeSeriesEntryIndexToNvBlockIndexPtrType;
typedef P2CONST(Dem_Cfg_TimeSeriesEntryTableType, TYPEDEF, DEM_CONST) Dem_Cfg_TimeSeriesEntryTablePtrType;
typedef P2CONST(Dem_Cfg_TimeSeriesFreezeFrameTableType, TYPEDEF, DEM_CONST) Dem_Cfg_TimeSeriesFreezeFrameTablePtrType;
typedef P2CONST(Dem_Cfg_TimeSeriesIndirectionTableType, TYPEDEF, DEM_CONST) Dem_Cfg_TimeSeriesIndirectionTablePtrType;
typedef P2CONST(Dem_Cfg_TimeSeriesSamplingProfileTableType, TYPEDEF, DEM_CONST) Dem_Cfg_TimeSeriesSamplingProfileTablePtrType;
typedef P2CONST(Dem_Cfg_UserDefinedOriginTableType, TYPEDEF, DEM_CONST) Dem_Cfg_UserDefinedOriginTablePtrType;
/** 
  \}
*/ 

/** 
  \defgroup  Dem_CfgPCRootValueTypes  Dem_Cfg Root Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value representations in root arrays.
  \{
*/ 
typedef struct sDem_PCConfigType
{
  uint8 Dem_PCConfigNeverUsed;
} Dem_PCConfigType;

typedef Dem_PCConfigType Dem_ConfigType;
/** 
  \}
*/ 
[!ENDMACRO!][!//
[!//
[!ENDIF!][!//
