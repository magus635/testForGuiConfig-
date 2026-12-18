[!NOCODE!][!//
[!/* DID -> operation -> operation class -> signal operation.
     One class can span several signals, so the final class is the end offset. */!]
[!VAR "didCount" = "0"!][!//
[!VAR "anyRead" = "'false'"!][!//
[!VAR "ioCount" = "0"!][!//
[!VAR "didLookup" = "''"!][!//
[!VAR "didRows" = "''"!][!//
[!VAR "opRows" = "''"!][!//
[!VAR "classRows" = "''"!][!//
[!VAR "signalRows" = "''"!][!//
[!VAR "ioRows" = "''"!][!//
[!VAR "ioDescriptors" = "''"!][!//
[!VAR "combinedRows" = "''"!][!//
[!VAR "didWrappers" = "''"!][!//
[!VAR "didRanges" = "''"!][!//
[!VAR "didRangeRefs" = "''"!][!//
[!VAR "opIndex" = "0"!][!//
[!VAR "classIndex" = "0"!][!//
[!VAR "signalIndex" = "0"!][!//
[!VAR "ioFlags" = "'|'"!][!//
[!VAR "defaultEndian" = "DcmConfigSet/DcmGeneral/DcmDspDataDefaultEndianness"!][!//

[!MACRO "DidOp", "operations"=""!][!NOCODE!][!//
[!VAR "code" = "text:toupper(substring-after(num:inttohex($operations,2),'0x'))"!][!//
[!VAR "opRows" = "concat($opRows,'{ ',$preIndex,'u, ',num:i($classIndex),'u, 0x',$code,'u };')"!][!//
[!VAR "opIndex" = "$opIndex+1"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "DidClass", "action"=""!][!NOCODE!][!//
[!VAR "classRows" = "concat($classRows,'{ ',num:i($signalIndex),'u };')"!][!//
[!VAR "classIndex" = "$classIndex+1"!][!//
[!LOOP "node:order(DcmDspDidSignal/*,'DcmDspDidDataPos')"!][!//
[!SELECT "node:ref(DcmDspDidDataRef)"!][!//
[!IF "$action!='ConditionCheckRead' or DcmDspDataConditionCheckReadFncUsed='true'"!][!//
[!VAR "port" = "as:name(.)"!][!//
[!VAR "method" = "concat($port,'_',$action)"!][!//
[!VAR "api" = "concat('Rte_Call_DataServices_',$method)"!][!//
[!VAR "width" = "num:i(ceiling(DcmDspDataSize div 8))"!][!//
[!VAR "async" = "contains(DcmDspDataUsePort,'ASYNCH')"!][!//
[!VAR "format" = "DcmDspDataType"!][!//
[!VAR "endian" = "$defaultEndian"!][!//
[!IF "node:exists(DcmDspDataEndianness)"!][!VAR "endian" = "DcmDspDataEndianness"!][!ENDIF!][!//
[!IF "$action='ReadData' or $action='WriteData'"!][!//
[!IF "$format='UINT8_N' or $format='UINT8_DYN'"!][!//
[!IF "$action='ReadData'"!][!VAR "opType" = "'0x0001u'"!][!IF "$async='true'"!][!VAR "opType" = "'0x0002u'"!][!ENDIF!][!//
[!ELSE!][!VAR "opType" = "'0x1001u'"!][!IF "$async='true'"!][!VAR "opType" = "'0x1002u'"!][!ENDIF!][!ENDIF!][!//
[!ELSE!][!//
[!VAR "api" = "concat('Dcm_DidMgr_',$method)"!][!//
[!IF "$action='ReadData'"!][!VAR "opType" = "'0x0007u'"!][!ELSE!][!VAR "opType" = "'0x1002u'"!][!ENDIF!][!//
[!VAR "spec" = "concat($method,':',$action,':',$format,':',$width,':',$endian,':',$async,';')"!][!//
[!IF "not(contains($didWrappers,$spec))"!][!VAR "didWrappers" = "concat($didWrappers,$spec)"!][!ENDIF!][!//
[!ENDIF!][!//
[!ELSEIF "$action='ConditionCheckRead'"!][!//
[!VAR "width" = "num:i(0)"!][!//
[!VAR "opType" = "'0x0200u'"!][!//
[!IF "$async='true'"!][!VAR "opType" = "'0x0201u'"!][!ENDIF!][!//
[!ELSEIF "$action='ShortTermAdjustment'"!][!//
[!VAR "opType" = "'0x2004u'"!][!//
[!ELSE!][!VAR "opType" = "'0x2003u'"!][!ENDIF!][!//
[!VAR "signalRows" = "concat($signalRows,'{ ((Dcm_DidMgrOpFuncType)(',$api,')), ',$width,'u, ',$width,'u, ',$opType,' };')"!][!//
[!VAR "signalIndex" = "$signalIndex+1"!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!IF "$useDid='true'"!][!//
[!VAR "lastDid" = "-1"!][!//
[!LOOP "node:order(DcmConfigSet/DcmDsp/DcmDspDid/*[DcmDspDidUsed='true'],'DcmDspDidIdentifier')"!][!//
[!VAR "didId" = "num:i(DcmDspDidIdentifier)"!][!//
[!IF "$lastDid=$didId"!][!ERROR!]Duplicate diagnostic identifier [!"$didId"!].[!ENDERROR!][!ENDIF!]
[!VAR "lastDid" = "$didId"!][!//
[!IF "not(node:refexists(DcmDspDidInfoRef))"!][!ERROR!]Missing DcmDspDidInfoRef on DID [!"$didId"!].[!ENDERROR!][!ENDIF!][!//
[!VAR "info" = "node:ref(DcmDspDidInfoRef)"!][!//
[!VAR "read" = "count($info/DcmDspDidAccess/DcmDspDidRead)>0 and $svc22='true'"!][!//
[!VAR "write" = "count($info/DcmDspDidAccess/DcmDspDidWrite)>0 and $svc2E='true'"!][!//
[!VAR "control" = "count($info/DcmDspDidAccess/DcmDspDidControl)>0 and $svc2F='true'"!][!//
[!VAR "accessMask" = "0"!][!//
[!IF "$read='true'"!][!VAR "accessMask" = "$accessMask+1"!][!ENDIF!][!//
[!IF "$write='true'"!][!VAR "accessMask" = "$accessMask+2"!][!ENDIF!][!//
[!IF "$control='true'"!][!VAR "accessMask" = "$accessMask+4"!][!ENDIF!][!//
[!IF "$accessMask>0"!][!//
[!VAR "dataBits" = "0"!][!//
[!VAR "hasCheck" = "0"!][!//
[!LOOP "node:order(DcmDspDidSignal/*,'DcmDspDidDataPos')"!][!//
[!IF "not(node:refexists(DcmDspDidDataRef))"!][!ERROR!]Unresolved data of signal [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!IF "DcmDspDidDataPos<$dataBits"!][!ERROR!]Overlapping signals on DID [!"$didId"!].[!ENDERROR!][!ENDIF!]
[!VAR "dataBits" = "num:i(DcmDspDidDataPos)+num:i(node:ref(DcmDspDidDataRef)/DcmDspDataSize)"!][!//
[!IF "node:ref(DcmDspDidDataRef)/DcmDspDataConditionCheckReadFncUsed='true'"!][!VAR "hasCheck" = "1"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$dataBits=0"!][!ERROR!]No data on active DID [!"$didId"!].[!ENDERROR!][!ENDIF!]
[!VAR "bytes" = "num:i(ceiling($dataBits div 8))"!][!//
[!VAR "didLookup" = "concat($didLookup,'0x',text:toupper(substring-after(num:inttohex($didId,4),'0x')),'u;')"!][!//
[!VAR "extraRef" = "num:i(0)"!][!//
[!IF "$control='true'"!][!VAR "extraRef" = "num:i($ioCount)"!][!ENDIF!][!//
[!VAR "didRows" = "concat($didRows,'{ ',$bytes,'u, ',$bytes,'u, ',$bytes,'u, ',num:i($opIndex),'u, ',$extraRef,'u, ',num:inttohex($accessMask,2),'u };')"!][!//
[!VAR "didCount" = "$didCount+1"!][!//
[!IF "$read='true'"!][!//
[!VAR "anyRead" = "'true'"!][!//
[!CALL "Access", "sessionRefs"="text:join($info/DcmDspDidAccess/DcmDspDidRead/DcmDspDidReadSessionRef/*,'|')", "securityRefs"="text:join($info/DcmDspDidAccess/DcmDspDidRead/DcmDspDidReadSecurityLevelRef/*,'|')"!][!//
[!CALL "DidOp", "operations"="1+4*$hasCheck"!][!//
[!CALL "DidClass", "action"="'ReadData'"!][!//
[!IF "$hasCheck=1"!][!CALL "DidClass", "action"="'ConditionCheckRead'"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$write='true'"!][!//
[!CALL "Access", "sessionRefs"="text:join($info/DcmDspDidAccess/DcmDspDidWrite/DcmDspDidWriteSessionRef/*,'|')", "securityRefs"="text:join($info/DcmDspDidAccess/DcmDspDidWrite/DcmDspDidWriteSecurityLevelRef/*,'|')"!][!//
[!CALL "DidOp", "operations"="1"!][!//
[!CALL "DidClass", "action"="'WriteData'"!][!//
[!ENDIF!][!//
[!IF "$control='true'"!][!//
[!VAR "ioCount" = "$ioCount+1"!][!//
[!VAR "ioMask" = "0"!][!//
[!VAR "ioList" = "''"!][!//
[!LOOP "$info/DcmDspDidAccess/DcmDspDidControl/*"!][!//
[!CALL "Access", "sessionRefs"="text:join(DcmDspDidControlSessionRef/*,'|')", "securityRefs"="text:join(DcmDspDidControlSecurityLevelRef/*,'|')"!][!//
[!IF "DcmDspDidReturnControlToEcu='true'"!][!VAR "ioList" = "concat($ioList,'ReturnControlToECU;')"!][!VAR "ioMask" = "$ioMask+1"!][!ENDIF!][!//
[!IF "DcmDspDidResetToDefault='true'"!][!VAR "ioList" = "concat($ioList,'ResetToDefault;')"!][!VAR "ioMask" = "$ioMask+2"!][!ENDIF!][!//
[!IF "DcmDspDidFreezeCurrentState='true'"!][!VAR "ioList" = "concat($ioList,'FreezeCurrentState;')"!][!VAR "ioMask" = "$ioMask+4"!][!ENDIF!][!//
[!IF "DcmDspDidShortTermAdjustment='true'"!][!VAR "ioList" = "concat($ioList,'ShortTermAdjustment;')"!][!VAR "ioMask" = "$ioMask+8"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "ioFlags" = "concat($ioFlags,$ioList)"!][!//
[!VAR "ioDescriptors" = "concat($ioDescriptors,num:i($classIndex),':',$preIndex,';')"!][!//
[!VAR "combinedRows" = "concat($combinedRows,'{ ',num:i($ioCount - 1),'u, 0u };')"!][!//
[!CALL "DidOp", "operations"="$ioMask"!][!//
[!IF "contains($ioList,'ReturnControlToECU;')"!][!CALL "DidClass", "action"="'ReturnControlToECU'"!][!ENDIF!][!//
[!IF "contains($ioList,'ResetToDefault;')"!][!CALL "DidClass", "action"="'ResetToDefault'"!][!ENDIF!][!//
[!IF "contains($ioList,'FreezeCurrentState;')"!][!CALL "DidClass", "action"="'FreezeCurrentState'"!][!ENDIF!][!//
[!IF "contains($ioList,'ShortTermAdjustment;')"!][!CALL "DidClass", "action"="'ShortTermAdjustment'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$didCount>0"!][!//
[!/* This field is conditional in Dcm_CfgDidMgrOpInfoIoControlType and
     therefore depends on the complete set of active IO operations. */!]
[!LOOP "text:split($ioDescriptors,';')"!][!//
[!VAR "retRef" = "''"!][!//
[!IF "contains($ioFlags,'ReturnControlToECU;')"!][!VAR "retRef" = "concat(substring-before(.,':'),'u, ')"!][!ENDIF!][!//
[!VAR "ioRows" = "concat($ioRows,'{ ',$retRef,substring-after(.,':'),'u, 0u, 0u };')"!][!//
[!ENDLOOP!][!//
[!VAR "didLookup" = "concat(num:i($didCount),'u;',$didLookup)"!][!//
[!VAR "didRanges" = "'{ 0u, 0u };'"!][!//
[!VAR "didRangeRefs" = "'0u;'"!][!//
[!VAR "classRows" = "concat($classRows,'{ ',num:i($signalIndex),'u };')"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
