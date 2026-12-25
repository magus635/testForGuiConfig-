[!INCLUDE "MemMap_Project.m"!][!//
[!INCLUDE "MemMap_Options.m"!][!//
[!/* The manifest explicitly requests optional project-relative user files.
     The adapter passes the file contents back as plain text, never as EB. */!]
[!IF "string-length(as:modconf('MemMap')/MemMapGeneral/MemMapPreUserConfigFile)>0"!][!//
@PreConfig|[!"as:modconf('MemMap')/MemMapGeneral/MemMapPreUserConfigFile"!]
[!ENDIF!][!//
[!IF "string-length(as:modconf('MemMap')/MemMapGeneral/MemMapPostUserConfigFile)>0"!][!//
@PostConfig|[!"as:modconf('MemMap')/MemMapGeneral/MemMapPostUserConfigFile"!]
[!ENDIF!][!//
[!INCLUDE "MemMap_Allocation.m"!][!//
[!/* Exclusions apply to the standalone files only. The compatibility
     header still collects eligible BSW sections from their implementations. */!]
[!VAR "excludedHeaders" = "text:tolower('|Brs_MemMap.h|CanTrcv_MemMap.h|Mcall_MemMap.h|MemMap_Cfg.h|Os_MemMap.h|Resource_MemMap.h|vBRS_MemMap.h|vSet_MemMap.h|VTTMemMap_MemMap.h|VX1000_MemMap.h|')"!][!//
[!INCLUDE "MemMap_Resolve.m"!][!//
[!INCLUDE "MemMap_Implementations.m"!][!//
[!CALL "AsrSections"!][!//
[!CALL "AdditionalSections"!][!//
[!IF "$legacyMcal='true'"!][!//
[!INCLUDE "MemMap_Mcal.m"!][!//
[!CALL "McalHeaders"!][!//
[!ENDIF!][!//
[!IF "$moduleMode!='NON'"!][!//
[!IF "$legacyMcal='true'"!][!//
[!IF "not(contains($ownedFiles,'|Dsadc_MemMap.h|'))"!][!//
Dsadc_MemMap.h|@driver
[!ENDIF!][!//
[!IF "not(contains($ownedFiles,'|Rdc_MemMap.h|'))"!][!//
Rdc_MemMap.h|@driver
[!ENDIF!][!//
[!IF "not(contains($ownedFiles,'|Sdk_MemMap.h|'))"!][!//
Sdk_MemMap.h|@driver
[!ENDIF!][!//
[!ENDIF!][!//
[!LOOP "as:modconf('MemMapInput')/modules/*"!][!//
[!VAR "filename" = "concat(.,'_MemMap.h')"!][!//
[!IF "not(contains('|MemMap|EcuC|vBaseEnv|vLinkGen|',concat('|',.,'|'))) and not(contains($ownedFiles,concat('|',$filename,'|')))"!][!//
[!IF "not(contains($excludedHeaders,concat('|',text:tolower($filename),'|'))) and not($legacyMcal='true' and contains('|Dsadc|Rdc|Sdk|',concat('|',.,'|')))"!][!//
[!"$filename"!]|@companion
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "not(contains($ownedFiles,'|WdgIf_MemMap.h|')) and not(contains(concat('|',text:join(modules/*,'|'),'|'),'|WdgIf|'))"!][!//
WdgIf_MemMap.h|@empty
[!ENDIF!][!//
[!ENDIF!][!//
