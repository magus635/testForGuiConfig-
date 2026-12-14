[!NOCODE!]
[!/* MemMap owns this re-entrant header. Resolve each addressing mode to the
     first section reference of its logical group, including groups where
     the group and a linker section share a short name. */!]
[!VAR "llvm" = "contains(text:tolower($Compiler),'llvm') or contains(text:tolower($Compiler),'clang') or contains(text:tolower($Compiler),'hightec')"!]
[!VAR "defaultApp" = "task_schedules/*[core_id=0][1]/os_application"!]
[!IF "string-length($defaultApp)=0"!][!VAR "defaultApp" = "os_applications/*[1]"!][!ENDIF!]
[!VAR "sections" = "'APPL_CODE CODE CONST_UNSPECIFIED'"!]
[!LOOP "swc_components/*"!]
[!VAR "sections" = "concat($sections,' ',text:toupper(swc_type_name),'_APPL_CODE')"!]
[!ENDLOOP!]
[!LOOP "as:modconf('Os')/OsTask/*"!]
[!VAR "sections" = "concat($sections,' ',text:toupper(as:name(.)),'_CODE')"!]
[!ENDLOOP!]
[!LOOP "os_applications/*"!]
[!VAR "sections" = "concat($sections,' ',text:toupper(.),'_CODE')"!]
[!ENDLOOP!]
[!IF "count(swc_components/*/pims/*)>0"!]
[!VAR "sections" = "concat($sections,' VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED')"!]
[!ENDIF!]
[!VAR "sections" = "concat($sections,' VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT VAR_ZERO_INIT_8BIT')"!]
[!LOOP "text:split('INIT_UNSPECIFIED NOCACHE_INIT_UNSPECIFIED NOCACHE_NOINIT_UNSPECIFIED NOCACHE_ZERO_INIT_8BIT NOCACHE_ZERO_INIT_UNSPECIFIED NOINIT_UNSPECIFIED ZERO_INIT_UNSPECIFIED',' ')"!]
[!VAR "variant" = "."!]
[!VAR "sections" = "concat($sections,' VAR_',$variant)"!]
[!LOOP "as:modconf('RteModel')/os_applications/*"!]
[!VAR "sections" = "concat($sections,' VAR_',.,'_',$variant)"!]
[!ENDLOOP!]
[!ENDLOOP!]

[!MACRO "SelectSection"!][!NOCODE!]
[!VAR "bss" = "''"!]
[!VAR "data" = "''"!]
[!VAR "rodata" = "''"!]
[!IF "$llvm='true' and $section='CONST_UNSPECIFIED'"!]
[!LOOP "as:modconf('MemMap')/MemMapAddressingModeSet/*[as:name(.)='MSR_CONST']/MemMapAddressingMode/*"!]
[!VAR "logical" = "substring-after(MemMapLinkerLogicalGroupRef,'/vLinkGenMemLayout/')"!]
[!LOOP "as:modconf('vLinkGen')/vLinkGenMemLayout/vLinkGenLogicalConstGroup/*[as:name(.)=$logical]/vLinkGenConstSectionGroup/*"!]
[!VAR "rodata" = "node:ref(vLinkGenConstSectionGroupRef/*[1])/vLinkGenLinkerConstSectionName"!]
[!BREAK!]
[!ENDLOOP!]
[!ENDLOOP!]
[!IF "string-length($rodata)=0"!][!ERROR "Missing vLinkGen constant section for RTE_CONST"!][!ENDIF!]
[!ELSEIF "$llvm='true' and starts-with($section,'VAR_')"!]
[!VAR "allocation" = "$defaultApp"!]
[!LOOP "as:modconf('RteModel')/os_applications/*"!]
[!IF "starts-with($section,concat('VAR_',.,'_'))"!][!VAR "allocation" = "."!][!ENDIF!]
[!ENDLOOP!]
[!IF "starts-with($section,'VAR_GLOBALSHARED_')"!][!VAR "allocation" = "'GLOBALSHARED'"!][!ENDIF!]
[!VAR "policy" = "'INIT'"!]
[!VAR "clear" = "'NONE'"!]
[!IF "contains($section,'ZERO_INIT_')"!]
[!VAR "policy" = "'ZERO_INIT'"!]
[!VAR "clear" = "'ZERO_INIT'"!]
[!ELSEIF "contains($section,'NOINIT_')"!]
[!VAR "policy" = "'NOINIT'"!]
[!ENDIF!]
[!VAR "modeSet" = "concat('OS_',$allocation,'_VAR_',$policy)"!]
[!LOOP "as:modconf('MemMap')/MemMapAddressingModeSet/*[as:name(.)=$modeSet]/MemMapAddressingMode/*"!]
[!VAR "logical" = "substring-after(MemMapLinkerLogicalGroupRef,'/vLinkGenMemLayout/')"!]
[!LOOP "as:modconf('vLinkGen')/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*[as:name(.)=$logical]/vLinkGenVarSectionGroup/*"!]
[!IF "vLinkGenVarSectionGroupInit=$clear"!]
[!VAR "bss" = "node:ref(vLinkGenVarSectionGroupRef/*[1])/vLinkGenLinkerVarSectionName"!]
[!ELSEIF "vLinkGenVarSectionGroupInit='INIT'"!]
[!VAR "data" = "node:ref(vLinkGenVarSectionGroupRef/*[1])/vLinkGenLinkerVarSectionName"!]
[!ENDIF!]
[!ENDLOOP!]
[!ENDLOOP!]
[!IF "string-length($bss)=0 or string-length($data)=0"!][!ERROR!]Incomplete vLinkGen mapping for [!"$modeSet"!].[!ENDERROR!][!ENDIF!]
[!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!]

