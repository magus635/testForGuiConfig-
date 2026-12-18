[!NOCODE!][!//
[!/* MemMapAllocCreator. Use full AUTOSAR paths for the method and section
     indexes. A section-specific mapping takes precedence over its method.
     The last assignment to an identical key wins in the Java maps. */!]
[!VAR "methods" = "'|'"!][!//
[!LOOP "as:modconf('MemMapInput')/methods/*"!][!//
[!VAR "methods" = "concat($methods,ref,'=',sectionType,':',policy,'|')"!][!//
[!ENDLOOP!][!//

[!VAR "generic" = "'|'"!][!//
[!VAR "specific" = "'|'"!][!//
[!LOOP "as:modconf('MemMap')/MemMapAllocation/*"!][!//
[!LOOP "MemMapGenericMapping/*"!][!//
[!VAR "setName" = "text:split(MemMapAddressingModeSetRef,'/')[last()]"!][!//
[!LOOP "MemMapSwAddressMethodRef/*"!][!//
[!VAR "generic" = "concat('|',.,'=',$setName,$generic)"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!LOOP "MemMapSectionSpecificMapping/*"!][!//
[!VAR "setName" = "text:split(MemMapAddressingModeSetRef,'/')[last()]"!][!//
[!LOOP "MemMapMemorySectionRef/*"!][!//
[!VAR "specific" = "concat('|',.,'=',$setName,$specific)"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('MemMap')/MemMapAllocation/*/MemMapAdditionalSpecificMapping/*"!][!//
[!VAR "setName" = "text:split(MemMapAddressingModeSetRef,'/')[last()]"!][!//
[!LOOP "MemMapAdditionalMemorySectionRef/*"!][!//
[!VAR "specific" = "concat('|',.,'=',$setName,$specific)"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!/* MemMapAddrModeSetCreator associates each alignment with a mode, not
     necessarily the mode that shares the name of its containing set. */!]
[!VAR "modes" = "'|'"!][!//
[!LOOP "as:modconf('MemMap')/MemMapAddressingModeSet/*"!][!//
[!VAR "setName" = "as:name(.)"!][!//
[!LOOP "MemMapAddressingMode/*"!][!//
[!VAR "group" = "'-'"!][!//
[!IF "node:exists(MemMapAddressingModeStart) and node:exists(MemMapAddressingModeStop)"!][!//
[!VAR "group" = "concat('@',$setName,'/',as:name(.))"!][!//
[!ELSEIF "string-length(MemMapLinkerLogicalGroupRef)>0"!][!//
[!VAR "group" = "text:split(MemMapLinkerLogicalGroupRef,'/')[last()]"!][!//
[!ENDIF!][!//
[!LOOP "MemMapAlignmentSelector/*"!][!//
[!VAR "modes" = "concat('|',$setName,':',.,'=',$group,$modes)"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!/* vLinkGen sections and logical groups can have identical short names.
     Walk explicitly from the logical group and keep reference order. */!]
[!VAR "linker" = "'|'"!][!//
[!LOOP "as:modconf('vLinkGen')/vLinkGenMemLayout/vLinkGenLogicalConstGroup/*"!][!//
[!VAR "group" = "as:name(.)"!][!//
[!LOOP "vLinkGenConstSectionGroup/*"!][!//
[!LOOP "node:refs(vLinkGenConstSectionGroupRef/*)"!][!//
[!IF "node:exists(vLinkGenLinkerCodeSectionName)"!][!//
[!VAR "linker" = "concat($linker,$group,':text=',vLinkGenLinkerCodeSectionName,'|')"!][!//
[!ELSEIF "node:exists(vLinkGenLinkerConstSectionName) and vLinkGenLinkerConstSectionFast!='true'"!][!//
[!VAR "linker" = "concat($linker,$group,':rodata=',vLinkGenLinkerConstSectionName,'|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('vLinkGen')/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*"!][!//
[!VAR "group" = "as:name(.)"!][!//
[!LOOP "vLinkGenVarSectionGroup/*"!][!//
[!VAR "init" = "vLinkGenVarSectionGroupInit"!][!//
[!IF "vLinkGenVarSectionGroupInitStage='POWER_ON' and $init!='NONE'"!][!//
[!VAR "init" = "concat('POWER_',$init)"!][!//
[!ENDIF!][!//
[!LOOP "node:refs(vLinkGenVarSectionGroupRef/*)"!][!//
[!IF "node:exists(vLinkGenLinkerVarSectionName)"!][!//
[!VAR "fast" = "''"!][!//
[!IF "vLinkGenLinkerVarSectionFast='true'"!][!VAR "fast" = "'FAST_'"!][!ENDIF!][!//
[!VAR "linker" = "concat($linker,$group,':',$fast,$init,'=',vLinkGenLinkerVarSectionName,'|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
