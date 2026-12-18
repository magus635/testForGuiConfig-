[!INCLUDE "Os_Sections.m"!][!//
[!LOOP "node:order(OsOS/OsStackSummary/OsStack/*)"!][!//
[!CALL "MapBss", "symbol"="concat('STACK_',text:toupper(as:name(.)),'_VAR_NOINIT')"!][!//
[!ENDLOOP!][!//
