[!NOCODE!][!//
[!/* ============================================================================
     Sbc_30_Tlf35584_Common.m
     Shared variables and TLF35584 register encoding macros for pure-EB
     generation of Sbc_30_Tlf35584_Cfg.h and Sbc_30_Tlf35584_Lcfg.c.
     Aligned with Vector Java generator DrvSbc__baseAsr / DrvSbc_Tlf35584Asr
     (Version 1.06.00).
     ============================================================================ */!]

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

[!/* ---- SbcPublicCfg switches ---- */!][!//
[!VAR "singleInstanceApi" = "'STD_ON'"!][!//
[!IF "node:exists(SbcPublicCfg/SbcSingleInstanceApi) and SbcPublicCfg/SbcSingleInstanceApi = 'false'"!][!//
[!VAR "singleInstanceApi" = "'STD_OFF'"!][!//
[!ENDIF!][!//

[!VAR "devErrorReport" = "'STD_ON'"!][!//
[!IF "node:exists(SbcPublicCfg/SbcDevErrorDetect) and SbcPublicCfg/SbcDevErrorDetect = 'false'"!][!//
[!VAR "devErrorReport" = "'STD_OFF'"!][!//
[!ENDIF!][!//

[!VAR "safeBswChecks" = "'STD_OFF'"!][!//
[!IF "node:exists(SbcPublicCfg/SbcSafeBswChecks) and SbcPublicCfg/SbcSafeBswChecks = 'true'"!][!//
[!VAR "safeBswChecks" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!VAR "devErrorDetect" = "'STD_OFF'"!][!//
[!IF "$devErrorReport = 'STD_ON' or $safeBswChecks = 'STD_ON'"!][!//
[!VAR "devErrorDetect" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!VAR "versionInfoApi" = "'STD_OFF'"!][!//
[!IF "node:exists(SbcPublicCfg/SbcGetVersionInfo) and SbcPublicCfg/SbcGetVersionInfo = 'true'"!][!//
[!VAR "versionInfoApi" = "'STD_ON'"!][!//
[!ENDIF!][!//

[!VAR "parityBitCalc" = "'STD_ON'"!][!//
[!IF "node:exists(SbcPublicCfg/SbcParityBitCalculation) and SbcPublicCfg/SbcParityBitCalculation = 'false'"!][!//
[!VAR "parityBitCalc" = "'STD_OFF'"!][!//
[!ENDIF!][!//

[!VAR "userConfigFile" = "''"!][!//
[!IF "node:exists(SbcPublicCfg/SbcUserConfigFile)"!][!//
[!VAR "userConfigFile" = "string(SbcPublicCfg/SbcUserConfigFile)"!][!//
[!ENDIF!][!//

[!/* ---- Helper macros for formatting & register calculation ---- */!][!//
[!MACRO "FmtHex", "val"="0", "width"="2"!][!//
[!VAR "hexRaw" = "text:toupper(substring-after(num:inttohex(num:i($val), num:i($width)), '0x'))"!][!//
[!VAR "hexOut" = "concat('0x', $hexRaw, 'u')"!][!//
[!ENDMACRO!][!//

[!MACRO "Pow2", "exp"="0"!][!//
[!VAR "pow2Out" = "num:i(1)"!][!//
[!VAR "expN" = "num:i($exp)"!][!//
[!IF "$expN > 0"!][!//
[!FOR "bi" = "num:i(1)" TO "$expN"!][!//
[!VAR "pow2Out" = "num:i($pow2Out * 2)"!][!//
[!ENDFOR!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "CsTypeForMax", "maxVal"="0"!][!//
[!VAR "mv" = "num:i($maxVal)"!][!//
[!IF "$mv <= 255"!][!//
[!VAR "csTypeOut" = "'uint8'"!][!//
[!ELSEIF "$mv <= 65535"!][!//
[!VAR "csTypeOut" = "'uint16'"!][!//
[!ELSE!][!//
[!VAR "csTypeOut" = "'uint32'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "CalcSyspcfg1"!][!//
[!VAR "regSyspcfg1" = "num:i(0)"!][!//
[!IF "node:exists(SbcInitConfig/SbcSafeState2Delay)"!][!//
[!VAR "ss2" = "string(SbcInitConfig/SbcSafeState2Delay)"!][!//
[!IF "$ss2 = 'SS2DEL_10MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 32)"!][!//
[!ELSEIF "$ss2 = 'SS2DEL_50MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 64)"!][!//
[!ELSEIF "$ss2 = 'SS2DEL_100MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 96)"!][!//
[!ELSEIF "$ss2 = 'SS2DEL_250MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 128)"!][!//
[!ELSEIF "$ss2 = 'SS2DEL_1250MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 160)"!][!//
[!ELSEIF "$ss2 = 'SS2DEL_2500MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 192)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcInitConfig/SbcErrPinMonitorInSleep) and SbcInitConfig/SbcErrPinMonitorInSleep = 'true'"!][!//
[!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 16)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcInitConfig/SbcErrPinMonitor) and SbcInitConfig/SbcErrPinMonitor = 'true'"!][!//
[!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 8)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcInitConfig/SbcErrPinMonitorRecovery) and SbcInitConfig/SbcErrPinMonitorRecovery = 'true'"!][!//
[!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 4)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcInitConfig/SbcErrPinRecoveryTime)"!][!//
[!VAR "errec" = "string(SbcInitConfig/SbcErrPinRecoveryTime)"!][!//
[!IF "$errec = 'ERREC_2_5MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 1)"!][!//
[!ELSEIF "$errec = 'ERREC_5MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 2)"!][!//
[!ELSEIF "$errec = 'ERREC_10MS'"!][!VAR "regSyspcfg1" = "num:i($regSyspcfg1 + 3)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "CalcSupplySyspcfg0"!][!//
[!VAR "regSyspcfg0" = "num:i(0)"!][!//
[!IF "node:exists(SbcEnableLDO_Stby) and SbcEnableLDO_Stby = 'true'"!][!//
[!VAR "regSyspcfg0" = "num:i($regSyspcfg0 + 1)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcDisableOffset) and SbcDisableOffset = 'true'"!][!//
[!VAR "regSyspcfg0" = "num:i($regSyspcfg0 + 128)"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "CalcSupplyDevctrl"!][!//
[!VAR "regDevctrl" = "num:i(0)"!][!//
[!IF "node:exists(SbcEnableVoltRef) and SbcEnableVoltRef = 'true'"!][!//
[!VAR "regDevctrl" = "num:i($regDevctrl + 8)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcEnableLDO_Com) and SbcEnableLDO_Com = 'true'"!][!//
[!VAR "regDevctrl" = "num:i($regDevctrl + 32)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcEnableTracker1) and SbcEnableTracker1 = 'true'"!][!//
[!VAR "regDevctrl" = "num:i($regDevctrl + 64)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcEnableTracker2) and SbcEnableTracker2 = 'true'"!][!//
[!VAR "regDevctrl" = "num:i($regDevctrl + 128)"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "CalcWdgRegs", "devHasDio"="'false'"!][!//
[!VAR "regWdcfg0" = "num:i(0)"!][!//
[!VAR "regWdcfg1" = "num:i(0)"!][!//
[!VAR "regFwdFast" = "num:i(0)"!][!//
[!VAR "regFwdSlow" = "num:i(0)"!][!//
[!VAR "regWwd0Fast" = "num:i(0)"!][!//
[!VAR "regWwd0Slow" = "num:i(0)"!][!//
[!VAR "regWwd1Fast" = "num:i(0)"!][!//
[!VAR "regWwd1Slow" = "num:i(0)"!][!//
[!VAR "wdgInitModeStr" = "'SBC_WDG_MODE_FAST'"!][!//
[!IF "node:exists(SbcWatchdogPeripheralCycleTime) and SbcWatchdogPeripheralCycleTime = 'WDCYC_1MS'"!][!//
[!VAR "regWdcfg0" = "num:i($regWdcfg0 + 1)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcWatchdogPeripheralType) and SbcWatchdogPeripheralType = 'FWD'"!][!//
[!VAR "regWdcfg0" = "num:i($regWdcfg0 + 4)"!][!//
[!IF "node:exists(SbcWatchdogErrorThreshold)"!][!//
[!VAR "regWdcfg1" = "num:i(SbcWatchdogErrorThreshold)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcWatchdogPeripheralFastMode/SbcFwdHeartbeatTimerPeriod)"!][!//
[!VAR "regFwdFast" = "num:i(SbcWatchdogPeripheralFastMode/SbcFwdHeartbeatTimerPeriod)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcWatchdogPeripheralSlowMode/SbcFwdHeartbeatTimerPeriod)"!][!//
[!VAR "regFwdSlow" = "num:i(SbcWatchdogPeripheralSlowMode/SbcFwdHeartbeatTimerPeriod)"!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!IF "$devHasDio = 'false'"!][!//
[!VAR "regWdcfg0" = "num:i($regWdcfg0 + 2)"!][!//
[!ENDIF!][!//
[!VAR "regWdcfg0" = "num:i($regWdcfg0 + 8)"!][!//
[!IF "node:exists(SbcWatchdogErrorThreshold)"!][!//
[!VAR "regWdcfg0" = "num:i($regWdcfg0 + num:i(SbcWatchdogErrorThreshold) * 16)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcWatchdogPeripheralFastMode/SbcWwdClosedWindow)"!][!//
[!VAR "regWwd0Fast" = "num:i(SbcWatchdogPeripheralFastMode/SbcWwdClosedWindow)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcWatchdogPeripheralSlowMode/SbcWwdClosedWindow)"!][!//
[!VAR "regWwd0Slow" = "num:i(SbcWatchdogPeripheralSlowMode/SbcWwdClosedWindow)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcWatchdogPeripheralFastMode/SbcWwdOpenWindow)"!][!//
[!VAR "regWwd1Fast" = "num:i(SbcWatchdogPeripheralFastMode/SbcWwdOpenWindow)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcWatchdogPeripheralSlowMode/SbcWwdOpenWindow)"!][!//
[!VAR "regWwd1Slow" = "num:i(SbcWatchdogPeripheralSlowMode/SbcWwdOpenWindow)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcWatchdogInitialMode)"!][!//
[!VAR "im" = "string(SbcWatchdogInitialMode)"!][!//
[!IF "$im = 'WDGIF_OFF_MODE'"!][!VAR "wdgInitModeStr" = "'SBC_WDG_MODE_OFF'"!][!//
[!ELSEIF "$im = 'WDGIF_SLOW_MODE'"!][!VAR "wdgInitModeStr" = "'SBC_WDG_MODE_SLOW'"!][!//
[!ELSE!][!VAR "wdgInitModeStr" = "'SBC_WDG_MODE_FAST'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "CalcCanTrcvDataRateReg", "baud"="500"!][!//
[!VAR "bval" = "num:i($baud)"!][!//
[!VAR "dataRateReg" = "num:i(0)"!][!//
[!IF "$bval = 50"!][!VAR "dataRateReg" = "num:i(0)"!][!//
[!ELSEIF "$bval = 100"!][!VAR "dataRateReg" = "num:i(1)"!][!//
[!ELSEIF "$bval = 125"!][!VAR "dataRateReg" = "num:i(2)"!][!//
[!ELSEIF "$bval = 250"!][!VAR "dataRateReg" = "num:i(3)"!][!//
[!ELSEIF "$bval = 500"!][!VAR "dataRateReg" = "num:i(5)"!][!//
[!ELSEIF "$bval = 1000"!][!VAR "dataRateReg" = "num:i(7)"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!/* ---- Aggregate device / peripheral / access metadata ---- */!][!//
[!VAR "numDevices" = "num:i(count(SbcDevice/*))"!][!//
[!VAR "maxCanTrcv" = "num:i(0)"!][!//
[!VAR "maxLinTrcv" = "num:i(0)"!][!//
[!VAR "maxWdg" = "num:i(0)"!][!//
[!VAR "totalCanTrcv" = "num:i(0)"!][!//
[!VAR "totalLinTrcv" = "num:i(0)"!][!//
[!VAR "totalWdg" = "num:i(0)"!][!//
[!VAR "totalCanTrcvPn" = "num:i(0)"!][!//
[!VAR "hasPorWakeup" = "'false'"!][!//
[!VAR "useSpi" = "'false'"!][!//
[!VAR "useDio" = "'false'"!][!//
[!VAR "useI2c" = "'false'"!][!//
[!VAR "hasFwdWdg" = "'false'"!][!//
[!VAR "hasWwdWdg" = "'false'"!][!//
[!VAR "maxCtrlLoop" = "num:i(0)"!][!//
[!VAR "maxWaitLoop" = "num:i(0)"!][!//
[!VAR "maxWuSrcPor" = "num:i(0)"!][!//
[!VAR "maxSpiChlId" = "num:i(0)"!][!//
[!VAR "maxSpiSeqId" = "num:i(0)"!][!//
[!VAR "maxPnBaud" = "num:i(0)"!][!//
[!VAR "maxPnId" = "num:i(0)"!][!//
[!VAR "maxPnMask" = "num:i(0)"!][!//
[!VAR "maxPnDlc" = "num:i(0)"!][!//
[!VAR "spiChlNames" = "'|'"!][!//
[!VAR "spiSeqNames" = "'|'"!][!//
[!VAR "dioChlNames" = "'|'"!][!//

[!LOOP "SbcDevice/*"!][!//
[!VAR "nCan" = "num:i(count(SbcCanTrcvPeripheral/*))"!][!//
[!VAR "nLin" = "num:i(count(SbcLinTrcvPeripheral/*))"!][!//
[!VAR "nWdg" = "num:i(count(SbcWatchdogPeripheral/*))"!][!//
[!VAR "totalCanTrcv" = "num:i($totalCanTrcv + $nCan)"!][!//
[!VAR "totalLinTrcv" = "num:i($totalLinTrcv + $nLin)"!][!//
[!VAR "totalWdg" = "num:i($totalWdg + $nWdg)"!][!//
[!IF "$nCan > $maxCanTrcv"!][!VAR "maxCanTrcv" = "$nCan"!][!ENDIF!][!//
[!IF "$nLin > $maxLinTrcv"!][!VAR "maxLinTrcv" = "$nLin"!][!ENDIF!][!//
[!IF "$nWdg > $maxWdg"!][!VAR "maxWdg" = "$nWdg"!][!ENDIF!][!//
[!IF "node:exists(SbcCtrlLoopMaxCycles) and num:i(SbcCtrlLoopMaxCycles) > $maxCtrlLoop"!][!//
[!VAR "maxCtrlLoop" = "num:i(SbcCtrlLoopMaxCycles)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcPorWakeupSourceRef) and node:refvalid(SbcPorWakeupSourceRef) = 'true'"!][!//
[!VAR "hasPorWakeup" = "'true'"!][!//
[!VAR "wuId" = "num:i(node:ref(SbcPorWakeupSourceRef)/EcuMWakeupSourceId)"!][!//
[!CALL "Pow2", "exp"="$wuId"!][!//
[!IF "$pow2Out > $maxWuSrcPor"!][!VAR "maxWuSrcPor" = "$pow2Out"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcDeviceAccess/SbcDeviceAccessInterface/SbcSpiAccess)"!][!//
[!VAR "useSpi" = "'true'"!][!//
[!LOOP "SbcDeviceAccess/SbcDeviceAccessInterface/SbcSpiAccess/SbcSpiChannel/*"!][!//
[!VAR "cn" = "string(@name)"!][!//
[!IF "not(contains($spiChlNames, concat('|', $cn, '|')))"!][!//
[!VAR "spiChlNames" = "concat($spiChlNames, $cn, '|')"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcSpiChannelRef) and node:refvalid(SbcSpiChannelRef) = 'true'"!][!//
[!VAR "cid" = "num:i(node:ref(SbcSpiChannelRef)/SpiChannelId)"!][!//
[!IF "$cid > $maxSpiChlId"!][!VAR "maxSpiChlId" = "$cid"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "SbcDeviceAccess/SbcDeviceAccessInterface/SbcSpiAccess/SbcSpiSequence/*"!][!//
[!VAR "sn" = "string(@name)"!][!//
[!IF "not(contains($spiSeqNames, concat('|', $sn, '|')))"!][!//
[!VAR "spiSeqNames" = "concat($spiSeqNames, $sn, '|')"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcSpiSequenceRef) and node:refvalid(SbcSpiSequenceRef) = 'true'"!][!//
[!VAR "sid" = "num:i(node:ref(SbcSpiSequenceRef)/SpiSequenceId)"!][!//
[!IF "$sid > $maxSpiSeqId"!][!VAR "maxSpiSeqId" = "$sid"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcDeviceAccess/SbcDioAccess)"!][!//
[!VAR "useDio" = "'true'"!][!//
[!IF "node:exists(SbcDeviceAccess/SbcDioAccess/SbcWaitLoopCycles) and num:i(SbcDeviceAccess/SbcDioAccess/SbcWaitLoopCycles) > $maxWaitLoop"!][!//
[!VAR "maxWaitLoop" = "num:i(SbcDeviceAccess/SbcDioAccess/SbcWaitLoopCycles)"!][!//
[!ENDIF!][!//
[!LOOP "SbcDeviceAccess/SbcDioAccess/SbcDioChannel/*"!][!//
[!VAR "dn" = "string(@name)"!][!//
[!IF "not(contains($dioChlNames, concat('|', $dn, '|')))"!][!//
[!VAR "dioChlNames" = "concat($dioChlNames, $dn, '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcDeviceAccess/SbcDeviceAccessInterface/SbcI2cAccess)"!][!//
[!VAR "useI2c" = "'true'"!][!//
[!ENDIF!][!//
[!LOOP "SbcWatchdogPeripheral/*"!][!//
[!IF "node:exists(SbcWatchdogPeripheralType) and SbcWatchdogPeripheralType = 'FWD'"!][!//
[!VAR "hasFwdWdg" = "'true'"!][!//
[!ELSE!][!//
[!VAR "hasWwdWdg" = "'true'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "SbcCanTrcvPeripheral/*"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork)"!][!//
[!VAR "totalCanTrcvPn" = "num:i($totalCanTrcvPn + 1)"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvBaudRate) and num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvBaudRate) > $maxPnBaud"!][!//
[!VAR "maxPnBaud" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvBaudRate)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanId) and num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanId) > $maxPnId"!][!//
[!VAR "maxPnId" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanId)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanIdMask) and num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanIdMask) > $maxPnMask"!][!//
[!VAR "maxPnMask" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanIdMask)"!][!//
[!ENDIF!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameDlc) and num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameDlc) > $maxPnDlc"!][!//
[!VAR "maxPnDlc" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameDlc)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!/* ---- Connection interface string ---- */!][!//
[!VAR "connIf" = "'SPI'"!][!//
[!IF "$useI2c = 'true' and $useSpi = 'false'"!][!//
[!VAR "connIf" = "'I2C'"!][!//
[!ENDIF!][!//

[!/* ---- CSL auto-sized integer types ---- */!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxCtrlLoop"!][!VAR "ctrlLoopType" = "$csTypeOut"!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxWaitLoop"!][!VAR "waitLoopType" = "$csTypeOut"!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxWuSrcPor"!][!VAR "wuSrcPorType" = "$csTypeOut"!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxSpiChlId"!][!VAR "spiChlType" = "$csTypeOut"!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxSpiSeqId"!][!VAR "spiSeqType" = "$csTypeOut"!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxPnBaud"!][!VAR "pnBaudType" = "$csTypeOut"!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxPnId"!][!VAR "pnIdType" = "$csTypeOut"!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxPnMask"!][!VAR "pnMaskType" = "$csTypeOut"!][!//
[!CALL "CsTypeForMax", "maxVal"="$maxPnDlc"!][!VAR "pnDlcType" = "$csTypeOut"!][!//

[!VAR "wuSrcPorWidth" = "num:i(2)"!][!//
[!IF "$wuSrcPorType = 'uint16'"!][!VAR "wuSrcPorWidth" = "num:i(4)"!][!//
[!ELSEIF "$wuSrcPorType = 'uint32'"!][!VAR "wuSrcPorWidth" = "num:i(8)"!][!ENDIF!][!//

[!VAR "pnIdWidth" = "num:i(2)"!][!//
[!IF "$pnIdType = 'uint16'"!][!VAR "pnIdWidth" = "num:i(4)"!][!//
[!ELSEIF "$pnIdType = 'uint32'"!][!VAR "pnIdWidth" = "num:i(8)"!][!ENDIF!][!//

[!VAR "pnMaskWidth" = "num:i(2)"!][!//
[!IF "$pnMaskType = 'uint16'"!][!VAR "pnMaskWidth" = "num:i(4)"!][!//
[!ELSEIF "$pnMaskType = 'uint32'"!][!VAR "pnMaskWidth" = "num:i(8)"!][!ENDIF!][!//

[!VAR "pnDlcWidth" = "num:i(2)"!][!//
[!IF "$pnDlcType = 'uint16'"!][!VAR "pnDlcWidth" = "num:i(4)"!][!//
[!ELSEIF "$pnDlcType = 'uint32'"!][!VAR "pnDlcWidth" = "num:i(8)"!][!ENDIF!][!//

[!VAR "totalCanTrcvPnData" = "num:i($totalCanTrcvPn * 8)"!][!//
[!VAR "hasCanTrcv" = "'false'"!][!//
[!IF "$totalCanTrcv > 0"!][!VAR "hasCanTrcv" = "'true'"!][!ENDIF!][!//
[!VAR "hasCanTrcvPn" = "'false'"!][!//
[!IF "$totalCanTrcvPn > 0"!][!VAR "hasCanTrcvPn" = "'true'"!][!ENDIF!][!//
[!VAR "hasWdg" = "'false'"!][!//
[!IF "$totalWdg > 0"!][!VAR "hasWdg" = "'true'"!][!ENDIF!][!//
[!VAR "hasSpiChl" = "'false'"!][!//
[!IF "$useSpi = 'true' and string-length($spiChlNames) > 1"!][!VAR "hasSpiChl" = "'true'"!][!ENDIF!][!//
[!VAR "hasSpiSeq" = "'false'"!][!//
[!IF "$useSpi = 'true' and string-length($spiSeqNames) > 1"!][!VAR "hasSpiSeq" = "'true'"!][!ENDIF!][!//
[!VAR "hasDioChl" = "'false'"!][!//
[!IF "$useDio = 'true' and string-length($dioChlNames) > 1"!][!VAR "hasDioChl" = "'true'"!][!ENDIF!][!//

[!/* ---- Convenience STD_ON / STD_OFF switch strings ---- */!][!//
[!VAR "swPorNotification" = "'STD_OFF'"!][!//
[!IF "$hasPorWakeup = 'true'"!][!VAR "swPorNotification" = "'STD_ON'"!][!ENDIF!][!//
[!VAR "swCanTrcv" = "'STD_OFF'"!][!//
[!IF "$hasCanTrcv = 'true'"!][!VAR "swCanTrcv" = "'STD_ON'"!][!ENDIF!][!//
[!VAR "swCanTrcvPn" = "'STD_OFF'"!][!//
[!IF "$hasCanTrcvPn = 'true'"!][!VAR "swCanTrcvPn" = "'STD_ON'"!][!ENDIF!][!//
[!VAR "swWdg" = "'STD_OFF'"!][!//
[!IF "$hasWdg = 'true'"!][!VAR "swWdg" = "'STD_ON'"!][!ENDIF!][!//
[!VAR "swFwdWdg" = "'STD_OFF'"!][!//
[!IF "$hasFwdWdg = 'true'"!][!VAR "swFwdWdg" = "'STD_ON'"!][!ENDIF!][!//
[!VAR "swWwdWdg" = "'STD_OFF'"!][!//
[!IF "$hasWwdWdg = 'true'"!][!VAR "swWwdWdg" = "'STD_ON'"!][!ENDIF!][!//
[!VAR "swWaitLoop" = "'STD_OFF'"!][!//
[!IF "$useDio = 'true'"!][!VAR "swWaitLoop" = "'STD_ON'"!][!ENDIF!][!//
[!ENDNOCODE!][!//
