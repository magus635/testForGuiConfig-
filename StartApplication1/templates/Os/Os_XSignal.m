[!NOCODE!][!//
[!/* OsXSignalModule hides ChainTask and GetElapsedValue. Service IDs are
     assigned to the enabled set first and the other BSWMD literals last. */!]
[!VAR "apiList" = "''"!][!//
[!VAR "unusedApiList" = "''"!][!//
[!VAR "apiSet" = "concat('|',text:join(as:modconf('Os')/OsIsr/*/OsIsrXSignalReceiver/OsIsrXSignalReceiverProvidedApis/*,'|'),'|')"!][!//
[!VAR "visibleApis" = "'ActivateTask CancelAlarm ControlIdle GetAlarm GetApplicationState GetCounterValue GetErrorHookStackUsage GetEvent GetISRStackUsage GetInitHookStackUsage GetKernelStackUsage GetNonTrustedFunctionStackUsage GetProtectionHookStackUsage GetScheduleTableStatus GetShutdownHookStackUsage GetStartupHookStackUsage GetTaskStackUsage GetTaskState HookCallCallback NextScheduleTable SetAbsAlarm SetEvent SetRelAlarm ShutdownAllCores StartScheduleTableAbs StartScheduleTableRel StopScheduleTable TerminateApplication'"!][!//
[!LOOP "text:split($visibleApis,' ')"!][!//
[!IF "contains($apiSet,concat('|',.,'|'))"!][!//
[!VAR "apiList" = "concat($apiList,.,' ')"!][!//
[!ELSE!][!//
[!VAR "unusedApiList" = "concat($unusedApiList,.,' ')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

[!/* One row per channel: sender, send ID, receiver ISR, receive ID,
     target core, physical ring size (one extra slot distinguishes full). */!]
[!VAR "xsChannels" = "''"!][!//
[!VAR "xsReceivers" = "'|'"!][!//
[!LOOP "$cores"!][!//
[!VAR "xsFrom" = "as:name(.)"!][!//
[!VAR "sendId" = "0"!][!//
[!LOOP "OsCoreXSignalChannel/*"!][!//
[!VAR "xsIsr" = "as:name(node:ref(OsCoreXSignalChannelReceiverIsr))"!][!//
[!VAR "xsTo" = "substring-before(substring-after($locations,concat('|',$xsIsr,':')),'|')"!][!//
[!IF "string-length($xsTo)=0 or $xsTo=$xsFrom"!][!ERROR!]Invalid XSignal destination [!"$xsIsr"!] on [!"$xsFrom"!].[!ENDERROR!][!ENDIF!]
[!VAR "recvId" = "0"!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!IF "text:split(.,'|')[3]=$xsIsr"!][!VAR "recvId" = "$recvId+1"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "xsReceivers" = "concat($xsReceivers,$xsIsr,'|')"!][!//
[!VAR "xsChannels" = "concat($xsChannels,$xsFrom,'|',num:i($sendId),'|',$xsIsr,'|',num:i($recvId),'|',$xsTo,'|',num:i(OsCoreXSignalChannelSize+1),' ')"!][!//
[!VAR "sendId" = "$sendId+1"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!VAR "hasXSig" = "string-length($xsChannels)>0"!][!//

[!MACRO "XSChannel"!][!NOCODE!][!//
[!VAR "xsFrom" = "text:split(.,'|')[1]"!][!//
[!VAR "xsIsr" = "text:split(.,'|')[3]"!][!//
[!VAR "xsTo" = "text:split(.,'|')[5]"!][!//
[!VAR "xsSize" = "num:i(text:split(.,'|')[6])"!][!//
[!VAR "tx" = "concat($xsFrom,'_Send',text:split(.,'|')[2])"!][!//
[!VAR "rx" = "concat($xsIsr,'_Recv',text:split(.,'|')[4])"!][!//
[!VAR "xsName" = "concat($tx,'_',$rx)"!][!//
[!VAR "xsBuffer" = "concat('OS_CFG_SIZE_',text:toupper($xsName),'_BUFFER')"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "XSReceivers"!][!NOCODE!][!//
[!VAR "isrNames" = "''"!][!//
[!VAR "isrCount" = "0"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($xsReceivers,concat('|',as:name(.),'|')) and contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!VAR "isrNames" = "concat($isrNames,as:name(.),' ')"!][!//
[!VAR "isrCount" = "$isrCount+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
