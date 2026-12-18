[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
#ifndef OS_HAL_INTERRUPT_CFG_H
# define OS_HAL_INTERRUPT_CFG_H
[!LOOP "text:split('TP ISR1 ISR2',' ')"!][!//
# define OS_CFG_HAL_[!"."!]_DISABLE_LEVEL ([!"num:i($disableLevel)"!])
[!ENDLOOP!][!//
#endif /* OS_HAL_INTERRUPT_CFG_H */
