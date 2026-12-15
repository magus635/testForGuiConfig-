[!NOCODE!][!//
[!/* OsIsrLevelsCalculator restarts the level counter on each core.
     A lower GIC priority value denotes a higher urgency. */!]
[!VAR "numLevels" = "num:i(0)"!][!//
[!VAR "levelIndex" = "'|'"!][!//
[!VAR "depths" = "'|'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!VAR "used" = "'|'"!][!//
[!VAR "depth" = "0"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*[OsIsrCategory='CATEGORY_2'],'OsIsrInterruptPriority')"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!VAR "irqPrio" = "num:i(OsIsrInterruptPriority)"!][!//
[!IF "not(contains($used,concat('|',$irqPrio,'|')))"!][!//
[!VAR "used" = "concat('|',$irqPrio,$used)"!][!//
[!VAR "depth" = "$depth+1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "depths" = "concat($depths,$core,':',num:i($depth),'|')"!][!//
[!IF "$depth>$numLevels"!][!VAR "numLevels" = "num:i($depth)"!][!ENDIF!][!//
[!VAR "idx" = "0"!][!//
[!LOOP "text:split($used,'|')"!][!//
[!VAR "idx" = "$idx+1"!][!//
[!VAR "levelIndex" = "concat($levelIndex,$core,'/',.,':',num:i($idx),'|')"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
