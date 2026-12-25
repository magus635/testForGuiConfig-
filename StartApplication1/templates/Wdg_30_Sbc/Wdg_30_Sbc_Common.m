[!NOCODE!][!//
[!/* ============================================================================
     Wdg_30_Sbc_Common.m
     Shared variables and helper macros for pure-EB generation of
     Wdg_30_Sbc_Cfg.h and Wdg_30_Sbc_Lcfg.c.
     Aligned with Vector Java generator DrvWd__coreAsr (3.03.02) and
     DrvWd_SbcWdAsr (2.02.03).
     Module-name agnostic: accesses self parameters relative to current root.
     ============================================================================ */!]

[!/* ---- API prefixes (Vector DrvWd_SbcWdAsr fixed MSN) ---- */!][!//
[!VAR "apiPrefix" = "'Wdg_30_Sbc'"!][!//
[!VAR "apiPrefixUC" = "'WDG_30_SBC'"!][!//

[!/* ---- General / platform defines (vSet with EcuC fallback) ---- */!][!//
[!VAR "dummyKind" = "'SelfAssignment'"!][!//
[!VAR "dummyKindOrigin" = "'/MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind'"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetGeneral) and string-length(string(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)) > 0"!][!//
[!VAR "dummyKind" = "node:value(as:modconf('vSet')[1]/vSetGeneral/vSetDummyStatementKind)"!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')[1]/EcucGeneral)"!][!//
[!IF "as:modconf('EcuC')[1]/EcucGeneral/DummyStatement = 'false'"!][!//
[!VAR "dummyKind" = "'None'"!][!//
[!VAR "dummyKindOrigin" = "'/MICROSAR/EcuC/EcucGeneral/DummyStatement'"!][!//
[!ELSEIF "string-length(string(as:modconf('EcuC')[1]/EcucGeneral/DummyStatementKind)) > 0"!][!//
[!VAR "dummyKind" = "node:value(as:modconf('EcuC')[1]/EcucGeneral/DummyStatementKind)"!][!//
[!VAR "dummyKindOrigin" = "'/MICROSAR/EcuC/EcucGeneral/DummyStatementKind'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//

[!VAR "atomicBitAccess" = "'STD_OFF'"!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral) and as:modconf('EcuC')[1]/EcucGeneral/AtomicBitAccessInBitfield = 'true'"!][!//
[!VAR "atomicBitAccess" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!VAR "atomicVarAccess" = "'32u'"!][!//
[!IF "node:exists(as:modconf('EcuC')[1]/EcucGeneral) and string-length(string(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)) > 0"!][!//
[!VAR "avaVal" = "node:value(as:modconf('EcuC')[1]/EcucGeneral/AtomicVariableAccess)"!][!//
[!IF "$avaVal = 'Atomic8BitAccess'"!][!//
[!VAR "atomicVarAccess" = "'8u'"!][!//
[!ELSEIF "$avaVal = 'Atomic16BitAccess'"!][!//
[!VAR "atomicVarAccess" = "'16u'"!][!//
[!ELSEIF "$avaVal = 'Atomic32BitAccess'"!][!//
[!VAR "atomicVarAccess" = "'32u'"!][!//
[!ELSEIF "$avaVal = 'Atomic64BitAccess'"!][!//
[!VAR "atomicVarAccess" = "'64u'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//

[!VAR "bitOrder" = "'LSB_to_MSB'"!][!//
[!IF "node:exists(as:modconf('vSet')[1]/vSetPlatform) and string-length(string(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder)) > 0"!][!//
[!VAR "bitOrder" = "node:value(as:modconf('vSet')[1]/vSetPlatform/vSetBitOrder)"!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')[1]/EcucGeneral) and string-length(string(as:modconf('EcuC')[1]/EcucGeneral/BitOrder)) > 0"!][!//
[!VAR "bitOrder" = "node:value(as:modconf('EcuC')[1]/EcucGeneral/BitOrder)"!][!//
[!ENDIF!][!//

[!/* ---- WdgGeneral parameters ---- */!][!//
[!VAR "maxTimeoutMs" = "num:i(0)"!][!//
[!IF "node:exists(WdgGeneral/WdgMaxTimeout)"!][!//
[!VAR "maxTimeoutMs" = "num:i(num:f(WdgGeneral/WdgMaxTimeout) * 1000.0)"!][!//
[!ENDIF!][!//

[!VAR "initialTimeoutMs" = "num:i(0)"!][!//
[!IF "node:exists(WdgGeneral/WdgInitialTimeout)"!][!//
[!VAR "initialTimeoutMs" = "num:i(num:f(WdgGeneral/WdgInitialTimeout) * 1000.0)"!][!//
[!ENDIF!][!//

[!VAR "asr3Compat" = "'STD_OFF'"!][!//
[!VAR "asr3TimeoutMs" = "num:i(0)"!][!//
[!IF "node:exists(WdgAsr3Compatibility/WdgTriggerTimeout)"!][!//
[!VAR "asr3Compat" = "'STD_ON'"!][!//
[!VAR "asr3TimeoutMs" = "num:i(num:f(WdgAsr3Compatibility/WdgTriggerTimeout) * 1000.0)"!][!//
[!ENDIF!][!//

[!VAR "userConfigFile" = "''"!][!//
[!IF "node:exists(WdgGeneral/WdgUserConfigFile)"!][!//
[!VAR "userConfigFile" = "string(WdgGeneral/WdgUserConfigFile)"!][!//
[!ENDIF!][!//

[!VAR "devErrorReport" = "'STD_OFF'"!][!//
[!IF "node:exists(WdgGeneral/WdgDevErrorDetect) and WdgGeneral/WdgDevErrorDetect = 'true'"!][!//
[!VAR "devErrorReport" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!VAR "safeBswChecks" = "'STD_OFF'"!][!//
[!IF "node:exists(WdgGeneral/WdgSafeBswChecks) and WdgGeneral/WdgSafeBswChecks = 'true'"!][!//
[!VAR "safeBswChecks" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!VAR "devErrorDetect" = "'STD_OFF'"!][!//
[!IF "$devErrorReport = 'STD_ON' or $safeBswChecks = 'STD_ON'"!][!//
[!VAR "devErrorDetect" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!VAR "disableAllowed" = "'STD_OFF'"!][!//
[!IF "node:exists(WdgGeneral/WdgDisableAllowed) and WdgGeneral/WdgDisableAllowed = 'true'"!][!//
[!VAR "disableAllowed" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!VAR "versionInfoApi" = "'STD_OFF'"!][!//
[!IF "node:exists(WdgGeneral/WdgVersionInfoApi) and WdgGeneral/WdgVersionInfoApi = 'true'"!][!//
[!VAR "versionInfoApi" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!/* ---- WdgPublishedInformation: Supported Modes ---- */!][!//
[!VAR "fastSupp" = "'false'"!][!//
[!VAR "slowSupp" = "'false'"!][!//
[!VAR "offSupp" = "'false'"!][!//
[!IF "node:exists(WdgPublishedInformation/WdgFastModeSupported)"!][!VAR "fastSupp" = "string(WdgPublishedInformation/WdgFastModeSupported)"!][!ENDIF!][!//
[!IF "node:exists(WdgPublishedInformation/WdgSlowModeSupported)"!][!VAR "slowSupp" = "string(WdgPublishedInformation/WdgSlowModeSupported)"!][!ENDIF!][!//
[!IF "node:exists(WdgPublishedInformation/WdgOffModeSupported)"!][!VAR "offSupp" = "string(WdgPublishedInformation/WdgOffModeSupported)"!][!ENDIF!][!//

[!VAR "supportedModes" = "''"!][!//
[!IF "$fastSupp = 'true' and $slowSupp = 'true' and $offSupp = 'true'"!][!//
[!VAR "supportedModes" = "concat($apiPrefixUC, '_MODES_ALL')"!][!//
[!ELSEIF "$fastSupp = 'true' and $slowSupp = 'true' and $offSupp != 'true'"!][!//
[!VAR "supportedModes" = "concat($apiPrefixUC, '_MODES_FAST_SLOW')"!][!//
[!ELSEIF "$fastSupp = 'true' and $slowSupp != 'true' and $offSupp = 'true'"!][!//
[!VAR "supportedModes" = "concat($apiPrefixUC, '_MODES_FAST_OFF')"!][!//
[!ELSEIF "$fastSupp = 'true' and $slowSupp != 'true' and $offSupp != 'true'"!][!//
[!VAR "supportedModes" = "concat($apiPrefixUC, '_MODES_FAST')"!][!//
[!ENDIF!][!//

[!/* ---- SBC module prefix & referenced watchdog peripheral ---- */!][!//
[!VAR "wdgTriggerLoc" = "''"!][!//
[!IF "node:exists(WdgGeneral/WdgTriggerLocation)"!][!//
[!VAR "wdgTriggerLoc" = "string(WdgGeneral/WdgTriggerLocation)"!][!//
[!ENDIF!][!//

[!VAR "sbcPrefix" = "'Sbc_30_Tlf35584'"!][!//
[!IF "text:contains($wdgTriggerLoc, '_Wdg_Trigger')"!][!//
[!VAR "sbcPrefix" = "substring-before($wdgTriggerLoc, '_Wdg_Trigger')"!][!//
[!ENDIF!][!//
[!VAR "sbcPrefixUC" = "text:toupper($sbcPrefix)"!][!//

[!VAR "wdgPeripheralId" = "num:i(0)"!][!//
[!VAR "hasSbcSlowMode" = "'false'"!][!//
[!IF "node:exists(WdgGeneral/WdgSbcRef) and node:refexists(WdgGeneral/WdgSbcRef)"!][!//
[!IF "node:exists(node:ref(WdgGeneral/WdgSbcRef)/SbcWatchdogPeripheralId)"!][!//
[!VAR "wdgPeripheralId" = "num:i(node:ref(WdgGeneral/WdgSbcRef)/SbcWatchdogPeripheralId)"!][!//
[!ENDIF!][!//
[!IF "node:exists(node:ref(WdgGeneral/WdgSbcRef)/SbcWatchdogPeripheralSlowMode)"!][!//
[!VAR "hasSbcSlowMode" = "'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//

[!VAR "numSettings" = "num:i(count(WdgSettingsConfig))"!][!//

[!/* ---- Helper macro: Symbol Name (AR3 vs AR4) ---- */!][!//
[!MACRO "SymName", "refPath"="", "ar4Prefix"=""!][!//
[!VAR "symNameOut" = "''"!][!//
[!IF "node:refexists($refPath)"!][!//
[!VAR "symBase" = "node:name(node:ref($refPath))"!][!//
[!ELSE!][!//
[!VAR "symBase" = "text:split(string($refPath), '/')[last()]"!][!//
[!ENDIF!][!//
[!IF "$asr3Compat = 'STD_ON'"!][!//
[!VAR "symNameOut" = "$symBase"!][!//
[!ELSE!][!//
[!VAR "symNameOut" = "concat($ar4Prefix, $symBase)"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!/* ---- Helper macro: Trigger cycle duration (ms) & timer ticks ---- */!][!//
[!MACRO "CalcWdgTiming", "freqHz"="0", "sbcRefPath"=""!][!//
[!VAR "slowMs" = "num:i(0)"!][!//
[!VAR "fastMs" = "num:i(0)"!][!//
[!VAR "slowTicks" = "num:i(0)"!][!//
[!VAR "fastTicks" = "num:i(0)"!][!//
[!VAR "freqKHz" = "num:f($freqHz) * 0.001"!][!//
[!IF "node:refexists($sbcRefPath)"!][!//
[!VAR "trigOffset" = "num:i(0)"!][!//
[!IF "node:exists(node:ref($sbcRefPath)/SbcWatchdogTriggerOffset)"!][!//
[!VAR "trigOffset" = "num:i(node:ref($sbcRefPath)/SbcWatchdogTriggerOffset)"!][!//
[!ENDIF!][!//
[!IF "node:exists(node:ref($sbcRefPath)/SbcWatchdogPeripheralSlowMode/SbcWatchdogTriggerPeriod)"!][!//
[!VAR "slowPeriod" = "num:i(node:ref($sbcRefPath)/SbcWatchdogPeripheralSlowMode/SbcWatchdogTriggerPeriod)"!][!//
[!VAR "slowMs" = "num:i(num:floor(($slowPeriod * $trigOffset) div 100))"!][!//
[!VAR "slowTicks" = "num:i(num:floor((num:f($slowPeriod) * $freqKHz * num:f($trigOffset)) div 100.0))"!][!//
[!ENDIF!][!//
[!IF "node:exists(node:ref($sbcRefPath)/SbcWatchdogPeripheralFastMode/SbcWatchdogTriggerPeriod)"!][!//
[!VAR "fastPeriod" = "num:i(node:ref($sbcRefPath)/SbcWatchdogPeripheralFastMode/SbcWatchdogTriggerPeriod)"!][!//
[!VAR "fastMs" = "num:i(num:floor(($fastPeriod * $trigOffset) div 100))"!][!//
[!VAR "fastTicks" = "num:i(num:floor((num:f($fastPeriod) * $freqKHz * num:f($trigOffset)) div 100.0))"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
