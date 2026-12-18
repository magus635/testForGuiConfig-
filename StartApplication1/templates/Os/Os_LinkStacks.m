[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Linker.m"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!IF "$cid=$linkCore"!][!//
#if defined ( OS_LINK_KERNEL_STACKS )
_OS_[!"$tag"!]_STACKS_START = ABSOLUTE(.);
[!LOOP "node:order(as:modconf('Os')/OsOS/OsStackSummary/OsStack/*)"!][!//
[!IF "as:name(node:ref(OsStackCore))=$core"!][!//
[!CALL "LinkNormal", "symbol"="concat('STACK_',text:toupper(as:name(.)),'_VAR_NOINIT')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
_OS_[!"$tag"!]_STACKS_END = ABSOLUTE(. - 1);
_OS_[!"$tag"!]_STACKS_LIMIT = ABSOLUTE(.);
_OS_[!"$tag"!]_STACKS_END_ALIAS = (_OS_[!"$tag"!]_STACKS_END & ~ 0xF0000000) | 0xD0000000;
_OS_[!"$tag"!]_STACKS_LIMIT_ALIAS = (_OS_[!"$tag"!]_STACKS_LIMIT & ~ 0xF0000000) | 0xD0000000;
#endif
[!CALL "LinkUndef", "keys"="'KERNEL_STACKS'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
