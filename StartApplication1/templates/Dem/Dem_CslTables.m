[!/* Dem_CslTables.m - Pure EB CSL table computation, deduplication & constant-folding */!][!//
[!IF "not(var:defined('DEM_CSL_TABLES_M'))"!][!//
[!VAR "DEM_CSL_TABLES_M" = "'1'"!][!//
[!INCLUDE "Dem_Switches.m"!][!//
[!NOCODE!][!//
[!//
[!/* Helper: analyze comma/pipe separated column values for CSL ISDEF/EQ2 folding
 * Sets $g_ColIsDef = 'true'/'false', $g_ColEq2 = first value if constant else '' */!][!//
[!MACRO "Dem_AnalyzeConstCol", "vals"!][!//
[!VAR "g_ColIsDef" = "'false'"!][!//
[!VAR "g_ColEq2" = "''"!][!//
[!IF "$vals != ''"!][!//
  [!VAR "_first" = "''"!][!//
  [!VAR "_allSame" = "'true'"!][!//
  [!VAR "_cnt" = "num:i(0)"!][!//
  [!LOOP "text:split($vals, '|')"!][!//
    [!IF "$_cnt = 0"!][!//
      [!VAR "_first" = "."!][!//
    [!ELSEIF ". != $_first"!][!//
      [!VAR "_allSame" = "'false'"!][!//
    [!ENDIF!][!//
    [!VAR "_cnt" = "num:i($_cnt + 1)"!][!//
  [!ENDLOOP!][!//
  [!IF "$_cnt > 0 and $_allSame = 'true'"!][!//
    [!VAR "g_ColIsDef" = "'true'"!][!//
    [!VAR "g_ColEq2" = "$_first"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 1. ConfigurationId (DemUtil.concentrateToMaxType UINT16)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "_cfgIdA" = "num:i($g_CompiledConfigId)"!][!//
[!VAR "_cfgIdB" = "num:i($g_CompiledPostbuildCrc)"!][!//
[!VAR "_cfgIdNum" = "bit:xor(bit:xor(bit:and($_cfgIdA, 65535), bit:and(bit:shr($_cfgIdA, 16), 65535)), bit:xor(bit:and($_cfgIdB, 65535), bit:and(bit:shr($_cfgIdB, 16), 65535)))"!][!//
[!VAR "g_CslConfigurationId" = "concat('0x', text:toupper(substring-after(num:inttohex($_cfgIdNum, 4), '0x')), 'u')"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 2. CycleIdTable rows
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_CycCol_OpType" = "''"!][!//
[!VAR "g_CycCol_UsedForAging" = "''"!][!//
[!VAR "g_CycCol_EndsOnInit" = "''"!][!//
[!VAR "_ci" = "num:i(0)"!][!//
[!LOOP "text:split($g_CycleNames, '~')"!][!//
  [!IF ". != ''"!][!//
    [!VAR "_cn" = "."!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_CycleTypeMap", "key"="$_cn", "default"="'DEM_OPCYC_OTHER'"!][!//
    [!VAR "_ctRaw" = "$g_Ret"!][!//
    [!VAR "_ctDef" = "'DEM_CFG_OPCYC_OTHER'"!][!//
    [!IF "$_ctRaw = 'DEM_OPCYC_IGNITION'"!][!VAR "_ctDef" = "'DEM_CFG_OPCYC_IGNITION'"!][!//
    [!ELSEIF "$_ctRaw = 'DEM_OPCYC_OBD_DCY'"!][!VAR "_ctDef" = "'DEM_CFG_OPCYC_OBD_DCY'"!][!//
    [!ELSEIF "$_ctRaw = 'DEM_OPCYC_POWER'"!][!VAR "_ctDef" = "'DEM_CFG_OPCYC_POWER'"!][!//
    [!ELSEIF "$_ctRaw = 'DEM_OPCYC_TIME'"!][!VAR "_ctDef" = "'DEM_CFG_OPCYC_TIME'"!][!//
    [!ELSEIF "$_ctRaw = 'DEM_OPCYC_WARMUP'"!][!VAR "_ctDef" = "'DEM_CFG_OPCYC_WARMUP'"!][!//
    [!ELSEIF "$_ctRaw = 'DEM_OPCYC_IGNITION_HYBRID'"!][!VAR "_ctDef" = "'DEM_CFG_OPCYC_IGNITION_HYBRID'"!][!//
    [!ENDIF!][!//
    [!VAR "_uAging" = "node:when(contains($g_CycleUsedForAging, concat('~', $_cn, '::=')), 'TRUE', 'FALSE')"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_CycleAutoStartMap", "key"="$_cn", "default"="'FALSE'"!][!//
    [!VAR "_eInit" = "$g_Ret"!][!//
    [!VAR "g_CycCol_OpType" = "concat($g_CycCol_OpType, node:when($_ci > 0, '|', ''), $_ctDef)"!][!//
    [!VAR "g_CycCol_UsedForAging" = "concat($g_CycCol_UsedForAging, node:when($_ci > 0, '|', ''), $_uAging)"!][!//
    [!VAR "g_CycCol_EndsOnInit" = "concat($g_CycCol_EndsOnInit, node:when($_ci > 0, '|', ''), $_eInit)"!][!//
    [!VAR "_ci" = "num:i($_ci + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_CycCol_OpType"!][!VAR "g_CycIsDef_OpType"="$g_ColIsDef"!][!VAR "g_CycEq2_OpType"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_CycCol_UsedForAging"!][!VAR "g_CycIsDef_UsedForAging"="$g_ColIsDef"!][!VAR "g_CycEq2_UsedForAging"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_CycCol_EndsOnInit"!][!VAR "g_CycIsDef_EndsOnInit"="$g_ColIsDef"!][!VAR "g_CycEq2_EndsOnInit"="$g_ColEq2"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 3. DataElementTable & DataCollectionTable columns
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_DeCol_Size" = "''"!][!//
[!VAR "g_DeCol_Type" = "''"!][!//
[!VAR "g_DeCol_Kind" = "''"!][!//
[!VAR "g_DeCol_Func" = "''"!][!//
[!VAR "g_DeCol_Nv" = "''"!][!//
[!VAR "_di" = "num:i(0)"!][!//
[!LOOP "text:split($g_DataElmtKeys, '|')"!][!//
  [!VAR "_k" = "."!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_DataElmtSizeMap", "key"="$_k", "default"="'0'"!][!VAR "_szNum" = "num:i($g_Ret)"!][!VAR "_sz" = "concat($g_Ret, 'u')"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_DataElmtTypeMap", "key"="$_k", "default"="'DEM_CFG_DATAELEMENT_UINT8_N'"!][!VAR "_tpRaw" = "$g_Ret"!][!//
    [!IF "$_tpRaw = 'DEM_CFG_DATAELEMENT_INTERNAL'"!][!//
      [!IF "$_szNum = 1"!][!VAR "_tp" = "'DEM_CFG_DATA_TYPE_UINT8'"!][!//
      [!ELSEIF "$_szNum = 2"!][!VAR "_tp" = "'DEM_CFG_DATA_TYPE_UINT16'"!][!//
      [!ELSEIF "$_szNum = 4"!][!VAR "_tp" = "'DEM_CFG_DATA_TYPE_UINT32'"!][!//
      [!ELSE!][!VAR "_tp" = "'DEM_CFG_DATA_TYPE_UINT8_N'"!][!ENDIF!][!//
    [!ELSE!][!//
      [!VAR "_tp" = "concat('DEM_CFG_DATA_TYPE_', substring-after($_tpRaw, 'DEM_CFG_DATAELEMENT_'))"!][!//
    [!ENDIF!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_DataElmtKindMap", "key"="$_k", "default"="'DEM_CFG_DATAELEMENT_INVALID'"!][!VAR "_kd" = "$g_Ret"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_DataElmtFuncMap", "key"="$_k", "default"="'NULL_PTR'"!][!VAR "_fn" = "$g_Ret"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_DataElmtNvMap", "key"="$_k", "default"="'FALSE'"!][!VAR "_nv" = "$g_Ret"!][!//
  [!VAR "g_DeCol_Size" = "concat($g_DeCol_Size, node:when($_di > 0, '|', ''), $_sz)"!][!//
  [!VAR "g_DeCol_Type" = "concat($g_DeCol_Type, node:when($_di > 0, '|', ''), $_tp)"!][!//
  [!VAR "g_DeCol_Kind" = "concat($g_DeCol_Kind, node:when($_di > 0, '|', ''), $_kd)"!][!//
  [!VAR "g_DeCol_Func" = "concat($g_DeCol_Func, node:when($_di > 0, '|', ''), $_fn)"!][!//
  [!VAR "g_DeCol_Nv" = "concat($g_DeCol_Nv, node:when($_di > 0, '|', ''), $_nv)"!][!//
  [!VAR "_di" = "num:i($_di + 1)"!][!//
[!ENDLOOP!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DeCol_Size"!][!VAR "g_DeIsDef_Size"="$g_ColIsDef"!][!VAR "g_DeEq2_Size"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DeCol_Type"!][!VAR "g_DeIsDef_Type"="$g_ColIsDef"!][!VAR "g_DeEq2_Type"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DeCol_Kind"!][!VAR "g_DeIsDef_Kind"="$g_ColIsDef"!][!VAR "g_DeEq2_Kind"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DeCol_Func"!][!VAR "g_DeIsDef_Func"="$g_ColIsDef"!][!VAR "g_DeEq2_Func"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DeCol_Nv"!][!VAR "g_DeIsDef_Nv"="$g_ColIsDef"!][!VAR "g_DeEq2_Nv"="$g_ColEq2"!][!//
[!//
[!VAR "g_DcCol_Size" = "''"!][!//
[!VAR "g_DcCol_End" = "''"!][!//
[!VAR "g_DcCol_Start" = "''"!][!//
[!VAR "g_DcCol_Id" = "''"!][!//
[!VAR "g_DcCol_StoKind" = "''"!][!//
[!VAR "g_DcCol_Trig" = "''"!][!//
[!VAR "g_DcCol_Upd" = "''"!][!//
[!VAR "g_DcCol_Used" = "''"!][!//
[!VAR "_dci" = "num:i(0)"!][!//
[!LOOP "text:split($g_CollKeys, '|')"!][!//
  [!VAR "_k" = "."!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CollSizeMap", "key"="$_k", "default"="'0'"!][!VAR "_csz" = "concat($g_Ret, 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CollEndMap", "key"="$_k", "default"="'255'"!][!VAR "_cend" = "concat($g_Ret, 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CollStartMap", "key"="$_k", "default"="'255'"!][!VAR "_cstart" = "concat($g_Ret, 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CollIdNumMap", "key"="$_k", "default"="'0'"!][!//
  [!VAR "_cidHex" = "concat('0x', text:toupper(substring-after(num:inttohex(num:i($g_Ret), 4), '0x')), 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CollStoKindMap", "key"="$_k", "default"="'DEM_CFG_EREC_TYPE_GLOBAL'"!][!VAR "_csk" = "$g_Ret"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CollTriggerMap", "key"="$_k", "default"="'DEM_CFG_TRIGGER_NONE'"!][!VAR "_ctr" = "$g_Ret"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CollUpdateMap", "key"="$_k", "default"="'FALSE'"!][!VAR "_cup" = "$g_Ret"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_CollUsedMap", "key"="$_k", "default"="'FALSE'"!][!VAR "_cu" = "$g_Ret"!][!//
  [!VAR "g_DcCol_Size" = "concat($g_DcCol_Size, node:when($_dci > 0, '|', ''), $_csz)"!][!//
  [!VAR "g_DcCol_End" = "concat($g_DcCol_End, node:when($_dci > 0, '|', ''), $_cend)"!][!//
  [!VAR "g_DcCol_Start" = "concat($g_DcCol_Start, node:when($_dci > 0, '|', ''), $_cstart)"!][!//
  [!VAR "g_DcCol_Id" = "concat($g_DcCol_Id, node:when($_dci > 0, '|', ''), $_cidHex)"!][!//
  [!VAR "g_DcCol_StoKind" = "concat($g_DcCol_StoKind, node:when($_dci > 0, '|', ''), $_csk)"!][!//
  [!VAR "g_DcCol_Trig" = "concat($g_DcCol_Trig, node:when($_dci > 0, '|', ''), $_ctr)"!][!//
  [!VAR "g_DcCol_Upd" = "concat($g_DcCol_Upd, node:when($_dci > 0, '|', ''), $_cup)"!][!//
  [!VAR "g_DcCol_Used" = "concat($g_DcCol_Used, node:when($_dci > 0, '|', ''), $_cu)"!][!//
  [!VAR "_dci" = "num:i($_dci + 1)"!][!//
[!ENDLOOP!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DcCol_Size"!][!VAR "g_DcIsDef_Size"="$g_ColIsDef"!][!VAR "g_DcEq2_Size"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DcCol_End"!][!VAR "g_DcIsDef_End"="$g_ColIsDef"!][!VAR "g_DcEq2_End"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DcCol_Start"!][!VAR "g_DcIsDef_Start"="$g_ColIsDef"!][!VAR "g_DcEq2_Start"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DcCol_Id"!][!VAR "g_DcIsDef_Id"="$g_ColIsDef"!][!VAR "g_DcEq2_Id"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DcCol_StoKind"!][!VAR "g_DcIsDef_StoKind"="$g_ColIsDef"!][!VAR "g_DcEq2_StoKind"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DcCol_Trig"!][!VAR "g_DcIsDef_Trig"="$g_ColIsDef"!][!VAR "g_DcEq2_Trig"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DcCol_Upd"!][!VAR "g_DcIsDef_Upd"="$g_ColIsDef"!][!VAR "g_DcEq2_Upd"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_Col2ElmtIndList"!][!VAR "g_Col2ElmtIsDef"="$g_ColIsDef"!][!VAR "g_Col2ElmtEq2"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_ExtDataEdr2CollInd"!][!VAR "g_Edr2CollIsDef"="$g_ColIsDef"!][!VAR "g_Edr2CollEq2"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_Ffm2CollInd"!][!VAR "g_Ffm2CollIsDef"="$g_ColIsDef"!][!VAR "g_Ffm2CollEq2"="$g_ColEq2"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 4. ExtendedDataTable & FreezeFrameTable columns
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_EdCol_MaxSize" = "''"!][!//
[!VAR "g_EdCol_Start" = "''"!][!//
[!VAR "g_EdCol_End" = "''"!][!//
[!VAR "_ei" = "num:i(0)"!][!//
[!LOOP "text:split($g_ExtDataKeys, '|')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_ExtDataMaxRecSizeMap", "key"=".", "default"="'0'"!][!VAR "_msz" = "concat($g_Ret, 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_ExtDataStartMap", "key"=".", "default"="'255'"!][!VAR "_st" = "concat($g_Ret, 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_ExtDataEndMap", "key"=".", "default"="'255'"!][!VAR "_en" = "concat($g_Ret, 'u')"!][!//
  [!VAR "g_EdCol_MaxSize" = "concat($g_EdCol_MaxSize, node:when($_ei > 0, '|', ''), $_msz)"!][!//
  [!VAR "g_EdCol_Start" = "concat($g_EdCol_Start, node:when($_ei > 0, '|', ''), $_st)"!][!//
  [!VAR "g_EdCol_End" = "concat($g_EdCol_End, node:when($_ei > 0, '|', ''), $_en)"!][!//
  [!VAR "_ei" = "num:i($_ei + 1)"!][!//
[!ENDLOOP!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EdCol_MaxSize"!][!VAR "g_EdIsDef_MaxSize"="$g_ColIsDef"!][!VAR "g_EdEq2_MaxSize"="$g_ColEq2"!][!//
[!VAR "g_EdMaxSizeIsId" = "'true'"!][!//
[!VAR "_edi" = "num:i(0)"!][!//
[!LOOP "text:split($g_EdCol_MaxSize, '|')"!][!//
  [!IF ". != concat($_edi, 'u')"!][!VAR "g_EdMaxSizeIsId" = "'false'"!][!ENDIF!][!//
  [!VAR "_edi" = "num:i($_edi + 1)"!][!//
[!ENDLOOP!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EdCol_Start"!][!VAR "g_EdIsDef_Start"="$g_ColIsDef"!][!VAR "g_EdEq2_Start"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EdCol_End"!][!VAR "g_EdIsDef_End"="$g_ColIsDef"!][!VAR "g_EdEq2_End"="$g_ColEq2"!][!//
[!//
[!VAR "g_FfCol_RecSize" = "''"!][!//
[!VAR "g_FfCol_RecSizeUds" = "''"!][!//
[!VAR "g_FfCol_Start" = "''"!][!//
[!VAR "g_FfCol_End" = "''"!][!//
[!VAR "_fi" = "num:i(0)"!][!//
[!LOOP "text:split($g_FFKeys, '|')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_FFRecSizeMap", "key"=".", "default"="'0'"!][!VAR "_rsz" = "concat($g_Ret, 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_FFRecSizeUdsMap", "key"=".", "default"="'0'"!][!VAR "_usz" = "concat($g_Ret, 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_FFStartMap", "key"=".", "default"="'255'"!][!VAR "_st" = "concat($g_Ret, 'u')"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_FFEndMap", "key"=".", "default"="'255'"!][!VAR "_en" = "concat($g_Ret, 'u')"!][!//
  [!VAR "g_FfCol_RecSize" = "concat($g_FfCol_RecSize, node:when($_fi > 0, '|', ''), $_rsz)"!][!//
  [!VAR "g_FfCol_RecSizeUds" = "concat($g_FfCol_RecSizeUds, node:when($_fi > 0, '|', ''), $_usz)"!][!//
  [!VAR "g_FfCol_Start" = "concat($g_FfCol_Start, node:when($_fi > 0, '|', ''), $_st)"!][!//
  [!VAR "g_FfCol_End" = "concat($g_FfCol_End, node:when($_fi > 0, '|', ''), $_en)"!][!//
  [!VAR "_fi" = "num:i($_fi + 1)"!][!//
[!ENDLOOP!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_FfCol_RecSize"!][!VAR "g_FfIsDef_RecSize"="$g_ColIsDef"!][!VAR "g_FfEq2_RecSize"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_FfCol_RecSizeUds"!][!VAR "g_FfIsDef_RecSizeUds"="$g_ColIsDef"!][!VAR "g_FfEq2_RecSizeUds"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_FfCol_Start"!][!VAR "g_FfIsDef_Start"="$g_ColIsDef"!][!VAR "g_FfEq2_Start"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_FfCol_End"!][!VAR "g_FfIsDef_End"="$g_ColIsDef"!][!VAR "g_FfEq2_End"="$g_ColEq2"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 5. DtcCalibTable, DtcFunctionalUnitTable, DtcTable
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_DtcCol_Prio" = "'0u'"!][!//
[!VAR "g_DtcCol_Sev" = "'0u'"!][!//
[!VAR "g_DtcCol_Uds" = "'16777215u'"!][!//
[!VAR "g_DtcCol_ImmNv" = "'FALSE'"!][!//
[!VAR "g_DtcCol_FuncUnitRaw" = "'255'"!][!//
[!VAR "g_DtcFuncUnitsSorted" = "''"!][!//
[!VAR "g_DtcFuncUnitIdxMap" = "''"!][!//
[!VAR "_dtcEvtPrioMap" = "''"!][!//
[!SELECT "as:modconf('Dem')[1]"!][!//
[!IF "node:exists(DemConfigSet/DemEventParameter)"!][!//
  [!LOOP "DemConfigSet/DemEventParameter/*"!][!//
    [!IF "node:exists(DemDTCClassRef) and node:refvalid(DemDTCClassRef)"!][!//
      [!VAR "_evDtcN" = "node:name(node:ref(DemDTCClassRef))"!][!//
      [!IF "node:exists(DemEventClass/DemEventPriority)"!][!//
        [!VAR "_dtcEvtPrioMap" = "concat($_dtcEvtPrioMap, '~', $_evDtcN, '::=', num:i(DemEventClass/DemEventPriority), '~')"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!VAR "_di2" = "num:i(0)"!][!//
[!LOOP "text:split($g_DtcKeys, '|')"!][!//
  [!VAR "_dk" = "."!][!//
  [!IF "$_dk != '#NoUdsDtcConfigured'"!][!//
    [!SELECT "as:modconf('Dem')[1]/DemConfigSet/DemDTCClass/*[node:name(.) = $_dk]"!][!//
      [!VAR "_udsVal" = "num:i(16777215)"!][!//
      [!IF "node:exists(DemUdsDTC)"!][!VAR "_udsVal" = "num:i(DemUdsDTC)"!][!ENDIF!][!//
      [!VAR "_sevRaw" = "'DEM_DTC_SEV_NO_SEVERITY'"!][!//
      [!IF "node:exists(DemDTCSeverity)"!][!VAR "_sevRaw" = "string(node:value(DemDTCSeverity))"!][!ENDIF!][!//
      [!VAR "_sevHex" = "'0u'"!][!//
      [!IF "$_sevRaw = 'DEM_DTC_SEV_MAINTENANCE_ONLY'"!][!VAR "_sevHex" = "'32u'"!][!//
      [!ELSEIF "$_sevRaw = 'DEM_DTC_SEV_CHECK_AT_NEXT_HALT'"!][!VAR "_sevHex" = "'64u'"!][!//
      [!ELSEIF "$_sevRaw = 'DEM_DTC_SEV_CHECK_IMMEDIATELY'"!][!VAR "_sevHex" = "'128u'"!][!//
      [!ENDIF!][!//
      [!VAR "_imm" = "node:when(node:exists(DemImmediateNvStorage) and node:value(DemImmediateNvStorage) = 'true', 'TRUE', 'FALSE')"!][!//
      [!VAR "_prio" = "num:i(0)"!][!//
      [!VAR "_prioSet" = "'false'"!][!//
      [!VAR "_fu" = "num:i(0)"!][!//
      [!IF "node:exists(DemDTCFunctionalUnit)"!][!VAR "_fu" = "num:i(DemDTCFunctionalUnit)"!][!ENDIF!][!//
      [!IF "node:exists(DemDTCAttributesRef) and node:refvalid(DemDTCAttributesRef)"!][!//
        [!SELECT "node:ref(DemDTCAttributesRef)"!][!//
          [!IF "node:exists(DemDTCPriority)"!][!VAR "_prio" = "num:i(DemDTCPriority)"!][!VAR "_prioSet" = "'true'"!][!ENDIF!][!//
          [!IF "node:exists(DemDTCFunctionalUnit)"!][!VAR "_fu" = "num:i(DemDTCFunctionalUnit)"!][!ENDIF!][!//
        [!ENDSELECT!][!//
      [!ENDIF!][!//
      [!IF "$_prioSet != 'true'"!][!//
        [!CALL "Dem_MapGetVar", "map"="$_dtcEvtPrioMap", "key"="$_dk", "default"="'0'"!][!//
        [!VAR "_prio" = "num:i($g_Ret)"!][!//
      [!ENDIF!][!//
      [!VAR "g_DtcCol_Prio" = "concat($g_DtcCol_Prio, '|', $_prio, 'u')"!][!//
      [!VAR "g_DtcCol_Sev" = "concat($g_DtcCol_Sev, '|', $_sevHex)"!][!//
      [!VAR "g_DtcCol_Uds" = "concat($g_DtcCol_Uds, '|', $_udsVal, 'u')"!][!//
      [!VAR "g_DtcCol_ImmNv" = "concat($g_DtcCol_ImmNv, '|', $_imm)"!][!//
      [!VAR "g_DtcCol_FuncUnitRaw" = "concat($g_DtcCol_FuncUnitRaw, '|', $_fu)"!][!//
    [!ENDSELECT!][!//
  [!ENDIF!][!//
  [!VAR "_di2" = "num:i($_di2 + 1)"!][!//
[!ENDLOOP!][!//
[!//
[!/* Deduplicate and sort DtcFunctionalUnit values ascending using num:order */!][!//
[!VAR "_uniqFu" = "''"!][!//
[!LOOP "text:split($g_DtcCol_FuncUnitRaw, '|')"!][!//
  [!IF "not(contains(concat('|', $_uniqFu, '|'), concat('|', ., '|')))"!][!//
    [!VAR "_uniqFu" = "concat($_uniqFu, node:when($_uniqFu != '', '|', ''), .)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_DtcFuCount" = "num:i(0)"!][!//
[!VAR "g_DtcFuValues" = "''"!][!//
[!LOOP "num:order(text:split($_uniqFu, '|'))"!][!//
  [!VAR "_fuv" = "num:i(.)"!][!//
  [!VAR "g_DtcFuValues" = "concat($g_DtcFuValues, node:when($g_DtcFuCount > 0, '|', ''), $_fuv, 'u')"!][!//
  [!VAR "g_DtcFuncUnitIdxMap" = "concat($g_DtcFuncUnitIdxMap, '~', $_fuv, '::=', $g_DtcFuCount, '~')"!][!//
  [!VAR "g_DtcFuCount" = "num:i($g_DtcFuCount + 1)"!][!//
[!ENDLOOP!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DtcCol_Prio"!][!VAR "g_DtcCalIsDef_Prio"="$g_ColIsDef"!][!VAR "g_DtcCalEq2_Prio"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DtcCol_Sev"!][!VAR "g_DtcCalIsDef_Sev"="$g_ColIsDef"!][!VAR "g_DtcCalEq2_Sev"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DtcCol_Uds"!][!VAR "g_DtcCalIsDef_Uds"="$g_ColIsDef"!][!VAR "g_DtcCalEq2_Uds"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DtcCol_ImmNv"!][!VAR "g_DtcIsDef_ImmNv"="$g_ColIsDef"!][!VAR "g_DtcEq2_ImmNv"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DtcFuValues"!][!VAR "g_DtcFuIsDef"="$g_ColIsDef"!][!VAR "g_DtcFuEq2"="$g_ColEq2"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 6. DebounceTable & DebounceIndexTable
 * Deduplicate debounce parameter sets, pack MaskedBits, sort by MaskedBits asc
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_DebRawRows" = "''"!][!//
[!VAR "g_DebEventToSig" = "''"!][!//
[!VAR "_debUniqSigs" = "''"!][!//
[!SELECT "as:modconf('Dem')[1]"!][!//
[!VAR "g_DebLastClassSig" = "''"!][!//
[!IF "node:exists(DemConfigSet/DemDebounceCounterBasedClass)"!][!//
  [!LOOP "DemConfigSet/DemDebounceCounterBasedClass/*"!][!//
    [!VAR "_cInc" = "num:i(1)"!][!VAR "_cDec" = "num:i(-1)"!][!VAR "_cFail" = "num:i(127)"!][!VAR "_cPass" = "num:i(-128)"!][!//
    [!VAR "_cJdv" = "num:i(0)"!][!VAR "_cJuv" = "num:i(0)"!][!VAR "_cJd" = "num:i(0)"!][!VAR "_cJu" = "num:i(0)"!][!VAR "_cBh" = "num:i(0)"!][!VAR "_cCt" = "num:i(0)"!][!//
    [!IF "node:exists(DemDebounceCounterIncrementStepSize)"!][!VAR "_cInc" = "num:i(DemDebounceCounterIncrementStepSize)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterDecrementStepSize)"!][!VAR "_cDec" = "num:i(-1 * num:i(DemDebounceCounterDecrementStepSize))"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterFailedThreshold)"!][!VAR "_cFail" = "num:i(DemDebounceCounterFailedThreshold)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterPassedThreshold)"!][!VAR "_cPass" = "num:i(DemDebounceCounterPassedThreshold)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterJumpDown) and node:value(DemDebounceCounterJumpDown) = 'true'"!][!VAR "_cJd" = "num:i(1)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterJumpUp) and node:value(DemDebounceCounterJumpUp) = 'true'"!][!VAR "_cJu" = "num:i(1)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterJumpDownValue)"!][!VAR "_cJdv" = "num:i(DemDebounceCounterJumpDownValue)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterJumpUpValue)"!][!VAR "_cJuv" = "num:i(DemDebounceCounterJumpUpValue)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceBehavior) and node:value(DemDebounceBehavior) = 'DEM_DEBOUNCE_RESET'"!][!VAR "_cBh" = "num:i(1)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceContinuous) and node:value(DemDebounceContinuous) = 'true'"!][!VAR "_cCt" = "num:i(1)"!][!ENDIF!][!//
    [!VAR "_cMsk" = "num:i($_cCt * 8 + $_cBh * 4 + $_cJd * 2 + $_cJu)"!][!//
    [!VAR "g_DebLastClassSig" = "concat('DEM_CFG_DEBOUNCETYPE_COUNTER:', $_cInc, ':', $_cDec, ':', $_cFail, ':', $_cPass, ':', $_cJdv, ':', $_cJuv, ':', $_cMsk)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!LOOP "text:split($g_EventOrderNames, '|')"!][!//
  [!VAR "_evN" = "."!][!//
  [!SELECT "as:modconf('Dem')[1]/DemConfigSet/DemEventParameter/*[node:name(.) = $_evN]"!][!//
    [!VAR "_dInc" = "num:i(1)"!][!//
    [!VAR "_dDec" = "num:i(-1)"!][!//
    [!VAR "_dFail" = "num:i(127)"!][!//
    [!VAR "_dPass" = "num:i(-128)"!][!//
    [!VAR "_dJDownVal" = "num:i(0)"!][!//
    [!VAR "_dJUpVal" = "num:i(0)"!][!//
    [!VAR "_dJDown" = "num:i(0)"!][!//
    [!VAR "_dJUp" = "num:i(0)"!][!//
    [!VAR "_dBehav" = "num:i(0)"!][!//
    [!VAR "_dCont" = "num:i(0)"!][!//
    [!VAR "_dAlgo" = "'DEM_CFG_DEBOUNCETYPE_COUNTER'"!][!//
    [!IF "node:exists(DemDebounceAlgorithmClass/DemDebounceCounterBased) or node:exists(DemEventClass/DemDebounceAlgorithmClass/DemDebounceCounterBased)"!][!//
      [!IF "node:exists(DemDebounceAlgorithmClass/DemDebounceCounterBased)"!][!//
        [!SELECT "DemDebounceAlgorithmClass/DemDebounceCounterBased"!][!//
          [!IF "node:exists(DemDebounceCounterBasedClassRef) and node:refvalid(DemDebounceCounterBasedClassRef)"!][!//
            [!SELECT "node:ref(DemDebounceCounterBasedClassRef)"!][!//
              [!IF "node:exists(DemDebounceCounterIncrementStepSize)"!][!VAR "_dInc" = "num:i(DemDebounceCounterIncrementStepSize)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterDecrementStepSize)"!][!VAR "_dDec" = "num:i(-1 * num:i(DemDebounceCounterDecrementStepSize))"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterFailedThreshold)"!][!VAR "_dFail" = "num:i(DemDebounceCounterFailedThreshold)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterPassedThreshold)"!][!VAR "_dPass" = "num:i(DemDebounceCounterPassedThreshold)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterJumpDown) and node:value(DemDebounceCounterJumpDown) = 'true'"!][!VAR "_dJDown" = "num:i(1)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterJumpUp) and node:value(DemDebounceCounterJumpUp) = 'true'"!][!VAR "_dJUp" = "num:i(1)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterJumpDownValue)"!][!VAR "_dJDownVal" = "num:i(DemDebounceCounterJumpDownValue)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterJumpUpValue)"!][!VAR "_dJUpVal" = "num:i(DemDebounceCounterJumpUpValue)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceBehavior) and node:value(DemDebounceBehavior) = 'DEM_DEBOUNCE_RESET'"!][!VAR "_dBehav" = "num:i(1)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceContinuous) and node:value(DemDebounceContinuous) = 'true'"!][!VAR "_dCont" = "num:i(1)"!][!ENDIF!][!//
            [!ENDSELECT!][!//
          [!ELSE!][!//
            [!IF "node:exists(DemDebounceCounterIncrementStepSize)"!][!VAR "_dInc" = "num:i(DemDebounceCounterIncrementStepSize)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterDecrementStepSize)"!][!VAR "_dDec" = "num:i(-1 * num:i(DemDebounceCounterDecrementStepSize))"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterFailedThreshold)"!][!VAR "_dFail" = "num:i(DemDebounceCounterFailedThreshold)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterPassedThreshold)"!][!VAR "_dPass" = "num:i(DemDebounceCounterPassedThreshold)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterJumpDown) and node:value(DemDebounceCounterJumpDown) = 'true'"!][!VAR "_dJDown" = "num:i(1)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterJumpUp) and node:value(DemDebounceCounterJumpUp) = 'true'"!][!VAR "_dJUp" = "num:i(1)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterJumpDownValue)"!][!VAR "_dJDownVal" = "num:i(DemDebounceCounterJumpDownValue)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterJumpUpValue)"!][!VAR "_dJUpVal" = "num:i(DemDebounceCounterJumpUpValue)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceBehavior) and node:value(DemDebounceBehavior) = 'DEM_DEBOUNCE_RESET'"!][!VAR "_dBehav" = "num:i(1)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceContinuous) and node:value(DemDebounceContinuous) = 'true'"!][!VAR "_dCont" = "num:i(1)"!][!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDSELECT!][!//
      [!ELSE!][!//
        [!SELECT "DemEventClass/DemDebounceAlgorithmClass/DemDebounceCounterBased"!][!//
          [!IF "node:exists(DemDebounceCounterBasedClassRef) and node:refvalid(DemDebounceCounterBasedClassRef)"!][!//
            [!SELECT "node:ref(DemDebounceCounterBasedClassRef)"!][!//
              [!IF "node:exists(DemDebounceCounterIncrementStepSize)"!][!VAR "_dInc" = "num:i(DemDebounceCounterIncrementStepSize)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterDecrementStepSize)"!][!VAR "_dDec" = "num:i(-1 * num:i(DemDebounceCounterDecrementStepSize))"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterFailedThreshold)"!][!VAR "_dFail" = "num:i(DemDebounceCounterFailedThreshold)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterPassedThreshold)"!][!VAR "_dPass" = "num:i(DemDebounceCounterPassedThreshold)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterJumpDown) and node:value(DemDebounceCounterJumpDown) = 'true'"!][!VAR "_dJDown" = "num:i(1)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterJumpUp) and node:value(DemDebounceCounterJumpUp) = 'true'"!][!VAR "_dJUp" = "num:i(1)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterJumpDownValue)"!][!VAR "_dJDownVal" = "num:i(DemDebounceCounterJumpDownValue)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceCounterJumpUpValue)"!][!VAR "_dJUpVal" = "num:i(DemDebounceCounterJumpUpValue)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceBehavior) and node:value(DemDebounceBehavior) = 'DEM_DEBOUNCE_RESET'"!][!VAR "_dBehav" = "num:i(1)"!][!ENDIF!][!//
              [!IF "node:exists(DemDebounceContinuous) and node:value(DemDebounceContinuous) = 'true'"!][!VAR "_dCont" = "num:i(1)"!][!ENDIF!][!//
            [!ENDSELECT!][!//
          [!ELSE!][!//
            [!IF "node:exists(DemDebounceCounterIncrementStepSize)"!][!VAR "_dInc" = "num:i(DemDebounceCounterIncrementStepSize)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterDecrementStepSize)"!][!VAR "_dDec" = "num:i(-1 * num:i(DemDebounceCounterDecrementStepSize))"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterFailedThreshold)"!][!VAR "_dFail" = "num:i(DemDebounceCounterFailedThreshold)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterPassedThreshold)"!][!VAR "_dPass" = "num:i(DemDebounceCounterPassedThreshold)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterJumpDown) and node:value(DemDebounceCounterJumpDown) = 'true'"!][!VAR "_dJDown" = "num:i(1)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterJumpUp) and node:value(DemDebounceCounterJumpUp) = 'true'"!][!VAR "_dJUp" = "num:i(1)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterJumpDownValue)"!][!VAR "_dJDownVal" = "num:i(DemDebounceCounterJumpDownValue)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceCounterJumpUpValue)"!][!VAR "_dJUpVal" = "num:i(DemDebounceCounterJumpUpValue)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceBehavior) and node:value(DemDebounceBehavior) = 'DEM_DEBOUNCE_RESET'"!][!VAR "_dBehav" = "num:i(1)"!][!ENDIF!][!//
            [!IF "node:exists(DemDebounceContinuous) and node:value(DemDebounceContinuous) = 'true'"!][!VAR "_dCont" = "num:i(1)"!][!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDSELECT!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!VAR "_dMask" = "num:i($_dCont * 8 + $_dBehav * 4 + $_dJDown * 2 + $_dJUp)"!][!//
    [!VAR "_sig" = "concat($_dAlgo, ':', $_dInc, ':', $_dDec, ':', $_dFail, ':', $_dPass, ':', $_dJDownVal, ':', $_dJUpVal, ':', $_dMask)"!][!//
    [!VAR "g_DebEventToSig" = "concat($g_DebEventToSig, '~', $_evN, '::=', $_sig, '~')"!][!//
    [!IF "not(contains(concat('|', $_debUniqSigs, '|'), concat('|', $_sig, '|')))"!][!//
      [!VAR "_debUniqSigs" = "concat($_debUniqSigs, node:when($_debUniqSigs != '', '|', ''), $_sig)"!][!//
    [!ENDIF!][!//
  [!ENDSELECT!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!//
[!/* Order unique DebounceTable rows ascending by MaskedBits then signature */!][!//
[!VAR "g_DebSigList" = "''"!][!//
[!VAR "g_DebSigToIdx" = "''"!][!//
[!VAR "g_DebCount" = "num:i(0)"!][!//
[!VAR "g_DebCol_Algo" = "''"!][!//
[!VAR "g_DebCol_Inc" = "''"!][!//
[!VAR "g_DebCol_Dec" = "''"!][!//
[!VAR "g_DebCol_Fail" = "''"!][!//
[!VAR "g_DebCol_Pass" = "''"!][!//
[!VAR "g_DebCol_JDownVal" = "''"!][!//
[!VAR "g_DebCol_JUpVal" = "''"!][!//
[!VAR "g_DebCol_Mask" = "''"!][!//
[!VAR "g_DebCol_Cont" = "''"!][!//
[!VAR "g_DebCol_Behav" = "''"!][!//
[!VAR "g_DebCol_JDown" = "''"!][!//
[!VAR "g_DebCol_JUp" = "''"!][!//
[!FOR "_mTarget" = "0" TO "15"!][!//
  [!LOOP "text:split($_debUniqSigs, '|')"!][!//
    [!VAR "_s" = "."!][!//
    [!VAR "_mVal" = "num:i(text:split($_s, ':')[8])"!][!//
    [!IF "$_mVal = $_mTarget"!][!//
      [!VAR "_pAlgo" = "text:split($_s, ':')[1]"!][!//
      [!VAR "_pInc" = "text:split($_s, ':')[2]"!][!//
      [!VAR "_pDec" = "text:split($_s, ':')[3]"!][!//
      [!VAR "_pFail" = "text:split($_s, ':')[4]"!][!//
      [!VAR "_pPass" = "text:split($_s, ':')[5]"!][!//
      [!VAR "_pJdv" = "text:split($_s, ':')[6]"!][!//
      [!VAR "_pJuv" = "text:split($_s, ':')[7]"!][!//
      [!VAR "_mHex" = "concat('0x', text:toupper(substring-after(num:inttohex($_mVal, 2), '0x')), 'u')"!][!//
      [!VAR "g_DebSigList" = "concat($g_DebSigList, node:when($g_DebCount > 0, '|', ''), $_s)"!][!//
      [!VAR "g_DebSigToIdx" = "concat($g_DebSigToIdx, '~', $_s, '::=', $g_DebCount, '~')"!][!//
      [!VAR "g_DebCol_Algo" = "concat($g_DebCol_Algo, node:when($g_DebCount > 0, '|', ''), $_pAlgo)"!][!//
      [!VAR "g_DebCol_Inc" = "concat($g_DebCol_Inc, node:when($g_DebCount > 0, '|', ''), $_pInc)"!][!//
      [!VAR "g_DebCol_Dec" = "concat($g_DebCol_Dec, node:when($g_DebCount > 0, '|', ''), $_pDec)"!][!//
      [!VAR "g_DebCol_Fail" = "concat($g_DebCol_Fail, node:when($g_DebCount > 0, '|', ''), $_pFail)"!][!//
      [!VAR "g_DebCol_Pass" = "concat($g_DebCol_Pass, node:when($g_DebCount > 0, '|', ''), $_pPass)"!][!//
      [!VAR "g_DebCol_JDownVal" = "concat($g_DebCol_JDownVal, node:when($g_DebCount > 0, '|', ''), $_pJdv)"!][!//
      [!VAR "g_DebCol_JUpVal" = "concat($g_DebCol_JUpVal, node:when($g_DebCount > 0, '|', ''), $_pJuv)"!][!//
      [!VAR "g_DebCol_Mask" = "concat($g_DebCol_Mask, node:when($g_DebCount > 0, '|', ''), $_mHex)"!][!//
      [!VAR "g_DebCol_Cont" = "concat($g_DebCol_Cont, node:when($g_DebCount > 0, '|', ''), node:when(bit:and($_mVal, 8) != 0, 'TRUE', 'FALSE'))"!][!//
      [!VAR "g_DebCol_Behav" = "concat($g_DebCol_Behav, node:when($g_DebCount > 0, '|', ''), node:when(bit:and($_mVal, 4) != 0, 'TRUE', 'FALSE'))"!][!//
      [!VAR "g_DebCol_JDown" = "concat($g_DebCol_JDown, node:when($g_DebCount > 0, '|', ''), node:when(bit:and($_mVal, 2) != 0, 'TRUE', 'FALSE'))"!][!//
      [!VAR "g_DebCol_JUp" = "concat($g_DebCol_JUp, node:when($g_DebCount > 0, '|', ''), node:when(bit:and($_mVal, 1) != 0, 'TRUE', 'FALSE'))"!][!//
      [!VAR "g_DebCount" = "num:i($g_DebCount + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDFOR!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_Algo"!][!VAR "g_DebIsDef_Algo"="$g_ColIsDef"!][!VAR "g_DebEq2_Algo"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_Inc"!][!VAR "g_DebIsDef_Inc"="$g_ColIsDef"!][!VAR "g_DebEq2_Inc"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_Dec"!][!VAR "g_DebIsDef_Dec"="$g_ColIsDef"!][!VAR "g_DebEq2_Dec"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_Fail"!][!VAR "g_DebIsDef_Fail"="$g_ColIsDef"!][!VAR "g_DebEq2_Fail"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_Pass"!][!VAR "g_DebIsDef_Pass"="$g_ColIsDef"!][!VAR "g_DebEq2_Pass"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_JDownVal"!][!VAR "g_DebIsDef_JDownVal"="$g_ColIsDef"!][!VAR "g_DebEq2_JDownVal"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_JUpVal"!][!VAR "g_DebIsDef_JUpVal"="$g_ColIsDef"!][!VAR "g_DebEq2_JUpVal"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_Mask"!][!VAR "g_DebIsDef_Mask"="$g_ColIsDef"!][!VAR "g_DebEq2_Mask"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_Cont"!][!VAR "g_DebIsDef_Cont"="$g_ColIsDef"!][!VAR "g_DebEq2_Cont"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_Behav"!][!VAR "g_DebIsDef_Behav"="$g_ColIsDef"!][!VAR "g_DebEq2_Behav"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_JDown"!][!VAR "g_DebIsDef_JDown"="$g_ColIsDef"!][!VAR "g_DebEq2_JDown"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_DebCol_JUp"!][!VAR "g_DebIsDef_JUp"="$g_ColIsDef"!][!VAR "g_DebEq2_JUp"="$g_ColEq2"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 7. EventTable, EventPrecompileDataTable, EventCalibTable, EventIndicatorData, InitMonitorForEvent
 * Note row 0 (#EVENT_INVALID) mirrors event 1 via DemUtil.avoid0EventName!
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_AllEventRows" = "concat('#EVENT_INVALID|', $g_EventOrderNames)"!][!//
[!VAR "g_FirstRealEvent" = "text:split($g_EventOrderNames, '|')[1]"!][!//
[!//
[!/* Build InitMonitorForEvent table first */!][!//
[!VAR "g_InitMonList" = "'NULL_PTR'"!][!//
[!VAR "g_InitMonEventMap" = "'~#EVENT_INVALID::=0~'"!][!//
[!VAR "g_InitMonCount" = "num:i(1)"!][!//
[!SELECT "as:modconf('Dem')[1]"!][!//
[!VAR "g_DebLastClassSig" = "''"!][!//
[!IF "node:exists(DemConfigSet/DemDebounceCounterBasedClass)"!][!//
  [!LOOP "DemConfigSet/DemDebounceCounterBasedClass/*"!][!//
    [!VAR "_cInc" = "num:i(1)"!][!VAR "_cDec" = "num:i(-1)"!][!VAR "_cFail" = "num:i(127)"!][!VAR "_cPass" = "num:i(-128)"!][!//
    [!VAR "_cJdv" = "num:i(0)"!][!VAR "_cJuv" = "num:i(0)"!][!VAR "_cJd" = "num:i(0)"!][!VAR "_cJu" = "num:i(0)"!][!VAR "_cBh" = "num:i(0)"!][!VAR "_cCt" = "num:i(0)"!][!//
    [!IF "node:exists(DemDebounceCounterIncrementStepSize)"!][!VAR "_cInc" = "num:i(DemDebounceCounterIncrementStepSize)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterDecrementStepSize)"!][!VAR "_cDec" = "num:i(-1 * num:i(DemDebounceCounterDecrementStepSize))"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterFailedThreshold)"!][!VAR "_cFail" = "num:i(DemDebounceCounterFailedThreshold)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterPassedThreshold)"!][!VAR "_cPass" = "num:i(DemDebounceCounterPassedThreshold)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterJumpDown) and node:value(DemDebounceCounterJumpDown) = 'true'"!][!VAR "_cJd" = "num:i(1)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterJumpUp) and node:value(DemDebounceCounterJumpUp) = 'true'"!][!VAR "_cJu" = "num:i(1)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterJumpDownValue)"!][!VAR "_cJdv" = "num:i(DemDebounceCounterJumpDownValue)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceCounterJumpUpValue)"!][!VAR "_cJuv" = "num:i(DemDebounceCounterJumpUpValue)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceBehavior) and node:value(DemDebounceBehavior) = 'DEM_DEBOUNCE_RESET'"!][!VAR "_cBh" = "num:i(1)"!][!ENDIF!][!//
    [!IF "node:exists(DemDebounceContinuous) and node:value(DemDebounceContinuous) = 'true'"!][!VAR "_cCt" = "num:i(1)"!][!ENDIF!][!//
    [!VAR "_cMsk" = "num:i($_cCt * 8 + $_cBh * 4 + $_cJd * 2 + $_cJu)"!][!//
    [!VAR "g_DebLastClassSig" = "concat('DEM_CFG_DEBOUNCETYPE_COUNTER:', $_cInc, ':', $_cDec, ':', $_cFail, ':', $_cPass, ':', $_cJdv, ':', $_cJuv, ':', $_cMsk)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!LOOP "text:split($g_EventOrderNames, '|')"!][!//
  [!VAR "_eN" = "."!][!//
  [!SELECT "as:modconf('Dem')[1]/DemConfigSet/DemEventParameter/*[node:name(.) = $_eN]"!][!//
    [!IF "node:exists(DemCallbackInitMForE)"!][!//
      [!VAR "_cbName" = "concat('Rte_Call_CBInitEvt_', $_eN, '_InitMonitorForEvent')"!][!//
      [!IF "node:exists(DemCallbackInitMForE/DemCallbackInitMForEFnc) and string(node:value(DemCallbackInitMForE/DemCallbackInitMForEFnc)) != ''"!][!//
        [!VAR "_cbName" = "string(node:value(DemCallbackInitMForE/DemCallbackInitMForEFnc))"!][!//
      [!ENDIF!][!//
      [!VAR "g_InitMonList" = "concat($g_InitMonList, '|', $_cbName)"!][!//
      [!VAR "g_InitMonEventMap" = "concat($g_InitMonEventMap, '~', $_eN, '::=', $g_InitMonCount, '~')"!][!//
      [!VAR "g_InitMonCount" = "num:i($g_InitMonCount + 1)"!][!//
    [!ELSE!][!//
      [!VAR "g_InitMonEventMap" = "concat($g_InitMonEventMap, '~', $_eN, '::=0~')"!][!//
    [!ENDIF!][!//
  [!ENDSELECT!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!//
[!/* Build deduplicated IndicatorAttributeTable & EventIndicatorData table */!][!//
[!VAR "g_IndAttrCount" = "num:i(0)"!][!//
[!VAR "g_IndAttrCol_Behav" = "''"!][!//
[!VAR "g_IndAttrCol_Id" = "''"!][!//
[!VAR "g_IndAttrKeyToIdx" = "''"!][!//
[!VAR "g_IndicatorNames" = "''"!][!//
[!VAR "g_IndicatorIdMap" = "''"!][!//
[!VAR "_indIdxGen" = "num:i(0)"!][!//
[!SELECT "as:modconf('Dem')[1]"!][!//
[!IF "node:exists(DemGeneral/DemIndicator)"!][!//
  [!LOOP "node:order(DemGeneral/DemIndicator/*)"!][!//
    [!VAR "_inN" = "node:name(.)"!][!//
    [!VAR "_inId" = "num:i($_indIdxGen)"!][!//
    [!IF "node:exists(DemIndicatorID)"!][!VAR "_inId" = "num:i(DemIndicatorID)"!][!ENDIF!][!//
    [!VAR "g_IndicatorNames" = "concat($g_IndicatorNames, node:when($g_IndicatorNames != '', '|', ''), $_inN)"!][!//
    [!VAR "g_IndicatorIdMap" = "concat($g_IndicatorIdMap, '~', $_inN, '::=', $_inId, '~')"!][!//
    [!VAR "_indIdxGen" = "num:i($_indIdxGen + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!VAR "g_EvtIndHealList" = "''"!][!//
[!VAR "g_EvtIndAttrList" = "''"!][!//
[!VAR "g_EvtIndCount" = "num:i(0)"!][!//
[!VAR "g_EvtToIndIdxMap" = "''"!][!//
[!VAR "g_EvCalUniqKeys" = "''"!][!//
[!VAR "g_EvCalIdxMap" = "''"!][!//
[!VAR "g_EvCalCol_FailThresh" = "''"!][!//
[!VAR "g_EvCalCol_OpCycle" = "''"!][!//
[!VAR "g_EvCalCount" = "num:i(0)"!][!//
[!//
[!/* EventTable / EventPrecompileDataTable / EventCalibTable column lists */!][!//
[!VAR "g_EvCol_AgingThresh" = "''"!][!//
[!VAR "g_EvCol_AgingCycle" = "''"!][!//
[!VAR "g_EvCol_DtcCalibIdx" = "''"!][!//
[!VAR "g_EvCol_DtcFuIdx" = "''"!][!//
[!VAR "g_EvCol_DtcTableIdx" = "''"!][!//
[!VAR "g_EvCol_EnCondGrpIdx" = "''"!][!//
[!VAR "g_EvCol_EvCalibIdx" = "''"!][!//
[!VAR "g_EvCol_EvDest" = "''"!][!//
[!VAR "g_EvCol_EvIndIdx" = "''"!][!//
[!VAR "g_EvCol_EvIndUsed" = "''"!][!//
[!VAR "g_EvCol_ExtDataIdx" = "''"!][!//
[!VAR "g_EvCol_FfStdIdx" = "''"!][!//
[!VAR "g_EvCol_SrecNumStart" = "''"!][!//
[!VAR "g_EvCol_SrecNumEnd" = "''"!][!//
[!VAR "g_EvCol_InitMonIdx" = "''"!][!//
[!VAR "g_EvCol_InitMonUsed" = "''"!][!//
[!VAR "g_EvCol_Kind" = "''"!][!//
[!VAR "g_EvCol_Sig" = "''"!][!//
[!VAR "g_EvCol_SatEventIdx" = "''"!][!//
[!VAR "g_EvCol_SatInfoIdx" = "''"!][!//
[!VAR "g_EvCol_PcMask" = "''"!][!//
[!VAR "g_EvCol_AgingAllowed" = "''"!][!//
[!VAR "g_EvCol_DebNvSto" = "''"!][!//
[!VAR "g_EvCol_LatchTf" = "''"!][!//
[!VAR "g_EvCol_FailThresh" = "''"!][!//
[!VAR "g_EvCol_OpCycle" = "''"!][!//
[!VAR "g_EvCol_DebIdx" = "''"!][!//
[!VAR "g_EvCol_ObdDelay" = "''"!][!//
[!//
[!VAR "_ri" = "num:i(0)"!][!//
[!SELECT "as:modconf('Dem')[1]"!][!//
[!LOOP "text:split($g_AllEventRows, '|')"!][!//
  [!VAR "_rawE" = "."!][!//
  [!VAR "_effE" = "node:when($_rawE = '#EVENT_INVALID', $g_FirstRealEvent, $_rawE)"!][!//
  [!//
  [!/* Indicator attributes for _rawE directly (invalid row #0 gets NO indicator) */!][!//
  [!VAR "_indIdxVal" = "num:i(255)"!][!//
  [!VAR "_indUsedVal" = "'FALSE'"!][!//
  [!IF "$_rawE != '#EVENT_INVALID'"!][!//
    [!SELECT "as:modconf('Dem')[1]/DemConfigSet/DemEventParameter/*[node:name(.) = $_rawE]/DemEventClass"!][!//
      [!IF "node:exists(DemIndicatorAttribute) and count(DemIndicatorAttribute/*) > 0"!][!//
        [!VAR "_indIdxVal" = "$g_EvtIndCount"!][!//
        [!VAR "_indUsedVal" = "'TRUE'"!][!//
        [!VAR "_htMax" = "num:i(0)"!][!//
        [!VAR "_attrMask" = "num:i(0)"!][!//
        [!LOOP "DemIndicatorAttribute/*"!][!//
          [!IF "node:exists(DemIndicatorHealingCycleCounterThreshold)"!][!//
            [!VAR "_ht" = "num:i(DemIndicatorHealingCycleCounterThreshold)"!][!//
            [!IF "$_ht > $_htMax"!][!VAR "_htMax" = "$_ht"!][!ENDIF!][!//
          [!ENDIF!][!//
          [!VAR "_iBehav" = "'DEM_INDICATOR_OFF'"!][!//
          [!IF "node:exists(DemIndicatorBehaviour)"!][!VAR "_iBehav" = "string(node:value(DemIndicatorBehaviour))"!][!ENDIF!][!//
          [!VAR "_iId" = "num:i(0)"!][!//
          [!IF "node:exists(DemIndicatorRef) and node:refvalid(DemIndicatorRef)"!][!//
            [!CALL "Dem_MapGetVar", "map"="$g_IndicatorIdMap", "key"="node:name(node:ref(DemIndicatorRef))", "default"="'0'"!][!//
            [!VAR "_iId" = "num:i($g_Ret)"!][!//
          [!ENDIF!][!//
          [!VAR "_iaKey" = "concat($_iBehav, ':', $_iId)"!][!//
          [!CALL "Dem_MapGetVar", "map"="$g_IndAttrKeyToIdx", "key"="$_iaKey", "default"="'-1'"!][!//
          [!IF "num:i($g_Ret) < 0"!][!//
            [!VAR "_iaIdx" = "$g_IndAttrCount"!][!//
            [!VAR "g_IndAttrKeyToIdx" = "concat($g_IndAttrKeyToIdx, '~', $_iaKey, '::=', $_iaIdx, '~')"!][!//
            [!VAR "g_IndAttrCol_Behav" = "concat($g_IndAttrCol_Behav, node:when($g_IndAttrCount > 0, '|', ''), $_iBehav)"!][!//
            [!VAR "g_IndAttrCol_Id" = "concat($g_IndAttrCol_Id, node:when($g_IndAttrCount > 0, '|', ''), $_iId, 'u')"!][!//
            [!VAR "g_IndAttrCount" = "num:i($g_IndAttrCount + 1)"!][!//
          [!ELSE!][!//
            [!VAR "_iaIdx" = "num:i($g_Ret)"!][!//
          [!ENDIF!][!//
          [!VAR "_attrMask" = "num:i(bit:or($_attrMask, bit:shl(1, $_iaIdx)))"!][!//
        [!ENDLOOP!][!//
        [!VAR "g_EvtIndHealList" = "concat($g_EvtIndHealList, node:when($g_EvtIndCount > 0, '|', ''), $_htMax, 'u')"!][!//
        [!VAR "_hexMask" = "text:toupper(substring-after(num:inttohex($_attrMask, 1), '0x'))"!][!//
        [!IF "$_hexMask = ''"!][!VAR "_hexMask" = "'0'"!][!ENDIF!][!//
        [!VAR "g_EvtIndAttrList" = "concat($g_EvtIndAttrList, node:when($g_EvtIndCount > 0, '|', ''), '0x', $_hexMask)"!][!//
        [!VAR "g_EvtIndCount" = "num:i($g_EvtIndCount + 1)"!][!//
      [!ENDIF!][!//
    [!ENDSELECT!][!//
  [!ENDIF!][!//
  [!//
  [!SELECT "as:modconf('Dem')[1]/DemConfigSet/DemEventParameter/*[node:name(.) = $_effE]"!][!//
    [!VAR "_agAllowed" = "node:exists(DemEventClass/DemAgingAllowed) and node:value(DemEventClass/DemAgingAllowed) = 'true'"!][!//
    [!VAR "_agThresh" = "num:i(255)"!][!//
    [!IF "node:exists(DemEventClass/DemAgingCycleCounterThreshold)"!][!VAR "_agThresh" = "num:i(DemEventClass/DemAgingCycleCounterThreshold)"!][!ENDIF!][!//
    [!VAR "_agCycId" = "num:i(0)"!][!//
    [!VAR "_agCycSym" = "concat($g_CycleCount, 'u')"!][!//
    [!IF "node:exists(DemEventClass/DemAgingCycleRef) and node:refvalid(DemEventClass/DemAgingCycleRef)"!][!//
      [!VAR "_agRefN" = "node:name(node:ref(DemEventClass/DemAgingCycleRef))"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_CycleIdMap", "key"="$_agRefN", "default"="'0'"!][!//
      [!VAR "_agCycId" = "num:i($g_Ret)"!][!//
      [!VAR "_agCycSym" = "concat('DemConf_DemOperationCycle_', $_agRefN)"!][!//
    [!ELSEIF "node:exists(DemEventClass/DemOperationCycleRef) and node:refvalid(DemEventClass/DemOperationCycleRef)"!][!//
      [!VAR "_agRefN" = "node:name(node:ref(DemEventClass/DemOperationCycleRef))"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_CycleIdMap", "key"="$_agRefN", "default"="'0'"!][!//
      [!VAR "_agCycId" = "num:i($g_Ret)"!][!//
      [!VAR "_agCycSym" = "concat('DemConf_DemOperationCycle_', $_agRefN)"!][!//
    [!ENDIF!][!//
    [!VAR "_opCycId" = "num:i(0)"!][!//
    [!VAR "_opCycSym" = "concat($g_CycleCount, 'u')"!][!//
    [!IF "node:exists(DemEventClass/DemOperationCycleRef) and node:refvalid(DemEventClass/DemOperationCycleRef)"!][!//
      [!VAR "_opRefN" = "node:name(node:ref(DemEventClass/DemOperationCycleRef))"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_CycleIdMap", "key"="$_opRefN", "default"="'0'"!][!//
      [!VAR "_opCycId" = "num:i($g_Ret)"!][!//
      [!VAR "_opCycSym" = "concat('DemConf_DemOperationCycle_', $_opRefN)"!][!//
    [!ENDIF!][!//
    [!VAR "_failThresh" = "num:i(0)"!][!//
    [!IF "node:exists(DemEventClass/DemEventFailureCycleCounterThreshold)"!][!VAR "_failThresh" = "num:i(DemEventClass/DemEventFailureCycleCounterThreshold)"!][!ENDIF!][!//
    [!//
    [!VAR "_dtcIdx" = "num:i(0)"!][!//
    [!VAR "_fuVal" = "num:i(255)"!][!//
    [!VAR "_evDest" = "'DEM_CFG_MEMORYID_INVALID'"!][!//
    [!IF "node:exists(DemDTCClassRef) and node:refvalid(DemDTCClassRef)"!][!//
      [!VAR "_dtcN" = "node:name(node:ref(DemDTCClassRef))"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_DtcIdxMap", "key"="$_dtcN", "default"="'0'"!][!//
      [!VAR "_dtcIdx" = "num:i($g_Ret)"!][!//
      [!VAR "_fuVal" = "num:i(0)"!][!//
      [!IF "node:exists(node:ref(DemDTCClassRef)/DemDTCFunctionalUnit)"!][!VAR "_fuVal" = "num:i(node:ref(DemDTCClassRef)/DemDTCFunctionalUnit)"!][!ENDIF!][!//
      [!IF "node:exists(node:ref(DemDTCClassRef)/DemDTCAttributesRef) and node:refvalid(node:ref(DemDTCClassRef)/DemDTCAttributesRef)"!][!//
        [!SELECT "node:ref(node:ref(DemDTCClassRef)/DemDTCAttributesRef)"!][!//
          [!IF "node:exists(DemDTCFunctionalUnit)"!][!VAR "_fuVal" = "num:i(DemDTCFunctionalUnit)"!][!ENDIF!][!//
          [!IF "node:exists(DemMemoryDestinationRef) and node:refvalid(DemMemoryDestinationRef)"!][!//
            [!VAR "_evDest" = "'DEM_CFG_MEMORYID_PRIMARY'"!][!//
          [!ENDIF!][!//
        [!ENDSELECT!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_DtcFuncUnitIdxMap", "key"="string($_fuVal)", "default"="'0'"!][!//
    [!VAR "_fuIdx" = "num:i($g_Ret)"!][!//
    [!//
    [!VAR "_edIdx" = "num:i(0)"!][!//
    [!IF "node:exists(DemExtendedDataClassRef) and node:refvalid(DemExtendedDataClassRef)"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_ExtDataIdxMap", "key"="node:name(node:ref(DemExtendedDataClassRef))", "default"="'0'"!][!//
      [!VAR "_edIdx" = "num:i($g_Ret)"!][!//
    [!ENDIF!][!//
    [!VAR "_ffIdx" = "num:i(0)"!][!//
    [!IF "node:exists(DemFreezeFrameClassRef) and node:refvalid(DemFreezeFrameClassRef)"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_FFIdxMap", "key"="node:name(node:ref(DemFreezeFrameClassRef))", "default"="'0'"!][!//
      [!VAR "_ffIdx" = "num:i($g_Ret)"!][!//
    [!ENDIF!][!//
    [!//
    [!CALL "Dem_MapGetVar", "map"="$g_InitMonEventMap", "key"="$_effE", "default"="'0'"!][!//
    [!VAR "_imIdx" = "num:i($g_Ret)"!][!//
    [!VAR "_imUsed" = "node:when($_imIdx > 0, 'TRUE', 'FALSE')"!][!//
    [!VAR "_imIdxOut" = "$_imIdx"!][!//
    [!//
    [!VAR "_evKind" = "'DEM_CFG_DEM_EVENT_KIND_BSW'"!][!//
    [!IF "node:exists(DemEventKind) and node:value(DemEventKind) = 'DEM_EVENT_KIND_SWC'"!][!VAR "_evKind" = "'DEM_CFG_DEM_EVENT_KIND_SWC'"!][!ENDIF!][!//
    [!VAR "_evSig" = "'DEM_CFG_DEM_EVENT_SIGNIFICANCE_FAULT'"!][!//
    [!IF "node:exists(DemEventClass/DemEventSignificance) and node:value(DemEventClass/DemEventSignificance) = 'OCCURRENCE'"!][!VAR "_evSig" = "'DEM_CFG_DEM_EVENT_SIGNIFICANCE_OCCURRENCE'"!][!ENDIF!][!//
    [!VAR "_latchTf" = "node:exists(DemEventLatchTestFailed) and node:value(DemEventLatchTestFailed) = 'true'"!][!//
    [!VAR "_debSto" = "(node:exists(DemDebounceAlgorithmClass/DemDebounceCounterBased/DemDebounceCounterStorage) and node:value(DemDebounceAlgorithmClass/DemDebounceCounterBased/DemDebounceCounterStorage) = 'true') or (node:exists(DemEventClass/DemDebounceAlgorithmClass/DemDebounceCounterBased/DemDebounceCounterStorage) and node:value(DemEventClass/DemDebounceAlgorithmClass/DemDebounceCounterBased/DemDebounceCounterStorage) = 'true')"!][!//
    [!VAR "_pcMask" = "num:i(0)"!][!//
    [!IF "string($_agAllowed) = 'true' or string($_agAllowed) = 'True'"!][!VAR "_pcMask" = "num:i($_pcMask + 4)"!][!ENDIF!][!//
    [!IF "string($_debSto) = 'true' or string($_debSto) = 'True'"!][!VAR "_pcMask" = "num:i($_pcMask + 2)"!][!ENDIF!][!//
    [!IF "string($_latchTf) = 'true' or string($_latchTf) = 'True'"!][!VAR "_pcMask" = "num:i($_pcMask + 1)"!][!ENDIF!][!//
    [!//
    [!VAR "_satEvtIdx" = "node:when($_rawE = '#EVENT_INVALID', 0, num:i($_ri - 1))"!][!//
    [!/* Wait: check SatelliteEventIdx of row 0 in EventPrecompileDataTable via avoid0EventName */!][!//
    [!IF "$_rawE = '#EVENT_INVALID' and $g_DebLastClassSig != ''"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_DebSigToIdx", "key"="$g_DebLastClassSig", "default"="'0'"!][!//
    [!ELSE!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_DebEventToSig", "key"="$_effE", "default"="''"!][!//
      [!CALL "Dem_MapGetVar", "map"="$g_DebSigToIdx", "key"="$g_Ret", "default"="'0'"!][!//
    [!ENDIF!][!//
    [!VAR "_debIdx" = "num:i($g_Ret)"!][!//
    [!//
    [!VAR "_evCalKey" = "concat($_opCycId, ':', $_failThresh, ':', $_opCycSym)"!][!//
    [!IF "not(contains(concat('|', $g_EvCalUniqKeys, '|'), concat('|', $_evCalKey, '|')))"!][!//
      [!VAR "g_EvCalUniqKeys" = "concat($g_EvCalUniqKeys, node:when($g_EvCalUniqKeys != '', '|', ''), $_evCalKey)"!][!//
    [!ENDIF!][!//
    [!//
    [!VAR "g_EvCol_AgingThresh" = "concat($g_EvCol_AgingThresh, node:when($_ri > 0, '|', ''), $_agThresh, 'u')"!][!//
    [!VAR "g_EvCol_AgingCycle" = "concat($g_EvCol_AgingCycle, node:when($_ri > 0, '|', ''), $_agCycSym)"!][!//
    [!VAR "g_EvCol_DtcCalibIdx" = "concat($g_EvCol_DtcCalibIdx, node:when($_ri > 0, '|', ''), $_dtcIdx, 'u')"!][!//
    [!VAR "g_EvCol_DtcFuIdx" = "concat($g_EvCol_DtcFuIdx, node:when($_ri > 0, '|', ''), $_fuIdx, 'u')"!][!//
    [!VAR "g_EvCol_DtcTableIdx" = "concat($g_EvCol_DtcTableIdx, node:when($_ri > 0, '|', ''), $_dtcIdx, 'u')"!][!//
    [!VAR "g_EvCol_EnCondGrpIdx" = "concat($g_EvCol_EnCondGrpIdx, node:when($_ri > 0, '|', ''), '0u')"!][!//
    [!VAR "g_EvCol_EvDest" = "concat($g_EvCol_EvDest, node:when($_ri > 0, '|', ''), $_evDest)"!][!//
    [!VAR "g_EvCol_EvIndIdx" = "concat($g_EvCol_EvIndIdx, node:when($_ri > 0, '|', ''), $_indIdxVal, 'u')"!][!//
    [!VAR "g_EvCol_EvIndUsed" = "concat($g_EvCol_EvIndUsed, node:when($_ri > 0, '|', ''), $_indUsedVal)"!][!//
    [!VAR "g_EvCol_ExtDataIdx" = "concat($g_EvCol_ExtDataIdx, node:when($_ri > 0, '|', ''), $_edIdx, 'u')"!][!//
    [!VAR "g_EvCol_FfStdIdx" = "concat($g_EvCol_FfStdIdx, node:when($_ri > 0, '|', ''), $_ffIdx, 'u')"!][!//
    [!VAR "g_EvCol_InitMonIdx" = "concat($g_EvCol_InitMonIdx, node:when($_ri > 0, '|', ''), $_imIdxOut, 'u')"!][!//
    [!VAR "g_EvCol_InitMonUsed" = "concat($g_EvCol_InitMonUsed, node:when($_ri > 0, '|', ''), $_imUsed)"!][!//
    [!VAR "g_EvCol_Kind" = "concat($g_EvCol_Kind, node:when($_ri > 0, '|', ''), $_evKind)"!][!//
    [!VAR "g_EvCol_Sig" = "concat($g_EvCol_Sig, node:when($_ri > 0, '|', ''), $_evSig)"!][!//
    [!VAR "g_EvCol_SatEventIdx" = "concat($g_EvCol_SatEventIdx, node:when($_ri > 0, '|', ''), $_satEvtIdx, 'u')"!][!//
    [!VAR "g_EvCol_SatInfoIdx" = "concat($g_EvCol_SatInfoIdx, node:when($_ri > 0, '|', ''), '0u')"!][!//
    [!VAR "g_EvCol_PcMask" = "concat($g_EvCol_PcMask, node:when($_ri > 0, '|', ''), '0x', text:toupper(substring-after(num:inttohex($_pcMask, 2), '0x')), 'u')"!][!//
    [!VAR "g_EvCol_AgingAllowed" = "concat($g_EvCol_AgingAllowed, node:when($_ri > 0, '|', ''), node:when(string($_agAllowed) = 'true' or string($_agAllowed) = 'True', 'TRUE', 'FALSE'))"!][!//
    [!VAR "g_EvCol_DebNvSto" = "concat($g_EvCol_DebNvSto, node:when($_ri > 0, '|', ''), node:when(string($_debSto) = 'true' or string($_debSto) = 'True', 'TRUE', 'FALSE'))"!][!//
    [!VAR "g_EvCol_LatchTf" = "concat($g_EvCol_LatchTf, node:when($_ri > 0, '|', ''), node:when(string($_latchTf) = 'true' or string($_latchTf) = 'True', 'TRUE', 'FALSE'))"!][!//
    [!VAR "g_EvCol_FailThresh" = "concat($g_EvCol_FailThresh, node:when($_ri > 0, '|', ''), $_failThresh, 'u')"!][!//
    [!VAR "g_EvCol_OpCycle" = "concat($g_EvCol_OpCycle, node:when($_ri > 0, '|', ''), $_opCycSym)"!][!//
    [!VAR "g_EvCol_DebIdx" = "concat($g_EvCol_DebIdx, node:when($_ri > 0, '|', ''), $_debIdx, 'u')"!][!//
    [!IF "$_rawE = '#EVENT_INVALID'"!][!//
      [!VAR "_obdDel" = "'FALSE'"!][!//
    [!ELSEIF "node:exists(DemEventClass/DemOBDVisibilityDelayedUntilDcyQualification)"!][!//
      [!VAR "_obdDel" = "node:when(node:value(DemEventClass/DemOBDVisibilityDelayedUntilDcyQualification) = 'true', 'TRUE', 'FALSE')"!][!//
    [!ELSE!][!//
      [!VAR "_obdDel" = "node:when($_failThresh > 0, 'TRUE', 'FALSE')"!][!//
    [!ENDIF!][!//
    [!VAR "g_EvCol_ObdDelay" = "concat($g_EvCol_ObdDelay, node:when($_ri > 0, '|', ''), $_obdDel)"!][!//
  [!ENDSELECT!][!//
  [!VAR "_ri" = "num:i($_ri + 1)"!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!//
[!/* Sort EventCalibTable ascending by (OpCycleId, FailThresh) and map EventTable.EventCalibTableIdx */!][!//
[!VAR "g_EvCalCol_OpCycleSym" = "''"!][!//
[!VAR "_ecSortedKeys" = "''"!][!//
[!FOR "_cyT" = "0" TO "$g_CycleCount"!][!//
  [!LOOP "text:split($g_EvCalUniqKeys, '|')"!][!//
    [!VAR "_eck" = "."!][!//
    [!VAR "_eCy" = "num:i(text:split($_eck, ':')[1])"!][!//
    [!IF "$_eCy = $_cyT"!][!//
      [!VAR "_eFt" = "text:split($_eck, ':')[2]"!][!//
      [!VAR "_eSym" = "text:split($_eck, ':')[3]"!][!//
      [!VAR "g_EvCalIdxMap" = "concat($g_EvCalIdxMap, '~', $_eSym, '|', $_eFt, 'u::=', $g_EvCalCount, '~')"!][!//
      [!VAR "g_EvCalCol_FailThresh" = "concat($g_EvCalCol_FailThresh, node:when($g_EvCalCount > 0, '|', ''), $_eFt, 'u')"!][!//
      [!VAR "g_EvCalCol_OpCycle" = "concat($g_EvCalCol_OpCycle, node:when($g_EvCalCount > 0, '|', ''), $_eCy, 'u')"!][!//
      [!VAR "g_EvCalCol_OpCycleSym" = "concat($g_EvCalCol_OpCycleSym, node:when($g_EvCalCount > 0, '|', ''), $_eSym)"!][!//
      [!VAR "g_EvCalCount" = "num:i($g_EvCalCount + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDFOR!][!//
[!VAR "_ri2" = "num:i(0)"!][!//
[!LOOP "text:split($g_EvCol_OpCycle, '|')"!][!//
  [!VAR "_ocS" = "."!][!//
  [!VAR "_ftS" = "text:split($g_EvCol_FailThresh, '|')[position() = num:i($_ri2 + 1)]"!][!//
  [!CALL "Dem_MapGetVar", "map"="$g_EvCalIdxMap", "key"="concat($_ocS, '|', $_ftS)", "default"="'0'"!][!//
  [!VAR "g_EvCol_EvCalibIdx" = "concat($g_EvCol_EvCalibIdx, node:when($_ri2 > 0, '|', ''), $g_Ret, 'u')"!][!//
  [!VAR "_ri2" = "num:i($_ri2 + 1)"!][!//
[!ENDLOOP!][!//
[!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCalCol_FailThresh"!][!VAR "g_EvCalIsDef_FailThresh"="$g_ColIsDef"!][!VAR "g_EvCalEq2_FailThresh"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCalCol_OpCycleSym"!][!VAR "g_EvCalIsDef_OpCycle"="$g_ColIsDef"!][!VAR "g_EvCalEq2_OpCycle"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_IndAttrCol_Behav"!][!VAR "g_IndAttrIsDef_Behav"="$g_ColIsDef"!][!VAR "g_IndAttrEq2_Behav"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_IndAttrCol_Id"!][!VAR "g_IndAttrIsDef_Id"="$g_ColIsDef"!][!VAR "g_IndAttrEq2_Id"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_DebIdx"!][!VAR "g_DebIsDef_Idx"="$g_ColIsDef"!][!VAR "g_DebEq2_Idx"="$g_ColEq2"!][!//
[!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_AgingThresh"!][!VAR "g_EvIsDef_AgingThresh"="$g_ColIsDef"!][!VAR "g_EvEq2_AgingThresh"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_AgingCycle"!][!VAR "g_EvIsDef_AgingCycle"="$g_ColIsDef"!][!VAR "g_EvEq2_AgingCycle"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_DtcCalibIdx"!][!VAR "g_EvIsDef_DtcCalibIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_DtcCalibIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_DtcFuIdx"!][!VAR "g_EvIsDef_DtcFuIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_DtcFuIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_DtcTableIdx"!][!VAR "g_EvIsDef_DtcTableIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_DtcTableIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_EnCondGrpIdx"!][!VAR "g_EvIsDef_EnCondGrpIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_EnCondGrpIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_EvCalibIdx"!][!VAR "g_EvIsDef_EvCalibIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_EvCalibIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_EvDest"!][!VAR "g_EvIsDef_EvDest"="$g_ColIsDef"!][!VAR "g_EvEq2_EvDest"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_EvIndIdx"!][!VAR "g_EvIsDef_EvIndIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_EvIndIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_ExtDataIdx"!][!VAR "g_EvIsDef_ExtDataIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_ExtDataIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_FfStdIdx"!][!VAR "g_EvIsDef_FfStdIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_FfStdIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_InitMonIdx"!][!VAR "g_EvIsDef_InitMonIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_InitMonIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_Kind"!][!VAR "g_EvIsDef_Kind"="$g_ColIsDef"!][!VAR "g_EvEq2_Kind"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_Sig"!][!VAR "g_EvIsDef_Sig"="$g_ColIsDef"!][!VAR "g_EvEq2_Sig"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_SatEventIdx"!][!VAR "g_EvIsDef_SatEventIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_SatEventIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_SatInfoIdx"!][!VAR "g_EvIsDef_SatInfoIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_SatInfoIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_PcMask"!][!VAR "g_EvIsDef_PcMask"="$g_ColIsDef"!][!VAR "g_EvEq2_PcMask"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_AgingAllowed"!][!VAR "g_EvIsDef_AgingAllowed"="$g_ColIsDef"!][!VAR "g_EvEq2_AgingAllowed"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_DebNvSto"!][!VAR "g_EvIsDef_DebNvSto"="$g_ColIsDef"!][!VAR "g_EvEq2_DebNvSto"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_LatchTf"!][!VAR "g_EvIsDef_LatchTf"="$g_ColIsDef"!][!VAR "g_EvEq2_LatchTf"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_FailThresh"!][!VAR "g_EvIsDef_FailThresh"="$g_ColIsDef"!][!VAR "g_EvEq2_FailThresh"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_OpCycle"!][!VAR "g_EvIsDef_OpCycle"="$g_ColIsDef"!][!VAR "g_EvEq2_OpCycle"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_DebIdx"!][!VAR "g_EvIsDef_DebIdx"="$g_ColIsDef"!][!VAR "g_EvEq2_DebIdx"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvtIndHealList"!][!VAR "g_EvIndIsDef_Heal"="$g_ColIsDef"!][!VAR "g_EvIndEq2_Heal"="$g_ColEq2"!][!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvtIndAttrList"!][!VAR "g_EvIndIsDef_Attr"="$g_ColIsDef"!][!VAR "g_EvIndEq2_Attr"="$g_ColEq2"!][!//
[!//
[!/* CSL single-value bitmask folding & boolean correlation analysis */!][!//
[!MACRO "Dem_MakeBitMaskExpr", "getterExpr", "maskConst", "maskCol", "bitVal"!][!//
  [!VAR "_tot" = "num:i(0)"!][!//
  [!VAR "_setCnt" = "num:i(0)"!][!//
  [!VAR "_uniqVal" = "''"!][!//
  [!VAR "_uniqCnt" = "num:i(0)"!][!//
  [!LOOP "text:split($maskCol, '|')"!][!//
    [!IF ". != ''"!][!//
      [!VAR "_vStr" = "."!][!//
      [!VAR "_vInt" = "num:i(0)"!][!//
      [!IF "starts-with($_vStr, '0x') or starts-with($_vStr, '0X')"!][!//
        [!VAR "_hexCore" = "substring-before(concat(substring($_vStr, 3), 'u'), 'u')"!][!//
        [!VAR "_vInt" = "num:i(num:hextoint($_hexCore))"!][!//
      [!ELSE!][!//
        [!VAR "_vInt" = "num:i(substring-before(concat($_vStr, 'u'), 'u'))"!][!//
      [!ENDIF!][!//
      [!IF "bit:and($_vInt, num:i($bitVal)) != 0"!][!//
        [!VAR "_setCnt" = "num:i($_setCnt + 1)"!][!//
        [!IF "$_uniqVal = ''"!][!//
          [!VAR "_uniqVal" = "$_vStr"!][!//
          [!VAR "_uniqCnt" = "num:i(1)"!][!//
        [!ELSEIF "$_vStr != $_uniqVal"!][!//
          [!VAR "_uniqCnt" = "num:i($_uniqCnt + 1)"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
      [!VAR "_tot" = "num:i($_tot + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!IF "$_tot > 0 and $_setCnt = $_tot"!][!//
    [!VAR "g_Ret" = "'(((TRUE)) != FALSE)'"!][!//
  [!ELSEIF "$_setCnt = 0"!][!//
    [!VAR "g_Ret" = "'(((FALSE)) != FALSE)'"!][!//
  [!ELSEIF "$_uniqCnt = 1"!][!//
    [!VAR "g_Ret" = "concat('(((boolean)(', $getterExpr, ' == ', $_uniqVal, ')) != FALSE)')"!][!//
  [!ELSE!][!//
    [!VAR "g_Ret" = "concat('((', $getterExpr, ' & ', $maskConst, ') != 0u)')"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!CALL "Dem_MakeBitMaskExpr", "getterExpr"="'Dem_Cfg_GetMaskedBitsOfDebounceTable(Index)'", "maskConst"="'DEM_CFG_DEBOUNCECONTINUOUSOFDEBOUNCETABLE_MASK'", "maskCol"="$g_DebCol_Mask", "bitVal"="8"!][!VAR "g_DebBitExpr_Cont"="$g_Ret"!][!//
[!CALL "Dem_MakeBitMaskExpr", "getterExpr"="'Dem_Cfg_GetMaskedBitsOfDebounceTable(Index)'", "maskConst"="'DEM_CFG_EVENTDEBOUNCEBEHAVIOROFDEBOUNCETABLE_MASK'", "maskCol"="$g_DebCol_Mask", "bitVal"="4"!][!VAR "g_DebBitExpr_Behav"="$g_Ret"!][!//
[!CALL "Dem_MakeBitMaskExpr", "getterExpr"="'Dem_Cfg_GetMaskedBitsOfDebounceTable(Index)'", "maskConst"="'DEM_CFG_JUMPDOWNOFDEBOUNCETABLE_MASK'", "maskCol"="$g_DebCol_Mask", "bitVal"="2"!][!VAR "g_DebBitExpr_JDown"="$g_Ret"!][!//
[!CALL "Dem_MakeBitMaskExpr", "getterExpr"="'Dem_Cfg_GetMaskedBitsOfDebounceTable(Index)'", "maskConst"="'DEM_CFG_JUMPUPOFDEBOUNCETABLE_MASK'", "maskCol"="$g_DebCol_Mask", "bitVal"="1"!][!VAR "g_DebBitExpr_JUp"="$g_Ret"!][!//
[!//
[!CALL "Dem_MakeBitMaskExpr", "getterExpr"="'Dem_Cfg_GetMaskedBitsOfEventPrecompileDataTable(Index)'", "maskConst"="'DEM_CFG_AGINGALLOWEDOFEVENTPRECOMPILEDATATABLE_MASK'", "maskCol"="$g_EvCol_PcMask", "bitVal"="4"!][!VAR "g_EvBitExpr_AgingAllowed"="$g_Ret"!][!//
[!CALL "Dem_MakeBitMaskExpr", "getterExpr"="'Dem_Cfg_GetMaskedBitsOfEventPrecompileDataTable(Index)'", "maskConst"="'DEM_CFG_DEBOUNCECOUNTERSTORAGEOFEVENTPRECOMPILEDATATABLE_MASK'", "maskCol"="$g_EvCol_PcMask", "bitVal"="2"!][!VAR "g_EvBitExpr_DebNvSto"="$g_Ret"!][!//
[!CALL "Dem_MakeBitMaskExpr", "getterExpr"="'Dem_Cfg_GetMaskedBitsOfEventPrecompileDataTable(Index)'", "maskConst"="'DEM_CFG_EVENTLATCHTFOFEVENTPRECOMPILEDATATABLE_MASK'", "maskCol"="$g_EvCol_PcMask", "bitVal"="1"!][!VAR "g_EvBitExpr_LatchTf"="$g_Ret"!][!//
[!//
[!CALL "Dem_AnalyzeConstCol", "vals"="$g_EvCol_ObdDelay"!][!//
[!IF "$g_ColIsDef = 'true'"!][!//
  [!VAR "g_EvObdDelayExpr" = "concat('(((', $g_ColEq2, ')) != FALSE)')"!][!//
[!ELSE!][!//
  [!VAR "_tVal" = "''"!][!//
  [!VAR "_tCnt" = "num:i(0)"!][!//
  [!VAR "_conflict" = "'false'"!][!//
  [!VAR "_oi" = "num:i(1)"!][!//
  [!LOOP "text:split($g_EvCol_ObdDelay, '|')"!][!//
    [!VAR "_aTh" = "text:split($g_EvCol_AgingThresh, '|')[position() = $_oi]"!][!//
    [!IF ". = 'TRUE'"!][!//
      [!IF "$_tVal = ''"!][!VAR "_tVal" = "$_aTh"!][!VAR "_tCnt" = "num:i(1)"!][!//
      [!ELSEIF "$_aTh != $_tVal"!][!VAR "_tCnt" = "num:i($_tCnt + 1)"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!VAR "_oi" = "num:i($_oi + 1)"!][!//
  [!ENDLOOP!][!//
  [!VAR "_oi" = "num:i(1)"!][!//
  [!LOOP "text:split($g_EvCol_ObdDelay, '|')"!][!//
    [!VAR "_aTh" = "text:split($g_EvCol_AgingThresh, '|')[position() = $_oi]"!][!//
    [!IF ". = 'FALSE' and $_aTh = $_tVal"!][!VAR "_conflict" = "'true'"!][!ENDIF!][!//
    [!VAR "_oi" = "num:i($_oi + 1)"!][!//
  [!ENDLOOP!][!//
  [!IF "$_tCnt = 1 and $_conflict = 'false' and $_tVal != ''"!][!//
    [!VAR "g_EvObdDelayExpr" = "concat('(((boolean)(Dem_Cfg_GetAgingCycleCounterThresholdOfEventTable(Index) == ', $_tVal, ')) != FALSE)')"!][!//
  [!ELSE!][!//
    [!VAR "g_EvObdDelayExpr" = "'((FALSE) != FALSE)'"!][!//
  [!ENDIF!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 8. NvBlock Arrays & Global Derived Constants
 * Parallel arrays: Dem_Cfg_NvBlockDataPtr[], Dem_Cfg_NvBlockDataSize[], Dem_Cfg_NvBlockId[]
 * Order: Admin -> Status -> Primary0..N-1
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_NvIdSymList" = "''"!][!//
[!VAR "g_NvNvmIdList" = "''"!][!//
[!VAR "g_NvCommentList" = "''"!][!//
[!VAR "g_NvDataPtrList" = "''"!][!//
[!VAR "g_NvDataSizeList" = "''"!][!//
[!VAR "g_NvPrimaryCount" = "num:i(0)"!][!//
[!VAR "g_NvAdminBlockIdx" = "num:i(255)"!][!//
[!VAR "g_NvStatusBlockIdx" = "num:i(255)"!][!//
[!VAR "g_NvFirstPrimaryIdx" = "num:i(255)"!][!//
[!VAR "g_NvTotalCount" = "num:i(0)"!][!//
[!//
[!SELECT "as:modconf('Dem')[1]"!][!//
[!IF "node:exists(DemGeneral/DemNvRamBlockId)"!][!//
  [!LOOP "DemGeneral/DemNvRamBlockId/*[node:exists(DemNvRamBlockIdType) and node:value(DemNvRamBlockIdType) = 'DEM_NVBLOCK_ADMIN']"!][!//
    [!IF "node:exists(DemNvRamBlockIdRef) and node:refvalid(DemNvRamBlockIdRef)"!][!//
      [!VAR "_nvmRefName" = "node:name(node:ref(DemNvRamBlockIdRef))"!][!//
      [!VAR "_nvmIdNum" = "''"!][!//
      [!IF "node:exists(node:ref(DemNvRamBlockIdRef)/NvMNvramBlockIdentifier)"!][!VAR "_nvmIdNum" = "string(num:i(node:ref(DemNvRamBlockIdRef)/NvMNvramBlockIdentifier))"!][!ENDIF!][!//
      [!VAR "g_NvAdminBlockIdx" = "$g_NvTotalCount"!][!//
      [!VAR "g_NvCommentList" = "concat($g_NvCommentList, node:when($g_NvTotalCount > 0, '|', ''), node:name(.))"!][!//
      [!VAR "g_NvIdSymList" = "concat($g_NvIdSymList, node:when($g_NvTotalCount > 0, '|', ''), 'NvMConf_NvMBlockDescriptor_', $_nvmRefName)"!][!//
      [!VAR "g_NvNvmIdList" = "concat($g_NvNvmIdList, node:when($g_NvTotalCount > 0, '|', ''), $_nvmIdNum)"!][!//
      [!VAR "g_NvDataPtrList" = "concat($g_NvDataPtrList, node:when($g_NvTotalCount > 0, '|', ''), '&Dem_Cfg_GetAdminData()')"!][!//
      [!VAR "g_NvDataSizeList" = "concat($g_NvDataSizeList, node:when($g_NvTotalCount > 0, '|', ''), 'sizeof(Dem_Cfg_GetAdminData())')"!][!//
      [!VAR "g_NvTotalCount" = "num:i($g_NvTotalCount + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!LOOP "DemGeneral/DemNvRamBlockId/*[node:exists(DemNvRamBlockIdType) and node:value(DemNvRamBlockIdType) = 'DEM_NVBLOCK_STATUS']"!][!//
    [!IF "node:exists(DemNvRamBlockIdRef) and node:refvalid(DemNvRamBlockIdRef)"!][!//
      [!VAR "_nvmRefName" = "node:name(node:ref(DemNvRamBlockIdRef))"!][!//
      [!VAR "_nvmIdNum" = "''"!][!//
      [!IF "node:exists(node:ref(DemNvRamBlockIdRef)/NvMNvramBlockIdentifier)"!][!VAR "_nvmIdNum" = "string(num:i(node:ref(DemNvRamBlockIdRef)/NvMNvramBlockIdentifier))"!][!ENDIF!][!//
      [!VAR "g_NvStatusBlockIdx" = "$g_NvTotalCount"!][!//
      [!VAR "g_NvCommentList" = "concat($g_NvCommentList, node:when($g_NvTotalCount > 0, '|', ''), node:name(.))"!][!//
      [!VAR "g_NvIdSymList" = "concat($g_NvIdSymList, node:when($g_NvTotalCount > 0, '|', ''), 'NvMConf_NvMBlockDescriptor_', $_nvmRefName)"!][!//
      [!VAR "g_NvNvmIdList" = "concat($g_NvNvmIdList, node:when($g_NvTotalCount > 0, '|', ''), $_nvmIdNum)"!][!//
      [!VAR "g_NvDataPtrList" = "concat($g_NvDataPtrList, node:when($g_NvTotalCount > 0, '|', ''), '&Dem_Cfg_GetStatusData()')"!][!//
      [!VAR "g_NvDataSizeList" = "concat($g_NvDataSizeList, node:when($g_NvTotalCount > 0, '|', ''), 'sizeof(Dem_Cfg_GetStatusData())')"!][!//
      [!VAR "g_NvTotalCount" = "num:i($g_NvTotalCount + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "g_NvFirstPrimaryIdx" = "$g_NvTotalCount"!][!//
  [!LOOP "node:order(DemGeneral/DemNvRamBlockId/*[not(node:exists(DemNvRamBlockIdType)) or (node:value(DemNvRamBlockIdType) != 'DEM_NVBLOCK_ADMIN' and node:value(DemNvRamBlockIdType) != 'DEM_NVBLOCK_STATUS')], 'num:i(DemNvRamBlockIdIndex)')"!][!//
    [!IF "node:exists(DemNvRamBlockIdRef) and node:refvalid(DemNvRamBlockIdRef)"!][!//
      [!VAR "_nvmRefName" = "node:name(node:ref(DemNvRamBlockIdRef))"!][!//
      [!VAR "_nvmIdNum" = "''"!][!//
      [!IF "node:exists(node:ref(DemNvRamBlockIdRef)/NvMNvramBlockIdentifier)"!][!VAR "_nvmIdNum" = "string(num:i(node:ref(DemNvRamBlockIdRef)/NvMNvramBlockIdentifier))"!][!ENDIF!][!//
      [!VAR "g_NvCommentList" = "concat($g_NvCommentList, node:when($g_NvTotalCount > 0, '|', ''), node:name(.))"!][!//
      [!VAR "g_NvIdSymList" = "concat($g_NvIdSymList, node:when($g_NvTotalCount > 0, '|', ''), 'NvMConf_NvMBlockDescriptor_', $_nvmRefName)"!][!//
      [!VAR "g_NvNvmIdList" = "concat($g_NvNvmIdList, node:when($g_NvTotalCount > 0, '|', ''), $_nvmIdNum)"!][!//
      [!VAR "g_NvDataPtrList" = "concat($g_NvDataPtrList, node:when($g_NvTotalCount > 0, '|', ''), '&Dem_Cfg_GetPrimaryEntry_', $g_NvPrimaryCount, '()')"!][!//
      [!VAR "g_NvDataSizeList" = "concat($g_NvDataSizeList, node:when($g_NvTotalCount > 0, '|', ''), 'sizeof(Dem_Cfg_GetPrimaryEntry_', $g_NvPrimaryCount, '())')"!][!//
      [!VAR "g_NvPrimaryCount" = "num:i($g_NvPrimaryCount + 1)"!][!//
      [!VAR "g_NvTotalCount" = "num:i($g_NvTotalCount + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!//
[!/* Derived Global Constants for Dem_Lcfg.h */!][!//
[!VAR "g_GlobalPrimaryFirst" = "num:i(0)"!][!//
[!VAR "g_GlobalPrimaryLast" = "num:i(0)"!][!//
[!VAR "g_GlobalInternalFirst" = "num:i(0)"!][!//
[!VAR "g_GlobalInternalLast" = "num:i(0)"!][!//
[!VAR "_ei" = "num:i(1)"!][!//
[!LOOP "text:split($g_EvCol_EvDest, '|')"!][!//
  [!IF "$_ei > 1"!][!//
    [!VAR "_evIdNum" = "num:i($_ei - 1)"!][!//
    [!IF ". = 'DEM_CFG_MEMORYID_PRIMARY'"!][!//
      [!IF "$g_GlobalPrimaryFirst = 0"!][!VAR "g_GlobalPrimaryFirst" = "$_evIdNum"!][!ENDIF!][!//
      [!VAR "g_GlobalPrimaryLast" = "$_evIdNum"!][!//
    [!ELSEIF ". = 'DEM_CFG_MEMORYID_INVALID'"!][!//
      [!IF "$g_GlobalInternalFirst = 0"!][!VAR "g_GlobalInternalFirst" = "$_evIdNum"!][!ENDIF!][!//
      [!VAR "g_GlobalInternalLast" = "$_evIdNum"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "_ei" = "num:i($_ei + 1)"!][!//
[!ENDLOOP!][!//
[!VAR "g_GlobalObdDcyId" = "num:i(0)"!][!//
[!VAR "g_GlobalWucId" = "num:i(0)"!][!//
[!VAR "_ci2" = "num:i(0)"!][!//
[!LOOP "text:split($g_CycleNames, '~')"!][!//
  [!IF ". != ''"!][!//
    [!CALL "Dem_MapGetVar", "map"="$g_CycleTypeMap", "key"=".", "default"="'DEM_OPCYC_OTHER'"!][!//
    [!IF "$g_Ret = 'DEM_OPCYC_OBD_DCY'"!][!VAR "g_GlobalObdDcyId" = "$_ci2"!][!ENDIF!][!//
    [!IF "$g_Ret = 'DEM_OPCYC_WARMUP'"!][!VAR "g_GlobalWucId" = "$_ci2"!][!ENDIF!][!//
    [!VAR "_ci2" = "num:i($_ci2 + 1)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_GlobalSeverityMaskNum" = "num:i(0)"!][!//
[!LOOP "text:split($g_DtcCol_Sev, '|')"!][!//
  [!IF ". = '32u' or . = '0x20u'"!][!VAR "g_GlobalSeverityMaskNum" = "num:i(bit:or($g_GlobalSeverityMaskNum, 32))"!][!//
  [!ELSEIF ". = '64u' or . = '0x40u'"!][!VAR "g_GlobalSeverityMaskNum" = "num:i(bit:or($g_GlobalSeverityMaskNum, 64))"!][!//
  [!ELSEIF ". = '128u' or . = '0x80u'"!][!VAR "g_GlobalSeverityMaskNum" = "num:i(bit:or($g_GlobalSeverityMaskNum, 128))"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "g_DtcStatusAvailabilityMaskHex" = "concat('0x', text:toupper(substring(num:inttohex(num:i($g_DtcStatusAvailabilityMask), 2), 3)), 'u')"!][!//
[!VAR "g_GlobalSeverityMaskHex" = "concat('0x', text:toupper(substring-after(num:inttohex($g_GlobalSeverityMaskNum, 2), '0x')), 'u')"!][!//
[!VAR "g_EnableCondAllCount" = "num:i($g_EnCondCount + node:when(string($g_DcmSupport) = 'true' or string($g_DcmSupport) = 'True', 1, 0))"!][!//
[!//
[!/* Compute PrimaryEntrySnapshot size = max FreezeFrame RecordSize */!][!//
[!VAR "g_PrimaryMaxSrecSize" = "node:when(num:i($g_MaxSizeFFDerived) > 0, $g_MaxSizeFFDerived, 1)"!][!//
[!VAR "g_PrimaryNumSrecs" = "node:when(num:i($g_MaxFailureThresh) > 0, 1, 1)"!][!//
[!/* Memory overflow array uint32 words: ceil((1 primary + userDefined + (maxPermanent>0?1:0)) / 32) */!][!//
[!VAR "_numMemWithOvfl" = "num:i(1 + $g_UserDefinedMemCount + node:when(num:i($g_MaxPermanent) > 0, 1, 0))"!][!//
[!VAR "g_AdminOverflowCount" = "num:i(($_numMemWithOvfl + 31) div 32)"!][!//
[!VAR "g_AdminStatusCount" = "$g_TotalEventCount"!][!//
[!//
[!/* EventEntry count = PrimaryMemSize + 1 ReadoutBuffer */!][!//
[!VAR "g_EventEntryCount" = "num:i($g_PrimaryMemSize + 1)"!][!//
[!VAR "g_MemStatusCount" = "$g_NvTotalCount"!][!//
[!VAR "g_PrimaryChronoCount" = "node:when($g_PrimaryMemSize > 0, $g_PrimaryMemSize, 1)"!][!//
[!VAR "g_TaskMs" = "num:i(round($g_TaskTime * 1000))"!][!//
[!VAR "g_DebounceLoResTicks" = "num:i(150 div $g_TaskMs)"!][!//
[!VAR "g_ReportedEventsWords" = "num:i((($g_TotalEventCount - 1) div 32) + 1)"!][!//
[!VAR "g_RequestedIndBitsWords" = "node:when($g_EvtIndCount > 0, num:i((($g_EvtIndCount - 1) div 32) + 1), 1)"!][!//
[!VAR "g_IndAttrBitFieldBlocks" = "node:when($g_IndAttrCount > 0, num:i((($g_IndAttrCount - 1) div 8) + 1), 1)"!][!//
[!VAR "g_IndAttrBitFieldBits" = "num:i($g_IndAttrBitFieldBlocks * 8)"!][!//
[!//
[!ENDNOCODE!][!//
[!ENDIF!][!//
