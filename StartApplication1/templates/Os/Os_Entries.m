[!NOCODE!][!//
[!/* These names are used by the application ISR/TASK macros. */!][!//
[!VAR "entries" = "''"!][!//
[!VAR "taskEntries" = "''"!][!//
[!VAR "isrEntries" = "''"!][!//
[!VAR "idleList" = "concat('|',text:join(as:modconf('Os')/OsCore/*/OsCoreIdleTask,'|'),'|')"!][!//
[!LOOP "as:modconf('Os')/OsTask/*"!][!//
[!IF "not(contains($idleList,concat('/',as:name(.),'|')))"!][!//
[!VAR "taskEntries" = "concat($taskEntries,as:name(.),' ')"!][!//
[!VAR "entries" = "concat($entries,as:name(.),' ')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('Os')/OsIsr/*"!][!//
[!CALL "Interrupt"!][!//
[!IF "$xsig='false' and $timer='false' and not(contains(concat(' ',$isrEntries),concat(' ',$entry,' ')))"!][!//
[!VAR "isrEntries" = "concat($isrEntries,$entry,' ')"!][!//
[!VAR "entries" = "concat($entries,$entry,' ')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "callbacks" = "''"!][!//
[!LOOP "as:modconf('Os')/OsAlarm/*/OsAlarmAction/OsAlarmCallback/OsAlarmCallbackName"!][!//
[!IF "string-length(.)>0 and not(contains(concat(' ',$callbacks),concat(' ',.,' ')))"!][!//
[!VAR "callbacks" = "concat($callbacks,.,' ')"!][!//
[!VAR "entries" = "concat($entries,.,' ')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
