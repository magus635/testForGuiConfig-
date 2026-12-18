[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_Linker.m"!][!//
[!INCLUDE "Os_LinkObjects.m"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!IF "$cid=$linkCore"!][!//
[!VAR "objects" = "''"!][!//
[!VAR "callouts" = "''"!][!//
[!LOOP "node:order(as:modconf('Os')/OsApplication/*[OsApplicationCoreRef=$coreRef])"!][!//
[!VAR "objects" = "concat($objects,'APP|',as:name(.),' ')"!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsTask/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!VAR "objects" = "concat($objects,'TASK|',as:name(.),' ')"!][!//
[!IF "as:name(.)!=$idle"!][!VAR "callouts" = "concat($callouts,as:name(.),' ')"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!IF "OsIsrCategory='CATEGORY_2'"!][!//
[!VAR "objects" = "concat($objects,'ISR|',as:name(.),' ')"!][!//
[!CALL "Interrupt"!][!//
[!IF "$timer='false' and $xsig='false'"!][!VAR "callouts" = "concat($callouts,$entry,' ')"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('Os')/OsAlarm/*"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|')) and string-length(OsAlarmAction/OsAlarmCallback/OsAlarmCallbackName)>0"!][!//
[!VAR "callouts" = "concat($callouts,OsAlarmAction/OsAlarmCallback/OsAlarmCallbackName,' ')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

#if defined ( OS_LINK_INTVEC_CODE )
[!CALL "LinkSection", "label"="concat('INTVEC_',$tag,'_CODE')", "alignment"="$intAlign", "keep"="'true'"!][!//
#endif
#if defined ( OS_LINK_EXCVEC_CODE )
[!CALL "LinkSection", "label"="concat('EXCVEC_',$tag,'_CODE')", "alignment"="$excAlign", "keep"="'true'"!][!//
#endif
#if defined ( OS_LINK_CALLOUT_CODE )
[!VAR "prior" = "''"!][!//
[!LOOP "text:order(text:split($callouts,' '))"!][!//
[!IF ".!=$prior"!][!//
[!CALL "LinkNormal", "symbol"="concat(.,'_CODE')"!][!//
[!VAR "prior" = "."!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
#endif
[!CALL "LinkUndef", "keys"="'INTVEC_CODE EXCVEC_CODE CALLOUT_CODE'"!][!//

#if defined ( OS_LINK_CONST ) || defined ( OS_LINK_CONST_KERNEL ) || defined ( OS_LINK_CONST_KERNEL_FAR )
[!CALL "LinkNormal", "symbol"="concat($tag,'_CONST')"!][!//
#endif
#if defined ( OS_LINK_CONST ) || defined ( OS_LINK_CONST_KERNEL ) || defined ( OS_LINK_CONST_KERNEL_NEAR )
[!CALL "LinkNormal", "symbol"="concat($tag,'_CONST_FAST')"!][!//
#endif
#if defined ( OS_LINK_INTVEC_CONST )
[!CALL "LinkSection", "label"="concat('INTVEC_',$tag,'_CONST')", "alignment"="$intAlign", "keep"="'true'"!][!//
#endif
#if defined ( OS_LINK_EXCVEC_CONST )
[!CALL "LinkSection", "label"="concat('EXCVEC_',$tag,'_CONST')", "alignment"="$excAlign", "keep"="'true'"!][!//
#endif
[!CALL "LinkObjectConstants"!][!//
[!CALL "LinkUndef", "keys"="'CONST CONST_APP CONST_TASK CONST_ISR CONST_KERNEL CONST_KERNEL_FAR CONST_KERNEL_NEAR INTVEC_CONST EXCVEC_CONST'"!][!//

[!CALL "LinkVars", "key"="'VAR_KERNEL'", "scope"="''", "objName"="$tag", "modes"="'INIT NOINIT'"!][!//
[!CALL "KernelVars", "group"="'TRACE'", "sectionGroup"="'PUBLIC'", "policy"="'CACHE'"!][!//
[!CALL "KernelVars", "group"="'BARRIERS'", "sectionGroup"="'BARRIER'", "policy"="'NOCACHE'"!][!//
[!CALL "KernelVars", "group"="'CORESTATUS'", "sectionGroup"="'CORESTATUS'", "policy"="'NOCACHE'"!][!//
[!CALL "LinkObjectVariables"!][!//
[!CALL "LinkUndef", "keys"="'VAR VAR_APP VAR_TASK VAR_ISR KERNEL_TRACE KERNEL_TRACE_FAR KERNEL_TRACE_NEAR KERNEL_BARRIERS KERNEL_BARRIERS_FAR KERNEL_BARRIERS_NEAR KERNEL_CORESTATUS KERNEL_CORESTATUS_FAR KERNEL_CORESTATUS_NEAR VAR_KERNEL'"!][!//
[!CALL "LinkVariants", "base"="'VAR_KERNEL'", "ranges"="'FAR NEAR'", "initials"="'INIT NOINIT'"!][!//
[!/* Preserve the two trailing conditional undefs in OsLinkCoreExtJet. */!][!//
[!CALL "LinkUndef", "keys"="'VAR_KERNEL_NEAR_CACHE_INIT VAR_KERNEL_NEAR_CACHE_INIT'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
