[!NOCODE!][!//
[!/* One linker selection is shared by all sections with the same method,
     alignment and effective mapping. The cache is local to this render. */!]
[!VAR "ownedFiles" = "'|'"!][!//
[!VAR "resolved" = "'|'"!][!//
[!MACRO "Resolve"!][!NOCODE!][!//
[!VAR "methodInfo" = "substring-before(substring-after($methods,concat('|',$methodRef,'=')),'|')"!][!//
[!VAR "type" = "substring-before($methodInfo,':')"!][!//
[!VAR "policy" = "substring-after($methodInfo,':')"!][!//
[!VAR "reduced" = "'UNSPECIFIED'"!][!//
[!IF "$type='CONST' or $type='CODE'"!][!VAR "reduced" = "$type"!][!//
[!ELSEIF "$type='VAR' or $type='VAR-FAST'"!][!VAR "reduced" = "'VAR'"!][!ENDIF!][!//
[!VAR "area" = "'none'"!][!//
[!VAR "target" = "'-'"!][!//
[!VAR "data" = "'-'"!][!//
[!IF "$usePragmas='true'"!][!//
[!VAR "setName" = "$override"!][!//
[!IF "string-length($setName)=0"!][!//
[!VAR "setName" = "substring-before(substring-after($generic,concat('|',$methodRef,'=')),'|')"!][!//
[!ENDIF!][!//
[!VAR "group" = "substring-before(substring-after($modes,concat('|',$setName,':',$boundary,'=')),'|')"!][!//
[!IF "string-length($methodInfo)=0"!][!ERROR!]Unknown SW-ADDR-METHOD [!"$methodRef"!] for [!"$sectionRef"!].[!ENDERROR!][!ENDIF!]
[!IF "string-length($setName)=0"!][!ERROR!]Missing MemMap allocation for [!"$methodRef"!] at [!"$sectionRef"!].[!ENDERROR!][!ENDIF!]
[!IF "string-length($group)=0"!][!ERROR!]No [!"$boundary"!] alignment in [!"$setName"!] for [!"$sectionRef"!].[!ENDERROR!][!ENDIF!]
[!IF "starts-with($group,'@')"!][!//
[!VAR "area" = "'manual'"!][!//
[!VAR "target" = "substring-after($group,'@')"!][!//
[!ELSEIF "$group!='-'"!][!//
[!IF "$type='CODE'"!][!//
[!VAR "code" = "substring-before(substring-after($linker,concat('|',$group,':text=')),'|')"!][!//
[!IF "$code!=$keepDefaultText and string-length($code)>0"!][!//
[!VAR "area" = "'text'"!][!//
[!VAR "target" = "$code"!][!//
[!ENDIF!][!//
[!ELSEIF "$type='CONST' or $type='CALPRM' or $type='CONFIG-DATA'"!][!//
[!VAR "area" = "'rodata'"!][!//
[!VAR "target" = "substring-before(substring-after($linker,concat('|',$group,':rodata=')),'|')"!][!//
[!ELSEIF "starts-with($type,'VAR')"!][!//
[!VAR "area" = "'bss'"!][!//
[!VAR "address" = "''"!][!//
[!IF "$useFast='true' and $type='VAR-FAST'"!][!VAR "address" = "'FAST_'"!][!ENDIF!][!//
[!VAR "stage" = "''"!][!//
[!IF "starts-with($policy,'POWER_ON') or starts-with($policy,'POWER-ON')"!][!VAR "stage" = "'POWER_'"!][!ENDIF!][!//
[!VAR "zero" = "'NONE'"!][!//
[!IF "$policy='CLEARED' or $policy='ZERO_INIT' or $policy='POWER_ON_CLEARED' or $policy='POWER-ON-CLEARED'"!][!//
[!VAR "zero" = "concat($stage,'ZERO_INIT')"!][!//
[!ENDIF!][!//
[!VAR "lookup" = "concat('|',$group,':',$address)"!][!//
[!VAR "target" = "substring-before(substring-after($linker,concat($lookup,$zero,'=')),'|')"!][!//
[!VAR "data" = "substring-before(substring-after($linker,concat($lookup,$stage,'INIT=')),'|')"!][!//
[!ENDIF!][!//
[!IF "string-length($target)=0 or string-length($data)=0"!][!ERROR!]No matching linker sections in [!"$group"!] for [!"$methodRef"!] ([!"$boundary"!]).[!ENDERROR!][!ENDIF!]
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "choice" = "concat($reduced,':',$area,':',$target,':',$data)"!][!//
[!VAR "resolved" = "concat($resolved,$cacheKey,$choice,'|')"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "Section", "dest"="", "prefixName"="", "symbolName"="", "methodRef"="", "align"="", "sectionRef"="", "compatible"=""!][!//
[!VAR "boundary" = "'UNSPECIFIED'"!][!//
[!IF "string-length($align)>0"!][!VAR "boundary" = "$align"!][!ENDIF!][!//
[!VAR "override" = "substring-before(substring-after($specific,concat('|',$sectionRef,'=')),'|')"!][!//
[!VAR "cacheKey" = "concat($methodRef,':',$boundary,':',$override,'=')"!][!//
[!VAR "choice" = "substring-before(substring-after($resolved,concat('|',$cacheKey)),'|')"!][!//
[!IF "string-length($choice)=0"!][!CALL "Resolve"!][!ENDIF!][!//
[!VAR "stem" = "''"!][!//
[!IF "string-length($prefixName)>0"!][!VAR "stem" = "concat($prefixName,'_')"!][!ENDIF!][!//
[!VAR "key" = "concat($stem,'START_SEC_',$symbolName)"!][!//
[!VAR "open" = "concat($stem,$symbolName,'_OPEN')"!][!//
[!VAR "allocation" = "substring-after($choice,':')"!][!//
[!IF "$moduleMode!='NON' and not(contains($excludedHeaders,concat('|',text:tolower($dest),'|')))"!][!//
[!IF "not(contains($ownedFiles,concat('|',$dest,'|')))"!][!VAR "ownedFiles" = "concat($ownedFiles,$dest,'|')"!][!ENDIF!][!//
[!VAR "check" = "$open"!][!//
[!IF "$dest='MemMap_Common.h'"!][!VAR "check" = "concat($stem,substring-before($choice,':'),'_OPEN')"!][!ENDIF!][!//
[!"$dest"!]|[!"$key"!]:[!"$check"!]:[!"$allocation"!]
[!ENDIF!][!//
[!IF "$compatible='true' and $compatMode!='NON'"!][!//
MemMap_Compatibility.h|[!"$key"!]:[!"$open"!]:[!"$allocation"!]
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
