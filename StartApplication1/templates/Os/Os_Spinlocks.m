[!NOCODE!][!//
[!/* OsSpinlockModule assigns user IDs first. IOC locks are system objects. */!][!//
[!VAR "systemLocks" = "'|'"!][!//
[!LOOP "as:modconf('Os')/OsIoc/OsIocCommunication/*/OsIocSpinlock"!][!//
[!VAR "systemLocks" = "concat($systemLocks,as:name(node:ref(.)),'|')"!][!//
[!ENDLOOP!][!//

[!MACRO "SpinSection"!][!NOCODE!][!//
[!VAR "isSystemLock" = "contains($systemLocks,concat('|',as:name(.),'|'))"!][!//
[!VAR "lockMode" = "'USER'"!][!//
[!VAR "lockType" = "'OPTIMIZED'"!][!//
[!VAR "linkage" = "'CORESHARED'"!][!//
[!IF "$isSystemLock='false'"!][!//
[!VAR "lockMode" = "'SUPERVISOR'"!][!//
[!VAR "lockType" = "OsSpinlockLockType"!][!//
[!IF "$lockType='OPTIMIZED' and as:modconf('Os')/OsOS/OsForcibleTermination='false'"!][!//
[!VAR "linkage" = "'APPSHARED'"!][!//
[!IF "OsSpinlockLockMethod='LOCK_NOTHING'"!][!VAR "lockMode" = "'USER'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "bits" = "0"!][!//
[!VAR "accessList" = "concat(text:join(OsSpinlockAccessingApplication/*,'|'),'|')"!][!//
[!VAR "aid" = "0"!][!//
[!LOOP "node:order(as:modconf('Os')/OsApplication/*)"!][!//
[!IF "contains($accessList,concat('/',as:name(.),'|'))"!][!//
[!VAR "index" = "$aid"!][!//
[!IF "$linkage='CORESHARED'"!][!VAR "index" = "num:i(node:ref(OsApplicationCoreRef)/EcucCoreId)"!][!ENDIF!][!//
[!VAR "bits" = "bit:or($bits,bit:shl(1,$index))"!][!//
[!ENDIF!][!//
[!VAR "aid" = "$aid+1"!][!//
[!ENDLOOP!][!//
[!VAR "shared" = "concat($linkage,'_',text:toupper(num:inttohex($bits,8)))"!][!//
[!VAR "spinSection" = "concat($shared,'_VAR_NOCACHE_NOINIT_UNSPECIFIED')"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!/* The longest predecessor chain determines the user lock order. */!][!//
[!MACRO "SpinOrder"!][!NOCODE!][!//
[!VAR "lockOrder" = "0"!][!//
[!IF "$isSystemLock='false'"!][!//
[!VAR "lockName" = "as:name(.)"!][!//
[!VAR "limit" = "count(as:modconf('Os')/OsSpinlock/*)"!][!//
[!LOOP "as:modconf('Os')/OsSpinlock/*"!][!//
[!VAR "nextLock" = "as:name(.)"!][!//
[!FOR "step"="1" TO "$limit"!][!//
[!SELECT "as:modconf('Os')/OsSpinlock/*[as:name(.)=$nextLock]"!][!//
[!VAR "nextLock" = "''"!][!//
[!IF "node:exists(OsSpinlockSuccessor)"!][!VAR "nextLock" = "as:name(node:ref(OsSpinlockSuccessor))"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!IF "string-length($nextLock)=0"!][!BREAK!][!ENDIF!][!//
[!IF "$step=$limit"!][!ERROR "Cyclic OsSpinlockSuccessor"!][!ENDIF!][!//
[!IF "$nextLock=$lockName and $step>$lockOrder"!][!VAR "lockOrder" = "$step"!][!ENDIF!][!//
[!ENDFOR!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
