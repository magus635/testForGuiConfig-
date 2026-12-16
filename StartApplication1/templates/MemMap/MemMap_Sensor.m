[!NOCODE!][!//
[!VAR "unit" = "'mcal'"!][!//
[!IF "$device='RDC'"!][!VAR "unit" = "'sdk'"!][!ENDIF!][!//
[!/* These START calls are disabled in the project's supplied driver
     headers. The public symbols and the STOP operations remain active. */!]
[!VAR "omitStart" = "'|SEC_CODE_ASIL_D_GLOBAL|'"!][!//
[!IF "$device='DSADC'"!][!//
[!VAR "omitStart" = "concat($omitStart,'SEC_CONFIG_DATA_ASIL_D_GLOBAL_UNSPECIFIED|SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED|SEC_VAR_CLEARED_ASIL_D_GLOBAL_UNSPECIFIED_NO_CACHEABLE|SEC_VAR_CLEARED_ASIL_D_CORE0_UNSPECIFIED|SEC_CONFIG_DATA_ASIL_D_CORE1_UNSPECIFIED|SEC_VAR_CLEARED_ASIL_D_CORE1_UNSPECIFIED|')"!][!//
[!ENDIF!][!//
[!MACRO "DriverPragma", "opening"=""!][!//
[!IF "$opening='true'"!][!//
[!IF "not(contains($omitStart,concat('|',$suffix,'|')))"!][!//
  MEMMAP_START_[!"$kind"!](".[!"$label"!]")
[!ENDIF!][!//
[!ELSE!][!//
  MEMMAP_STOP_[!"$kind"!]()
[!ENDIF!][!//
[!ENDMACRO!][!//

[!VAR "families" = "'CONFIG_DATA:RODATA:const_cfg CONST:RODATA:const VAR_NO_INIT:DATA:no_init VAR_INIT:DATA:data VAR_CLEARED:BSS:bss'"!][!//
[!VAR "codeFamilies" = "'CODE:text RAMCODE:ramcode CALLOUT_CODE:text_callout CODE_FAST:text_fast'"!][!//
[!VAR "sizes" = "'BOOLEAN:bool 8:8 16:16 32:32 UNSPECIFIED:unspecified'"!][!//
[!MACRO "DataSections", "familiesIn"="", "where"="", "uncached"=""!][!//
[!VAR "keywordExtra" = "''"!][!//
[!VAR "elfExtra" = "''"!][!//
[!IF "starts-with($where,'LMU')"!][!VAR "elfExtra" = "concat('_',text:tolower($where))"!][!ENDIF!][!//
[!IF "$uncached='true'"!][!//
[!VAR "keywordExtra" = "'_NO_CACHEABLE'"!][!//
[!VAR "elfExtra" = "concat($elfExtra,'_uncached')"!][!//
[!ENDIF!][!//
[!IF "starts-with($where,'CORE')"!][!//
[!IF "$uncached='true'"!][!VAR "elfExtra" = "concat('_uncached_',text:tolower($where))"!][!//
[!ELSE!][!VAR "elfExtra" = "concat('_',text:tolower($where))"!][!ENDIF!][!//
[!ENDIF!][!//
[!LOOP "text:split($familiesIn,' ')"!][!//
[!VAR "group" = "text:split(.,':')[1]"!][!//
[!VAR "area" = "text:split(.,':')[2]"!][!//
[!VAR "className" = "text:split(.,':')[3]"!][!//
[!LOOP "text:split($sizes,' ')"!][!//
[!VAR "width" = "substring-before(.,':')"!][!//
[!IF "not(starts-with($where,'CORE') and $uncached='true' and $width='UNSPECIFIED')"!][!//
[!VAR "token" = "concat('SEC_',$group,'_ASIL_D_',$where,'_',$width,$keywordExtra)"!][!//
[!VAR "section" = "concat($unit,'_',$className,'_asil_d_',substring-after(.,':'),$elfExtra)"!][!//
[!CALL "DriverPair", "suffix"="$token", "kind"="$area", "label"="$section"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "CodeSections", "where"=""!][!//
[!VAR "elfExtra" = "''"!][!//
[!IF "$where!='GLOBAL'"!][!VAR "elfExtra" = "concat('_',text:tolower($where))"!][!ENDIF!][!//
[!LOOP "text:split($codeFamilies,' ')"!][!//
[!CALL "DriverPair", "suffix"="concat('SEC_',substring-before(.,':'),'_ASIL_D_',$where)", "kind"="'TEXT'", "label"="concat($unit,'_',substring-after(.,':'),'_asil_d',$elfExtra)"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
[!CALL "DataSections", "familiesIn"="$families", "where"="'GLOBAL'", "uncached"="'false'"!][!//
[!CALL "DataSections", "familiesIn"="'VAR_NO_INIT:DATA:no_init VAR_INIT:DATA:data VAR_CLEARED:BSS:bss'", "where"="'GLOBAL'", "uncached"="'true'"!][!//
[!FOR "i"="1" TO "3"!][!//
[!CALL "DataSections", "familiesIn"="'VAR_INIT:DATA:data VAR_CLEARED:BSS:bss'", "where"="concat('LMU',$i)", "uncached"="'true'"!][!//
[!CALL "DataSections", "familiesIn"="'VAR_INIT:DATA:data VAR_CLEARED:BSS:bss'", "where"="concat('LMU',$i)", "uncached"="'false'"!][!//
[!ENDFOR!][!//
[!CALL "CodeSections", "where"="'GLOBAL'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_VAR_CLEARED_ASIL_D_PRIVATE_CLONE'", "kind"="'BSS'", "label"="'private_clone_bss'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_VAR_INIT_ASIL_D_PRIVATE_CLONE'", "kind"="'DATA'", "label"="'private_clone_data'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_CODE_ASIL_D_PRIVATE_CLONE'", "kind"="'TEXT'", "label"="'private_clone_code'"!][!//
[!LOOP "node:order(as:modconf('Os')/OsPublishedInformation/OsDerivativeInformation/*[1]/OsPhysicalCore/*,'OsPhysicalCoreId')"!][!//
[!VAR "cpu" = "num:i(OsPhysicalCoreId)"!][!//
[!VAR "coreName" = "concat('CORE',$cpu)"!][!//
[!CALL "DataSections", "familiesIn"="$families", "where"="$coreName", "uncached"="'false'"!][!//
[!IF "$cpu=0 or $cpu=2"!][!//
[!CALL "DataSections", "familiesIn"="'VAR_NO_INIT:DATA:no_init'", "where"="$coreName", "uncached"="'true'"!][!//
[!ENDIF!][!//
[!CALL "CodeSections", "where"="$coreName"!][!//
[!ENDLOOP!][!//
