[!NOCODE!][!//
[!/* Each record starts with a START_SEC keyword. Java uses String.compareTo
     on this keyword, with stable order for multiple instances of a BSW impl. */!]
[!VAR "selected" = "$moduleMode"!][!//
[!VAR "common" = "$FileName='MemMap_Common.h'"!][!//
[!VAR "checkName" = "$common='false' and $FileName!='MemMap_Compatibility.h' and $errorLevel!='NON'"!][!//
[!IF "$FileName='MemMap_Compatibility.h'"!][!VAR "selected" = "$compatMode"!][!ENDIF!][!//
[!MACRO "Keywords"!][!NOCODE!][!//
[!VAR "start" = "text:split(.,':')[1]"!][!//
[!VAR "stop" = "concat(substring-before($start,'START_SEC_'),'STOP_SEC_',substring-after($start,'START_SEC_'))"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "ManualPragma", "direction"=""!][!//
[!VAR "manualSet" = "substring-before($target,'/')"!][!//
[!VAR "manualMode" = "substring-after($target,'/')"!][!//
[!LOOP "as:modconf('MemMap')/MemMapAddressingModeSet/*[as:name(.)=$manualSet]/MemMapAddressingMode/*[as:name(.)=$manualMode]"!][!//
[!IF "$direction='start'"!][!//
[!"MemMapAddressingModeStart"!]
[!ELSE!][!//
[!"MemMapAddressingModeStop"!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
[!IF "$selected='EMPTY'"!][!//
/* Memory mapping disabled for this file. */
[!ELSEIF "$selected='USER_CONFIG_ONLY'"!][!//
/* User memory mapping configuration. */
[!"$PreConfig"!]
[!"$PostConfig"!]
[!ELSEIF "$selected='FULL'"!][!//
/* Memory mapping is deliberately re-evaluated for each inclusion. */
#ifndef MICROSAR_DISABLE_MEMMAP
[!IF "string-length($PreConfig)>0"!][!//
[!"$PreConfig"!]
[!ENDIF!][!//
[!IF "$checkName='true'"!][!//
#define MEMMAP_ERROR
[!IF "$FileName='MemMap.h'"!][!//
/* SchM_Eth.h uses the generic Eth scheduler section names. */
#ifdef ETH_START_SEC_CODE
# undef ETH_START_SEC_CODE
# define START_SEC_CODE
#endif
#ifdef ETH_STOP_SEC_CODE
# undef ETH_STOP_SEC_CODE
# define STOP_SEC_CODE
#endif
[!ENDIF!][!//
[!IF "contains($passThroughHeaders,concat('|',$FileName,'|'))"!][!//
# undef MEMMAP_ERROR
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "branch" = "'if'"!][!//
[!VAR "emittedKeys" = "'|'"!][!//
[!LOOP "$ordered"!][!//
[!CALL "Keywords"!][!//
[!IF "contains($emittedKeys,concat('|',$start,'|'))"!][!//
[!ELSE!][!//
[!VAR "emittedKeys" = "concat($emittedKeys,$start,'|')"!][!//
[!VAR "opened" = "text:split(.,':')[2]"!][!//
[!VAR "area" = "text:split(.,':')[3]"!][!//
[!VAR "target" = "text:split(.,':')[4]"!][!//
[!VAR "data" = "text:split(.,':')[5]"!][!//
#[!"$branch"!] defined [!"$start"!]
[!IF "$errorLevel!='NON'"!][!//
# ifdef MEMMAP_SECTION_OPEN
#  error Using [!"$start"!] is not possible as a memory section has already been opened.[!IF "$companion='false'"!] Nesting is not supported.[!ENDIF!]
# endif
# define MEMMAP_SECTION_OPEN
# define [!"$opened"!]
[!ENDIF!][!//
[!IF "$area='manual'"!][!//
[!CALL "ManualPragma", "direction"="'start'"!][!//
[!ELSEIF "$area!='none' and $usePragmas='true'"!][!//
# pragma clang section [!"$area"!] = ".[!"$target"!]"
[!IF "$data!='-'"!][!//
# pragma clang section data = ".[!"$data"!]"
[!ENDIF!][!//
[!ENDIF!][!//
# undef [!"$start"!]
# undef MEMMAP_ERROR

#elif defined [!"$stop"!]
[!IF "$errorLevel!='NON'"!][!//
# ifndef MEMMAP_SECTION_OPEN
#  error Using [!"$stop"!] is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef [!"$opened"!]
#  error Using [!"$stop"!] is not possible as the corresponding memory section has not been opened.
# endif
# undef [!"$opened"!]
[!ENDIF!][!//
[!IF "$area='manual'"!][!//
[!CALL "ManualPragma", "direction"="'stop'"!][!//
[!ELSEIF "$area!='none' and $usePragmas='true'"!][!//
# pragma clang section [!"$area"!] = ""
[!IF "$data!='-'"!][!//
# pragma clang section data = ""
[!ENDIF!][!//
[!ENDIF!][!//
# undef [!"$stop"!]
# undef MEMMAP_ERROR

[!VAR "branch" = "'elif'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$branch='elif'"!][!//
#endif
[!ENDIF!][!//
[!IF "$common='true' and $withOs='true'"!][!//
#ifdef MEMMAP_ERROR
# include "Os_MemMap.h"
#endif
[!ENDIF!][!//

[!IF "$errorLevel='ALL' and $companion='false'"!][!//
[!LOOP "$ordered"!][!//
[!CALL "Keywords"!][!//
[!IF "string-length($standaloneConstants)=0 or not(starts-with($start,$standaloneConstants))"!][!//
#ifdef [!"$start"!]
# error Using [!"$start"!] is not possible as multiple memory allocation keywords are defined. Include the MemMap separately for each one.
#endif
#ifdef [!"$stop"!]
# error Using [!"$stop"!] is not possible as multiple memory allocation keywords are defined. Include the MemMap separately for each one.
#endif
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$checkName='true'"!][!//
#ifdef MEMMAP_ERROR
[!IF "$companion='true'"!][!//
# error "Error in [!"$FileName"!]: MemMap section not mapped"
[!ELSE!][!//
# error No MemMap section found in [!"$FileName"!]. Check your section define for validity.
[!ENDIF!][!//
#endif
[!ENDIF!][!//
[!IF "string-length($PostConfig)>0"!][!//
[!"$PostConfig"!]
[!ENDIF!][!//
#endif /* MICROSAR_DISABLE_MEMMAP */
[!ENDIF!][!//
