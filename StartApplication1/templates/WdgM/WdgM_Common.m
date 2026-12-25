[!/* =========================================================================
 * WdgM_Common.m - Shared pure-EB helper macros and computed model variables
 * Mirrors Vector SysService_Asr4WdM (6.01.00) generator data collectors.
 * ========================================================================= */!][!//
[!VAR "wdgmSwMajor" = "6"!][!//
[!VAR "wdgmSwMinor" = "1"!][!//
[!VAR "wdgmSwPatch" = "0"!][!//
[!VAR "wdgmGenModName" = "text:toupper(node:name(as:modconf('WdgM')[1]))"!][!//
[!VAR "wdgmConfigSetCount" = "count(as:modconf('WdgM')[1]/WdgMConfigSet/*)"!][!//
[!VAR "wdgmIsMulticore" = "$wdgmConfigSetCount > 1"!][!//
[!VAR "wdgmUseRte" = "as:modconf('WdgM')[1]/WdgMGeneral/WdgMUseRte = 'true'"!][!//
[!VAR "wdgmStatusMechanism" = "string(as:modconf('WdgM')[1]/WdgMGeneral/WdgMStatusReportingMechanism)"!][!//
[!VAR "wdgmTimebaseSource" = "string(as:modconf('WdgM')[1]/WdgMGeneral/WdgMTimebaseSource)"!][!//
[!VAR "wdgmDemReport" = "as:modconf('WdgM')[1]/WdgMGeneral/WdgMDemReport = 'true'"!][!//
[!VAR "wdgmNotifyDetectedViolations" = "false()"!][!//
[!IF "node:exists(as:modconf('WdgM')[1]/WdgMGeneral/WdgMNotifyDetectedViolations)"!][!//
[!IF "as:modconf('WdgM')[1]/WdgMGeneral/WdgMNotifyDetectedViolations = 'true'"!][!//
[!VAR "wdgmNotifyDetectedViolations" = "true()"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "wdgmUseOsCoreId" = "false()"!][!//
[!IF "node:exists(as:modconf('WdgM')[1]/WdgMGeneral/WdgMUseOsCoreIdentification)"!][!//
[!IF "as:modconf('WdgM')[1]/WdgMGeneral/WdgMUseOsCoreIdentification = 'true'"!][!//
[!VAR "wdgmUseOsCoreId" = "true()"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!/* Counts matching WdgMCustomCreatorCfgH.java */!][!//
[!VAR "wdgmNrOfCheckpoints" = "count(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*/WdgMCheckpoint/*)"!][!//
[!VAR "wdgmNrOfEntities" = "count(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*)"!][!//
[!VAR "wdgmNrOfAllowedCallers" = "count(as:modconf('WdgM')[1]/WdgMGeneral/WdgMCallerIds/WdgMCallerId/*)"!][!//
[!VAR "wdgmNrOfGlobalTransitions" = "count(as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMExternalLogicalSupervision/WdgMExternalTransition/*)"!][!//
[!VAR "wdgmNrOfLocalTransitions" = "count(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*/WdgMInternalTransition/*)"!][!//
[!/* Switches matching WdgMGeneralDataCollectors.java & WdgMCustomCreatorCfgFeatures.java */!][!//
[!VAR "wdgmHasLocalTrans" = "$wdgmNrOfLocalTransitions > 0"!][!//
[!VAR "wdgmHasExtLogicalSup" = "false()"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMExternalLogicalSupervision"!][!//
[!IF "node:exists(WdgMExternalCheckpointInitialRef)"!][!//
[!IF "string-length(string(WdgMExternalCheckpointInitialRef)) > 0"!][!//
[!VAR "wdgmHasExtLogicalSup" = "true()"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "wdgmHasGlobalTransFeature" = "$wdgmNrOfGlobalTransitions > 0"!][!//
[!/* OS Application core ref presence (bl in WdgMCustomCreatorOsMemMapH.java) */!][!//
[!VAR "wdgmHasOsAppCoreRef" = "false()"!][!//
[!IF "node:exists(as:modconf('Os')[1])"!][!//
[!IF "count(as:modconf('Os')[1]/OsApplication/*/OsApplicationCoreRef) > 0"!][!//
[!VAR "wdgmHasOsAppCoreRef" = "true()"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!/* Build alive supervision SE-to-index map matching WdgMGeneralDataCollectors.createAliveSupervisionEntityMap():
     Format: |<seId>=<cpPath>=<aliveIdx>| sorted by seId ascending */!][!//
[!VAR "wdgmAliveSeSeen" = "'|'"!][!//
[!VAR "wdgmAliveMap" = "'|'"!][!//
[!VAR "wdgmAliveIdx" = "0"!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!VAR "_curSeId" = "num:i(WdgMSupervisedEntityId)"!][!//
[!VAR "_curSePath" = "node:path(.)"!][!//
[!VAR "_aliveCpPath" = "''"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMAliveSupervision/*"!][!//
[!IF "node:exists(WdgMAliveSupervisionCheckpointRef)"!][!//
[!IF "string-length(string(WdgMAliveSupervisionCheckpointRef)) > 0"!][!//
[!VAR "_refCp" = "node:path(node:ref(WdgMAliveSupervisionCheckpointRef))"!][!//
[!VAR "_refSe" = "node:path(node:ref(WdgMAliveSupervisionCheckpointRef)/../..)"!][!//
[!IF "$_refSe = $_curSePath"!][!//
[!VAR "_aliveCpPath" = "$_refCp"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "string-length($_aliveCpPath) > 0"!][!//
[!VAR "wdgmAliveSeSeen" = "concat($wdgmAliveSeSeen, $_curSeId, '|')"!][!//
[!VAR "wdgmAliveMap" = "concat($wdgmAliveMap, $_curSeId, '=', $_aliveCpPath, '=', num:i($wdgmAliveIdx), '|')"!][!//
[!VAR "wdgmAliveIdx" = "$wdgmAliveIdx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!/* Compute unique watchdogs and trigger mode counts per core (WDGM_MULTIPLE_TRIGGER_MODES) */!][!//
[!VAR "wdgmMultiTriggerModes" = "false()"!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_trigCount" = "count(WdgMMode/WdgMTrigger/*)"!][!//
[!VAR "_wdgSeen" = "'|'"!][!//
[!VAR "_wdgCount" = "0"!][!//
[!LOOP "WdgMMode/WdgMTrigger/*"!][!//
[!IF "node:exists(WdgMTriggerWatchdogRef)"!][!//
[!IF "string-length(string(WdgMTriggerWatchdogRef)) > 0"!][!//
[!VAR "_wdgPath" = "node:path(node:ref(WdgMTriggerWatchdogRef))"!][!//
[!IF "not(contains($_wdgSeen, concat('|', $_wdgPath, '|')))"!][!//
[!VAR "_wdgSeen" = "concat($_wdgSeen, $_wdgPath, '|')"!][!//
[!VAR "_wdgCount" = "$_wdgCount + 1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "($_wdgCount > 0) and (num:i(num:floor($_trigCount div $_wdgCount)) > 1)"!][!//
[!VAR "wdgmMultiTriggerModes" = "true()"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!/* Helper macro: format boolean as STD_ON / STD_OFF */!][!//
[!MACRO "WdgM_BoolStd", "val"!][!//
[!IF "$val"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!/* Helper macro: format boolean as TRUE / FALSE */!][!//
[!MACRO "WdgM_BoolTF", "val"!][!//
[!IF "$val"!]TRUE[!ELSE!]FALSE[!ENDIF!][!//
[!ENDMACRO!][!//
[!/* Helper macro: get MemMap define prefix matching WdgMCustomCreatorOsMemMapH.getMemMapDefinePrefix */!][!//
[!MACRO "WdgM_MemMapPrefix", "hasCoreRef", "appName", "isStart"!][!//
[!IF "$appName = 'Invalid_Application'"!][!//
[!IF "$isStart"!]WDGM_START_SEC[!ELSE!]WDGM_STOP_SEC[!ENDIF!][!//
[!ELSEIF "$hasCoreRef"!][!//
[!IF "$isStart"!]OS_START_SEC_[!"$appName"!][!ELSE!]OS_STOP_SEC_[!"$appName"!][!ENDIF!][!//
[!ELSE!][!//
[!IF "$isStart"!][!"$appName"!]_START_SEC[!ELSE!][!"$appName"!]_STOP_SEC[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!/* Helper macro: safe check for optional non-empty callback parameter */!][!//
[!MACRO "WdgM_HasNonEmptyParam", "paramName"!][!//
[!VAR "wdgmHasNonEmpty" = "false()"!][!//
[!IF "$paramName = 'WdgMGlobalStateChangeCbk'"!][!//
[!IF "node:exists(WdgMGlobalStateChangeCbk)"!][!//
[!IF "string-length(normalize-space(string(WdgMGlobalStateChangeCbk))) > 0"!][!//
[!VAR "wdgmHasNonEmpty" = "true()"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ELSEIF "$paramName = 'WdgMLocalStateChangeCbk'"!][!//
[!IF "node:exists(WdgMLocalStateChangeCbk)"!][!//
[!IF "string-length(normalize-space(string(WdgMLocalStateChangeCbk))) > 0"!][!//
[!VAR "wdgmHasNonEmpty" = "true()"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!/* Helper macro: check if a WdgMConfigSet core has at least one RTE status notification function
     Sets caller variable "wdgmCoreNeedNotifFile" to true/false. */!][!//
[!MACRO "WdgM_CheckCoreNotification", "cfgSetPath"!][!//
[!VAR "wdgmCoreNeedNotifFile" = "false()"!][!//
[!IF "($wdgmStatusMechanism = 'WDGM_USE_MODE_SWITCH_PORTS') or ($wdgmStatusMechanism = 'WDGM_USE_NOTIFICATIONS')"!][!//
[!IF "$wdgmUseRte"!][!//
[!SELECT "node:ref($cfgSetPath)/WdgMMode"!][!//
[!CALL "WdgM_HasNonEmptyParam", "paramName"="'WdgMGlobalStateChangeCbk'"!][!//
[!IF "$wdgmHasNonEmpty"!][!ELSE!][!IF "WdgMReportStatusViaRte = 'true'"!][!//
[!VAR "wdgmCoreNeedNotifFile" = "true()"!][!//
[!ENDIF!][!ENDIF!][!//
[!LOOP "WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef)"!][!//
[!IF "string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0"!][!//
[!SELECT "node:ref(WdgMLocalStatusSupervisedEntityRef)"!][!//
[!CALL "WdgM_HasNonEmptyParam", "paramName"="'WdgMLocalStateChangeCbk'"!][!//
[!IF "$wdgmHasNonEmpty"!][!ELSE!][!IF "WdgMReportStatusViaRte = 'true'"!][!//
[!VAR "wdgmCoreNeedNotifFile" = "true()"!][!//
[!ENDIF!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!/* Helper macro: compute core unique watchdog count and trigger modes per watchdog
     Sets caller variables "wdgmCoreWdgCount" and "wdgmCoreTrigCount" and "wdgmCoreTrigModeCount". */!][!//
[!MACRO "WdgM_CalcCoreWatchdogs", "modePath"!][!//
[!VAR "wdgmCoreWdgCount" = "0"!][!//
[!VAR "wdgmCoreTrigCount" = "0"!][!//
[!VAR "wdgmCoreTrigModeCount" = "0"!][!//
[!VAR "_seenW" = "'|'"!][!//
[!SELECT "node:ref($modePath)"!][!//
[!VAR "wdgmCoreTrigCount" = "count(WdgMTrigger/*)"!][!//
[!LOOP "WdgMTrigger/*"!][!//
[!IF "node:exists(WdgMTriggerWatchdogRef)"!][!//
[!IF "string-length(string(WdgMTriggerWatchdogRef)) > 0"!][!//
[!VAR "_wp" = "node:path(node:ref(WdgMTriggerWatchdogRef))"!][!//
[!IF "not(contains($_seenW, concat('|', $_wp, '|')))"!][!//
[!VAR "_seenW" = "concat($_seenW, $_wp, '|')"!][!//
[!VAR "wdgmCoreWdgCount" = "$wdgmCoreWdgCount + 1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!IF "$wdgmCoreWdgCount > 0"!][!//
[!VAR "wdgmCoreTrigModeCount" = "num:i(num:floor($wdgmCoreTrigCount div $wdgmCoreWdgCount))"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!/* Helper macro: compute WdgMConfigChecksum matching WdgMCustomCreatorCfgC.calculateSumForChecksum() */!][!//
[!MACRO "WdgM_CalcCoreChecksum", "modePath", "coreIdVal"!][!//
[!VAR "wdgmChecksum" = "0"!][!//
[!VAR "_cpIdx" = "0"!][!//
[!VAR "_seIdx" = "0"!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!SELECT "node:ref($modePath)"!][!//
[!LOOP "WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef)"!][!//
[!IF "string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
[!VAR "_seIdVal" = "num:i(WdgMSupervisedEntityId)"!][!//
[!IF "($_seIdx mod 2) = 0"!][!//
[!VAR "wdgmChecksum" = "$wdgmChecksum + ($_seIdVal * 2)"!][!//
[!ELSE!][!//
[!VAR "wdgmChecksum" = "$wdgmChecksum + $_seIdVal"!][!//
[!ENDIF!][!//
[!LOOP "node:order(WdgMCheckpoint/*, 'num:i(WdgMCheckpointId)')"!][!//
[!VAR "_cpIdVal" = "num:i(WdgMCheckpointId)"!][!//
[!IF "($_cpIdx mod 2) = 0"!][!//
[!VAR "wdgmChecksum" = "$wdgmChecksum + ($_cpIdVal * 2)"!][!//
[!ELSE!][!//
[!VAR "wdgmChecksum" = "$wdgmChecksum + $_cpIdVal"!][!//
[!ENDIF!][!//
[!VAR "_cpIdx" = "$_cpIdx + 1"!][!//
[!ENDLOOP!][!//
[!VAR "_seIdx" = "$_seIdx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "wdgmChecksum" = "num:i($wdgmChecksum + (2 * $wdgmSwMajor) + $wdgmSwMinor + num:i($coreIdVal))"!][!//
[!ENDMACRO!][!//
[!/* Helper macro: lookup alive supervision index & checkpoint shortname for a given SE id
     Sets "wdgmAliveFound", "wdgmAliveFoundIdx", "wdgmAliveFoundCpName" */!][!//
[!MACRO "WdgM_GetAliveForSe", "seIdVal"!][!//
[!VAR "wdgmAliveFound" = "false()"!][!//
[!VAR "wdgmAliveFoundIdx" = "0"!][!//
[!VAR "wdgmAliveFoundCpPath" = "''"!][!//
[!VAR "wdgmAliveFoundCpName" = "''"!][!//
[!VAR "_key" = "concat('|', num:i($seIdVal), '=')"!][!//
[!IF "contains($wdgmAliveMap, $_key)"!][!//
[!VAR "_rest" = "substring-after($wdgmAliveMap, $_key)"!][!//
[!VAR "_entry" = "substring-before($_rest, '|')"!][!//
[!VAR "wdgmAliveFoundCpPath" = "substring-before($_entry, '=')"!][!//
[!VAR "wdgmAliveFoundIdx" = "num:i(substring-after($_entry, '='))"!][!//
[!VAR "wdgmAliveFoundCpName" = "node:name(node:ref($wdgmAliveFoundCpPath))"!][!//
[!VAR "wdgmAliveFound" = "true()"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
