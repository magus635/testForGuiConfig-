[!NOCODE!][!//
[!/* Checks from the NvM block, integrity and Csm job validators.
     Run once per descriptor, before allocating RAM or indexing job pairs. */!]
[!MACRO "ValidateBlock"!][!NOCODE!][!//
[!IF "$hasCrc='true'"!][!//
[!IF "not(node:exists(NvMBlockCrcType)) or (NvMBlockCrcType!='NVM_CRC16' and NvMBlockCrcType!='NVM_CRC32')"!][!//
[!ERROR!]NvM block [!"as:name(.)"!] requires NvMBlockCrcType NVM_CRC16 or NVM_CRC32.[!ENDERROR!]
[!ENDIF!][!//
[!IF "$hasMac='true' or node:exists(NvMCsmMacVerificationJobReference) or node:exists(NvMCsmMacSize)"!][!//
[!ERROR!]NvM block [!"as:name(.)"!] cannot combine CRC with a MAC.[!ENDERROR!]
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$explicitSync='true' and $vendorBuffer='false'"!][!//
[!ERROR!]Explicit synchronization of [!"as:name(.)"!] requires NvMDataIntegrityIntBuffer.[!ENDERROR!]
[!ENDIF!][!//
[!IF "$ciphered='true'"!][!//
[!IF "$storedLength<NvMNvBlockLength or ($storedLength mod 16)!=0"!][!//
[!ERROR!]NvMNvBlockNVRAMDataLength of [!"as:name(.)"!] must cover the block and be a multiple of 16.[!ENDERROR!]
[!ENDIF!][!//
[!IF "not(node:exists(node:ref(node:ref(NvMCsmEncryptionJobReference)/CsmJobPrimitiveRef)/CsmEncrypt)) or not(node:exists(node:ref(node:ref(NvMCsmDecryptionJobReference)/CsmJobPrimitiveRef)/CsmDecrypt))"!][!//
[!ERROR!]Check the CsmEncrypt and CsmDecrypt primitives of [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!ELSEIF "node:exists(NvMCsmDecryptionJobReference)"!][!//
[!ERROR!]Missing encryption job for [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!IF "$hasMac='true'"!][!//
[!IF "not(node:exists(node:ref(node:ref(NvMCsmMacGenerationJobReference)/CsmJobPrimitiveRef)/CsmMacGenerate)) or not(node:exists(node:ref(node:ref(NvMCsmMacVerificationJobReference)/CsmJobPrimitiveRef)/CsmMacVerify))"!][!//
[!ERROR!]Check the CsmMacGenerate and CsmMacVerify primitives of [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!ELSEIF "node:exists(NvMCsmMacVerificationJobReference) or node:exists(NvMCsmMacSize)"!][!//
[!ERROR!]Missing MAC generation job for [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
