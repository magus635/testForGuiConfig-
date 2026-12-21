[!NOCODE!][!//
[!INCLUDE "NvM_Integrity.m"!][!//
[!INCLUDE "NvM_Validate.m"!][!//
[!/* The generated table is indexed directly by NvM_BlockIdType. Its
     synthetic MultiBlockRequest occupies slot 0. The config block is ID 1. */!]
[!VAR "blocks" = "node:order(as:modconf('NvM')/NvMBlockDescriptor/*,'NvMNvramBlockIdentifier')"!][!//
[!VAR "total" = "num:i(count($blocks)+1)"!][!//
[!VAR "vendorBuffer" = "NvMCommonVendorParams/NvMDataIntegrityIntBuffer='true'"!][!//
[!VAR "forward" = "NvMCommonVendorParams/NvMJobForwardingToMemoryCore='true'"!][!//
[!VAR "repair" = "NvMCommon/NvMRepairRedundantBlocksApi='true'"!][!//
[!VAR "ramStatus" = "NvMCommon/NvMSetRamBlockStatusApi='true'"!][!//
[!VAR "detReport" = "NvMCommon/NvMDevErrorDetect='true'"!][!//
[!VAR "detDetect" = "$detReport='true' or NvMCommon/NvMSafeBswChecks='true'"!][!//
[!VAR "asr440" = "NvMCommon/NvMUseAsr440CallbackInterface='true'"!][!//
[!VAR "multiNotify" = "NvMCommon/NvMBswMMultiBlockJobStatusInformation='true'"!][!//
[!VAR "blockNotify" = "false()"!][!//
[!VAR "useRte" = "false()"!][!//
[!VAR "useCrc16" = "false()"!][!//
[!VAR "useCrc32" = "false()"!][!//
[!VAR "calcRamCrc" = "false()"!][!//
[!VAR "hasImmediate" = "false()"!][!//
[!VAR "stdMax" = "0"!][!//
[!VAR "immediateMax" = "0"!][!//
[!VAR "syncMax" = "0"!][!//
[!VAR "maxMac" = "0"!][!//
[!VAR "cryptoLength" = "0"!][!//
[!VAR "cryptoJobs" = "'|'"!][!//
[!VAR "macJobs" = "'|'"!][!//
[!VAR "cryptoRefs" = "'|'"!][!//
[!VAR "macRefs" = "'|'"!][!//
[!VAR "numCrypto" = "num:i(0)"!][!//
[!VAR "numMac" = "num:i(0)"!][!//
[!VAR "expectedId" = "1"!][!//
[!IF "$total=1"!][!ERROR "NvM needs a configuration ID block with ID 1"!][!ENDIF!][!//
[!LOOP "$blocks"!][!//
[!IF "num:i(NvMNvramBlockIdentifier)!=$expectedId"!][!ERROR!]NvM block [!"as:name(.)"!] has ID [!"NvMNvramBlockIdentifier"!]. Expected [!"num:i($expectedId)"!] in the contiguous ID sequence.[!ENDERROR!][!ENDIF!]
[!VAR "expectedId" = "$expectedId+1"!][!//
[!CALL "Integrity"!][!//
[!CALL "ValidateBlock"!][!//
[!CALL "RegisterJobs"!][!//
[!IF "NvMBswMBlockStatusInformation='true'"!][!VAR "blockNotify" = "true()"!][!ENDIF!][!//
[!IF "NvMUseServicePorts='true' and (NvMUseJobendCallback='true' or NvMUseInitCallback='true')"!][!VAR "useRte" = "true()"!][!ENDIF!][!//
[!IF "$crcSize=2"!][!VAR "useCrc16" = "true()"!][!ENDIF!][!//
[!IF "$crcSize=4"!][!VAR "useCrc32" = "true()"!][!ENDIF!][!//
[!IF "node:exists(NvMCalcRamBlockCrc) and NvMCalcRamBlockCrc='true'"!][!//
[!VAR "calcRamCrc" = "true()"!][!//
[!IF "$explicitSync='true' and $workSize>$syncMax"!][!VAR "syncMax" = "$workSize"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "immediate" = "NvMBlockJobPriority=0"!][!//
[!IF "$immediate='true'"!][!VAR "hasImmediate" = "true()"!][!ENDIF!][!//
[!VAR "buffered" = "$explicitSync='true' or ($repair='true' and NvMBlockManagementType='NVM_BLOCK_REDUNDANT') or ($vendorBuffer='true' and ($hasCrc='true' or $hasMac='true')) or ($forward='true' and $ciphered='false')"!][!//
[!IF "$buffered='true'"!][!//
[!IF "$immediate='true'"!][!//
[!IF "$workSize>$immediateMax"!][!VAR "immediateMax" = "$workSize"!][!ENDIF!][!//
[!ELSEIF "$workSize>$stdMax"!][!VAR "stdMax" = "$workSize"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "useBswM" = "$blockNotify='true' or $multiNotify='true'"!][!//
[!VAR "checkId" = "node:exists(NvMCommon/NvMUseBlockIdCheck) and NvMCommon/NvMUseBlockIdCheck='true' and count(NvMBlockDescriptor/*[NvMBlockUseCrc='true'])>0"!][!//
[!VAR "standardQueue" = "num:i(NvMCommon/NvMSizeStandardJobQueue)"!][!//
[!VAR "immediateQueue" = "num:i(0)"!][!//
[!IF "NvMCommon/NvMApiConfigClass='NVM_API_CONFIG_CLASS_1'"!][!VAR "standardQueue" = "num:i(1)"!][!//
[!ELSEIF "node:exists(NvMCommon/NvMSizeImmediateJobQueue)"!][!VAR "immediateQueue" = "num:i(NvMCommon/NvMSizeImmediateJobQueue)"!][!ENDIF!][!//

[!MACRO "Std", "value"=""!][!IF "$value='true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ENDMACRO!]
[!MACRO "BswMInclude"!][!//
[!IF "$useBswM='true'"!][!//
#include "BswM_NvM.h"
[!ENDIF!][!//
[!ENDMACRO!][!//
[!MACRO "CallbackIncludes"!][!//
[!LOOP "as:modconf('NvM')/NvMCommonVendorParams/NvMCfgCbkIncludeList/*"!][!//
#include "[!"."!]"
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
