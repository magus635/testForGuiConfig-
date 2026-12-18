[!NOCODE!][!//
[!/* OsPrioritiesCalculator assigns descending unique priorities. The idle
     priority is the reserved maximum and occupies the last queue. */!]
[!VAR "levels" = "'|'"!][!//
[!VAR "idlePrio" = "''"!][!//
[!LOOP "num:order(as:modconf('Os')/OsTask/*/OsTaskPriority)"!][!//
[!VAR "prio" = "num:i(.)"!][!//
[!IF "$prio!=$idlePrio"!][!//
[!IF "string-length($idlePrio)>0"!][!VAR "levels" = "concat('|',$idlePrio,$levels)"!][!ENDIF!][!//
[!VAR "idlePrio" = "$prio"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "levels" = "concat($levels,$idlePrio,'|')"!][!//
[!VAR "priorities" = "'|'"!][!//
[!VAR "queues" = "0"!][!//
[!LOOP "text:split($levels,'|')"!][!//
[!VAR "priorities" = "concat($priorities,.,':',num:i($queues),'|')"!][!//
[!VAR "queues" = "$queues+1"!][!//
[!ENDLOOP!][!//
[!VAR "queues" = "num:i($queues)"!][!//

[!MACRO "TaskPriority"!][!NOCODE!][!//
[!VAR "homePrio" = "substring-before(substring-after($priorities,concat('|',num:i(OsTaskPriority),':')),'|')"!][!//
[!VAR "runPrio" = "$homePrio"!][!//
[!IF "OsTaskSchedule='NON'"!][!VAR "runPrio" = "num:i(0)"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "ResourceCeiling"!][!NOCODE!][!//
[!VAR "res" = "as:name(.)"!][!//
[!VAR "ceiling" = "$queues"!][!//
[!LOOP "as:modconf('Os')/OsTask/*"!][!//
[!IF "contains(concat(text:join(OsTaskResourceRef/*,'|'),'|'),concat('/',$res,'|'))"!][!//
[!CALL "TaskPriority"!][!//
[!IF "$homePrio<$ceiling"!][!VAR "ceiling" = "$homePrio"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "QueueSlots", "rank"=""!][!NOCODE!][!//
[!VAR "capacity" = "1"!][!//
[!VAR "extra" = "0"!][!//
[!VAR "hasLock" = "0"!][!//
[!IF "$rank=0 and count(as:modconf('Os')/OsSpinlock/*)>0"!][!VAR "hasLock" = "1"!][!ENDIF!][!//
[!LOOP "as:modconf('Os')/OsTask/*"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "TaskPriority"!][!//
[!IF "$homePrio=$rank"!][!VAR "capacity" = "$capacity+OsTaskActivation"!][!ENDIF!][!//
[!IF "$runPrio=$rank and $homePrio!=$runPrio"!][!VAR "extra" = "1"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('Os')/OsResource/*"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "ResourceCeiling"!][!//
[!IF "$ceiling=$rank"!][!VAR "hasLock" = "1"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "slots" = "num:i($capacity+$extra+$hasLock)"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
