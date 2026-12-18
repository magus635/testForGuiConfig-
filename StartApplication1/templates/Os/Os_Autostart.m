[!NOCODE!][!//
[!/* OsBaseAutostartElement combines mode identifiers in name order.
     No mode means the object is not started by StartOS. */!]
[!MACRO "AppModes", "appRefs"=""!][!NOCODE!][!//
[!VAR "modes" = "'OS_APPMODE_NONE'"!][!//
[!VAR "modeCount" = "0"!][!//
[!LOOP "node:order(as:modconf('Os')/OsAppMode/*)"!][!//
[!IF "contains(concat($appRefs,'|'),concat('/',as:name(.),'|'))"!][!//
[!IF "$modeCount=0"!][!VAR "modes" = "as:name(.)"!][!//
[!ELSE!][!VAR "modes" = "concat($modes,' | ',as:name(.))"!][!ENDIF!][!//
[!VAR "modeCount" = "$modeCount+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$modeCount>1"!][!VAR "modes" = "concat('(',$modes,')')"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!/* For an explicit absolute zero, use the next wrap of the counter.
     This applies to OsAlarmAutostart and OsScheduleTableAutostart only. */!]
[!MACRO "StartTick", "value"="", "maxValue"="", "mode"=""!][!NOCODE!][!//
[!VAR "startTime" = "num:i($value)"!][!//
[!IF "$mode='ABSOLUTE' and $startTime=0"!][!//
[!VAR "startTime" = "num:i($maxValue)"!][!//
[!IF "$startTime<4294967295"!][!VAR "startTime" = "num:i($startTime+1)"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
