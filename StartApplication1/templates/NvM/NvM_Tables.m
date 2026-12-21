[!NOCODE!][!//
[!/* The no-job sentinel equals the size of the respective Csm table.
     With the integrity buffer off, the RAM integrity pointer is omitted
     from both the C structure and each initializer. */!]
[!MACRO "JobTable", "jobs"="", "size"=""!][!//
{
[!VAR "i" = "0"!][!//
[!LOOP "text:split($jobs,'|')"!][!//
[!VAR "i" = "$i+1"!][!//
  {
    [!"substring-before(.,':')"!]u,
    [!"substring-after(.,':')"!]u
  }[!IF "$i<$size"!],[!ENDIF!]
[!ENDLOOP!][!//
};
[!ENDMACRO!][!//

[!MACRO "JobIndex", "jobs"="", "refs"=""!][!NOCODE!][!//
[!VAR "jobKey" = "substring-before(substring-after($refs,concat('|',$block,'=')),'|')"!][!//
[!VAR "jobIndex" = "0"!][!//
[!LOOP "text:split($jobs,'|')"!][!//
[!IF ".=$jobKey"!][!BREAK!][!ENDIF!][!//
[!VAR "jobIndex" = "$jobIndex+1"!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "MultiBlock"!][!//
  { /* ID 0, MultiBlockRequest */
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
[!IF "$vendorBuffer='true'"!][!//
    NULL_PTR,
[!ENDIF!][!//
    NULL_PTR,
    { 0u },
    0x0001u,
    0U,
    0U,
    [!"$numCrypto"!]u,
    0u,
    [!"$numMac"!]u,
    0u,
    255u,
    0u,
    NVM_BLOCK_NATIVE,
    NVM_BLOCK_DATA_INTEGRITY_OFF
  },
[!ENDMACRO!][!//

[!MACRO "Descriptor"!][!//
[!CALL "Integrity"!][!//
[!CALL "Addresses"!][!//
[!CALL "ResolveTarget"!][!//
[!CALL "Callbacks"!][!//
[!VAR "integrityPtr" = "'NULL_PTR'"!][!//
[!VAR "comparePtr" = "'NULL_PTR'"!][!//
[!IF "$id!=1"!][!//
[!IF "$permanent='true' or $explicitSync='true'"!][!//
[!IF "$hasCrc='true'"!][!VAR "integrityPtr" = "concat($block,'_Crc')"!][!//
[!ELSEIF "$hasMac='true'"!][!VAR "integrityPtr" = "concat($block,'_Mac')"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$crcCompare='true'"!][!VAR "comparePtr" = "concat($block,'_CompCrc')"!][!//
[!ELSEIF "$macCompare='true'"!][!VAR "comparePtr" = "concat($block,'_CompMac')"!][!ENDIF!][!//
[!ENDIF!][!//
  { /* ID [!"$id"!], [!"$block"!] -> [!"$destination"!] */
    [!"$ramAddr"!],
    [!"$romAddr"!],
    [!"$init"!],
    [!"$initExt"!],
    [!"$job"!],
    [!"$jobExt"!],
    [!"$getMirror"!],
    [!"$setMirror"!],
    [!"$beforeWrite"!],
    [!"$afterRead"!],
[!IF "$vendorBuffer='true'"!][!//
    [!"$integrityPtr"!],
[!ENDIF!][!//
    [!"$comparePtr"!],
[!CALL "Flags"!][!//
    [!"$nvNumber"!],
    [!"$lengthExpr"!],
[!IF "$ciphered='true'"!][!//
[!CALL "JobIndex", "jobs"="$cryptoJobs", "refs"="$cryptoRefs"!][!//
    [!"$storedLength"!]u,
    [!"num:i($jobIndex)"!]u,
[!ELSE!][!//
    [!"$lengthExpr"!],
    [!"$numCrypto"!]u,
[!ENDIF!][!//
[!IF "$hasMac='true'"!][!//
[!CALL "JobIndex", "jobs"="$macJobs", "refs"="$macRefs"!][!//
    [!"num:i($macSize)"!]u,
    [!"num:i($jobIndex)"!]u,
[!ELSE!][!//
    0u,
    [!"$numMac"!]u,
[!ENDIF!][!//
    [!"num:i(NvMNvBlockNum)"!]u,
    [!"num:i(NvMBlockJobPriority)"!]u,
    MEMIF_[!"$device"!],
    [!"NvMBlockManagementType"!],
    [!"$integrity"!]
  }[!IF "$id+1<$total"!],[!ENDIF!]
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
