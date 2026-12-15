[!NOCODE!][!//
[!/* Stack user references include shared stacks as well as private task stacks. */!][!//
[!VAR "threadStacks" = "'|'"!][!//
[!LOOP "as:modconf('Os')/OsOS/OsStackSummary/OsStack/*"!][!//
[!VAR "stack" = "as:name(.)"!][!//
[!LOOP "OsStackUser/*"!][!//
[!VAR "user" = "text:split(.,'/')[last()]"!][!//
[!VAR "threadStacks" = "concat($threadStacks,$user,':',$stack,'|')"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!MACRO "ThreadStack"!][!NOCODE!][!//
[!VAR "stack" = "substring-before(substring-after($threadStacks,concat('|',$name,':')),'|')"!][!//
[!IF "string-length($stack)=0"!][!ERROR!]No OsStackUser for thread [!"$name"!].[!ENDERROR!][!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