[!VAR "seen" = "'|'"!]
[!VAR "first" = "'yes'"!]
[!ENDNOCODE!][!//
/* RTE allocation keywords. No include guard, one section per inclusion. */
#ifndef MICROSAR_DISABLE_MEMMAP
#define MEMMAP_ERROR
[!LOOP "text:order(text:split($sections,' '))"!][!//
[!VAR "section" = "."!][!//
[!IF "not(contains($seen,concat('|',$section,'|')))"!][!//
[!VAR "seen" = "concat($seen,$section,'|')"!][!//
[!CALL "SelectSection"!][!//
#[!IF "$first='no'"!]el[!ENDIF!]if defined RTE_START_SEC_[!"$section"!]
[!VAR "first" = "'no'"!][!//
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_[!"$section"!] is not possible as a memory section has already been opened. Nesting is not supported.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_[!"$section"!]_OPEN
[!IF "string-length($rodata)>0"!][!//
# pragma clang section rodata = ".[!"$rodata"!]"
[!ELSEIF "string-length($bss)>0"!][!//
# pragma clang section bss = ".[!"$bss"!]"
# pragma clang section data = ".[!"$data"!]"
[!ENDIF!][!//
# undef RTE_START_SEC_[!"$section"!]
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_[!"$section"!]
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_[!"$section"!] is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_[!"$section"!]_OPEN
#  error Using RTE_STOP_SEC_[!"$section"!] is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_[!"$section"!]_OPEN
[!IF "string-length($rodata)>0"!][!//
# pragma clang section rodata = ""
[!ELSEIF "string-length($bss)>0"!][!//
# pragma clang section bss = ""
# pragma clang section data = ""
[!ENDIF!][!//
# undef RTE_STOP_SEC_[!"$section"!]
# undef MEMMAP_ERROR
[!ENDIF!][!//
[!ENDLOOP!][!//
#endif

[!LOOP "text:split($seen,'|')"!][!//
[!IF "string-length(.)>0"!][!//
[!VAR "section" = "."!][!//
[!LOOP "text:split('START STOP',' ')"!][!//
#ifdef RTE_[!"."!]_SEC_[!"$section"!]
# error Using RTE_[!"."!]_SEC_[!"$section"!] is not possible as multiple memory allocation keywords are defined. Include the MemMap separately for each one.
#endif
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
#ifdef MEMMAP_ERROR
# error No MemMap section found in Rte_MemMap.h. Check your section define for validity.
#endif
#endif
