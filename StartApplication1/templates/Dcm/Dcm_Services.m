[!NOCODE!][!//
[!/* KBComponentDiag_AR4 assigns indices as it visits services in ascending SID
     order. Slot zero is the neutral implementation for each callback class. */!]
[!VAR "post" = "'Dcm_ServiceNoPostProcessor;'"!][!//
[!VAR "cancel" = "'Dcm_ServiceNoCancel;'"!][!//
[!VAR "update" = "''"!][!//
[!VAR "init" = "''"!][!//
[!VAR "preHandler" = "'Dcm_ServiceNoPreHandler;'"!][!//
[!VAR "postHandler" = "'Dcm_ServiceNoPostHandler;'"!][!//
[!VAR "serviceRows" = "''"!][!//
[!VAR "serviceConditions" = "''"!][!//
[!VAR "protocolMasks" = "''"!][!//
[!VAR "lengths" = "'|10=1|11=1|14=3|19=1|22=2|23=3|24=2|27=1|28=1|29=1|2A=1|2C=1|2E=3|2F=3|31=3|34=4|35=4|36=1|37=0|38=1|3D=4|3E=1|85=1|86=1|'"!][!//
[!VAR "confirm" = "'|10|11|19|22|27|28|29|2A|2C|85|'"!][!//
[!VAR "fastConfirm" = "'|10|11|'"!][!//
[!VAR "initializers" = "'|27|29|2A|2C|2F|86|'"!][!//
[!VAR "cancellers" = "'|14|19|22|85|'"!][!//
[!VAR "withSubTable" = "'|10|11|19|27|28|3E|85|'"!][!//
[!VAR "len19" = "'|01=2|02=2|03=1|04=5|05=2|06=5|07=3|08=3|09=4|0A=1|0B=1|0C=1|0D=1|0E=1|0F=2|10=5|11=2|12=2|13=2|14=1|15=1|16=2|17=3|18=6|19=6|1A=2|42=4|55=2|56=3|'"!][!//
[!IF "$paged='true'"!][!//
[!VAR "update" = "'Dcm_ServiceNoUpdater;Dcm_PagedBufferDataPadding;'"!][!//
[!ENDIF!][!//
[!LOOP "$services"!][!//
[!VAR "sid" = "text:toupper(substring-after(num:inttohex(DcmDsdSidTabServiceId,2),'0x'))"!][!//
[!VAR "svc" = "concat('Dcm_Service',$sid)"!][!//
[!VAR "sKey" = "concat('|',$sid,'|')"!][!//
[!VAR "minLen" = "substring-before(substring-after($lengths,concat('|',$sid,'=')),'|')"!][!//
[!IF "string-length($minLen)=0"!][!ERROR!]Missing diagnostic service descriptor for 0x[!"$sid"!].[!ENDERROR!][!ENDIF!]
[!VAR "flags" = "0"!][!//
[!IF "DcmDsdSidTabSubfuncAvail='true'"!][!VAR "flags" = "1"!][!ENDIF!][!//
[!IF "$sid='27' or $sid='29'"!][!VAR "flags" = "$flags+2"!][!ENDIF!][!//
[!VAR "postIx" = "num:i(0)"!][!//
[!VAR "fastIx" = "num:i(0)"!][!//
[!VAR "cancelIx" = "num:i(0)"!][!//
[!VAR "updateField" = "''"!][!//
[!IF "contains($initializers,$sKey)"!][!VAR "init" = "concat($init,$svc,'Init;')"!][!ENDIF!][!//
[!IF "contains($confirm,$sKey)"!][!//
[!VAR "postIx" = "num:i(count(text:split($post,';')))"!][!//
[!VAR "post" = "concat($post,$svc,'PostProcessor;')"!][!//
[!ENDIF!][!//
[!IF "contains($fastConfirm,$sKey)"!][!//
[!VAR "fastIx" = "num:i(count(text:split($post,';')))"!][!//
[!VAR "post" = "concat($post,$svc,'FastPostProcessor;')"!][!//
[!ENDIF!][!//
[!IF "contains($cancellers,$sKey)"!][!//
[!VAR "cancelIx" = "num:i(count(text:split($cancel,';')))"!][!//
[!VAR "cancel" = "concat($cancel,$svc,'Cancel;')"!][!//
[!ENDIF!][!//
[!IF "$paged='true'"!][!//
[!VAR "updateField" = "'0u, '"!][!//
[!IF "$sid='19'"!][!//
[!VAR "updateField" = "concat(num:i(count(text:split($update,';'))),'u, ')"!][!//
[!VAR "update" = "concat($update,$svc,'Updater;')"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "serviceRows" = "concat($serviceRows,'{ ',$svc,'Processor, ',num:inttohex($flags,2),'u, ',$minLen,'u, ',$postIx,'u, ',$fastIx,'u, ',$updateField,$cancelIx,'u, 0u, 0u };')"!][!//
[!CALL "Access", "sessionRefs"="text:join(DcmDsdSidTabSessionLevelRef/*,'|')", "securityRefs"="text:join(DcmDsdSidTabSecurityLevelRef/*,'|')"!][!//
[!VAR "serviceConditions" = "concat($serviceConditions,$preIndex,'u;')"!][!//
[!VAR "tab" = "as:name(../..)"!][!//
[!VAR "bits" = "0"!][!//
[!VAR "weight" = "1"!][!//
[!LOOP "node:order(as:modconf('Dcm')/DcmConfigSet/DcmDsl/DcmDslProtocol/DcmDslProtocolRow/*,'DcmDslProtocolPriority')"!][!//
[!IF "as:name(node:ref(DcmDslProtocolSIDTable))=$tab"!][!VAR "bits" = "$bits+$weight"!][!ENDIF!][!//
[!VAR "weight" = "$weight*2"!][!//
[!ENDLOOP!][!//
[!VAR "protocolMasks" = "concat($protocolMasks,'0x',text:toupper(substring-after(num:inttohex($bits,2),'0x')),'u;')"!][!//
[!ENDLOOP!][!//
[!VAR "serviceRows" = "concat($serviceRows,'{ Dcm_RepeaterDeadEnd, 0x00u, 0u, 0u, 0u, 0u, 0u, 0u')"!][!//
[!IF "$paged='true'"!][!VAR "serviceRows" = "concat($serviceRows,', 0u')"!][!ENDIF!][!//
[!VAR "serviceRows" = "concat($serviceRows,' };')"!][!//

[!/* Calculate lookup, function and execution condition rows in one pass. */!][!//
[!MACRO "SubFunctions"!][!NOCODE!][!//
[!VAR "sid" = "text:toupper(substring-after(num:inttohex(DcmDsdSidTabServiceId,2),'0x'))"!][!//
[!VAR "subTable" = "concat('Svc',$sid,'SubFunc')"!][!//
[!VAR "subLookup" = "''"!][!//
[!VAR "subInfo" = "''"!][!//
[!VAR "subConditions" = "''"!][!//
[!IF "contains($withSubTable,concat('|',$sid,'|'))"!][!//
[!VAR "subLookup" = "concat(num:i(count(DcmDsdSubService/*)),'u;')"!][!//
[!LOOP "node:order(DcmDsdSubService/*,'DcmDsdSubServiceId')"!][!//
[!VAR "sf" = "num:i(DcmDsdSubServiceId)"!][!//
[!VAR "sub" = "text:toupper(substring-after(num:inttohex($sf,2),'0x'))"!][!//
[!VAR "subLookup" = "concat($subLookup,'0x',$sub,'u;')"!][!//
[!CALL "Access", "sessionRefs"="text:join(DcmDsdSubServiceSessionLevelRef/*,'|')", "securityRefs"="text:join(DcmDsdSubServiceSecurityLevelRef/*,'|')"!][!//
[!VAR "subConditions" = "concat($subConditions,$preIndex,'u;')"!][!//
[!IF "$sid='10'"!][!//
[!VAR "found" = "0"!][!//
[!LOOP "as:modconf('Dcm')/DcmConfigSet/DcmDsp/DcmDspSession/DcmDspSessionRow/*[DcmDspSessionLevel=$sf]"!][!//
[!VAR "found" = "1"!][!//
[!VAR "subInfo" = "concat($subInfo,'{ { ',num:i(round(DcmDspSessionP2ServerMax*1000)),'u, ',num:i(floor(round(DcmDspSessionP2StarServerMax*1000) div 10)),'u } };')"!][!//
[!ENDLOOP!][!//
[!IF "$found=0"!][!ERROR!]No session for service 0x10 subfunction 0x[!"$sub"!].[!ENDERROR!][!ENDIF!]
[!ELSEIF "$sid='11'"!][!//
[!VAR "subInfo" = "concat($subInfo,'{ Dcm_Service11_',$sub,'Processor };')"!][!//
[!ELSEIF "$sid='19'"!][!//
[!VAR "sfLen" = "substring-before(substring-after($len19,concat('|',$sub,'=')),'|')"!][!//
[!IF "string-length($sfLen)=0"!][!ERROR!]Undefined SID 0x19 subfunction 0x[!"$sub"!].[!ENDERROR!][!ENDIF!]
[!VAR "subInfo" = "concat($subInfo,'{ Dcm_Service19_',$sub,'Processor, ',$sfLen,'u };')"!][!//
[!ELSEIF "$sid='28'"!][!//
[!VAR "subInfo" = "concat($subInfo,'{ Dcm_Service28_XXProcessor, 2u };')"!][!//
[!ELSEIF "$sid='85'"!][!//
[!IF "$sf=1"!][!VAR "subInfo" = "concat($subInfo,'{ Dem_EnableDTCSetting, RTE_MODE_DcmControlDtcSetting_ENABLEDTCSETTING };')"!][!//
[!ELSEIF "$sf=2"!][!VAR "subInfo" = "concat($subInfo,'{ Dem_DisableDTCSetting, RTE_MODE_DcmControlDtcSetting_DISABLEDTCSETTING };')"!][!//
[!ELSE!][!ERROR "Unsupported DTC setting subfunction"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!/* Resolve new sub-service conditions before Dcm_CfgStatePreconditions is sized. */!][!//
[!LOOP "$services"!][!CALL "SubFunctions"!][!ENDLOOP!][!//
[!VAR "alfid" = "''"!][!//
[!VAR "memoryIds" = "''"!][!//
[!IF "$useFbl='true'"!][!//
[!VAR "alfid" = "'16u;'"!][!//
[!FOR "sizeBytes"="1" TO "4"!][!//
[!FOR "addrBytes"="1" TO "4"!][!//
[!VAR "alfid" = "concat($alfid,'0x',$sizeBytes,$addrBytes,'u;')"!][!//
[!ENDFOR!][!//
[!ENDFOR!][!//
[!VAR "memoryIds" = "'0u;'"!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
