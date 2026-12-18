[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
#ifndef OS_HAL_ENTRY_CFG_H
# define OS_HAL_ENTRY_CFG_H
# define OS_CFG_HAL_NUMBER_OF_ISR ([!"num:i(count(OsIsr/*))"!])
# define OS_CFG_HAL_GLOBAL_DISABLE_LEVEL ([!"num:i($disableLevel)"!])
# define OS_CFG_HAL_ISR1_DISABLE_MASK (OS_HAL_PSR_INTERRUPTS_MASKED)
#endif /* OS_HAL_ENTRY_CFG_H */
