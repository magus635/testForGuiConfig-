[!INCLUDE "MemMap_Project.m"!][!//
[!INCLUDE "MemMap_Options.m"!][!//
[!IF "$Records='@empty'"!][!//
/* No memory sections configured for this integration. */
[!ELSEIF "$Records='@driver' and $moduleMode='FULL'"!][!//
[!INCLUDE "MemMap_Driver.m"!][!//
[!ELSE!][!//
[!VAR "companion" = "$Records='@companion'"!][!//
[!IF "$companion='true'"!][!//
[!INCLUDE "MemMap_Companion.m"!][!//
[!VAR "ordered" = "text:split($Records,' ')"!][!//
[!ELSE!][!//
[!VAR "ordered" = "text:order(text:split($Records,' '))"!][!//
[!ENDIF!][!//
[!INCLUDE "MemMap_Header.m"!][!//
[!ENDIF!][!//
