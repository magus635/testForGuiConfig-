[!NOCODE!][!//
[!VAR "levelList" = "'|'"!][!//
[!VAR "disableLevel" = "255"!][!//
[!LOOP "as:modconf('Os')/OsIsr/*[OsIsrCategory='CATEGORY_2']"!][!//
[!VAR "level" = "num:i(OsIsrInterruptPriority)"!][!//
[!IF "not(contains($levelList,concat('|',$level,'|')))"!][!VAR "levelList" = "concat($levelList,$level,'|')"!][!ENDIF!][!//
[!IF "$level<$disableLevel"!][!VAR "disableLevel" = "$level"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "numLevels" = "num:i(count(text:split($levelList,'|')))"!][!//

[!MACRO "Interrupt"!][!NOCODE!][!//
[!CALL "Object"!][!//
[!VAR "entry" = "$name"!][!//
[!IF "node:exists(OsIsrSpecialFunctionName)"!][!VAR "entry" = "OsIsrSpecialFunctionName"!][!ENDIF!][!//
[!VAR "source" = "num:i(OsIsrInterruptSource)"!][!//
[!VAR "level" = "num:i(OsIsrInterruptPriority)"!][!//
[!VAR "xsig" = "count(OsIsrXSignalReceiver/*)>0"!][!//
[!VAR "timer" = "$entry='Os_TimerPfrtIsr' or $entry='Os_TimerHrtIsr' or $entry='Os_TimerPitIsr'"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "IsrRef"!][!//
[!CALL "Interrupt"!][!//
[!IF "$timer='true'"!][!//
  OS_TIMER_CASTCONFIG_TIMERISR_2_ISR(OsCfg_Isr_[!"$name"!]),
[!ELSEIF "$xsig='true'"!][!//
  OS_XSIGNAL_CASTCONFIG_XSIGNALISR_2_ISR(OsCfg_Isr_[!"$name"!]),
[!ELSE!][!//
  OS_ISR_CASTCONFIG_ISR_2_ISR(OsCfg_Isr_[!"$name"!]),
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
