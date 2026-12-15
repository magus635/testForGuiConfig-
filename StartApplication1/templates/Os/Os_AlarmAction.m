[!NOCODE!][!//
[!MACRO "AlarmAction"!][!NOCODE!][!//
[!IF "count(OsAlarmAction/OsAlarmSetEvent/*)>0"!][!VAR "kind" = "'SetEvent'"!][!//
[!ELSEIF "count(OsAlarmAction/OsAlarmIncrementCounter/*)>0"!][!VAR "kind" = "'IncrementCounter'"!][!//
[!ELSEIF "count(OsAlarmAction/OsAlarmActivateTask/*)>0"!][!VAR "kind" = "'ActivateTask'"!][!//
[!ELSEIF "string-length(OsAlarmAction/OsAlarmCallback/OsAlarmCallbackName)>0"!][!VAR "kind" = "'Callback'"!][!//
[!ELSE!][!ERROR!]Missing or unsupported action of [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
