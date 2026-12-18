[!NOCODE!][!//
[!INCLUDE "Dcm_Common.m"!][!//
[!IF "count(DcmConfigSet/*)!=1"!][!ERROR "Select a single active DcmConfigSet for pre-compile generation"!][!ENDIF!][!//
[!VAR "tick" = "num:f(DcmConfigSet/DcmGeneral/DcmTaskTime)"!][!//
[!IF "not($tick>0)"!][!ERROR "DcmTaskTime must be positive"!][!ENDIF!][!//
[!VAR "taskMs" = "num:i(round($tick*1000))"!][!//
[!IF "$taskMs<1"!][!ERROR "DcmTaskTime must be representable in milliseconds"!][!ENDIF!][!//
[!VAR "sessionCount" = "num:i(count(DcmConfigSet/DcmDsp/DcmDspSession/DcmDspSessionRow/*))"!][!//
[!VAR "secCount" = "num:i(count(DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityRow/*))"!][!//
[!VAR "sessionWidth" = "2"!][!//
[!IF "$sessionCount>8"!][!VAR "sessionWidth" = "4"!][!ENDIF!][!//
[!IF "$sessionCount>16"!][!VAR "sessionWidth" = "8"!][!ENDIF!][!//
[!VAR "securityWidth" = "2"!][!//
[!IF "$secCount>=8"!][!VAR "securityWidth" = "4"!][!ENDIF!][!//
[!IF "$secCount>=16"!][!VAR "securityWidth" = "8"!][!ENDIF!][!//
[!VAR "preRows" = "''"!][!//
[!CALL "Access", "sessionRefs"="''", "securityRefs"="''"!][!//
[!VAR "sessionInfo" = "''"!][!//
[!VAR "securityInfo" = "''"!][!//
[!VAR "securityOps" = "''"!][!//
[!VAR "attempts" = "count(DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityRow/*[DcmDspSecurityNumAttDelay>0])>0"!][!//
[!VAR "hasBoot" = "$attempts='true' and count(DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityRow/*[DcmDspSecurityDelayTimeOnBoot>0])>0"!][!//
[!VAR "hasCounters" = "$attempts='true' and count(DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityRow/*[DcmDspSecurityAttemptCounterEnabled='true'])>0"!][!//
[!VAR "maxSeed" = "0"!][!//
[!VAR "lastLevel" = "-1"!][!//
[!LOOP "node:order(DcmConfigSet/DcmDsp/DcmDspSession/DcmDspSessionRow/*,'DcmDspSessionLevel')"!][!//
[!VAR "level" = "num:i(DcmDspSessionLevel)"!][!//
[!IF "$level=$lastLevel"!][!ERROR!]Duplicate DcmDspSessionLevel [!"$level"!].[!ENDERROR!][!ENDIF!]
[!VAR "lastLevel" = "$level"!][!//
[!VAR "rteMode" = "text:toupper(as:name(.))"!][!//
[!IF "$level=1"!][!VAR "rteMode" = "'DEFAULT_SESSION'"!][!//
[!ELSEIF "$level=2"!][!VAR "rteMode" = "'PROGRAMMING_SESSION'"!][!//
[!ELSEIF "$level=3"!][!VAR "rteMode" = "'EXTENDED_SESSION'"!][!//
[!ELSEIF "$level=4"!][!VAR "rteMode" = "'SAFETY_SYSTEM_DIAGNOSTIC_SESSION'"!][!ENDIF!][!//
[!CALL "Ticks", "seconds"="DcmDspSessionP2ServerMax", "roundUp"="'no'"!][!//
[!VAR "p2" = "$ticks"!][!//
[!CALL "Ticks", "seconds"="DcmDspSessionP2StarServerMax", "roundUp"="'no'"!][!//
[!VAR "p2star" = "$ticks"!][!//
[!VAR "sessionInfo" = "concat($sessionInfo,'{ { ',$p2,'u, ',$p2star,'u }, RTE_MODE_DcmDiagnosticSessionControl_',$rteMode,', 0x',text:toupper(substring-after(num:inttohex($level,2),'0x')),'u };')"!][!//
[!ENDLOOP!][!//
[!VAR "lastLevel" = "0"!][!//
[!LOOP "node:order(DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityRow/*,'DcmDspSecurityLevel')"!][!//
[!IF "DcmDspSecurityLevel<=$lastLevel"!][!ERROR "Invalid or duplicate DcmDspSecurityLevel"!][!ENDIF!][!//
[!VAR "lastLevel" = "num:i(DcmDspSecurityLevel)"!][!//
[!CALL "Ticks", "seconds"="DcmDspSecurityDelayTime", "roundUp"="'no'"!][!//
[!VAR "times" = "concat($ticks,'u, ')"!][!//
[!IF "$hasBoot='true'"!][!//
[!CALL "Ticks", "seconds"="DcmDspSecurityDelayTimeOnBoot", "roundUp"="'no'"!][!//
[!VAR "times" = "concat($times,$ticks,'u, ')"!][!//
[!ENDIF!][!//
[!IF "node:exists(DcmDspSecurityDelayTimeOnFailedGetAttemptCounter)"!][!//
[!CALL "Ticks", "seconds"="DcmDspSecurityDelayTimeOnFailedGetAttemptCounter", "roundUp"="'yes'"!][!//
[!VAR "times" = "concat($times,$ticks,'u, TRUE, ')"!][!//
[!ELSE!][!VAR "times" = "concat($times,'0u, FALSE, ')"!][!ENDIF!][!//
[!VAR "securityInfo" = "concat($securityInfo,'{ ',$times,num:i(DcmDspSecurityNumAttDelay),'u, 0x',text:toupper(substring-after(num:inttohex($lastLevel,2),'0x')),'u };')"!][!//
[!IF "DcmDspSecuritySeedSize>$maxSeed"!][!VAR "maxSeed" = "num:i(DcmDspSecuritySeedSize)"!][!ENDIF!][!//
[!VAR "client" = "concat('Rte_Call_SecurityAccess_',as:name(.),'_')"!][!//
[!VAR "seed" = "concat($client,'GetSeed')"!][!//
[!VAR "compare" = "concat($client,'CompareKey')"!][!//
[!IF "contains(DcmDspSecurityUsePort,'FNC')"!][!//
[!VAR "seed" = "DcmDspSecurityGetSeedFnc"!][!//
[!VAR "compare" = "DcmDspSecurityCompareKeyFnc"!][!//
[!ENDIF!][!//
[!VAR "counterOps" = "''"!][!//
[!IF "$hasCounters='true'"!][!//
[!IF "DcmDspSecurityAttemptCounterEnabled='true'"!][!//
[!IF "contains(DcmDspSecurityUsePort,'FNC')"!][!//
[!VAR "counterOps" = "concat(DcmDspSecurityGetAttemptCounterFnc,', ',DcmDspSecuritySetAttemptCounterFnc,', ')"!][!//
[!ELSE!][!VAR "counterOps" = "concat($client,'GetSecurityAttemptCounter, ',$client,'SetSecurityAttemptCounter, ')"!][!ENDIF!][!//
[!ELSE!][!VAR "counterOps" = "'Dcm_Svc27_Dummy_GetSecurityAttemptCounter, Dcm_Svc27_Dummy_SetSecurityAttemptCounter, '"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "adr" = "num:i(0)"!][!//
[!IF "node:exists(DcmDspSecurityADRSize)"!][!VAR "adr" = "num:i(DcmDspSecurityADRSize)"!][!ENDIF!][!//
[!VAR "adrClass" = "num:i(0)"!][!IF "$adr>0"!][!VAR "adrClass" = "num:i(1)"!][!ENDIF!][!//
[!VAR "securityOps" = "concat($securityOps,'{ ((Dcm_Svc27GetSeedFuncType)(',$seed,')), ',$compare,', ',$counterOps,num:i(DcmDspSecuritySeedSize),'u, ',num:i(DcmDspSecurityKeySize),'u, ',$adr,'u, ',$adrClass,'u };')"!][!//
[!ENDLOOP!][!//

[!VAR "serviceKeys" = "'|'"!][!//
[!VAR "subKeys" = "'|'"!][!//
[!VAR "services" = "node:order(DcmConfigSet/DcmDsd/DcmDsdServiceTable/*/DcmDsdService/*[DcmDsdSidTabUsed='true'],'DcmDsdSidTabServiceId')"!][!//
[!VAR "nService" = "num:i(count($services))"!][!//
[!VAR "serviceIds" = "concat($nService,'u;')"!][!//
[!LOOP "$services"!][!//
[!VAR "sid" = "text:toupper(substring-after(num:inttohex(DcmDsdSidTabServiceId,2),'0x'))"!][!//
[!IF "contains($serviceKeys,concat('|',$sid,'|'))"!][!ERROR!]Duplicate Dcm service 0x[!"$sid"!].[!ENDERROR!][!ENDIF!]
[!VAR "serviceKeys" = "concat($serviceKeys,$sid,'|')"!][!//
[!VAR "serviceIds" = "concat($serviceIds,'0x',$sid,'u;')"!][!//
[!LOOP "DcmDsdSubService/*"!][!//
[!VAR "subKey" = "concat($sid,'_',text:toupper(substring-after(num:inttohex(DcmDsdSubServiceId,2),'0x')))"!][!//
[!IF "contains($subKeys,concat('|',$subKey,'|'))"!][!ERROR!]Duplicate subfunction [!"$subKey"!].[!ENDERROR!][!ENDIF!]
[!VAR "subKeys" = "concat($subKeys,$subKey,'|')"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!VAR "svc10" = "contains($serviceKeys,'|10|')"!][!//
[!VAR "svc11" = "contains($serviceKeys,'|11|')"!][!//
[!VAR "svc19" = "contains($serviceKeys,'|19|')"!][!//
[!VAR "svc22" = "contains($serviceKeys,'|22|')"!][!//
[!VAR "svc27" = "contains($serviceKeys,'|27|')"!][!//
[!VAR "svc28" = "contains($serviceKeys,'|28|')"!][!//
[!VAR "svc2E" = "contains($serviceKeys,'|2E|')"!][!//
[!VAR "svc2F" = "contains($serviceKeys,'|2F|')"!][!//
[!VAR "svc31" = "contains($serviceKeys,'|31|')"!][!//
[!VAR "svc85" = "contains($serviceKeys,'|85|')"!][!//
[!VAR "useDid" = "$svc22='true' or $svc2E='true' or $svc2F='true'"!][!//
[!VAR "useFbl" = "contains($serviceKeys,'|34|') or contains($serviceKeys,'|35|') or contains($serviceKeys,'|36|') or contains($serviceKeys,'|37|')"!][!//
[!VAR "useDem" = "$svc19='true' or contains($serviceKeys,'|14|') or $svc85='true'"!][!//
[!VAR "paged" = "DcmConfigSet/DcmPageBufferCfg/DcmPagedBufferEnabled='true' and $svc19='true'"!][!//
[!ENDNOCODE!][!//
