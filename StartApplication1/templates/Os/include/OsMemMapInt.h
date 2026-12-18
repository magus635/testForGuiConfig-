[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_Entries.m"!][!//
[!INCLUDE "Os_Sections.m"!][!//
[!/* Keep the configured case of task and ISR entry names. System hook
     sections use uppercase callouts. FAST is an alias on LLVM HighTec. */!]
[!IF "OsOS/OsGenerateMemMap!='EMPTY'"!][!//
[!LOOP "text:order(text:split(text:toupper($systemCallouts),' '))"!][!//
[!CALL "MapCode", "symbol"="concat(.,'_CODE')"!][!//
[!ENDLOOP!][!//
[!VAR "prior" = "''"!][!//
[!LOOP "text:order(text:split($entries,' '))"!][!//
[!IF ".!=$prior"!][!//
[!CALL "MapCode", "symbol"="concat(.,'_CODE')"!][!//
[!VAR "prior" = "."!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

[!VAR "alignments" = "'BOOLEAN 8BIT 16BIT 32BIT UNSPECIFIED'"!][!//
[!VAR "regions" = "'GLOBALSHARED '"!][!//
[!LOOP "OsApplication/*"!][!//
[!VAR "regions" = "concat($regions,as:name(.),' ')"!][!//
[!ENDLOOP!][!//
[!VAR "threadRegions" = "''"!][!//
[!IF "OsOS/OsGenerateMemMapForThreads='true'"!][!//
[!LOOP "OsTask/* | OsIsr/*[OsIsrCategory='CATEGORY_2']"!][!//
[!VAR "threadRegions" = "concat($threadRegions,as:name(.),' ')"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

[!LOOP "text:order(text:split(concat($regions,$threadRegions),' '))"!][!//
[!VAR "region" = "."!][!//
[!LOOP "text:split('CONST CONST_FAST',' ')"!][!//
[!VAR "prefix" = "concat($region,'_',.,'_')"!][!//
[!LOOP "text:split($alignments,' ')"!][!//
[!CALL "MapSection", "section"="concat($prefix,.)", "area"="'rodata'", "label"="concat($region,'_CONST')", "data"="''", "resetData"="'false'"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!MACRO "Variables", "classes"=""!][!//
[!VAR "region" = "."!][!//
[!LOOP "text:split($classes,' ')"!][!//
[!VAR "prefix" = "concat($region,'_',.)"!][!//
[!VAR "base" = "concat($region,'_VAR')"!][!//
[!IF ".='VAR_NOCACHE'"!][!VAR "base" = "concat($base,'_NOCACHE')"!][!ENDIF!][!//
[!LOOP "text:split('VAR NOINIT ZERO_INIT',' ')"!][!//
[!VAR "sectionBase" = "$prefix"!][!//
[!VAR "bss" = "concat($base,'_NOINIT')"!][!//
[!VAR "dataLabel" = "$base"!][!//
[!IF ".!='VAR'"!][!VAR "sectionBase" = "concat($prefix,'_',.)"!][!ENDIF!][!//
[!IF ".='ZERO_INIT'"!][!//
[!VAR "bss" = "concat($base,'_ZERO_INIT')"!][!//
[!VAR "dataLabel" = "''"!][!//
[!ENDIF!][!//
[!LOOP "text:split($alignments,' ')"!][!//
[!CALL "MapSection", "section"="concat($sectionBase,'_',.)", "area"="'bss'", "label"="$bss", "data"="$dataLabel", "resetData"="'true'"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!LOOP "text:order(text:split($regions,' '))"!][!//
[!CALL "Variables", "classes"="'VAR VAR_FAST VAR_NOCACHE'"!][!//
[!ENDLOOP!][!//
[!LOOP "text:order(text:split($threadRegions,' '))"!][!//
[!CALL "Variables", "classes"="'VAR VAR_FAST'"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
