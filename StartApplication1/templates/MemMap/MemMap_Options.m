[!NOCODE!][!//
[!VAR "moduleMode" = "as:modconf('MemMap')/MemMapGeneral/MemMapGeneration"!][!//
[!VAR "compatMode" = "as:modconf('MemMap')/MemMapGeneral/MemMapCompatibilityGeneration"!][!//
[!VAR "errorLevel" = "as:modconf('MemMap')/MemMapGeneral/MemMapErrorChecks"!][!//
[!VAR "usePragmas" = "as:modconf('MemMap')/MemMapGeneral/MemMapGeneratePragmas='true'"!][!//
[!VAR "useFast" = "as:modconf('MemMap')/MemMapGeneral/MemMapGeneratePragmasForNearAddressing='true'"!][!//
[!VAR "withOs" = "contains(concat('|',text:join(as:modconf('MemMapInput')/modules/*,'|'),'|'),'|Os|')"!][!//
[!ENDNOCODE!][!//
