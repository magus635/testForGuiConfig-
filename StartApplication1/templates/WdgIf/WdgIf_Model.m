[!/* WdgIf_Model.m - Pure EB ECUC & cross-module model extraction matching If_Asr4IfWd 2.03.01 */!][!//
[!IF "not(var:defined('WDGIF_MODEL_M'))"!][!//
[!VAR "WDGIF_MODEL_M" = "'1'"!][!//
[!NOCODE!][!//
[!//
[!IF "not(node:exists(as:modconf('WdgIf')[1]))"!][!//
  [!ERROR "WdgIf module configuration not found!"!][!//
[!ENDIF!][!//
[!//
[!/* Store last path segment of a reference path string into $g_LastSeg */!][!//
[!MACRO "WdgIf_LastPathSeg", "pathStr"!][!//
[!VAR "g_LastSeg" = "$pathStr"!][!//
[!IF "contains($pathStr, '/')"!][!//
  [!LOOP "text:split($pathStr, '/')"!][!//
    [!IF "string(.) != ''"!][!VAR "g_LastSeg" = "string(.)"!][!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Safe map lookup on ~key::=val~ encoded string into $g_Ret */!][!//
[!MACRO "WdgIf_MapGetVar", "map", "key", "default" = "''"!][!//
[!VAR "_wmgTag" = "concat('~', $key, '::=')"!][!//
[!IF "contains($map, $_wmgTag)"!][!//
  [!VAR "_wmgAfter" = "substring-after($map, $_wmgTag)"!][!//
  [!VAR "g_Ret" = "substring-before($_wmgAfter, '~')"!][!//
[!ELSE!][!//
  [!VAR "g_Ret" = "$default"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Check Os421 OsApplicationCoreRef presence across Os configuration before SELECT WdgIf */!][!//
[!VAR "g_IsOs421" = "'false'"!][!//
[!IF "node:exists(as:modconf('Os')[1])"!][!//
  [!LOOP "as:modconf('Os')[1]/OsApplication/*"!][!//
    [!IF "node:exists(OsApplicationCoreRef)"!][!//
      [!VAR "g_IsOs421" = "'true'"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!SELECT "as:modconf('WdgIf')[1]"!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 1. General Flags (WdgIfGeneral)
 * ------------------------------------------------------------------------- */!][!//
[!IF "not(node:exists(WdgIfGeneral/WdgIfDevErrorDetect)) or node:value(WdgIfGeneral/WdgIfDevErrorDetect) = 'true'"!][!VAR "g_DevErrorDetect" = "'true'"!][!ELSE!][!VAR "g_DevErrorDetect" = "'false'"!][!ENDIF!][!//
[!IF "node:exists(WdgIfGeneral/WdgIfVersionInfoApi) and node:value(WdgIfGeneral/WdgIfVersionInfoApi) = 'true'"!][!VAR "g_VersionInfoApi" = "'true'"!][!ELSE!][!VAR "g_VersionInfoApi" = "'false'"!][!ENDIF!][!//
[!IF "node:exists(WdgIfGeneral/WdgIfUseStateCombiner) and node:value(WdgIfGeneral/WdgIfUseStateCombiner) = 'true'"!][!VAR "g_UseStateCombiner" = "'true'"!][!ELSE!][!VAR "g_UseStateCombiner" = "'false'"!][!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 2. StateCombiner Containers (WdgIfGeneralDataCollectors & CustomCreators)
 *    Note: WdgIfGeneralDataCollectors uses exists(WdgIfStateCombiner)
 *    while MemMapH uses WdgIfUseStateCombiner == true.
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_StateCombinerUsed" = "'false'"!][!//
[!VAR "g_ScUseOsSpinlock" = "'false'"!][!//
[!VAR "g_ScSpinlockExpr" = "'0u'"!][!//
[!VAR "g_ScStartUpSyncCycles" = "num:i(0)"!][!//
[!VAR "g_ScMasterAppName" = "'Invalid_Application'"!][!//
[!VAR "g_ScMasterName" = "''"!][!//
[!VAR "g_ScMasterPath" = "''"!][!//
[!VAR "g_ScSlaveNames" = "''"!][!//
[!VAR "g_ScSlaveParamMap" = "''"!][!//
[!//
[!IF "count(WdgIfStateCombiner/*) > 0"!][!//
  [!VAR "g_StateCombinerUsed" = "'true'"!][!//
  [!IF "not(node:exists(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerUseOsSpinlock)) or node:value(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerUseOsSpinlock) = 'true'"!][!//
    [!VAR "g_ScUseOsSpinlock" = "'true'"!][!//
  [!ELSE!][!//
    [!VAR "g_ScUseOsSpinlock" = "'false'"!][!//
  [!ENDIF!][!//
  [!IF "node:exists(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerOSSpinlock) and node:refvalid(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerOSSpinlock)"!][!//
    [!VAR "g_ScSpinlockExpr" = "node:name(node:ref(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerOSSpinlock))"!][!//
  [!ELSEIF "node:exists(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerOSSpinlock) and string(node:value(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerOSSpinlock)) != ''"!][!//
    [!CALL "WdgIf_LastPathSeg", "pathStr"="string(node:value(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerOSSpinlock))"!][!//
    [!VAR "g_ScSpinlockExpr" = "$g_LastSeg"!][!//
  [!ELSEIF "node:exists(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerSpinlockID)"!][!//
    [!VAR "g_ScSpinlockExpr" = "concat(num:i(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerSpinlockID), 'u')"!][!//
  [!ENDIF!][!//
  [!IF "node:exists(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerStartUpSyncCycles)"!][!//
    [!VAR "g_ScStartUpSyncCycles" = "num:i(WdgIfStateCombiner/WdgIfStateCombinerGeneral/WdgIfStateCombinerStartUpSyncCycles)"!][!//
  [!ENDIF!][!//
  [!IF "node:exists(WdgIfStateCombiner/WdgIfStateCombinerMaster)"!][!//
    [!VAR "g_ScMasterName" = "node:name(WdgIfStateCombiner/WdgIfStateCombinerMaster)"!][!//
    [!VAR "g_ScMasterPath" = "node:path(WdgIfStateCombiner/WdgIfStateCombinerMaster)"!][!//
    [!IF "node:exists(WdgIfStateCombiner/WdgIfStateCombinerMaster/WdgIfGlobalMemoryAppTaskRef) and node:refvalid(WdgIfStateCombiner/WdgIfStateCombinerMaster/WdgIfGlobalMemoryAppTaskRef)"!][!//
      [!VAR "g_ScMasterAppName" = "node:name(node:ref(WdgIfStateCombiner/WdgIfStateCombinerMaster/WdgIfGlobalMemoryAppTaskRef))"!][!//
    [!ELSEIF "node:exists(WdgIfStateCombiner/WdgIfStateCombinerMaster/WdgIfGlobalMemoryAppTaskRef) and string(node:value(WdgIfStateCombiner/WdgIfStateCombinerMaster/WdgIfGlobalMemoryAppTaskRef)) != ''"!][!//
      [!CALL "WdgIf_LastPathSeg", "pathStr"="string(node:value(WdgIfStateCombiner/WdgIfStateCombinerMaster/WdgIfGlobalMemoryAppTaskRef))"!][!//
      [!VAR "g_ScMasterAppName" = "$g_LastSeg"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!/* Collect StateCombinerSlave containers and their timing parameters keyed by shortName */!][!//
  [!LOOP "WdgIfStateCombiner/WdgIfStateCombinerSlave/*"!][!//
    [!VAR "_sn" = "node:name(.)"!][!//
    [!VAR "_rc" = "num:i(1)"!][!IF "node:exists(WdgIfStateCombinerReferenceCycle)"!][!VAR "_rc" = "num:i(WdgIfStateCombinerReferenceCycle)"!][!ENDIF!][!//
    [!VAR "_mn" = "num:i(0)"!][!IF "node:exists(WdgIfStateCombinerSlaveIncrementsMin)"!][!VAR "_mn" = "num:i(WdgIfStateCombinerSlaveIncrementsMin)"!][!ENDIF!][!//
    [!VAR "_mx" = "num:i(0)"!][!IF "node:exists(WdgIfStateCombinerSlaveIncrementsMax)"!][!VAR "_mx" = "num:i(WdgIfStateCombinerSlaveIncrementsMax)"!][!ENDIF!][!//
    [!VAR "g_ScSlaveNames" = "concat($g_ScSlaveNames, '~', $_sn, '~')"!][!//
    [!VAR "g_ScSlaveParamMap" = "concat($g_ScSlaveParamMap, '~', $_sn, '::=', $_rc, '|', $_mn, '|', $_mx, '~')"!][!//
  [!ENDLOOP!][!//
[!ENDIF!][!//
[!//
[!/* -------------------------------------------------------------------------
 * 3. Devices Collection (ECUC order for structs/includes, sorted for table)
 * ------------------------------------------------------------------------- */!][!//
[!VAR "g_IncludeFiles" = "''"!][!//
[!VAR "g_FuncStructRows" = "''"!][!//
[!//
[!LOOP "WdgIfDevice/*"!][!//
  [!IF "node:exists(WdgIfDeviceIncludeFile)"!][!//
    [!VAR "_inc" = "string(node:value(WdgIfDeviceIncludeFile))"!][!//
    [!IF "$_inc != '' and not(contains(concat('|', $g_IncludeFiles, '|'), concat('|', $_inc, '|')))"!][!//
      [!IF "$g_IncludeFiles = ''"!][!VAR "g_IncludeFiles" = "$_inc"!][!ELSE!][!VAR "g_IncludeFiles" = "concat($g_IncludeFiles, '|', $_inc)"!][!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!IF "node:exists(WdgIfDeviceSetMode) and node:exists(WdgIfDeviceSetTriggerCondition)"!][!//
    [!VAR "_sm" = "string(node:value(WdgIfDeviceSetMode))"!][!//
    [!VAR "_st" = "string(node:value(WdgIfDeviceSetTriggerCondition))"!][!//
    [!IF "$_sm != '' and $_st != ''"!][!//
      [!VAR "_dLower" = "text:tolower(node:name(.))"!][!//
      [!VAR "_tgtShort" = "''"!][!//
      [!IF "node:exists(WdgIfDriverRef) and node:refvalid(WdgIfDriverRef)"!][!//
        [!VAR "_tgtShort" = "node:name(node:ref(WdgIfDriverRef))"!][!//
      [!ELSEIF "node:exists(WdgIfDriverRef)"!][!//
        [!CALL "WdgIf_LastPathSeg", "pathStr"="string(node:value(WdgIfDriverRef))"!][!//
        [!VAR "_tgtShort" = "$g_LastSeg"!][!//
      [!ENDIF!][!//
      [!VAR "_fRow" = "concat($_dLower, '|', $_sm, '|', $_st, '|', $_tgtShort)"!][!//
      [!IF "$g_FuncStructRows = ''"!][!VAR "g_FuncStructRows" = "$_fRow"!][!ELSE!][!VAR "g_FuncStructRows" = "concat($g_FuncStructRows, ';', $_fRow)"!][!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!//
[!/* Sort WdgIfDevice ascending by WdgIfDeviceIndex */!][!//
[!VAR "g_SortedDeviceRows" = "''"!][!//
[!VAR "g_SlaveConfigRows" = "''"!][!//
[!VAR "g_NumWdgIfDevices" = "num:i(0)"!][!//
[!VAR "g_NumSlaves" = "num:i(0)"!][!//
[!VAR "g_MasterDeviceLower" = "''"!][!//
[!//
[!LOOP "node:order(WdgIfDevice/*, 'num:i(WdgIfDeviceIndex)')"!][!//
  [!VAR "_devIdx" = "num:i(WdgIfDeviceIndex)"!][!//
  [!VAR "_devLower" = "text:tolower(node:name(.))"!][!//
  [!VAR "_rawRef" = "''"!][!//
  [!VAR "_tgtShort" = "''"!][!//
  [!IF "node:exists(WdgIfDriverRef)"!][!//
    [!VAR "_rawRef" = "string(node:value(WdgIfDriverRef))"!][!//
    [!IF "node:refvalid(WdgIfDriverRef)"!][!//
      [!VAR "_tgtShort" = "node:name(node:ref(WdgIfDriverRef))"!][!//
    [!ELSE!][!//
      [!CALL "WdgIf_LastPathSeg", "pathStr"="$_rawRef"!][!//
      [!VAR "_tgtShort" = "$g_LastSeg"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "_kind" = "'DRIVER'"!][!//
  [!VAR "_sOrd" = "'0'"!][!//
  [!IF "$g_StateCombinerUsed = 'true'"!][!//
    [!IF "($_tgtShort != '' and $_tgtShort = $g_ScMasterName) or contains($_rawRef, 'WdgIfStateCombinerMaster')"!][!//
      [!VAR "_kind" = "'MASTER'"!][!//
      [!VAR "g_MasterDeviceLower" = "$_devLower"!][!//
    [!ELSEIF "($_tgtShort != '' and contains($g_ScSlaveNames, concat('~', $_tgtShort, '~'))) or contains($_rawRef, 'WdgIfStateCombinerSlave')"!][!//
      [!VAR "_kind" = "'SLAVE'"!][!//
      [!VAR "g_NumSlaves" = "num:i($g_NumSlaves + 1)"!][!//
      [!VAR "_sOrd" = "string($g_NumSlaves)"!][!//
      [!CALL "WdgIf_MapGetVar", "map"="$g_ScSlaveParamMap", "key"="$_tgtShort", "default"="'1|0|0'"!][!//
      [!VAR "_scRow" = "concat($_sOrd, '|', $g_Ret)"!][!//
      [!IF "$g_SlaveConfigRows = ''"!][!VAR "g_SlaveConfigRows" = "$_scRow"!][!ELSE!][!VAR "g_SlaveConfigRows" = "concat($g_SlaveConfigRows, ';', $_scRow)"!][!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "_dRow" = "concat($_devIdx, '|', $_devLower, '|', $_kind, '|', $_tgtShort, '|', $_sOrd)"!][!//
  [!IF "$g_SortedDeviceRows = ''"!][!VAR "g_SortedDeviceRows" = "$_dRow"!][!ELSE!][!VAR "g_SortedDeviceRows" = "concat($g_SortedDeviceRows, ';', $_dRow)"!][!ENDIF!][!//
  [!VAR "g_NumWdgIfDevices" = "num:i($g_NumWdgIfDevices + 1)"!][!//
[!ENDLOOP!][!//
[!//
[!ENDSELECT!][!//
[!ENDNOCODE!][!//
[!ENDIF!][!//
