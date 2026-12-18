[!NOCODE!][!//
[!/* These integrations use the SDK's independent MEMMAP_MATCH_ERROR
     protocol. A STOP token has to match the very same INSIDE_* marker. */!]
[!VAR "device" = "text:toupper(substring-before($FileName,'_MemMap.h'))"!][!//
[!VAR "branch" = "'if'"!][!//
[!MACRO "DriverPair", "suffix"="", "kind"="", "label"=""!][!//
[!VAR "startKey" = "concat($device,'_START_',$suffix)"!][!//
[!VAR "stopKey" = "concat($device,'_STOP_',$suffix)"!][!//
#[!"$branch"!] defined [!"$startKey"!]
# undef [!IF "$legacySdkException='true' and $startKey='SDK_START_SEC_EXCEPTION_HANDLER'"!]INSIDE_[!ENDIF!][!"$startKey"!]
# define INSIDE_[!"$startKey"!]
# ifndef MEMMAP_MATCH_ERROR
#  define MEMMAP_MATCH_ERROR
# else
#  ifndef [!"$stopKey"!]
#   error "MemMap.h, no valid matching start-stop section defined."
#  endif
# endif
# undef MEMMAP_ERROR
[!CALL "DriverPragma", "opening"="'true'"!][!//
#elif defined [!"$stopKey"!]
# ifdef INSIDE_[!"$startKey"!]
#  undef INSIDE_[!"$startKey"!]
# else
#  error "MemMap.h, no valid matching start-stop section defined."
# endif
# ifdef MEMMAP_MATCH_ERROR
#  undef MEMMAP_MATCH_ERROR
# endif
# undef [!"$stopKey"!]
# undef MEMMAP_ERROR
[!CALL "DriverPragma", "opening"="'false'"!][!//

[!VAR "branch" = "'elif'"!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
#define MEMMAP_ERROR
[!IF "$device='SDK'"!][!//
[!INCLUDE "MemMap_Sdk.m"!][!//
[!ELSE!][!//
[!INCLUDE "MemMap_Sensor.m"!][!//
[!ENDIF!][!//
#endif
#ifdef MEMMAP_ERROR
# error "MemMap.h, no valid memory mapping symbol defined."
#endif
