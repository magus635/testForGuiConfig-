[!NOCODE!][!//
[!INCLUDE "Os_Spinlocks.m"!][!//
[!/* OsMemMapOsSectionsIntHJet groups lock storage by unique access mask. */!][!//
[!VAR "coreShared" = "''"!][!//
[!VAR "appShared" = "''"!][!//
[!VAR "seen" = "'|'"!][!//
[!LOOP "node:order(as:modconf('Os')/OsSpinlock/*)"!][!//
[!CALL "SpinSection"!][!//
[!IF "not(contains($seen,concat('|',$shared,'|')))"!][!//
[!VAR "seen" = "concat($seen,$shared,'|')"!][!//
[!IF "$linkage='CORESHARED'"!][!VAR "coreShared" = "concat($coreShared,$shared,' ')"!][!//
[!ELSE!][!VAR "appShared" = "concat($appShared,$shared,' ')"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
