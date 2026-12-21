[!/* FiM_Csl.m - Vector ComStackLib (CSL) folding analysis, types, macros, and data emission for FiM */!][!//
[!IF "not(var:defined('FIM_CSL_M'))"!][!//
[!VAR "FIM_CSL_M" = "'1'"!][!//
[!INCLUDE "FiM_Model.m"!][!//
[!NOCODE!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 1. Constant-Column Folding Analysis
 *    FiMGenerationBase: isReduceConstantData2Define() = true
 *    Folding allowed ONLY when PreCompile AND table is NOT volatile.
 *    Check each column across all rows for identical serialized value.
 * ------------------------------------------------------------------------- */!][!//
[!MACRO "FiM_CheckUniformCol", "rows", "colIdx", "sep" = "';'", "subSep" = "'|'", "isNum" = "'false'", "canFold" = "'true'"!][!//
[!VAR "g_ColUniform" = "'false'"!][!//
[!VAR "g_ColEqVal" = "''"!][!//
[!IF "$canFold = 'true' and $rows != ''"!][!//
  [!VAR "_ucFirst" = "''"!][!//
  [!VAR "_ucAllEq" = "'true'"!][!//
  [!VAR "_ucInit" = "'false'"!][!//
  [!IF "$sep = '|'"!][!//
    [!LOOP "text:split($rows, '|')"!][!//
      [!VAR "_cVal" = "string(.)"!][!//
      [!IF "$isNum = 'true' and not(contains($_cVal, 'u')) and not(contains($_cVal, 'FIM_')) and not(contains($_cVal, 'DemConf_'))"!][!//
        [!VAR "_cVal" = "concat($_cVal, 'u')"!][!//
      [!ENDIF!][!//
      [!IF "$_ucInit = 'false'"!][!//
        [!VAR "_ucFirst" = "$_cVal"!][!//
        [!VAR "_ucInit" = "'true'"!][!//
      [!ELSEIF "$_cVal != $_ucFirst"!][!//
        [!VAR "_ucAllEq" = "'false'"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ELSE!][!//
    [!LOOP "text:split($rows, ';')"!][!//
      [!VAR "_rTok" = "string(.)"!][!//
      [!VAR "_ci" = "num:i(0)"!][!//
      [!VAR "_cVal" = "''"!][!//
      [!LOOP "text:split($_rTok, '|')"!][!//
        [!VAR "_ci" = "num:i($_ci + 1)"!][!//
        [!IF "$_ci = num:i($colIdx)"!][!//
          [!VAR "_cVal" = "string(.)"!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
      [!IF "$isNum = 'true' and not(contains($_cVal, 'u')) and not(contains($_cVal, 'FIM_')) and not(contains($_cVal, 'DemConf_'))"!][!//
        [!VAR "_cVal" = "concat($_cVal, 'u')"!][!//
      [!ENDIF!][!//
      [!IF "$_ucInit = 'false'"!][!//
        [!VAR "_ucFirst" = "$_cVal"!][!//
        [!VAR "_ucInit" = "'true'"!][!//
      [!ELSEIF "$_cVal != $_ucFirst"!][!//
        [!VAR "_ucAllEq" = "'false'"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!IF "$_ucInit = 'true' and $_ucAllEq = 'true'"!][!//
    [!VAR "g_ColUniform" = "'true'"!][!//
    [!VAR "g_ColEqVal" = "$_ucFirst"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* LinkTime table SatelliteInfoTable is always in FiM_Lcfg, never PBL, wait: even in PBL LinkTime tables keep constant folding if LT root permits, here SatInfo has 1 row per satellite */!][!//
[!VAR "g_SatCanFold" = "'true'"!][!//
[!IF "$g_NumSatellites = 1"!][!//
  [!CALL "FiM_MapGetVar", "map"="$g_SatWordCountMap", "key"="'0'", "default"="'1'"!][!//
  [!VAR "_s0Words" = "$g_Ret"!][!//
  [!CALL "FiM_MapGetVar", "map"="$g_SatOsAppMap", "key"="'0'", "default"="$g_MasterOsApp"!][!//
  [!VAR "_s0OsApp" = "$g_Ret"!][!//
  [!VAR "g_IsDef_SatInhPtr" = "'STD_ON'"!][!VAR "g_Eq2_SatInhPtr" = "'FiM_InhStatusTable_Sat_0'"!][!//
  [!VAR "g_IsDef_SatInhSize" = "'STD_ON'"!][!VAR "g_Eq2_SatInhSize" = "concat($_s0Words, 'u')"!][!//
  [!VAR "g_IsDef_SatInitPtr" = "'STD_ON'"!][!VAR "g_Eq2_SatInitPtr" = "'&FiM_InitializationStatus_Sat_0'"!][!//
  [!VAR "g_IsDef_SatAppId" = "'STD_ON'"!][!VAR "g_Eq2_SatAppId" = "$_s0OsApp"!][!//
  [!VAR "g_EmitSatInfoTable" = "'false'"!][!//
[!ELSE!][!//
  [!VAR "g_IsDef_SatInhPtr" = "'STD_OFF'"!][!VAR "g_Eq2_SatInhPtr" = "''"!][!//
  [!VAR "g_IsDef_SatInitPtr" = "'STD_OFF'"!][!VAR "g_Eq2_SatInitPtr" = "''"!][!//
  [!/* Check if all satellites share same InhStatusSize */!][!//
  [!VAR "_sFirstW" = "''"!][!VAR "_sSameW" = "'true'"!][!//
  [!VAR "_sFirstApp" = "''"!][!VAR "_sSameApp" = "'true'"!][!//
  [!LOOP "text:split($g_SatIdList, '|')"!][!//
    [!VAR "_sid" = "string(.)"!][!//
    [!CALL "FiM_MapGetVar", "map"="$g_SatWordCountMap", "key"="$_sid", "default"="'1'"!][!//
    [!IF "$_sFirstW = ''"!][!VAR "_sFirstW" = "$g_Ret"!][!ELSEIF "$g_Ret != $_sFirstW"!][!VAR "_sSameW" = "'false'"!][!ENDIF!][!//
    [!CALL "FiM_MapGetVar", "map"="$g_SatOsAppMap", "key"="$_sid", "default"="$g_MasterOsApp"!][!//
    [!IF "$_sFirstApp = ''"!][!VAR "_sFirstApp" = "$g_Ret"!][!ELSEIF "$g_Ret != $_sFirstApp"!][!VAR "_sSameApp" = "'false'"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!IF "$_sSameW = 'true'"!][!VAR "g_IsDef_SatInhSize" = "'STD_ON'"!][!VAR "g_Eq2_SatInhSize" = "concat($_sFirstW, 'u')"!][!ELSE!][!VAR "g_IsDef_SatInhSize" = "'STD_OFF'"!][!VAR "g_Eq2_SatInhSize" = "''"!][!ENDIF!][!//
  [!IF "$_sSameApp = 'true'"!][!VAR "g_IsDef_SatAppId" = "'STD_ON'"!][!VAR "g_Eq2_SatAppId" = "$_sFirstApp"!][!ELSE!][!VAR "g_IsDef_SatAppId" = "'STD_OFF'"!][!VAR "g_Eq2_SatAppId" = "''"!][!ENDIF!][!//
  [!VAR "g_EmitSatInfoTable" = "'true'"!][!//
[!ENDIF!][!//
[!//
[!/* PostBuild tables: folded only when g_IsPrecompile AND not volatile */!][!//
[!VAR "g_PbFold" = "'false'"!][!//
[!IF "$g_IsPrecompile = 'true'"!][!VAR "g_PbFold" = "'true'"!][!ENDIF!][!//
[!//
[!/* EventIdTable columns: 1=EventId, 2=EventSatIdx, 3=SatInfoIdx */!][!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_EventRowList", "colIdx"="1", "isNum"="'true'", "canFold"="$g_PbFold"!][!//
[!VAR "g_IsDef_EvId" = "'STD_OFF'"!][!VAR "g_Eq2_EvId" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_EvId" = "'STD_ON'"!][!VAR "g_Eq2_EvId" = "$g_ColEqVal"!][!ENDIF!][!//
[!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_EventRowList", "colIdx"="2", "isNum"="'true'", "canFold"="$g_PbFold"!][!//
[!VAR "g_IsDef_EvSatIdx" = "'STD_OFF'"!][!VAR "g_Eq2_EvSatIdx" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_EvSatIdx" = "'STD_ON'"!][!VAR "g_Eq2_EvSatIdx" = "$g_ColEqVal"!][!ENDIF!][!//
[!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_EventRowList", "colIdx"="3", "isNum"="'true'", "canFold"="$g_PbFold"!][!//
[!VAR "g_IsDef_EvSatInfoIdx" = "'STD_OFF'"!][!VAR "g_Eq2_EvSatInfoIdx" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_EvSatInfoIdx" = "'STD_ON'"!][!VAR "g_Eq2_EvSatInfoIdx" = "$g_ColEqVal"!][!ENDIF!][!//
[!//
[!VAR "g_EmitEventIdTable" = "'true'"!][!//
[!IF "$g_IsDef_EvId = 'STD_ON' and $g_IsDef_EvSatIdx = 'STD_ON' and $g_IsDef_EvSatInfoIdx = 'STD_ON'"!][!VAR "g_EmitEventIdTable" = "'false'"!][!ENDIF!][!//
[!//
[!/* EventIdPendingTable & EventToFidPendingTable */!][!//
[!VAR "g_PendCanFold" = "'false'"!][!//
[!IF "$g_PbFold = 'true' and $g_CalibPending = 'false'"!][!VAR "g_PendCanFold" = "'true'"!][!ENDIF!][!//
[!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_EventPendRows", "colIdx"="1", "isNum"="'false'", "canFold"="$g_PendCanFold"!][!//
[!VAR "g_IsDef_PendEvId" = "'STD_OFF'"!][!VAR "g_Eq2_PendEvId" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_PendEvId" = "'STD_ON'"!][!VAR "g_Eq2_PendEvId" = "$g_ColEqVal"!][!ENDIF!][!//
[!//
[!VAR "g_IsDef_PendIdx" = "'STD_OFF'"!][!VAR "g_Eq2_PendIdx" = "''"!][!//
[!IF "$g_CalibPending = 'false'"!][!//
  [!CALL "FiM_CheckUniformCol", "rows"="$g_EventPendRows", "colIdx"="2", "isNum"="'true'", "canFold"="$g_PendCanFold"!][!//
  [!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_PendIdx" = "'STD_ON'"!][!VAR "g_Eq2_PendIdx" = "$g_ColEqVal"!][!ENDIF!][!//
[!ENDIF!][!//
[!//
[!VAR "g_EmitEventIdPendingTable" = "'true'"!][!//
[!IF "$g_CalibPending = 'false' and $g_IsDef_PendEvId = 'STD_ON' and $g_IsDef_PendIdx = 'STD_ON'"!][!VAR "g_EmitEventIdPendingTable" = "'false'"!][!ENDIF!][!//
[!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_EventToFidPendRows", "colIdx"="1", "isNum"="'false'", "canFold"="$g_PendCanFold"!][!//
[!VAR "g_IsDef_EvToFidPend" = "'STD_OFF'"!][!VAR "g_Eq2_EvToFidPend" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_EvToFidPend" = "'STD_ON'"!][!VAR "g_Eq2_EvToFidPend" = "$g_ColEqVal"!][!ENDIF!][!//
[!VAR "g_EmitEventToFidPendingTable" = "'true'"!][!//
[!IF "$g_IsDef_EvToFidPend = 'STD_ON'"!][!VAR "g_EmitEventToFidPendingTable" = "'false'"!][!ENDIF!][!//
[!//
[!/* FidTable columns: 1=StartIdx, 2=EndIdx (Used is computed from StartIdx != NO) */!][!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_FidTableRows", "colIdx"="1", "isNum"="'false'", "canFold"="$g_PbFold"!][!//
[!VAR "g_IsDef_FidStart" = "'STD_OFF'"!][!VAR "g_Eq2_FidStart" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_FidStart" = "'STD_ON'"!][!VAR "g_Eq2_FidStart" = "$g_ColEqVal"!][!ENDIF!][!//
[!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_FidTableRows", "colIdx"="2", "isNum"="'false'", "canFold"="$g_PbFold"!][!//
[!VAR "g_IsDef_FidEnd" = "'STD_OFF'"!][!VAR "g_Eq2_FidEnd" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_FidEnd" = "'STD_ON'"!][!VAR "g_Eq2_FidEnd" = "$g_ColEqVal"!][!ENDIF!][!//
[!//
[!VAR "g_EmitFidTable" = "'true'"!][!//
[!IF "$g_IsDef_FidStart = 'STD_ON' and $g_IsDef_FidEnd = 'STD_ON'"!][!VAR "g_EmitFidTable" = "'false'"!][!ENDIF!][!//
[!IF "$g_NumFids = 0"!][!VAR "g_EmitFidTable" = "'false'"!][!ENDIF!][!//
[!//
[!/* InhConfigTable columns: 1=EventIdTableIdx, 2=InhCode (never fold if Calibration enabled because volatile!) */!][!//
[!VAR "g_InhCfgCanFold" = "'false'"!][!//
[!IF "$g_PbFold = 'true' and $g_Calibration = 'false'"!][!VAR "g_InhCfgCanFold" = "'true'"!][!ENDIF!][!//
[!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_InhConfigRows", "colIdx"="1", "isNum"="'true'", "canFold"="$g_InhCfgCanFold"!][!//
[!VAR "g_IsDef_InhEvIdx" = "'STD_OFF'"!][!VAR "g_Eq2_InhEvIdx" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_InhEvIdx" = "'STD_ON'"!][!VAR "g_Eq2_InhEvIdx" = "$g_ColEqVal"!][!ENDIF!][!//
[!//
[!CALL "FiM_CheckUniformCol", "rows"="$g_InhConfigRows", "colIdx"="2", "isNum"="'false'", "canFold"="$g_InhCfgCanFold"!][!//
[!VAR "g_IsDef_InhCode" = "'STD_OFF'"!][!VAR "g_Eq2_InhCode" = "''"!][!//
[!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_InhCode" = "'STD_ON'"!][!VAR "g_Eq2_InhCode" = "$g_ColEqVal"!][!ENDIF!][!//
[!//
[!VAR "g_EmitInhConfigTable" = "'true'"!][!//
[!IF "$g_InhConfigTableSize = 0 or ($g_IsDef_InhEvIdx = 'STD_ON' and $g_IsDef_InhCode = 'STD_ON')"!][!VAR "g_EmitInhConfigTable" = "'false'"!][!ENDIF!][!//
[!//
[!/* EventToFidTable & EventToFidIdxTable (only when AffectedFidsId && !Calibration) */!][!//
[!VAR "g_IsDef_EvToFid" = "'STD_OFF'"!][!VAR "g_Eq2_EvToFid" = "''"!][!VAR "g_EmitEvToFidTable" = "'false'"!][!//
[!VAR "g_IsDef_EvToFidIdx" = "'STD_OFF'"!][!VAR "g_Eq2_EvToFidIdx" = "''"!][!VAR "g_EmitEvToFidIdxTable" = "'false'"!][!//
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
  [!CALL "FiM_CheckUniformCol", "rows"="$g_EventToFidList", "colIdx"="1", "sep"="'|'", "subSep"="'@'", "isNum"="'false'", "canFold"="$g_PbFold"!][!//
  [!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_EvToFid" = "'STD_ON'"!][!VAR "g_Eq2_EvToFid" = "$g_ColEqVal"!][!ELSE!][!VAR "g_EmitEvToFidTable" = "'true'"!][!ENDIF!][!//
  [!CALL "FiM_CheckUniformCol", "rows"="$g_EventToFidIdxList", "colIdx"="1", "sep"="'|'", "subSep"="'@'", "isNum"="'true'", "canFold"="$g_PbFold"!][!//
  [!IF "$g_ColUniform = 'true'"!][!VAR "g_IsDef_EvToFidIdx" = "'STD_ON'"!][!VAR "g_Eq2_EvToFidIdx" = "$g_ColEqVal"!][!ELSE!][!VAR "g_EmitEvToFidIdxTable" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* Where are PB tables placed? In FiM_Lcfg for PreCompile, FiM_PBcfg for PostBuildLoadable */!][!//
[!VAR "g_PbRoot" = "'PC'"!][!//
[!IF "$g_IsPostbuildLoadable = 'true'"!][!VAR "g_PbRoot" = "'PB'"!][!ENDIF!][!//
[!//
[!/* Volatile qualifier for calibratable ROM tables */!][!//
[!VAR "g_InhCfgQual" = "''"!][!//
[!IF "$g_Calibration = 'true'"!][!VAR "g_InhCfgQual" = "'volatile '"!][!ENDIF!][!//
[!VAR "g_PendQual" = "''"!][!//
[!IF "$g_CalibPending = 'true'"!][!VAR "g_PendQual" = "'volatile '"!][!ENDIF!][!//
[!//
[!ENDNOCODE!][!//
[!//
[!/* =========================================================================
 * 2. Typedefs for FiM_Lcfg.h & FiM_PBcfg.h
 * ========================================================================= */!][!//
[!MACRO "FiM_EmitLCfgTypes"!][!//
[!/* EventIdTable column & struct types */!][!//
typedef uint16 FiM_EventIdOfEventIdTableType;
typedef uint16 FiM_EventSatIdxOfEventIdTableType;
typedef [!"$g_SatInfoIdxType"!] FiM_SatelliteInfoTableIdxOfEventIdTableType;

[!/* SatelliteInfoTable types (LinkTime) */!][!//
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_NumSatellites"!] FiM_SatelliteInfoTableIterType;
typedef P2VAR(FiM_ProcessorWordType, TYPEDEF, FIM_VAR_NO_INIT) FiM_InhStatusBasePtrOfSatelliteInfoTableType;
typedef uint16 FiM_InhStatusSizeOfSatelliteInfoTableType;
typedef P2VAR(FiM_InitializationStatusType, TYPEDEF, FIM_VAR_INIT) FiM_InitStatusPtrOfSatelliteInfoTableType;
typedef ApplicationType FiM_ApplicationIdOfSatelliteInfoTableType;

typedef struct sFiM_SatelliteInfoTableType
{
[!IF "$g_IsDef_SatInhPtr = 'STD_OFF'"!]  FiM_InhStatusBasePtrOfSatelliteInfoTableType InhStatusBasePtrOfSatelliteInfoTable;
[!ENDIF!][!//
[!IF "$g_IsDef_SatInitPtr = 'STD_OFF'"!]  FiM_InitStatusPtrOfSatelliteInfoTableType InitStatusPtrOfSatelliteInfoTable;
[!ENDIF!][!//
[!IF "$g_IsDef_SatAppId = 'STD_OFF'"!]  FiM_ApplicationIdOfSatelliteInfoTableType ApplicationIdOfSatelliteInfoTable;
[!ENDIF!][!//
[!IF "$g_IsDef_SatInhSize = 'STD_OFF'"!]  FiM_InhStatusSizeOfSatelliteInfoTableType InhStatusSizeOfSatelliteInfoTable;
[!ENDIF!][!//
[!IF "$g_EmitSatInfoTable = 'false'"!]  uint8 neverUsed;
[!ENDIF!][!//
} FiM_SatelliteInfoTableType;

[!/* Satellite RAM array typedefs */!][!//
[!IF "$g_NumSatellites > 0"!][!//
  [!LOOP "text:split($g_SatIdList, '|')"!][!//
    [!VAR "_sid" = "string(.)"!][!//
typedef FiM_ProcessorWordType FiM_InhStatusTable_Sat_[!"$_sid"!]Type;
typedef [!CALL "FiM_CalcIterType", "maxVal"="'65535'"!] FiM_InhStatusTable_Sat_[!"$_sid"!]IterType;
  [!ENDLOOP!][!//
[!ENDIF!][!//

[!IF "$g_FeatureOBD = 'true'"!][!//
typedef FiM_FidCounterType FiM_FidPendingCounterType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_NumFids"!] FiM_FidPendingCounterIterType;
[!ENDIF!][!//
[!IF "$g_CyclicFidCalc = 'true'"!][!//
typedef FiM_ProcessorWordType FiM_PermStatusTableType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_FidWordCount"!] FiM_PermStatusTableIterType;
[!ENDIF!][!//
[!IF "$g_AffectedFidsId = 'true'"!][!//
typedef FiM_ProcessorWordType FiM_FidEventChangedTableType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_FidWordCount"!] FiM_FidEventChangedTableIterType;
[!ENDIF!][!//
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'true'"!][!//
typedef boolean FiM_FidEventInUseTableType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_EventIdTableSize"!] FiM_FidEventInUseTableIterType;
typedef FiM_FunctionIdType FiM_EventToFidDynTableType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_CalibMaxAffectedLinks"!] FiM_EventToFidDynTableIterType;
typedef uint16 FiM_EventToFidIdxDynTableType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_EventIdTableSize"!] FiM_EventToFidIdxDynTableIterType;
[!ENDIF!][!//

[!/* Types for EventIdTable, EventIdPendingTable, FidTable, InhConfigTable */!][!//
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_EventIdTableSize"!] FiM_EventIdTableIterType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_EventIdPendingTableSize"!] FiM_EventIdPendingTableIterType;
typedef Dem_EventIdType FiM_EventIdOfEventIdPendingTableType;
typedef uint16 FiM_EventToFidPendingTableIdxOfEventIdPendingTableType;
typedef FiM_FunctionIdType FiM_EventToFidPendingTableType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_EventToFidPendingTableSize"!] FiM_EventToFidPendingTableIterType;

typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_NumFids"!] FiM_FidTableIterType;
typedef [!"$g_InhCfgIdxType"!] FiM_InhConfigTableStartIdxOfFidTableType;
typedef [!"$g_InhCfgIdxType"!] FiM_InhConfigTableEndIdxOfFidTableType;
typedef boolean FiM_InhConfigTableUsedOfFidTableType;

typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_InhConfigTableSize"!] FiM_InhConfigTableIterType;
typedef [!"$g_EvTblIdxType"!] FiM_EventIdTableIdxOfInhConfigTableType;
typedef FiM_InhStatusCodesType FiM_InhCodeOfInhConfigTableType;

[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
typedef FiM_FunctionIdType FiM_EventToFidTableType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_EventToFidTableSize"!] FiM_EventToFidTableIterType;
typedef uint16 FiM_EventToFidIdxTableType;
typedef [!CALL "FiM_CalcIterType", "maxVal"="$g_EventToFidIdxTableSize"!] FiM_EventToFidIdxTableIterType;
[!ENDIF!][!//

[!/* Struct typedefs placed in LCfg when PC, or PBCfg when PBL */!][!//
[!IF "$g_IsPrecompile = 'true'"!][!//
[!CALL "FiM_EmitPbStructTypedefs"!][!//
typedef struct sFiM_PCConfigType
{
  uint8 FiM_PCConfigNeverUsed;
} FiM_PCConfigType;

typedef FiM_PCConfigType FiM_ConfigType;
[!ELSE!][!//
typedef struct sFiM_PCConfigType
{
  uint8 FiM_PCConfigNeverUsed;
} FiM_PCConfigType;
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "FiM_EmitPbStructTypedefs"!][!//
typedef struct sFiM_EventIdTableType
{
[!IF "$g_IsDef_EvId = 'STD_OFF'"!]  FiM_EventIdOfEventIdTableType EventIdOfEventIdTable;
[!ENDIF!][!//
[!IF "$g_IsDef_EvSatIdx = 'STD_OFF'"!]  FiM_EventSatIdxOfEventIdTableType EventSatIdxOfEventIdTable;
[!ENDIF!][!//
[!IF "$g_IsDef_EvSatInfoIdx = 'STD_OFF'"!]  FiM_SatelliteInfoTableIdxOfEventIdTableType SatelliteInfoTableIdxOfEventIdTable;
[!ENDIF!][!//
[!IF "$g_EmitEventIdTable = 'false'"!]  uint8 neverUsed;
[!ENDIF!][!//
} FiM_EventIdTableType;

typedef struct sFiM_EventIdPendingTableType
{
[!IF "$g_IsDef_PendEvId = 'STD_OFF'"!]  FiM_EventIdOfEventIdPendingTableType EventIdOfEventIdPendingTable;
[!ENDIF!][!//
[!IF "($g_CalibPending = 'false') and $g_IsDef_PendIdx = 'STD_OFF'"!]  FiM_EventToFidPendingTableIdxOfEventIdPendingTableType EventToFidPendingTableIdxOfEventIdPendingTable;
[!ENDIF!][!//
[!IF "$g_EmitEventIdPendingTable = 'false'"!]  uint8 neverUsed;
[!ENDIF!][!//
} FiM_EventIdPendingTableType;

typedef struct sFiM_FidTableType
{
[!IF "$g_IsDef_FidStart = 'STD_OFF'"!]  FiM_InhConfigTableStartIdxOfFidTableType InhConfigTableStartIdxOfFidTable;
[!ENDIF!][!//
[!IF "$g_IsDef_FidEnd = 'STD_OFF'"!]  FiM_InhConfigTableEndIdxOfFidTableType InhConfigTableEndIdxOfFidTable;
[!ENDIF!][!//
[!IF "$g_EmitFidTable = 'false'"!]  uint8 neverUsed;
[!ENDIF!][!//
} FiM_FidTableType;

typedef struct sFiM_InhConfigTableType
{
[!IF "$g_IsDef_InhEvIdx = 'STD_OFF'"!]  FiM_EventIdTableIdxOfInhConfigTableType EventIdTableIdxOfInhConfigTable;
[!ENDIF!][!//
[!IF "$g_IsDef_InhCode = 'STD_OFF'"!]  FiM_InhCodeOfInhConfigTableType InhCodeOfInhConfigTable;
[!ENDIF!][!//
[!IF "$g_EmitInhConfigTable = 'false'"!]  uint8 neverUsed;
[!ENDIF!][!//
} FiM_InhConfigTableType;
[!ENDMACRO!][!//
[!//
[!MACRO "FiM_EmitPBCfgTypes"!][!//
[!IF "$g_IsPostbuildLoadable = 'true'"!][!//
[!CALL "FiM_EmitPbStructTypedefs"!][!//

typedef P2CONST([!"$g_PendQual"!]FiM_EventIdPendingTableType, TYPEDEF, FIM_PBCFG) FiM_EventIdPendingTablePtrType;
typedef P2CONST(FiM_EventIdTableType, TYPEDEF, FIM_PBCFG) FiM_EventIdTablePtrType;
typedef P2CONST([!"$g_PendQual"!]FiM_EventToFidPendingTableType, TYPEDEF, FIM_PBCFG) FiM_EventToFidPendingTablePtrType;
typedef P2CONST(FiM_FidTableType, TYPEDEF, FIM_PBCFG) FiM_FidTablePtrType;
typedef P2CONST([!"$g_InhCfgQual"!]FiM_InhConfigTableType, TYPEDEF, FIM_PBCFG) FiM_InhConfigTablePtrType;
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
typedef P2CONST(FiM_EventToFidTableType, TYPEDEF, FIM_PBCFG) FiM_EventToFidTablePtrType;
typedef P2CONST(FiM_EventToFidIdxTableType, TYPEDEF, FIM_PBCFG) FiM_EventToFidIdxTablePtrType;
[!ENDIF!][!//

typedef struct sFiM_PBConfigType
{
  FiM_EventIdPendingTablePtrType EventIdPendingTableOfPBConfig;
  FiM_EventIdTablePtrType EventIdTableOfPBConfig;
  FiM_EventToFidPendingTablePtrType EventToFidPendingTableOfPBConfig;
  FiM_FidTablePtrType FidTableOfPBConfig;
  FiM_InhConfigTablePtrType InhConfigTableOfPBConfig;
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
  FiM_EventToFidTablePtrType EventToFidTableOfPBConfig;
  FiM_EventToFidIdxTablePtrType EventToFidIdxTableOfPBConfig;
[!ENDIF!][!//
  uint32 GeneratorCompatibilityVersionOfPBConfig;
  uint16 FinalMagicNumberOfPBConfig;
  uint16 MaxHandledFidsPerCycleOfPBConfig;
  FiM_EventIdPendingTableIterType SizeOfEventIdPendingTableOfPBConfig;
  FiM_EventIdTableIterType SizeOfEventIdTableOfPBConfig;
  FiM_EventToFidPendingTableIterType SizeOfEventToFidPendingTableOfPBConfig;
  FiM_FidTableIterType SizeOfFidTableOfPBConfig;
  FiM_InhConfigTableIterType SizeOfInhConfigTableOfPBConfig;
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
  FiM_EventToFidTableIterType SizeOfEventToFidTableOfPBConfig;
  FiM_EventToFidIdxTableIterType SizeOfEventToFidIdxTableOfPBConfig;
[!ENDIF!][!//
} FiM_PBConfigType;

typedef FiM_PBConfigType FiM_ConfigType;
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* =========================================================================
 * 3. External Data Prototypes for FiM_Lcfg.h & FiM_PBcfg.h
 * ========================================================================= */!][!//
[!MACRO "FiM_EmitLCfgPrototypes"!][!//
[!/* RAM Prototypes (LinkTime & PreCompile) */!][!//
[!LOOP "text:split($g_SatIdList, '|')"!][!//
  [!VAR "_sid" = "string(.)"!][!//
  [!CALL "FiM_MapGetVar", "map"="$g_SatOsAppMap", "key"="$_sid", "default"="$g_MasterOsApp"!][!//
  [!VAR "_sos" = "$g_Ret"!][!//
  [!CALL "FiM_MapGetVar", "map"="$g_SatWordCountMap", "key"="$_sid", "default"="'1'"!][!//
  [!VAR "_swc" = "$g_Ret"!][!//
#define FIM_START_SEC_VAR_NO_INIT_UNSPECIFIED_[!"$_sos"!]
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern VAR(FiM_InhStatusTable_Sat_[!"$_sid"!]Type, FIM_VAR_NO_INIT) FiM_InhStatusTable_Sat_[!"$_sid"!][[!"$_swc"!]];
#define FIM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_[!"$_sos"!]
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define FIM_START_SEC_VAR_INIT_UNSPECIFIED_[!"$_sos"!]
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern VAR(FiM_InitializationStatusType, FIM_VAR_INIT) FiM_InitializationStatus_Sat_[!"$_sid"!];
#define FIM_STOP_SEC_VAR_INIT_UNSPECIFIED_[!"$_sos"!]
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDLOOP!][!//
[!IF "$g_FeatureOBD = 'true'"!][!//
#define FIM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern VAR(FiM_FidPendingCounterType, FIM_VAR_NO_INIT) FiM_FidPendingCounter[[!IF "num:i($g_NumFids) > 0"!][!"$g_NumFids"!][!ELSE!]1[!ENDIF!]];
#define FIM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_CyclicFidCalc = 'true'"!][!//
#define FIM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern VAR(FiM_PermStatusTableType, FIM_VAR_NO_INIT) FiM_PermStatusTable[[!IF "num:i($g_FidWordCount) > 0"!][!"$g_FidWordCount"!][!ELSE!]1[!ENDIF!]];
#define FIM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_AffectedFidsId = 'true'"!][!//
#define FIM_START_SEC_VAR_NO_INIT_UNSPECIFIED_MASTERSATALL
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern VAR(FiM_FidEventChangedTableType, FIM_VAR_NO_INIT) FiM_FidEventChangedTable[[!IF "num:i($g_FidWordCount) > 0"!][!"$g_FidWordCount"!][!ELSE!]1[!ENDIF!]];
#define FIM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_MASTERSATALL
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'true'"!][!//
#define FIM_START_SEC_VAR_NO_INIT_8_MASTERSATALL
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern VAR(FiM_FidEventInUseTableType, FIM_VAR_NO_INIT) FiM_FidEventInUseTable[[!"$g_EventIdTableSize"!]];
#define FIM_STOP_SEC_VAR_NO_INIT_8_MASTERSATALL
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define FIM_START_SEC_VAR_NO_INIT_16
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern VAR(FiM_EventToFidDynTableType, FIM_VAR_NO_INIT) FiM_EventToFidDynTable[[!"$g_CalibMaxAffectedLinks"!]];
extern VAR(FiM_EventToFidIdxDynTableType, FIM_VAR_NO_INIT) FiM_EventToFidIdxDynTable[[!"$g_EventIdTableSize"!]];
#define FIM_STOP_SEC_VAR_NO_INIT_16
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!/* LinkTime ROM prototypes */!][!//
[!IF "$g_EmitSatInfoTable = 'true'"!][!//
#define FIM_START_SEC_CONST_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern CONST(FiM_SatelliteInfoTableType, FIM_CONST) FiM_SatelliteInfoTable[[!"$g_NumSatellites"!]];
#define FIM_STOP_SEC_CONST_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!/* In PreCompile mode, ROM tables live in FiM_Lcfg */!][!//
[!IF "$g_IsPrecompile = 'true'"!][!//
[!CALL "FiM_EmitRomPrototypes", "memClass"="'FIM_CONST'", "secPrefix"="'FIM_START_SEC_CONST'", "secStop"="'FIM_STOP_SEC_CONST'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "FiM_EmitRomPrototypes", "memClass" = "'FIM_CONST'", "secPrefix" = "'FIM_START_SEC_CONST'", "secStop" = "'FIM_STOP_SEC_CONST'"!][!//
[!IF "$g_EmitEventIdTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern CONST(FiM_EventIdTableType, [!"$memClass"!]) FiM_EventIdTable[[!"$g_EventIdTableSize"!]];
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitEventIdPendingTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern [!"$g_PendQual"!]CONST(FiM_EventIdPendingTableType, [!"$memClass"!]) FiM_EventIdPendingTable[[!"$g_EventIdPendingTableSize"!]];
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitEventToFidPendingTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern [!"$g_PendQual"!]CONST(FiM_EventToFidPendingTableType, [!"$memClass"!]) FiM_EventToFidPendingTable[[!"$g_EventToFidPendingTableSize"!]];
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitFidTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern CONST(FiM_FidTableType, [!"$memClass"!]) FiM_FidTable[[!"$g_NumFids"!]];
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitInhConfigTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern [!"$g_InhCfgQual"!]CONST(FiM_InhConfigTableType, [!"$memClass"!]) FiM_InhConfigTable[[!"$g_InhConfigTableSize"!]];
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitEvToFidTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern CONST(FiM_EventToFidTableType, [!"$memClass"!]) FiM_EventToFidTable[[!"$g_EventToFidTableSize"!]];
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitEvToFidIdxTable = 'true'"!][!//
#define [!"$secPrefix"!]_16
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
extern CONST(FiM_EventToFidIdxTableType, [!"$memClass"!]) FiM_EventToFidIdxTable[[!"$g_EventToFidIdxTableSize"!]];
#define [!"$secStop"!]_16
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* =========================================================================
 * 4. Global Data Definitions for FiM_Lcfg.c & FiM_PBcfg.c
 * ========================================================================= */!][!//
[!MACRO "FiM_EmitLCfgData"!][!//
/* RAM arrays & variables (RAM_IN_FRONT_OF_ROM) */
[!LOOP "text:split($g_SatIdList, '|')"!][!//
  [!VAR "_sid" = "string(.)"!][!//
  [!CALL "FiM_MapGetVar", "map"="$g_SatOsAppMap", "key"="$_sid", "default"="$g_MasterOsApp"!][!//
  [!VAR "_sos" = "$g_Ret"!][!//
  [!CALL "FiM_MapGetVar", "map"="$g_SatWordCountMap", "key"="$_sid", "default"="'1'"!][!//
  [!VAR "_swc" = "$g_Ret"!][!//
#define FIM_START_SEC_VAR_NO_INIT_UNSPECIFIED_[!"$_sos"!]
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
VAR(FiM_InhStatusTable_Sat_[!"$_sid"!]Type, FIM_VAR_NO_INIT) FiM_InhStatusTable_Sat_[!"$_sid"!][[!"$_swc"!]];
#define FIM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_[!"$_sos"!]
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define FIM_START_SEC_VAR_INIT_UNSPECIFIED_[!"$_sos"!]
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
VAR(FiM_InitializationStatusType, FIM_VAR_INIT) FiM_InitializationStatus_Sat_[!"$_sid"!] = 0u;
#define FIM_STOP_SEC_VAR_INIT_UNSPECIFIED_[!"$_sos"!]
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDLOOP!][!//
[!IF "$g_FeatureOBD = 'true'"!][!//
#define FIM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
VAR(FiM_FidPendingCounterType, FIM_VAR_NO_INIT) FiM_FidPendingCounter[[!IF "num:i($g_NumFids) > 0"!][!"$g_NumFids"!][!ELSE!]1[!ENDIF!]];
#define FIM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_CyclicFidCalc = 'true'"!][!//
#define FIM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
VAR(FiM_PermStatusTableType, FIM_VAR_NO_INIT) FiM_PermStatusTable[[!IF "num:i($g_FidWordCount) > 0"!][!"$g_FidWordCount"!][!ELSE!]1[!ENDIF!]];
#define FIM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_AffectedFidsId = 'true'"!][!//
#define FIM_START_SEC_VAR_NO_INIT_UNSPECIFIED_MASTERSATALL
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
VAR(FiM_FidEventChangedTableType, FIM_VAR_NO_INIT) FiM_FidEventChangedTable[[!IF "num:i($g_FidWordCount) > 0"!][!"$g_FidWordCount"!][!ELSE!]1[!ENDIF!]];
#define FIM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_MASTERSATALL
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'true'"!][!//
#define FIM_START_SEC_VAR_NO_INIT_8_MASTERSATALL
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
VAR(FiM_FidEventInUseTableType, FIM_VAR_NO_INIT) FiM_FidEventInUseTable[[!"$g_EventIdTableSize"!]];
#define FIM_STOP_SEC_VAR_NO_INIT_8_MASTERSATALL
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define FIM_START_SEC_VAR_NO_INIT_16
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
VAR(FiM_EventToFidDynTableType, FIM_VAR_NO_INIT) FiM_EventToFidDynTable[[!"$g_CalibMaxAffectedLinks"!]];
VAR(FiM_EventToFidIdxDynTableType, FIM_VAR_NO_INIT) FiM_EventToFidIdxDynTable[[!"$g_EventIdTableSize"!]];
#define FIM_STOP_SEC_VAR_NO_INIT_16
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
/* ROM tables */
[!IF "$g_EmitSatInfoTable = 'true'"!][!//
#define FIM_START_SEC_CONST_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(FiM_SatelliteInfoTableType, FIM_CONST) FiM_SatelliteInfoTable[[!"$g_NumSatellites"!]] = {  /* PRQA S 1514, 1533 */ /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_siCnt" = "num:i(0)"!][!//
[!LOOP "text:split($g_SatIdList, '|')"!][!//
[!VAR "_sid" = "string(.)"!][!//
[!CALL "FiM_MapGetVar", "map"="$g_SatOsAppMap", "key"="$_sid", "default"="$g_MasterOsApp"!][!//
[!VAR "_sos" = "$g_Ret"!][!//
[!CALL "FiM_MapGetVar", "map"="$g_SatWordCountMap", "key"="$_sid", "default"="'1'"!][!//
[!VAR "_swc" = "$g_Ret"!][!//
  { [!VAR "_hasF" = "'false'"!][!//
[!IF "$g_IsDef_SatInhPtr = 'STD_OFF'"!]FiM_InhStatusTable_Sat_[!"$_sid"!][!VAR "_hasF" = "'true'"!][!ENDIF!][!//
[!IF "$g_IsDef_SatInitPtr = 'STD_OFF'"!][!IF "$_hasF = 'true'"!], [!ENDIF!]&FiM_InitializationStatus_Sat_[!"$_sid"!][!VAR "_hasF" = "'true'"!][!ENDIF!][!//
[!IF "$g_IsDef_SatAppId = 'STD_OFF'"!][!IF "$_hasF = 'true'"!], [!ENDIF!][!"$_sos"!][!VAR "_hasF" = "'true'"!][!ENDIF!][!//
[!IF "$g_IsDef_SatInhSize = 'STD_OFF'"!][!IF "$_hasF = 'true'"!], [!ENDIF!][!"$_swc"!]u[!ENDIF!] }[!IF "$_siCnt + 1 < $g_NumSatellites"!],[!ENDIF!]
[!VAR "_siCnt" = "num:i($_siCnt + 1)"!][!//
[!ENDLOOP!][!//
};
#define FIM_STOP_SEC_CONST_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_IsPrecompile = 'true'"!][!//
[!CALL "FiM_EmitRomData", "memClass"="'FIM_CONST'", "secPrefix"="'FIM_START_SEC_CONST'", "secStop"="'FIM_STOP_SEC_CONST'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "FiM_EmitRomData", "memClass" = "'FIM_CONST'", "secPrefix" = "'FIM_START_SEC_CONST'", "secStop" = "'FIM_STOP_SEC_CONST'"!][!//
[!IF "$g_EmitEventIdTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(FiM_EventIdTableType, [!"$memClass"!]) FiM_EventIdTable[[!"$g_EventIdTableSize"!]] = {  /* PRQA S 1514, 1533 */ /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_ei" = "num:i(0)"!][!//
[!LOOP "text:split($g_EventRowList, ';')"!][!//
[!VAR "_rt" = "string(.)"!][!//
[!VAR "_cEv" = "text:split($_rt, '|')[1]"!][!//
[!VAR "_cSatIdx" = "text:split($_rt, '|')[2]"!][!//
[!VAR "_cSatInfo" = "text:split($_rt, '|')[3]"!][!//
[!VAR "_cShort" = "text:split($_rt, '|')[4]"!][!//
  { [!VAR "_hf" = "'false'"!][!//
[!IF "$g_IsDef_EvId = 'STD_OFF'"!][!"$_cEv"!]u /* ID at generation time: [!"$_cEv"!] ([!"$_cShort"!]) */[!VAR "_hf" = "'true'"!][!ENDIF!][!//
[!IF "$g_IsDef_EvSatIdx = 'STD_OFF'"!][!IF "$_hf = 'true'"!], [!ENDIF!][!"$_cSatIdx"!]u[!VAR "_hf" = "'true'"!][!ENDIF!][!//
[!IF "$g_IsDef_EvSatInfoIdx = 'STD_OFF'"!][!IF "$_hf = 'true'"!], [!ENDIF!][!"$_cSatInfo"!]u[!ENDIF!] }[!IF "$_ei + 1 < $g_EventIdTableSize"!],[!ENDIF!]
[!VAR "_ei" = "num:i($_ei + 1)"!][!//
[!ENDLOOP!][!//
};
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitEventIdPendingTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!"$g_PendQual"!]CONST(FiM_EventIdPendingTableType, [!"$memClass"!]) FiM_EventIdPendingTable[[!"$g_EventIdPendingTableSize"!]] = {  /* PRQA S 1514, 1533 */ /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_pi" = "num:i(0)"!][!//
[!LOOP "text:split($g_EventPendRows, ';')"!][!//
  [!VAR "_rt" = "string(.)"!][!//
  [!VAR "_pEv" = "text:split($_rt, '|')[1]"!][!//
  [!VAR "_pOff" = "text:split($_rt, '|')[2]"!][!//
  { [!VAR "_hf" = "'false'"!][!//
[!IF "$g_IsDef_PendEvId = 'STD_OFF'"!][!"$_pEv"!][!VAR "_hf" = "'true'"!][!ENDIF!][!//
[!IF "($g_CalibPending = 'false') and $g_IsDef_PendIdx = 'STD_OFF'"!][!IF "$_hf = 'true'"!], [!ENDIF!][!"$_pOff"!]u[!ENDIF!] }[!IF "$_pi + 1 < $g_EventIdPendingTableSize"!],[!ENDIF!]
  [!VAR "_pi" = "num:i($_pi + 1)"!][!//
[!ENDLOOP!][!//
};
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitEventToFidPendingTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!"$g_PendQual"!]CONST(FiM_EventToFidPendingTableType, [!"$memClass"!]) FiM_EventToFidPendingTable[[!"$g_EventToFidPendingTableSize"!]] = {  /* PRQA S 1514, 1533 */ /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_fpi" = "num:i(0)"!][!//
[!LOOP "text:split($g_EventToFidPendRows, ';')"!][!//
  [!VAR "_rt" = "string(.)"!][!//
  [!VAR "_pFid" = "text:split($_rt, '|')[1]"!][!//
  [!"$_pFid"!][!IF "$_fpi + 1 < $g_EventToFidPendingTableSize"!],[!ENDIF!]
  [!VAR "_fpi" = "num:i($_fpi + 1)"!][!//
[!ENDLOOP!][!//
};
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitFidTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(FiM_FidTableType, [!"$memClass"!]) FiM_FidTable[[!"$g_NumFids"!]] = {  /* PRQA S 1514, 1533 */ /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_fi" = "num:i(0)"!][!//
[!LOOP "text:split($g_FidTableRows, ';')"!][!//
  [!VAR "_rt" = "string(.)"!][!//
  [!VAR "_fSt" = "text:split($_rt, '|')[1]"!][!//
  [!VAR "_fEn" = "text:split($_rt, '|')[2]"!][!//
  [!VAR "_fSy" = "text:split($_rt, '|')[4]"!][!//
  { [!VAR "_hf" = "'false'"!][!//
[!IF "$g_IsDef_FidStart = 'STD_OFF'"!][!"$_fSt"!][!VAR "_hf" = "'true'"!][!ENDIF!][!//
[!IF "$g_IsDef_FidEnd = 'STD_OFF'"!][!IF "$_hf = 'true'"!], [!ENDIF!][!"$_fEn"!][!ENDIF!] }[!IF "$_fi + 1 < $g_NumFids"!],[!ENDIF!]  /* [!"$_fSy"!] */
  [!VAR "_fi" = "num:i($_fi + 1)"!][!//
[!ENDLOOP!][!//
};
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitInhConfigTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!"$g_InhCfgQual"!]CONST(FiM_InhConfigTableType, [!"$memClass"!]) FiM_InhConfigTable[[!"$g_InhConfigTableSize"!]] = {  /* PRQA S 1514, 1533 */ /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_ii" = "num:i(0)"!][!//
[!LOOP "text:split($g_InhConfigRows, ';')"!][!//
[!VAR "_rt" = "string(.)"!][!//
[!VAR "_iEv" = "text:split($_rt, '|')[1]"!][!//
[!VAR "_iCd" = "text:split($_rt, '|')[2]"!][!//
[!VAR "_iCm" = "text:split($_rt, '|')[3]"!][!//
  { [!VAR "_hf" = "'false'"!][!//
[!IF "$g_IsDef_InhEvIdx = 'STD_OFF'"!][!"$_iEv"!]u[!VAR "_hf" = "'true'"!][!ENDIF!][!//
[!IF "$g_IsDef_InhCode = 'STD_OFF'"!][!IF "$_hf = 'true'"!], [!ENDIF!][!"$_iCd"!][!ENDIF!] }[!IF "$_ii + 1 < $g_InhConfigTableSize"!],[!ENDIF!]  /* [!"$_iCm"!] */
[!VAR "_ii" = "num:i($_ii + 1)"!][!//
[!ENDLOOP!][!//
};
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitEvToFidTable = 'true'"!][!//
#define [!"$secPrefix"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(FiM_EventToFidTableType, [!"$memClass"!]) FiM_EventToFidTable[[!"$g_EventToFidTableSize"!]] = {  /* PRQA S 1514, 1533 */ /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_efi" = "num:i(0)"!][!//
[!LOOP "text:split($g_EventToFidList, '|')"!][!//
  [!"string(.)"!][!IF "$_efi + 1 < $g_EventToFidTableSize"!],[!ENDIF!]
  [!VAR "_efi" = "num:i($_efi + 1)"!][!//
[!ENDLOOP!][!//
};
#define [!"$secStop"!]_UNSPECIFIED
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$g_EmitEvToFidIdxTable = 'true'"!][!//
#define [!"$secPrefix"!]_16
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(FiM_EventToFidIdxTableType, [!"$memClass"!]) FiM_EventToFidIdxTable[[!"$g_EventToFidIdxTableSize"!]] = {  /* PRQA S 1514, 1533 */ /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_efii" = "num:i(0)"!][!//
[!LOOP "text:split($g_EventToFidIdxList, '|')"!][!//
  [!"string(.)"!]u[!IF "$_efii + 1 < $g_EventToFidIdxTableSize"!],[!ENDIF!]
  [!VAR "_efii" = "num:i($_efii + 1)"!][!//
[!ENDLOOP!][!//
};
#define [!"$secStop"!]_16
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* =========================================================================
 * 5. Unit Function Macros for FiM_Cfg_<Unit>.h
 * ========================================================================= */!][!//
[!MACRO "FiM_EmitUnitMacros", "unit"!][!//
[!IF "$unit = 'EvHdl'"!][!//
[!IF "$g_IsPostbuildLoadable = 'true'"!][!//
#define FiM_GetEventIdTableOfPBConfig()                                FiM_ConfigDataPtr->EventIdTableOfPBConfig
#define FiM_GetSizeOfEventIdTable()                                    FiM_ConfigDataPtr->SizeOfEventIdTableOfPBConfig
#define FiM_GetEventIdPendingTableOfPBConfig()                         FiM_ConfigDataPtr->EventIdPendingTableOfPBConfig
#define FiM_GetSizeOfEventIdPendingTable()                             FiM_ConfigDataPtr->SizeOfEventIdPendingTableOfPBConfig
#define FiM_GetEventToFidPendingTableOfPBConfig()                      FiM_ConfigDataPtr->EventToFidPendingTableOfPBConfig
#define FiM_GetSizeOfEventToFidPendingTable()                          FiM_ConfigDataPtr->SizeOfEventToFidPendingTableOfPBConfig
[!ELSE!][!//
#define FiM_GetEventIdTableOfPCConfig()                                FiM_EventIdTable
#define FiM_GetSizeOfEventIdTable()                                    [!"$g_EventIdTableSize"!]u
#define FiM_GetEventIdPendingTableOfPCConfig()                         FiM_EventIdPendingTable
#define FiM_GetSizeOfEventIdPendingTable()                             [!"$g_EventIdPendingTableSize"!]u
#define FiM_GetEventToFidPendingTableOfPCConfig()                      FiM_EventToFidPendingTable
#define FiM_GetSizeOfEventToFidPendingTable()                          [!"$g_EventToFidPendingTableSize"!]u
[!ENDIF!][!//

[!IF "$g_IsDef_EvId = 'STD_ON'"!][!//
#define FiM_GetEventIdOfEventIdTable(Index)                            FIM_EQ2_EVENTIDOFEVENTIDTABLE
[!ELSE!][!//
#define FiM_GetEventIdOfEventIdTable(Index)                            (FiM_GetEventIdTableOf[!"$g_PbRoot"!]Config()[(Index)].EventIdOfEventIdTable)
[!ENDIF!][!//
[!IF "$g_IsDef_EvSatIdx = 'STD_ON'"!][!//
#define FiM_GetEventSatIdxOfEventIdTable(Index)                        FIM_EQ2_EVENTSATIDXOFEVENTIDTABLE
[!ELSE!][!//
#define FiM_GetEventSatIdxOfEventIdTable(Index)                        (FiM_GetEventIdTableOf[!"$g_PbRoot"!]Config()[(Index)].EventSatIdxOfEventIdTable)
[!ENDIF!][!//
[!IF "$g_IsDef_EvSatInfoIdx = 'STD_ON'"!][!//
#define FiM_GetSatelliteInfoTableIdxOfEventIdTable(Index)              FIM_EQ2_SATELLITEINFOTABLEIDXOFEVENTIDTABLE
[!ELSE!][!//
#define FiM_GetSatelliteInfoTableIdxOfEventIdTable(Index)              (FiM_GetEventIdTableOf[!"$g_PbRoot"!]Config()[(Index)].SatelliteInfoTableIdxOfEventIdTable)
[!ENDIF!][!//

[!IF "$g_IsDef_PendEvId = 'STD_ON'"!][!//
#define FiM_GetEventIdOfEventIdPendingTable(Index)                     FIM_EQ2_EVENTIDOFEVENTIDPENDINGTABLE
[!ELSE!][!//
#define FiM_GetEventIdOfEventIdPendingTable(Index)                     (FiM_GetEventIdPendingTableOf[!"$g_PbRoot"!]Config()[(Index)].EventIdOfEventIdPendingTable)
[!ENDIF!][!//
[!IF "$g_CalibPending = 'false'"!][!//
  [!IF "$g_IsDef_PendIdx = 'STD_ON'"!][!//
#define FiM_GetEventToFidPendingTableIdxOfEventIdPendingTable(Index)   FIM_EQ2_EVENTTOFIDPENDINGTABLEIDXOFEVENTIDPENDINGTABLE
  [!ELSE!][!//
#define FiM_GetEventToFidPendingTableIdxOfEventIdPendingTable(Index)   (FiM_GetEventIdPendingTableOf[!"$g_PbRoot"!]Config()[(Index)].EventToFidPendingTableIdxOfEventIdPendingTable)
  [!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_IsDef_EvToFidPend = 'STD_ON'"!][!//
#define FiM_GetEventToFidPendingTable(Index)                           FIM_EQ2_EVENTTOFIDPENDINGTABLE
[!ELSE!][!//
#define FiM_GetEventToFidPendingTable(Index)                           (FiM_GetEventToFidPendingTableOf[!"$g_PbRoot"!]Config()[(Index)])
[!ENDIF!][!//
[!//
[!ELSEIF "$unit = 'FidHdl'"!][!//
[!IF "$g_IsPostbuildLoadable = 'true'"!][!//
#define FiM_GetFidTableOfPBConfig()                                    FiM_ConfigDataPtr->FidTableOfPBConfig
#define FiM_GetSizeOfFidTable()                                        FiM_ConfigDataPtr->SizeOfFidTableOfPBConfig
#define FiM_GetInhConfigTableOfPBConfig()                              FiM_ConfigDataPtr->InhConfigTableOfPBConfig
#define FiM_GetSizeOfInhConfigTable()                                  FiM_ConfigDataPtr->SizeOfInhConfigTableOfPBConfig
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
#define FiM_GetEventToFidTableOfPBConfig()                             FiM_ConfigDataPtr->EventToFidTableOfPBConfig
#define FiM_GetSizeOfEventToFidTable()                                 FiM_ConfigDataPtr->SizeOfEventToFidTableOfPBConfig
#define FiM_GetEventToFidIdxTableOfPBConfig()                          FiM_ConfigDataPtr->EventToFidIdxTableOfPBConfig
#define FiM_GetSizeOfEventToFidIdxTable()                              FiM_ConfigDataPtr->SizeOfEventToFidIdxTableOfPBConfig
[!ENDIF!][!//
[!ELSE!][!//
#define FiM_GetFidTableOfPCConfig()                                    FiM_FidTable
#define FiM_GetSizeOfFidTable()                                        [!"$g_NumFids"!]u
#define FiM_GetInhConfigTableOfPCConfig()                              FiM_InhConfigTable
#define FiM_GetSizeOfInhConfigTable()                                  [!"$g_InhConfigTableSize"!]u
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
#define FiM_GetEventToFidTableOfPCConfig()                             FiM_EventToFidTable
#define FiM_GetSizeOfEventToFidTable()                                 [!"$g_EventToFidTableSize"!]u
#define FiM_GetEventToFidIdxTableOfPCConfig()                          FiM_EventToFidIdxTable
#define FiM_GetSizeOfEventToFidIdxTable()                              [!"$g_EventToFidIdxTableSize"!]u
[!ENDIF!][!//
[!ENDIF!][!//

[!IF "$g_IsDef_FidStart = 'STD_ON'"!][!//
#define FiM_GetInhConfigTableStartIdxOfFidTable(Index)                 FIM_EQ2_INHCONFIGTABLESTARTIDXOFFIDTABLE
[!ELSE!][!//
#define FiM_GetInhConfigTableStartIdxOfFidTable(Index)                 (FiM_GetFidTableOf[!"$g_PbRoot"!]Config()[(Index)].InhConfigTableStartIdxOfFidTable)
[!ENDIF!][!//
[!IF "$g_IsDef_FidEnd = 'STD_ON'"!][!//
#define FiM_GetInhConfigTableEndIdxOfFidTable(Index)                   FIM_EQ2_INHCONFIGTABLEENDIDXOFFIDTABLE
[!ELSE!][!//
#define FiM_GetInhConfigTableEndIdxOfFidTable(Index)                   (FiM_GetFidTableOf[!"$g_PbRoot"!]Config()[(Index)].InhConfigTableEndIdxOfFidTable)
[!ENDIF!][!//
#define FiM_IsInhConfigTableUsedOfFidTable(Index)                      ((FiM_GetInhConfigTableStartIdxOfFidTable(Index)) != FIM_NO_INHCONFIGTABLESTARTIDXOFFIDTABLE)

[!IF "$g_IsDef_InhEvIdx = 'STD_ON'"!][!//
#define FiM_GetEventIdTableIdxOfInhConfigTable(Index)                  FIM_EQ2_EVENTIDTABLEIDXOFINHCONFIGTABLE
[!ELSE!][!//
#define FiM_GetEventIdTableIdxOfInhConfigTable(Index)                  (FiM_GetInhConfigTableOf[!"$g_PbRoot"!]Config()[(Index)].EventIdTableIdxOfInhConfigTable)
[!ENDIF!][!//
[!IF "$g_IsDef_InhCode = 'STD_ON'"!][!//
#define FiM_GetInhCodeOfInhConfigTable(Index)                          FIM_EQ2_INHCODEOFINHCONFIGTABLE
[!ELSE!][!//
#define FiM_GetInhCodeOfInhConfigTable(Index)                          (FiM_GetInhConfigTableOf[!"$g_PbRoot"!]Config()[(Index)].InhCodeOfInhConfigTable)
[!ENDIF!][!//

[!IF "$g_CyclicFidCalc = 'true'"!][!//
#define FiM_GetSizeOfPermStatusTable()                                 [!"$g_FidWordCount"!]u
#define FiM_GetPermStatusTable(Index)                                  (FiM_PermStatusTable[(Index)])
#define FiM_SetPermStatusTable(Index, Value)                           (FiM_PermStatusTable[(Index)] = (Value))
#define FiM_GetAddrPermStatusTable(Index)                              (&FiM_PermStatusTable[(Index)])
[!ENDIF!][!//
[!IF "$g_AffectedFidsId = 'true'"!][!//
#define FiM_GetSizeOfFidEventChangedTable()                            [!"$g_FidWordCount"!]u
#define FiM_GetFidEventChangedTable(Index)                             (FiM_FidEventChangedTable[(Index)])
#define FiM_SetFidEventChangedTable(Index, Value)                      (FiM_FidEventChangedTable[(Index)] = (Value))
#define FiM_GetAddrFidEventChangedTable(Index)                         (&FiM_FidEventChangedTable[(Index)])
  [!IF "$g_Calibration"!][!//
#define FiM_GetSizeOfFidEventInUseTable()                              [!"$g_EventIdTableSize"!]u
#define FiM_IsFidEventInUseTable(Index)                                (FiM_FidEventInUseTable[(Index)])
#define FiM_SetFidEventInUseTable(Index, Value)                        (FiM_FidEventInUseTable[(Index)] = (Value))
#define FiM_GetSizeOfEventToFidDynTable()                              [!"$g_CalibMaxAffectedLinks"!]u
#define FiM_GetEventToFidDynTable(Index)                               (FiM_EventToFidDynTable[(Index)])
#define FiM_SetEventToFidDynTable(Index, Value)                        (FiM_EventToFidDynTable[(Index)] = (Value))
#define FiM_GetSizeOfEventToFidIdxDynTable()                           [!"$g_EventIdTableSize"!]u
#define FiM_GetEventToFidIdxDynTable(Index)                            (FiM_EventToFidIdxDynTable[(Index)])
#define FiM_SetEventToFidIdxDynTable(Index, Value)                     (FiM_EventToFidIdxDynTable[(Index)] = (Value))
  [!ELSE!][!//
    [!IF "$g_IsDef_EvToFid = 'STD_ON'"!][!//
#define FiM_GetEventToFidTable(Index)                                  FIM_EQ2_EVENTTOFIDTABLE
    [!ELSE!][!//
#define FiM_GetEventToFidTable(Index)                                  (FiM_GetEventToFidTableOf[!"$g_PbRoot"!]Config()[(Index)])
    [!ENDIF!][!//
    [!IF "$g_IsDef_EvToFidIdx = 'STD_ON'"!][!//
#define FiM_GetEventToFidIdxTable(Index)                               FIM_EQ2_EVENTTOFIDIDXTABLE
    [!ELSE!][!//
#define FiM_GetEventToFidIdxTable(Index)                               (FiM_GetEventToFidIdxTableOf[!"$g_PbRoot"!]Config()[(Index)])
    [!ENDIF!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!//
[!ELSEIF "$unit = 'General'"!][!//
[!IF "$g_IsDef_SatInitPtr = 'STD_ON'"!][!//
#define FiM_GetInitStatusPtrOfSatelliteInfoTable(Index)                FIM_EQ2_INITSTATUSPTROFSATELLITEINFOTABLE
[!ELSE!][!//
#define FiM_GetInitStatusPtrOfSatelliteInfoTable(Index)                (FiM_SatelliteInfoTable[(Index)].InitStatusPtrOfSatelliteInfoTable)
[!ENDIF!][!//
[!IF "$g_IsDef_SatAppId = 'STD_ON'"!][!//
#define FiM_GetApplicationIdOfSatelliteInfoTable(Index)                FIM_EQ2_APPLICATIONIDOFSATELLITEINFOTABLE
[!ELSE!][!//
#define FiM_GetApplicationIdOfSatelliteInfoTable(Index)                (FiM_SatelliteInfoTable[(Index)].ApplicationIdOfSatelliteInfoTable)
[!ENDIF!][!//
[!LOOP "text:split($g_SatIdList, '|')"!][!//
  [!VAR "_sid" = "string(.)"!][!//
#define FiM_GetInitializationStatus_Sat_[!"$_sid"!]()                 FiM_InitializationStatus_Sat_[!"$_sid"!]
#define FiM_SetInitializationStatus_Sat_[!"$_sid"!](Value)             (FiM_InitializationStatus_Sat_[!"$_sid"!] = (Value))
#define FiM_GetAddrInitializationStatus_Sat_[!"$_sid"!]()             (&FiM_InitializationStatus_Sat_[!"$_sid"!])
[!ENDLOOP!][!//
[!//
[!ELSEIF "$unit = 'InhStatHdl'"!][!//
[!IF "$g_IsDef_SatInhPtr = 'STD_ON'"!][!//
#define FiM_GetInhStatusBasePtrOfSatelliteInfoTable(Index)             FIM_EQ2_INHSTATUSBASEPTROFSATELLITEINFOTABLE
[!ELSE!][!//
#define FiM_GetInhStatusBasePtrOfSatelliteInfoTable(Index)             (FiM_SatelliteInfoTable[(Index)].InhStatusBasePtrOfSatelliteInfoTable)
[!ENDIF!][!//
[!IF "$g_IsDef_SatInhSize = 'STD_ON'"!][!//
#define FiM_GetInhStatusSizeOfSatelliteInfoTable(Index)                FIM_EQ2_INHSTATUSSIZEOFSATELLITEINFOTABLE
[!ELSE!][!//
#define FiM_GetInhStatusSizeOfSatelliteInfoTable(Index)                (FiM_SatelliteInfoTable[(Index)].InhStatusSizeOfSatelliteInfoTable)
[!ENDIF!][!//
[!LOOP "text:split($g_SatIdList, '|')"!][!//
  [!VAR "_sid" = "string(.)"!][!//
  [!CALL "FiM_MapGetVar", "map"="$g_SatWordCountMap", "key"="$_sid", "default"="'1'"!][!//
#define FiM_GetSizeOfInhStatusTable_Sat_[!"$_sid"!]()                  [!"$g_Ret"!]u
#define FiM_GetInhStatusTable_Sat_[!"$_sid"!](Index)                   (FiM_InhStatusTable_Sat_[!"$_sid"!][(Index)])
#define FiM_SetInhStatusTable_Sat_[!"$_sid"!](Index, Value)            (FiM_InhStatusTable_Sat_[!"$_sid"!][(Index)] = (Value))
#define FiM_GetAddrInhStatusTable_Sat_[!"$_sid"!](Index)               (&FiM_InhStatusTable_Sat_[!"$_sid"!][(Index)])
[!ENDLOOP!][!//
[!//
[!ELSEIF "$unit = 'PendCntHdl'"!][!//
[!IF "$g_FeatureOBD = 'true'"!][!//
#define FiM_GetSizeOfFidPendingCounter()                               [!"$g_NumFids"!]u
#define FiM_GetFidPendingCounter(Index)                                (FiM_FidPendingCounter[(Index)])
#define FiM_SetFidPendingCounter(Index, Value)                         (FiM_FidPendingCounter[(Index)] = (Value))
#define FiM_IncFidPendingCounter(Index)                                (FiM_FidPendingCounter[(Index)]++)
#define FiM_DecFidPendingCounter(Index)                                (FiM_FidPendingCounter[(Index)]--)
#define FiM_GetAddrFidPendingCounter(Index)                            (&FiM_FidPendingCounter[(Index)])
[!ENDIF!][!//
[!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!ENDIF!][!//
