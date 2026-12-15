[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_IOC_CFG_H
# define OS_IOC_CFG_H
# include "Std_Types.h"
[!CALL "Flag", "name"="'IOC'", "on"="$hasIoc"!][!//
# define OS_CFG_IOC_HAS_CALLBACKS (STD_OFF)
[!LOOP "node:order(OsIoc/OsIocCommunication/*)"!][!//
# define OS_CFG_SIZE_IOC_[!"text:toupper(as:name(.))"!]_BUFFER (0u)
# define OS_CFG_NUM_IOC_[!"text:toupper(as:name(.))"!]_CALLBACKS (0u)
[!ENDLOOP!][!//
#endif /* OS_IOC_CFG_H */
