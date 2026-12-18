[!NOCODE!][!//
[!/* Resolve an AUTOSAR MEMORY-SECTION. The component type owns the default
     SWC prefix. The BSW module implementation prefix (MIP) is uppercase. */!]
[!MACRO "ImplementationSections", "instance"="", "component"=""!][!//
[!VAR "moduleFile" = "concat($instance,'_MemMap.h')"!][!//
[!VAR "declarations" = "node:order(artifacts/*)"!][!//
[!IF "count(artifacts/*[category='MEMMAP'])=1"!][!//
[!LOOP "artifacts/*[category='MEMMAP']"!][!//
[!IF "string-length(label)>0"!][!VAR "moduleFile" = "label"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!LOOP "sections/*"!][!//
[!VAR "sectionFile" = "$moduleFile"!][!//
[!VAR "sectionPrefix" = "text:toupper($instance)"!][!//
[!IF "$component='true'"!][!VAR "sectionPrefix" = "$instance"!][!ENDIF!][!//
[!IF "string-length(prefix)>0"!][!VAR "sectionPrefix" = "prefix"!][!ENDIF!][!//
[!IF "string-length(implementedIn)>0"!][!//
[!VAR "artifactRef" = "implementedIn"!][!//
[!LOOP "$declarations"!][!//
[!IF "ref=$artifactRef and string-length(label)>0"!][!VAR "sectionFile" = "label"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "sectionSymbol" = "name"!][!//
[!IF "string-length(symbol)>0"!][!VAR "sectionSymbol" = "symbol"!][!ENDIF!][!//
[!CALL "Section", "dest"="$sectionFile", "prefixName"="$sectionPrefix", "symbolName"="$sectionSymbol", "methodRef"="method", "align"="alignment", "sectionRef"="ref", "compatible"="$component='false'"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!/* Format 8 package metadata retains the combined section short name,
     alignment and SW-ADDRMETHOD-REF. Restore the declared MIP/SYMBOL and
     MEMMAP artifact aliases of the imported SIP before forming keywords. */!]
[!MACRO "PackageSections"!][!//
[!VAR "mip" = "module"!][!//
[!IF "library='Eth_30_Wrapper'"!][!VAR "mip" = "library"!][!ENDIF!][!//
[!IF "module='Fee' and contains(ref,'/Fee_30_FlexNor/')"!][!VAR "mip" = "'Fee_30_FlexNor'"!][!ENDIF!][!//
[!VAR "moduleFile" = "concat($mip,'_MemMap.h')"!][!//
[!IF "module='LinTp'"!][!VAR "moduleFile" = "'LinIf_MemMap.h'"!][!ENDIF!][!//
[!VAR "implRef" = "ref"!][!//
[!VAR "packageCompat" = "not($legacyMcal='true' and module='E2E')"!][!//
[!LOOP "sections/*"!][!//
[!VAR "sectionPrefix" = "text:toupper($mip)"!][!//
[!VAR "sectionSymbol" = "short_name"!][!//
[!IF "starts-with(short_name,concat($sectionPrefix,'_'))"!][!//
[!VAR "sectionSymbol" = "substring-after(short_name,concat($sectionPrefix,'_'))"!][!//
[!ELSEIF "starts-with(short_name,concat($mip,'_SWC_'))"!][!//
[!VAR "sectionPrefix" = "$mip"!][!//
[!VAR "sectionSymbol" = "substring-after(short_name,concat($mip,'_SWC_'))"!][!//
[!ENDIF!][!//
[!/* SYMBOL overrides recorded in CanIf_MemMap.arxml and Dcm_MemMap.arxml. */!][!//
[!IF "short_name='CANIF_VAR_FAST_NO_INIT_UNSPECIFIED'"!][!VAR "sectionSymbol" = "'VAR_FAST_NOINIT_UNSPECIFIED'"!][!ENDIF!][!//
[!IF "short_name='DCM_CONST_PBCFG'"!][!VAR "sectionSymbol" = "'PBCFG'"!][!ENDIF!][!//
[!CALL "Section", "dest"="$moduleFile", "prefixName"="$sectionPrefix", "symbolName"="$sectionSymbol", "methodRef"="sw_addr_method_ref", "align"="alignment", "sectionRef"="concat($implRef,'/ResourceConsumption/',short_name)", "compatible"="$packageCompat"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "AsrSections"!][!//
[!VAR "bswInstances" = "'|'"!][!//
[!LOOP "as:modconf('MemMapInput')/packages/*"!][!//
[!IF "active='true' or contains($extraLibraries,concat('|',library,'|'))"!][!//
[!IF "string-length(ref)>0"!][!//
[!VAR "bswInstances" = "concat($bswInstances,ref,':',module,'|')"!][!//
[!ENDIF!][!//
[!IF "not($legacyMcal='true' and (module='Can' or module='Lin'))"!][!//
[!CALL "PackageSections"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "prototypes" = "concat('|',text:join(as:modconf('MemMapInput')/prototypes/*,'|'),'|')"!][!//
[!LOOP "as:modconf('MemMapInput')/implementations/*"!][!//
[!IF "kind='BSW' and contains($bswInstances,concat('|',ref,':'))"!][!//
[!VAR "instanceName" = "substring-before(substring-after($bswInstances,concat('|',ref,':')),'|')"!][!//
[!IF "$instanceName='Cdd' and string-length($cddInstances)>0"!][!//
[!VAR "cddImplementation" = "ref"!][!//
[!LOOP "text:split($cddInstances,' ')"!][!//
[!VAR "activeCdd" = "."!][!//
[!LOOP "as:modconf('MemMapInput')/implementations/*[ref=$cddImplementation]"!][!//
[!CALL "ImplementationSections", "instance"="$activeCdd", "component"="'false'"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
[!CALL "ImplementationSections", "instance"="$instanceName", "component"="'false'"!][!//
[!ENDIF!][!//
[!ELSEIF "kind='SWC'"!][!//
[!VAR "typeRef" = "substring-before(behavior,concat('/',text:split(behavior,'/')[last()]))"!][!//
[!IF "contains($prototypes,concat('|',$typeRef,'|'))"!][!//
[!CALL "ImplementationSections", "instance"="text:split($typeRef,'/')[last()]", "component"="'true'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "AdditionalSections"!][!//
[!LOOP "as:modconf('MemMap')/MemMapModule/*[MemMapGenerateAdditionalMemorySections='true']"!][!//
[!VAR "instanceName" = "''"!][!//
[!IF "string-length(MemMapModuleRef)>0"!][!VAR "instanceName" = "text:split(MemMapModuleRef,'/')[last()]"!][!ENDIF!][!//
[!VAR "moduleName" = "as:name(.)"!][!//
[!LOOP "MemMapAdditionalMemorySection/*"!][!//
[!VAR "sectionFile" = "concat($instanceName,'_MemMap.h')"!][!//
[!IF "string-length(MemMapMemorySectionFileName)>0"!][!VAR "sectionFile" = "MemMapMemorySectionFileName"!][!ENDIF!][!//
[!VAR "sectionPrefix" = "text:toupper($instanceName)"!][!//
[!IF "node:exists(MemMapMemorySectionPrefix)"!][!VAR "sectionPrefix" = "concat('',MemMapMemorySectionPrefix)"!][!ENDIF!][!//
[!VAR "sectionSymbol" = "as:name(.)"!][!//
[!IF "string-length(MemMapMemorySectionSymbol)>0"!][!VAR "sectionSymbol" = "MemMapMemorySectionSymbol"!][!ENDIF!][!//
[!VAR "boundary" = "'UNSPECIFIED'"!][!//
[!IF "node:exists(MemMapMemorySectionAlignment)"!][!VAR "boundary" = "MemMapMemorySectionAlignment"!][!ENDIF!][!//
[!CALL "Section", "dest"="$sectionFile", "prefixName"="$sectionPrefix", "symbolName"="$sectionSymbol", "methodRef"="MemMapMemorySectionSwAddrMethodRef", "align"="$boundary", "sectionRef"="concat('/ActiveEcuC/MemMap/',$moduleName,'/',as:name(.))", "compatible"="'false'"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
