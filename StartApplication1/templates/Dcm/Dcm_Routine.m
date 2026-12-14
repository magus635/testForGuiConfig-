[!NOCODE!][!//
[!/* DcmDspRoutineInfo can be shared. Preserve its parameter order separately
     for Start, Stop and RequestResults. The offsets refer to request/response bytes. */!]
[!VAR "ridLookup" = "''"!][!//
[!VAR "ridRows" = "''"!][!//
[!VAR "ridOpRows" = "''"!][!//
[!VAR "ridWrappers" = "''"!][!//
[!VAR "ridIndex" = "0"!][!//
[!VAR "ridCount" = "0"!][!//
[!MACRO "RidSignal", "dir"=""!][!NOCODE!][!//
[!VAR "pos" = "num:i(DcmDspRoutineSignalPos div 8)"!][!//
[!VAR "size" = "num:i(ceiling(DcmDspRoutineSignalLength div 8))"!][!//
[!VAR "format" = "DcmDspRoutineSignalType"!][!//
[!VAR "isOpaque" = "$format='UINT8_N' or $format='UINT8_DYN'"!][!//
[!IF "$isOpaque='false'"!][!VAR "adapter" = "1"!][!ENDIF!][!//
[!VAR "spec" = "concat(as:name(.),'/',text:tolower($format),'/',$size,'/',DcmDspRoutineSignalEndianness,'/',$pos,'|')"!][!//
[!IF "$dir='in'"!][!//
[!IF "$pos<$inSize"!][!ERROR "Overlapping routine input signals"!][!ENDIF!][!//
[!VAR "inSize" = "$pos+$size"!][!//
[!VAR "inSpec" = "concat($inSpec,$spec)"!][!//
[!ELSE!][!//
[!IF "$pos<$outSize"!][!ERROR "Overlapping routine output signals"!][!ENDIF!][!//
[!VAR "outSize" = "$pos+$size"!][!//
[!VAR "outSpec" = "concat($outSpec,$spec)"!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "RidOperation", "op"=""!][!NOCODE!][!//
[!VAR "adapter" = "0"!][!//
[!VAR "inSize" = "0"!][!//
[!VAR "outSize" = "0"!][!//
[!VAR "inSpec" = "''"!][!//
[!VAR "outSpec" = "''"!][!//
[!IF "$op='Start'"!][!//
[!LOOP "node:order(DcmDspStartRoutineIn/DcmDspStartRoutineInSignal/*,'DcmDspRoutineSignalPos')"!][!CALL "RidSignal", "dir"="'in'"!][!ENDLOOP!][!//
[!LOOP "node:order(DcmDspStartRoutineOut/DcmDspStartRoutineOutSignal/*,'DcmDspRoutineSignalPos')"!][!CALL "RidSignal", "dir"="'out'"!][!ENDLOOP!][!//
[!ELSEIF "$op='Stop'"!][!//
[!LOOP "node:order(DcmDspRoutineStopIn/DcmDspRoutineStopInSignal/*,'DcmDspRoutineSignalPos')"!][!CALL "RidSignal", "dir"="'in'"!][!ENDLOOP!][!//
[!LOOP "node:order(DcmDspRoutineStopOut/DcmDspRoutineStopOutSignal/*,'DcmDspRoutineSignalPos')"!][!CALL "RidSignal", "dir"="'out'"!][!ENDLOOP!][!//
[!ELSE!][!//
[!LOOP "node:order(DcmDspRoutineRequestResIn/DcmDspRoutineRequestResInSignal/*,'DcmDspRoutineSignalPos')"!][!CALL "RidSignal", "dir"="'in'"!][!ENDLOOP!][!//
[!LOOP "node:order(DcmDspRoutineRequestResOut/DcmDspRoutineRequestResOutSignal/*,'DcmDspRoutineSignalPos')"!][!CALL "RidSignal", "dir"="'out'"!][!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "ridApi" = "concat('Rte_Call_RoutineServices_',$routine,'_',$op)"!][!//
[!VAR "ridFunc" = "$ridApi"!][!//
[!VAR "kind" = "0"!][!//
[!IF "$inSize>0"!][!VAR "kind" = "$kind+1"!][!ENDIF!][!//
[!IF "$outSize>0"!][!VAR "kind" = "$kind+2"!][!ENDIF!][!//
[!IF "$adapter=1"!][!//
[!VAR "kind" = "9"!][!//
[!VAR "ridFunc" = "concat('Dcm_RidMgr_',$rid,'_',$op)"!][!//
[!IF "string-length($inSpec)=0"!][!VAR "inSpec" = "'-'"!][!ENDIF!][!//
[!IF "string-length($outSpec)=0"!][!VAR "outSpec" = "'-'"!][!ENDIF!][!//
[!VAR "ridWrappers" = "concat($ridWrappers,$ridFunc,':',$ridApi,':',$inSpec,':',$outSpec,';')"!][!//
[!ENDIF!][!//
[!VAR "ridOpRows" = "concat($ridOpRows,'{ ((Dcm_RidMgrOpFuncType)(',$ridFunc,')), ',num:i($inSize),'u, ',num:i($inSize),'u, ',num:i($outSize),'u, ',num:i($outSize),'u, ',num:i($kind),'u, 0u };')"!][!//
[!VAR "ridIndex" = "$ridIndex+1"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!IF "$svc31='true'"!][!//
[!VAR "lastRid" = "-1"!][!//
[!LOOP "node:order(DcmConfigSet/DcmDsp/DcmDspRoutine/*[DcmDspRoutineUsed='true'],'DcmDspRoutineIdentifier')"!][!//
[!VAR "routine" = "as:name(.)"!][!//
[!VAR "rid" = "text:toupper(substring-after(num:inttohex(DcmDspRoutineIdentifier,4),'0x'))"!][!//
[!IF "$rid=$lastRid"!][!ERROR!]Duplicate routine ID 0x[!"$rid"!].[!ENDERROR!][!ENDIF!]
[!VAR "lastRid" = "$rid"!][!//
[!VAR "ridLookup" = "concat($ridLookup,'0x',$rid,'u;')"!][!//
[!VAR "ops" = "1"!][!//
[!VAR "stop" = "DcmDspStopRoutineSupported"!][!//
[!VAR "result" = "DcmDspRequestResultsRoutineSupported"!][!//
[!IF "$stop='true'"!][!VAR "ops" = "$ops+2"!][!ENDIF!][!//
[!IF "$result='true'"!][!VAR "ops" = "$ops+4"!][!ENDIF!][!//
[!IF "not(node:refexists(DcmDspRoutineInfoRef))"!][!ERROR!]Missing routine information for [!"$routine"!].[!ENDERROR!][!ENDIF!]
[!SELECT "node:ref(DcmDspRoutineInfoRef)"!][!//
[!CALL "Access", "sessionRefs"="text:join(DcmDspRoutineAuthorization/DcmDspRoutineSessionRef/*,'|')", "securityRefs"="text:join(DcmDspRoutineAuthorization/DcmDspRoutineSecurityLevelRef/*,'|')"!][!//
[!VAR "ridRows" = "concat($ridRows,'{ ',num:i($ridIndex),'u, ',$preIndex,'u, ',num:inttohex($ops,2),'u, 0u };')"!][!//
[!CALL "RidOperation", "op"="'Start'"!][!//
[!IF "$stop='true'"!][!CALL "RidOperation", "op"="'Stop'"!][!ENDIF!][!//
[!IF "$result='true'"!][!CALL "RidOperation", "op"="'RequestResults'"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!VAR "ridCount" = "$ridCount+1"!][!//
[!ENDLOOP!][!//
[!IF "$ridCount>0"!][!VAR "ridLookup" = "concat(num:i($ridCount),'u;',$ridLookup)"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
