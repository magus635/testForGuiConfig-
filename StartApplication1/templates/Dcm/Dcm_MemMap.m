[!NOCODE!][!//
[!/* DCM_* is supplied by Dcm_Impl. Case-sensitive Dcm_* keywords belong
     to the service component and use its own OS allocation. */!]
[!VAR "llvm" = "contains(text:tolower($Compiler),'llvm') or contains(text:tolower($Compiler),'clang') or contains(text:tolower($Compiler),'hightec')"!][!//
[!VAR "keywords" = "''"!][!//
[!LOOP "text:split($MemorySections,' ')"!][!//
[!VAR "name" = "."!][!//
[!IF "$name='DCM_CONST_PBCFG'"!][!VAR "name" = "'DCM_PBCFG'"!][!ENDIF!][!//
[!IF "starts-with($name,'DCM_')"!][!VAR "keywords" = "concat($keywords,$name,' ')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "string-length($keywords)=0"!][!ERROR "Dcm_Impl memory section metadata is missing"!][!ENDIF!][!//
[!IF "count(as:modconf('MemMap')/MemMapAllocation/*[as:name(.)='SWC_Dcm'])>0"!][!//
[!VAR "keywords" = "concat($keywords,'Dcm_CODE Dcm_CONST_UNSPECIFIED ')"!][!//
[!LOOP "as:modconf('MemMap')/MemMapAllocation/*[as:name(.)='SWC_Dcm']/MemMapSectionSpecificMapping/*"!][!//
[!VAR "keywords" = "concat($keywords,as:name(.),' ')"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

[!MACRO "DcmSectionNames"!][!NOCODE!][!//
[!VAR "prefix" = "substring-before($keyword,'_')"!][!//
[!VAR "section" = "substring-after($keyword,'_')"!][!//
[!VAR "start" = "concat($prefix,'_START_SEC_',$section)"!][!//
[!VAR "stop" = "concat($prefix,'_STOP_SEC_',$section)"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "DcmMapping"!][!NOCODE!][!//
[!VAR "modeSet" = "''"!][!//
[!VAR "ro" = "''"!][!//
[!VAR "bss" = "''"!][!//
[!VAR "data" = "''"!][!//
[!VAR "init" = "'NONE'"!][!//
[!IF "starts-with($section,'CONST_') or starts-with($section,'CALIB_')"!][!//
[!VAR "modeSet" = "'MSR_CONST'"!][!//
[!ELSEIF "$section='PBCFG'"!][!VAR "modeSet" = "'MSR_PBCFG_CONST'"!][!//
[!ELSEIF "$section='VAR_PBCFG'"!][!VAR "modeSet" = "'MSR_PBCFG_VAR'"!][!//
[!ELSEIF "starts-with($section,'VAR_')"!][!//
[!IF "$prefix='Dcm'"!][!//
[!LOOP "as:modconf('MemMap')/MemMapAllocation/*[as:name(.)='SWC_Dcm']/MemMapSectionSpecificMapping/*[as:name(.)=$keyword]"!][!//
[!VAR "modeSet" = "as:name(node:ref(MemMapAddressingModeSetRef))"!][!//
[!ENDLOOP!][!//
[!IF "contains($section,'ZERO_INIT_')"!][!VAR "init" = "'ZERO_INIT'"!][!ENDIF!][!//
[!ELSEIF "starts-with($section,'VAR_NO_INIT_')"!][!VAR "modeSet" = "'MSR_VAR_NO_INIT'"!][!//
[!ELSE!][!VAR "modeSet" = "'MSR_VAR_INIT'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$llvm='true' and string-length($modeSet)>0"!][!//
[!LOOP "as:modconf('MemMap')/MemMapAddressingModeSet/*[as:name(.)=$modeSet]/MemMapAddressingMode/*"!][!//
[!VAR "group" = "substring-after(MemMapLinkerLogicalGroupRef,'/vLinkGenMemLayout/')"!][!//
[!LOOP "as:modconf('vLinkGen')/vLinkGenMemLayout/vLinkGenLogicalConstGroup/*[as:name(.)=$group]/vLinkGenConstSectionGroup/*"!][!//
[!VAR "ro" = "node:ref(vLinkGenConstSectionGroupRef/*[1])/vLinkGenLinkerConstSectionName"!][!//
[!BREAK!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('vLinkGen')/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*[as:name(.)=$group]/vLinkGenVarSectionGroup/*"!][!//
[!IF "vLinkGenVarSectionGroupInit=$init and string-length($bss)=0"!][!//
[!VAR "bss" = "node:ref(vLinkGenVarSectionGroupRef/*[1])/vLinkGenLinkerVarSectionName"!][!//
[!ELSEIF "vLinkGenVarSectionGroupInit='INIT' and string-length($data)=0"!][!//
[!VAR "data" = "node:ref(vLinkGenVarSectionGroupRef/*[1])/vLinkGenLinkerVarSectionName"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!IF "string-length($ro)=0 and (string-length($bss)=0 or string-length($data)=0)"!][!ERROR!]Unresolved Dcm memory section [!"$keyword"!] via [!"$modeSet"!].[!ENDERROR!][!ENDIF!]
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!VAR "seen" = "'|'"!][!//
[!VAR "first" = "'yes'"!][!//
[!ENDNOCODE!][!//
/* Memory sections are opened and closed by separate inclusions. */
#ifndef MICROSAR_DISABLE_MEMMAP
#define MEMMAP_ERROR
[!LOOP "text:order(text:split($keywords,' '))"!][!//
[!VAR "keyword" = "."!][!//
[!IF "not(contains($seen,concat('|',$keyword,'|')))"!][!//
[!VAR "seen" = "concat($seen,$keyword,'|')"!][!//
[!CALL "DcmSectionNames"!][!//
[!CALL "DcmMapping"!][!//
#[!IF "$first='no'"!]el[!ENDIF!]if defined [!"$start"!]
[!VAR "first" = "'no'"!][!//
# ifdef MEMMAP_SECTION_OPEN
#  error Using [!"$start"!] is not possible as a memory section has already been opened. Nesting is not supported.
# endif
# define MEMMAP_SECTION_OPEN
# define [!"$keyword"!]_OPEN
[!IF "string-length($ro)>0"!][!//
# pragma clang section rodata = ".[!"$ro"!]"
[!ELSEIF "string-length($bss)>0"!][!//
# pragma clang section bss = ".[!"$bss"!]"
# pragma clang section data = ".[!"$data"!]"
[!ENDIF!][!//
# undef [!"$start"!]
# undef MEMMAP_ERROR
#elif defined [!"$stop"!]
# ifndef MEMMAP_SECTION_OPEN
#  error Using [!"$stop"!] is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef [!"$keyword"!]_OPEN
#  error Using [!"$stop"!] is not possible as the corresponding memory section has not been opened.
# endif
# undef [!"$keyword"!]_OPEN
[!IF "string-length($ro)>0"!][!//
# pragma clang section rodata = ""
[!ELSEIF "string-length($bss)>0"!][!//
# pragma clang section bss = ""
# pragma clang section data = ""
[!ENDIF!][!//
# undef [!"$stop"!]
# undef MEMMAP_ERROR
[!ENDIF!][!//
[!ENDLOOP!][!//
#endif

[!LOOP "text:split($seen,'|')"!][!//
[!VAR "keyword" = "."!][!//
[!CALL "DcmSectionNames"!][!//
#ifdef [!"$start"!]
# error Using [!"$start"!] is not possible as multiple memory allocation keywords are defined. Include the MemMap separately for each one.
#endif
#ifdef [!"$stop"!]
# error Using [!"$stop"!] is not possible as multiple memory allocation keywords are defined. Include the MemMap separately for each one.
#endif
[!ENDLOOP!][!//
#ifdef MEMMAP_ERROR
# error No MemMap section found in Dcm_MemMap.h. Check your section define for validity.
#endif
#endif
