[!NOCODE!][!//
[!/* OsEventMasksCalculator. Reserve all explicit masks first. For an
     automatic event, find the lowest bit unused in every referencing task.
     Disjoint tasks may reuse a bit. Event IDs and output follow name order. */!]
[!VAR "eventMasks" = "'|'"!][!//
[!LOOP "as:modconf('Os')/OsEvent/*"!][!//
[!IF "node:exists(OsEventMask)"!][!//
[!VAR "eventMasks" = "concat($eventMasks,as:name(.),':',num:i(OsEventMask),'|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsEvent/*)"!][!//
[!IF "not(node:exists(OsEventMask))"!][!//
[!VAR "eventName" = "as:name(.)"!][!//
[!VAR "occupied" = "0"!][!//
[!LOOP "as:modconf('Os')/OsTask/*"!][!//
[!IF "contains(concat(text:join(OsTaskEventRef/*,'|'),'|'),concat('/',$eventName,'|'))"!][!//
[!LOOP "node:refs(OsTaskEventRef/*)"!][!//
[!VAR "key" = "concat('|',as:name(.),':')"!][!//
[!IF "contains($eventMasks,$key)"!][!//
[!VAR "known" = "substring-before(substring-after($eventMasks,$key),'|')"!][!//
[!VAR "occupied" = "bit:or($occupied,$known)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!FOR "bitNumber"="0" TO "63"!][!//
[!VAR "candidate" = "bit:shl(1,$bitNumber)"!][!//
[!IF "bit:and($occupied,$candidate)=0"!][!BREAK!][!ENDIF!][!//
[!IF "$bitNumber=63"!][!ERROR!]All 64 event bits are occupied for [!"$eventName"!].[!ENDERROR!][!ENDIF!]
[!ENDFOR!][!//
[!VAR "eventMasks" = "concat($eventMasks,$eventName,':',num:i($candidate),'|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
