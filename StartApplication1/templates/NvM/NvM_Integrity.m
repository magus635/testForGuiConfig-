[!NOCODE!][!//
[!/* Util.getDataIntegrityType, ENvmBlockDataIntegrityType and
     NvmBlockDescriptionFactory.setCommonBlockDescPart. Sizes are bytes. */!]
[!MACRO "Integrity"!][!NOCODE!][!//
[!VAR "hasCrc" = "NvMBlockUseCrc='true'"!][!//
[!VAR "hasMac" = "node:exists(NvMCsmMacGenerationJobReference)"!][!//
[!VAR "ciphered" = "node:exists(NvMCsmEncryptionJobReference)"!][!//
[!VAR "explicitSync" = "NvMBlockUseSyncMechanism='true'"!][!//
[!VAR "crcSize" = "0"!][!//
[!VAR "macSize" = "0"!][!//
[!VAR "integrity" = "'NVM_BLOCK_DATA_INTEGRITY_OFF'"!][!//
[!IF "$hasCrc='true' and NvMBlockCrcType='NVM_CRC16'"!][!//
[!VAR "crcSize" = "2"!][!//
[!VAR "integrity" = "'NVM_BLOCK_CRC_16_ON'"!][!//
[!ELSEIF "$hasCrc='true' and NvMBlockCrcType='NVM_CRC32'"!][!//
[!VAR "crcSize" = "4"!][!//
[!VAR "integrity" = "'NVM_BLOCK_CRC_32_ON'"!][!//
[!ENDIF!][!//
[!IF "$hasMac='true'"!][!//
[!VAR "crcSize" = "0"!][!//
[!VAR "integrity" = "'NVM_BLOCK_MAC_ON'"!][!//
[!ENDIF!][!//
[!IF "node:exists(NvMCsmMacSize)"!][!VAR "macSize" = "num:i(NvMCsmMacSize)"!][!ENDIF!][!//
[!VAR "crcCompare" = "$hasCrc='true' and NvMBlockUseCRCCompMechanism='true'"!][!//
[!VAR "macCompare" = "$hasMac='true' and node:exists(NvMBlockUseMACCompMechanism) and NvMBlockUseMACCompMechanism='true'"!][!//
[!VAR "storedLength" = "num:i(NvMNvBlockLength)"!][!//
[!IF "$ciphered='true'"!][!//
[!IF "not(node:exists(NvMNvBlockNVRAMDataLength))"!][!ERROR!]NvM block [!"as:name(.)"!] requires NvMNvBlockNVRAMDataLength.[!ENDERROR!][!ENDIF!]
[!VAR "storedLength" = "num:i(NvMNvBlockNVRAMDataLength)"!][!//
[!ENDIF!][!//
[!VAR "workSize" = "num:i(NvMNvBlockLength+$crcSize+$macSize)"!][!//
[!VAR "nvSize" = "num:i($storedLength+$crcSize+$macSize)"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!/* Java indexes unique pairs of Csm jobs in block ID order. The number
     of unique pairs doubles as the sentinel for a block without a job. */!]
[!MACRO "CsmPair", "group"="", "producer"="", "consumer"=""!][!NOCODE!][!//
[!VAR "pair" = "concat(num:i($producer),':',num:i($consumer))"!][!//
[!IF "$group='crypto'"!][!//
[!IF "not(contains($cryptoJobs,concat('|',$pair,'|')))"!][!//
[!VAR "cryptoJobs" = "concat($cryptoJobs,$pair,'|')"!][!//
[!VAR "numCrypto" = "num:i($numCrypto+1)"!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!IF "not(contains($macJobs,concat('|',$pair,'|')))"!][!//
[!VAR "macJobs" = "concat($macJobs,$pair,'|')"!][!//
[!VAR "numMac" = "num:i($numMac+1)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "RegisterJobs"!][!NOCODE!][!//
[!IF "$ciphered='true'"!][!//
[!IF "not(node:exists(node:ref(NvMCsmEncryptionJobReference)/CsmJobId)) or not(node:exists(node:ref(NvMCsmDecryptionJobReference)/CsmJobId))"!][!ERROR!]Incomplete Csm encryption/decryption job pair for [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!CALL "CsmPair", "group"="'crypto'", "producer"="node:ref(NvMCsmEncryptionJobReference)/CsmJobId", "consumer"="node:ref(NvMCsmDecryptionJobReference)/CsmJobId"!][!//
[!VAR "cryptoRefs" = "concat($cryptoRefs,as:name(.),'=',$pair,'|')"!][!//
[!IF "$nvSize>$cryptoLength"!][!VAR "cryptoLength" = "$nvSize"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$hasMac='true'"!][!//
[!IF "not(node:exists(node:ref(NvMCsmMacGenerationJobReference)/CsmJobId)) or not(node:exists(node:ref(NvMCsmMacVerificationJobReference)/CsmJobId)) or $macSize=0"!][!ERROR!]Incomplete Csm MAC job pair or length for [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!CALL "CsmPair", "group"="'mac'", "producer"="node:ref(NvMCsmMacGenerationJobReference)/CsmJobId", "consumer"="node:ref(NvMCsmMacVerificationJobReference)/CsmJobId"!][!//
[!VAR "macRefs" = "concat($macRefs,as:name(.),'=',$pair,'|')"!][!//
[!ENDIF!][!//
[!IF "$macSize>$maxMac"!][!VAR "maxMac" = "$macSize"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
