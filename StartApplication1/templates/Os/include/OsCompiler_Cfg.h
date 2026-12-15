[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_Entries.m"!][!//
#ifndef OS_COMPILER_CFG_H
# define OS_COMPILER_CFG_H
[!LOOP "text:order(text:split($entries,' '))"!][!//
# define OS_[!"text:toupper(.)"!]_CODE
[!ENDLOOP!][!//
#endif /* OS_COMPILER_CFG_H */
