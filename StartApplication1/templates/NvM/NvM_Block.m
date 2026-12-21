[!NOCODE!][!//
[!/* Strip only leading address operators. The table stores one '&' for
     application objects and the array name for the generated config RAM. */!]
[!MACRO "Symbol", "expression"=""!][!NOCODE!][!//
[!VAR "symbol" = "string:trim($expression)"!][!//
[!FOR "pos"="1" TO "string-length($symbol)"!][!//
[!IF "not(starts-with($symbol,'&'))"!][!BREAK!][!ENDIF!][!//
[!VAR "symbol" = "string:trim(substring($symbol,2))"!][!//
[!ENDFOR!][!//
[!IF "string-length($symbol)=0"!][!VAR "symbol" = "'NULL_PTR'"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "Addresses"!][!NOCODE!][!//
[!VAR "block" = "as:name(.)"!][!//
[!VAR "id" = "num:i(NvMNvramBlockIdentifier)"!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMRamBlockDataAddress)"!][!//
[!VAR "ram" = "$symbol"!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMRomBlockDataAddress)"!][!//
[!VAR "rom" = "$symbol"!][!//
[!VAR "permanent" = "$ram!='NULL_PTR'"!][!//
[!VAR "hasDefault" = "$rom!='NULL_PTR'"!][!//
[!VAR "autoLength" = "node:exists(NvMAutomaticBlockLength) and NvMAutomaticBlockLength='true' and $permanent='true'"!][!//
[!VAR "checkLength" = "node:exists(NvMBlockLengthCheck) and NvMBlockLengthCheck='true'"!][!//
[!VAR "strictLength" = "node:exists(NvMBlockLengthCheckType) and NvMBlockLengthCheckType='true'"!][!//
[!VAR "lengthExpr" = "concat(num:i(NvMNvBlockLength),'u')"!][!//
[!IF "$autoLength='true'"!][!VAR "lengthExpr" = "concat('(uint16)sizeof(',$ram,')')"!][!ENDIF!][!//
[!VAR "ramAddr" = "'NULL_PTR'"!][!//
[!VAR "romAddr" = "'NULL_PTR'"!][!//
[!IF "$permanent='true'"!][!//
[!VAR "ramAddr" = "concat('(NvM_RamAddressType)&',$ram)"!][!//
[!ELSEIF "$id=1"!][!//
[!VAR "ramAddr" = "concat('(NvM_RamAddressType)',$block,'_RamBlock_au8')"!][!//
[!ENDIF!][!//
[!IF "$id!=1 and $hasDefault='true'"!][!VAR "romAddr" = "concat('(NvM_RomAddressType)&',$rom)"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "Callbacks"!][!NOCODE!][!//
[!VAR "job" = "'NULL_PTR'"!][!//
[!VAR "init" = "'NULL_PTR'"!][!//
[!VAR "initExt" = "'NULL_PTR'"!][!//
[!VAR "beforeWrite" = "'NULL_PTR'"!][!//
[!VAR "afterRead" = "'NULL_PTR'"!][!//
[!VAR "getMirror" = "'NULL_PTR'"!][!//
[!VAR "setMirror" = "'NULL_PTR'"!][!//
[!VAR "ports" = "NvMUseServicePorts='true'"!][!//
[!IF "NvMUseJobendCallback='true'"!][!//
[!IF "$ports='true'"!][!//
[!VAR "job" = "concat('Rte_Call_NvM_RpNotifyJobEnd_',$block,'_JobFinished')"!][!//
[!ELSE!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMSingleBlockCallback)"!][!//
[!VAR "job" = "$symbol"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMSingleBlockCallbackExtended)"!][!//
[!VAR "jobExt" = "$symbol"!][!//
[!IF "$id!=1"!][!//
[!IF "NvMUseInitCallback='true' and $hasDefault='false'"!][!//
[!IF "$ports='true'"!][!//
[!VAR "init" = "concat('Rte_Call_NvM_RpNotifyInit_',$block,'_InitBlock')"!][!//
[!ELSE!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMInitBlockCallback)"!][!//
[!VAR "init" = "$symbol"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMInitBlockCallbackExtended)"!][!//
[!VAR "initExt" = "$symbol"!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMBlockPreWriteTransformCallback)"!][!//
[!VAR "beforeWrite" = "$symbol"!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMBlockPostReadTransformCallback)"!][!//
[!VAR "afterRead" = "$symbol"!][!//
[!ENDIF!][!//
[!IF "$explicitSync='true'"!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMReadRamBlockFromNvCallback)"!][!//
[!VAR "getMirror" = "$symbol"!][!//
[!CALL "Symbol", "expression"="normalize-space(NvMWriteRamBlockToNvCallback)"!][!//
[!VAR "setMirror" = "$symbol"!][!//
[!IF "$getMirror='NULL_PTR' or $setMirror='NULL_PTR'"!][!ERROR!]Missing synchronization callback for [!"$block"!].[!ENDERROR!][!ENDIF!]
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
