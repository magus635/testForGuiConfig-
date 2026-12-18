[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
#ifndef OS_HAL_CFG_H
# define OS_HAL_CFG_H
# define OS_CFG_HAL_MAJOR_VERSION (2u)
# define OS_CFG_HAL_MINOR_VERSION (79u)
[!LOOP "node:order(OsIsr/*)"!][!//
[!CALL "Interrupt"!][!//
[!VAR "isr" = "text:toupper($name)"!][!//
[!LOOP "$cores"!][!//
[!IF "as:name(.)=$location"!][!//
# define OS_ISR_[!"$isr"!]_CORE ([!"num:i(node:ref(OsCoreEcucCoreRef)/EcucCoreId)"!])
[!ENDIF!][!//
[!ENDLOOP!][!//
# define OS_ISR_[!"$isr"!]_LEVEL ([!"$level"!])
[!ENDLOOP!][!//
[!VAR "systemTimer" = "as:name(node:ref(OsOS/OsSystemTimer))"!][!//
[!LOOP "node:order(OsCounter/*)"!][!//
[!VAR "counter" = "as:name(.)"!][!//
[!VAR "ns" = "num:i(round(OsSecondsPerTick*1000000000))"!][!//
[!IF "$ns<1"!][!ERROR!]OsCounter [!"$counter"!] needs a positive tick duration.[!ENDERROR!][!ENDIF!]
# define OSMAXALLOWEDVALUE_[!"$counter"!] ([!"num:i(OsCounterMaxAllowedValue)"!]u)
# define OSMINCYCLE_[!"$counter"!] ([!"num:i(OsCounterMinCycle)"!]u)
# define OSTICKSPERBASE_[!"$counter"!] ([!"num:i(OsCounterTicksPerBase)"!]u)
# define OSTICKDURATION_[!"$counter"!] ([!"$ns"!]u)
[!IF "$counter=$systemTimer"!][!//
[!LOOP "text:split('MAXALLOWEDVALUE MINCYCLE TICKSPERBASE TICKDURATION',' ')"!][!//
# define OS[!"."!] (OS[!"."!]_[!"$counter"!])
[!ENDLOOP!][!//
[!ENDIF!][!//
[!LOOP "text:split('NS:1 US:1000 MS:1000000 SEC:1000000000',' ')"!][!//
[!VAR "unit" = "substring-before(.,':')"!][!//
[!VAR "scale" = "num:i(substring-after(.,':'))"!][!//
[!VAR "a" = "$ns"!][!VAR "b" = "$scale"!][!//
[!FOR "iteration"="0" TO "64"!][!//
[!IF "$b=0"!][!BREAK!][!ENDIF!][!//
[!VAR "rem" = "$a mod $b"!][!VAR "a" = "$b"!][!VAR "b" = "$rem"!][!//
[!ENDFOR!][!//
[!VAR "to" = "num:i($scale div $a)"!][!VAR "from" = "num:i($ns div $a)"!][!//
# define OS_[!"$unit"!]2TICKS_[!"$counter"!](x) ((TickType)(((((uint32)(x))*[!"$to"!])+[!"num:i(floor($from div 2))"!])/[!"$from"!]))
# define OS_TICKS2[!"$unit"!]_[!"$counter"!](x) ((PhysicalTimeType)(((((uint32)(x))*[!"$from"!])+[!"num:i(floor($to div 2))"!])/[!"$to"!]))
[!ENDLOOP!][!//
[!ENDLOOP!][!//
# define OS_HAL_MASTERCORE_PHYISCALCOREID ([!"num:i(node:ref(node:ref(OsOS/OsMasterCore)/OsCorePhysicalCoreRef)/OsPhysicalCoreId)"!]uL)
#endif /* OS_HAL_CFG_H */
