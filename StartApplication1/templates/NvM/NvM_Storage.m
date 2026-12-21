[!NOCODE!][!//
[!/* NvMNvramBlockIdentifier indexes the NvM table. The target block
     supplies its own already-aligned FeeBlockNumber or EaBlockNumber.
     Resolve within the module's collection, since the first configured
     block can have exactly the same short name as its container type. */!]
[!VAR "targets" = "'|'"!][!//
[!VAR "datasetBits" = "num:i(as:modconf('NvM')/NvMCommon/NvMDatasetSelectionBits)"!][!//
[!VAR "stride" = "bit:shl(1,$datasetBits)"!][!//
[!MACRO "ResolveTarget"!][!NOCODE!][!//
[!VAR "device" = "''"!][!//
[!VAR "deviceNumber" = "-1"!][!//
[!VAR "deviceSize" = "-1"!][!//
[!VAR "deviceImmediate" = "''"!][!//
[!IF "string-length(NvMTargetBlockReference/NvMEaRef/NvMNameOfEaBlock)>0"!][!//
[!VAR "targetRef" = "NvMTargetBlockReference/NvMEaRef/NvMNameOfEaBlock"!][!//
[!VAR "device" = "$eaApi"!][!//
[!VAR "destination" = "text:split($targetRef,'/')[last()]"!][!//
[!IF "not(string:ends-with($targetRef,concat('/Ea/',$destination)))"!][!ERROR!]Invalid Ea reference [!"$targetRef"!] for [!"$block"!].[!ENDERROR!][!ENDIF!][!//
[!LOOP "as:modconf('Ea')/EaBlockConfiguration/*[as:name(.)=$destination]"!][!//
[!VAR "deviceNumber" = "num:i(EaBlockNumber)"!][!//
[!VAR "deviceSize" = "num:i(EaBlockSize)"!][!//
[!IF "node:exists(EaImmediateData)"!][!VAR "deviceImmediate" = "EaImmediateData"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSEIF "string-length(NvMTargetBlockReference/NvMFeeRef/NvMNameOfFeeBlock)>0"!][!//
[!VAR "targetRef" = "NvMTargetBlockReference/NvMFeeRef/NvMNameOfFeeBlock"!][!//
[!VAR "device" = "$feeApi"!][!//
[!VAR "destination" = "text:split($targetRef,'/')[last()]"!][!//
[!IF "not(string:ends-with($targetRef,concat('/Fee/',$destination)))"!][!ERROR!]Invalid Fee reference [!"$targetRef"!] for [!"$block"!].[!ENDERROR!][!ENDIF!][!//
[!LOOP "as:modconf('Fee')/FeeBlockConfiguration/*[as:name(.)=$destination]"!][!//
[!VAR "deviceNumber" = "num:i(FeeBlockNumber)"!][!//
[!VAR "deviceSize" = "num:i(FeeBlockSize)"!][!//
[!IF "node:exists(FeeImmediateData)"!][!VAR "deviceImmediate" = "FeeImmediateData"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
[!ERROR!]Missing Fee or Ea target for NvM block [!"$block"!].[!ENDERROR!]
[!ENDIF!][!//
[!IF "$deviceNumber<0"!][!ERROR!]Unresolved target [!"$targetRef"!] for NvM block [!"$block"!].[!ENDERROR!][!ENDIF!]
[!IF "contains($targets,concat('|',$targetRef,'|'))"!][!ERROR!]More than one NvM block references [!"$targetRef"!] at [!"$block"!].[!ENDERROR!][!ENDIF!]
[!VAR "targets" = "concat($targets,$targetRef,'|')"!][!//
[!IF "($deviceNumber mod $stride)!=0"!][!ERROR!]NvM block [!"$block"!] requires target number [!"$deviceNumber"!] aligned to [!"num:i($stride)"!].[!ENDERROR!][!ENDIF!]
[!IF "$deviceSize!=$nvSize"!][!ERROR!]NvM block [!"$block"!] needs [!"$nvSize"!] bytes including integrity data. [!"$destination"!] provides [!"$deviceSize"!].[!ENDERROR!][!ENDIF!]
[!IF "($deviceImmediate='true' and NvMBlockJobPriority!=0) or ($deviceImmediate='false' and NvMBlockJobPriority=0)"!][!//
[!ERROR!]Immediate data of [!"$destination"!] conflicts with NvMBlockJobPriority of [!"$block"!].[!ENDERROR!]
[!ENDIF!][!//
[!IF "NvMNvBlockNum<1"!][!ERROR!]Invalid number of NV copies for [!"$block"!].[!ENDERROR!][!ENDIF!][!//
[!IF "NvMNvBlockNum>$stride"!][!ERROR!]Not enough NvMDatasetSelectionBits for block [!"$block"!].[!ENDERROR!][!ENDIF!]
[!IF "(NvMBlockManagementType='NVM_BLOCK_NATIVE' and NvMNvBlockNum!=1) or (NvMBlockManagementType='NVM_BLOCK_REDUNDANT' and NvMNvBlockNum!=2)"!][!//
[!ERROR!]NvMNvBlockNum of [!"$block"!] conflicts with its management type.[!ENDERROR!]
[!ENDIF!][!//
[!VAR "nvNumber" = "concat('0x',text:toupper(substring-after(num:inttohex($deviceNumber,4),'0x')),'u')"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
