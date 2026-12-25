[!NOCODE!][!//
[!MACRO "VX1000_EmitBool", "name", "val"!][!//
[!IF "$val = 'true'"!][!//
[!CODE!]#define [!"$name"!]
[!ENDCODE!][!//
[!ELSE!][!//
[!CODE!]/*#define [!"$name"!]*/
[!ENDCODE!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "VX1000_EmitVal", "macroName", "val"!][!//
[!IF "string-length(text:replaceAll(string($val), '[ \t\r\n]', '')) > 0"!][!//
[!CODE!]#define [!"$macroName"!] [!"$val"!]
[!ENDCODE!][!//
[!ELSE!][!//
[!CODE!]/*#define [!"$macroName"!]*/
[!ENDCODE!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "VX1000_EmitMeasEventConfig"!][!//
[!VAR "measUsedCh" = "','"!][!//
[!LOOP "as:modconf('VX1000')[1]/VX1000Config/VX1000Events/VX1000Event/*"!][!//
[!IF "node:exists(VX1000EventChannelNumber) and (VX1000EventChannelNumber != '<auto>')"!][!//
[!VAR "measUsedCh" = "concat($measUsedCh, num:i(VX1000EventChannelNumber), ',')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CODE!]#define VX1000_MEAS_EVENT_CONFIG \
[!ENDCODE!][!//
[!VAR "measNextAuto" = "0"!][!//
[!LOOP "as:modconf('VX1000')[1]/VX1000Config/VX1000Events/VX1000Event/*"!][!//
[!VAR "measEvtCh" = "0"!][!//
[!IF "node:exists(VX1000EventChannelNumber) and (VX1000EventChannelNumber = '<auto>')"!][!//
[!VAR "measFound" = "0"!][!//
[!FOR "measCand" = "$measNextAuto" TO "511"!][!//
[!IF "($measFound = 0) and (num:i($measCand) != 31) and not(text:contains($measUsedCh, concat(',', num:i($measCand), ',')))"!][!//
[!VAR "measEvtCh" = "num:i($measCand)"!][!//
[!VAR "measUsedCh" = "concat($measUsedCh, num:i($measEvtCh), ',')"!][!//
[!VAR "measNextAuto" = "num:i($measCand + 1)"!][!//
[!VAR "measFound" = "1"!][!//
[!ENDIF!][!//
[!ENDFOR!][!//
[!ELSEIF "node:exists(VX1000EventChannelNumber)"!][!//
[!VAR "measEvtCh" = "num:i(VX1000EventChannelNumber)"!][!//
[!ENDIF!][!//
[!VAR "measEvtName" = "node:name(.)"!][!//
[!VAR "measEvtNameLen" = "num:i(string-length($measEvtName))"!][!//
[!VAR "measEvtPrio" = "0"!][!//
[!IF "node:exists(VX1000EventChannelPriority)"!][!VAR "measEvtPrio" = "num:i(VX1000EventChannelPriority)"!][!ENDIF!][!//
[!VAR "measEvtCycle" = "0"!][!//
[!IF "node:exists(VX1000EventChannelTimeCycleUs)"!][!VAR "measEvtCycle" = "num:i(VX1000EventChannelTimeCycleUs)"!][!ENDIF!][!//
[!VAR "measEvtType" = "'DAQ'"!][!//
[!IF "node:exists(VX1000EventChannelType)"!][!VAR "measEvtType" = "VX1000EventChannelType"!][!ENDIF!][!//
[!CODE!]VX1000_MEAS_INIT_EVENT([!"num:inttohex(num:i($measEvtCh))"!] /* channel = [!"num:i($measEvtCh)"!] */,\
         [!"num:inttohex(num:i($measEvtPrio))"!] /* priority = [!"num:i($measEvtPrio)"!] */,\
         VX1000_MEAS_EVENT_[!"$measEvtType"!] /* direction */,\
         [!"num:inttohex(num:i($measEvtCycle))"!] /* cycle time in us = [!"num:i($measEvtCycle)"!] */,\
         "[!"$measEvtName"!]" /* event name */,\
         [!"num:inttohex(num:i($measEvtNameLen))"!] /* event name length = [!"num:i($measEvtNameLen)"!] */)\
[!ENDCODE!][!//
[!ENDLOOP!][!//
[!CODE!]VX1000_MEAS_INIT_DONE()
[!ENDCODE!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
[!SELECT "as:modconf('VX1000')[1]"!][!//
/* VendorSpecifc File Header */

#if !defined(VX1000_CFG_H)
#define VX1000_CFG_H

/* ------------------------------------------------------------------------------ */
/* VX1000_cfg.h                                                                   */
/* Vector VX1000 Application Driver simplistic configuration template             */
/* Vector Informatik GmbH                                                         */
/*                                                                                */
/* User specific configuration settings                                           */
/* ------------------------------------------------------------------------------ */


[!IF "count(VX1000General/VX1000AdditionalIncludes/*) > 0"!][!//
/* ------------------------------------------------------------------------------- */
/* Put additional include files that are required for compilation here.            */
/* ------------------------------------------------------------------------------- */
[!LOOP "VX1000General/VX1000AdditionalIncludes/*"!][!//
[!IF "string-length(text:replaceAll(string(.), '[ \t\r\n]', '')) > 0"!][!//
#include "[!"."!]"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//


[!IF "node:exists(VX1000General)"!][!//
/* ------------------------------------------------------------------------------- */
/* General configuration options of the VX1000 module.                             */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000General"!][!//
[!IF "node:exists(VX1000_CFG_VER_MAJOR)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_CFG_VER_MAJOR'", "val" = "num:i(VX1000_CFG_VER_MAJOR)"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_CFG_VER_MINOR)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_CFG_VER_MINOR'", "val" = "num:i(VX1000_CFG_VER_MINOR)"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_APPDRIVER_CONFIGVERSION)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_APPDRIVER_CONFIGVERSION'", "val" = "num:i(VX1000_APPDRIVER_CONFIGVERSION)"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_DISABLE_INSTRUMENTATION)"!][!//
[!CALL "VX1000_EmitBool", "name" = "'VX1000_DISABLE_INSTRUMENTATION'", "val" = "VX1000_DISABLE_INSTRUMENTATION"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000MeasurementAutomation)"!][!//
[!SELECT "VX1000MeasurementAutomation"!][!//
[!IF "node:exists(VX1000_MEAS_CFG_ENABLE)"!][!//
[!CALL "VX1000_EmitBool", "name" = "'VX1000_MEAS_CFG_ENABLE'", "val" = "VX1000_MEAS_CFG_ENABLE"!][!//
[!IF "VX1000_MEAS_CFG_ENABLE = 'true'"!][!//
[!CALL "VX1000_EmitMeasEventConfig"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_MEAS_CFG_RAMSIZE)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_MEAS_CFG_RAMSIZE'", "val" = "VX1000_MEAS_CFG_RAMSIZE"!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//


[!IF "node:exists(VX1000Config)"!][!//
/* ------------------------------------------------------------------------------- */
/* Configuration of the VX1000 module.                                             */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000Config"!][!//

[!IF "node:exists(VX1000MemoryConfiguration)"!][!//
/* ------------------------------------------------------------------------------- */
/* Memory configuration for DAQ configuration or DAQ data.                         */
/* ------------------------------------------------------------------------------- */
[!LOOP "VX1000MemoryConfiguration/*"!][!//
[!IF "node:exists(VX1000_RES_MGMT)"!][!//
[!CALL "VX1000_EmitBool", "name" = "'VX1000_RES_MGMT'", "val" = "VX1000_RES_MGMT"!][!//
[!IF "node:exists(VX1000_RES_MGMT_RAM_START)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RES_MGMT_RAM_START'", "val" = "VX1000_RES_MGMT_RAM_START"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RES_MGMT_RAM_SIZE)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RES_MGMT_RAM_SIZE'", "val" = "VX1000_RES_MGMT_RAM_SIZE"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RES_MGMT_RAM_START_1)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RES_MGMT_RAM_START_1'", "val" = "VX1000_RES_MGMT_RAM_START_1"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RES_MGMT_RAM_SIZE_1)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RES_MGMT_RAM_SIZE_1'", "val" = "VX1000_RES_MGMT_RAM_SIZE_1"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RES_MGMT_RAM_START_2)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RES_MGMT_RAM_START_2'", "val" = "VX1000_RES_MGMT_RAM_START_2"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RES_MGMT_RAM_SIZE_2)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RES_MGMT_RAM_SIZE_2'", "val" = "VX1000_RES_MGMT_RAM_SIZE_2"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RES_MGMT_RAM_START_3)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RES_MGMT_RAM_START_3'", "val" = "VX1000_RES_MGMT_RAM_START_3"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RES_MGMT_RAM_SIZE_3)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RES_MGMT_RAM_SIZE_3'", "val" = "VX1000_RES_MGMT_RAM_SIZE_3"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_OLDA_MEMORY_SIZE)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_OLDA_MEMORY_SIZE'", "val" = "num:i(VX1000_OLDA_MEMORY_SIZE)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000Events)"!][!//
/* ------------------------------------------------------------------------------- */
/* The VX1000 measurement and stimulation events can be described here.            */
/* ------------------------------------------------------------------------------- */
[!VAR "usedCh" = "','"!][!//
[!LOOP "VX1000Events/VX1000Event/*"!][!//
[!IF "node:exists(VX1000EventChannelNumber) and (VX1000EventChannelNumber != '<auto>')"!][!//
[!VAR "usedCh" = "concat($usedCh, num:i(VX1000EventChannelNumber), ',')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "nextAuto" = "0"!][!//
[!LOOP "VX1000Events/VX1000Event/*"!][!//
[!VAR "evtCh" = "0"!][!//
[!IF "node:exists(VX1000EventChannelNumber) and (VX1000EventChannelNumber = '<auto>')"!][!//
[!VAR "found" = "0"!][!//
[!FOR "cand" = "$nextAuto" TO "511"!][!//
[!IF "($found = 0) and (num:i($cand) != 31) and not(text:contains($usedCh, concat(',', num:i($cand), ',')))"!][!//
[!VAR "evtCh" = "num:i($cand)"!][!//
[!VAR "usedCh" = "concat($usedCh, num:i($evtCh), ',')"!][!//
[!VAR "nextAuto" = "num:i($cand + 1)"!][!//
[!VAR "found" = "1"!][!//
[!ENDIF!][!//
[!ENDFOR!][!//
[!ELSEIF "node:exists(VX1000EventChannelNumber)"!][!//
[!VAR "evtCh" = "num:i(VX1000EventChannelNumber)"!][!//
[!ENDIF!][!//
[!IF "num:i($evtCh) < 10"!][!//
[!VAR "evtChPad" = "concat('0', num:i($evtCh))"!][!//
[!ELSE!][!//
[!VAR "evtChPad" = "num:i($evtCh)"!][!//
[!ENDIF!][!//
#define VX1000_EVENT[!"$evtChPad"!]_HANDLING ([!"VX1000EventHandling"!])
#define VX1000_EVTCH_[!"text:toupper(node:name(.))"!] [!"num:i($evtCh)"!]U
[!ENDLOOP!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000TimerSettings)"!][!//
/* ------------------------------------------------------------------------------- */
/* The VX1000_CLOCK are required for precision timestamping of DAQ events.         */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000TimerSettings"!][!//
[!IF "node:exists(VX1000_CLOCK_TIMER_ADDR)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_CLOCK_TIMER_ADDR'", "val" = "VX1000_CLOCK_TIMER_ADDR"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_CLOCK__)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_CLOCK()'", "val" = "VX1000_CLOCK__"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_CLOCK_TIMER_COUNTS_UP)"!][!//
[!IF "VX1000_CLOCK_TIMER_COUNTS_UP = 'true'"!][!//
#define VX1000_CLOCK_TIMER_COUNTS_UP
[!ELSE!][!//
#define VX1000_CLOCK_TIMER_COUNTS_DOWN
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_CLOCK_TIMER_SIZE)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_CLOCK_TIMER_SIZE'", "val" = "num:i(VX1000_CLOCK_TIMER_SIZE)"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_CLOCK_TICKS_BASE_NS)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_CLOCK_TICKS_BASE_NS'", "val" = "VX1000_CLOCK_TICKS_BASE_NS"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_CLOCK_TICKS_PER_BASE)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_CLOCK_TICKS_PER_BASE'", "val" = "VX1000_CLOCK_TICKS_PER_BASE"!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000ECUStartupConfiguration)"!][!//
/* ------------------------------------------------------------------------------- */
/* Configuration of the startup of the VX1000 Application Driver during the ECU.   */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000ECUStartupConfiguration"!][!//
[!IF "node:exists(VX1000_DETECTION_TIMEOUT_US)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_DETECTION_TIMEOUT_US'", "val" = "num:i(VX1000_DETECTION_TIMEOUT_US)"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_COLDSTART_TIMEOUT_MS)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_COLDSTART_TIMEOUT_MS'", "val" = "num:i(VX1000_COLDSTART_TIMEOUT_MS)"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_DETECTION)"!][!//
[!CALL "VX1000_EmitBool", "name" = "'VX1000_DETECTION'", "val" = "VX1000_DETECTION"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_GENERIC_INIT_CB__)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_GENERIC_INIT_CB()'", "val" = "VX1000_GENERIC_INIT_CB__"!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000CriticalSectionConfiguration)"!][!//
/* ------------------------------------------------------------------------------- */
/* Critical sections and memory access synchronization settings.                   */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000CriticalSectionConfiguration"!][!//
[!IF "node:exists(VX1000CriticalSection)"!][!//
[!SELECT "VX1000CriticalSection"!][!//
[!IF "node:exists(VX1000_ENTER_CRITICAL__AREA)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_ENTER_CRITICAL(AREA)'", "val" = "VX1000_ENTER_CRITICAL__AREA"!][!ENDIF!][!//
[!IF "node:exists(VX1000_LEAVE_CRITICAL__AREA)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_LEAVE_CRITICAL(AREA)'", "val" = "VX1000_LEAVE_CRITICAL__AREA"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000AtomicInstructions)"!][!//
[!SELECT "VX1000AtomicInstructions"!][!//
[!IF "node:exists(VX1000_ATOMIC_XOR8POW2__A_I)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_ATOMIC_XOR8POW2(A, I)'", "val" = "VX1000_ATOMIC_XOR8POW2__A_I"!][!ENDIF!][!//
[!IF "node:exists(VX1000_ATOMIC_XOR32__A_D)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_ATOMIC_XOR32(A, D)'", "val" = "VX1000_ATOMIC_XOR32__A_D"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000AccessOrderConfiguration)"!][!//
[!SELECT "VX1000AccessOrderConfiguration"!][!//
[!IF "node:exists(VX1000_BARRIER_FORCE_WRITE__)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_BARRIER_FORCE_WRITE()'", "val" = "VX1000_BARRIER_FORCE_WRITE__"!][!ENDIF!][!//
[!IF "node:exists(VX1000_BARRIER_FORCE_ORDER__)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_BARRIER_FORCE_ORDER()'", "val" = "VX1000_BARRIER_FORCE_ORDER__"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000TargetInterface)"!][!//
/* ------------------------------------------------------------------------------- */
/* Target interface configuration.                                                 */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000TargetInterface"!][!//
[!IF "node:exists(VX1000DigRFZipwireHSCTLfast/VX1000Zipwire)"!][!//
[!LOOP "VX1000DigRFZipwireHSCTLfast/VX1000Zipwire/*"!][!//
[!IF "node:exists(VX1000_RHSIF_CL_TXN_TXP_RXN_RXP__)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RHSIF_CL_TXN_TXP_RXN_RXP()'", "val" = "VX1000_RHSIF_CL_TXN_TXP_RXN_RXP__"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RHSIF_LVDSSUPPLY_IS_3V)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_RHSIF_LVDSSUPPLY_IS_3V'", "val" = "VX1000_RHSIF_LVDSSUPPLY_IS_3V"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RHSIF_LVDSSUPPLY_IS_5V)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_RHSIF_LVDSSUPPLY_IS_5V'", "val" = "VX1000_RHSIF_LVDSSUPPLY_IS_5V"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RHSIF_HIGHSPEED_DIV_BY_2)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_RHSIF_HIGHSPEED_DIV_BY_2'", "val" = "VX1000_RHSIF_HIGHSPEED_DIV_BY_2"!][!ENDIF!][!//
[!IF "node:exists(VX1000_RHSIF_FORCE_LOWSPEED)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_RHSIF_FORCE_LOWSPEED'", "val" = "VX1000_RHSIF_FORCE_LOWSPEED"!][!ENDIF!][!//
[!IF "node:exists(VX1000_SIPI_BASEADDR)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_SIPI_BASEADDR'", "val" = "VX1000_SIPI_BASEADDR"!][!ENDIF!][!//
[!IF "node:exists(VX1000_LFAST_BASEADDR)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_LFAST_BASEADDR'", "val" = "VX1000_LFAST_BASEADDR"!][!ENDIF!][!//
[!IF "node:exists(VX1000_LFAST_PLLMULOFS)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_LFAST_PLLMULOFS'", "val" = "VX1000_LFAST_PLLMULOFS"!][!ENDIF!][!//
[!IF "node:exists(VX1000_SIPI_CLK_TXN_TXP_RXN_RXP__)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_SIPI_CLK_TXN_TXP_RXN_RXP()'", "val" = "VX1000_SIPI_CLK_TXN_TXP_RXN_RXP__"!][!ENDIF!][!//
[!IF "node:exists(VX1000_LFAST_REFCLOCK_IS_10MHZ)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_LFAST_REFCLOCK_IS_10MHZ'", "val" = "VX1000_LFAST_REFCLOCK_IS_10MHZ"!][!ENDIF!][!//
[!IF "node:exists(VX1000_LFAST_FORCE_LOWSPEED)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_LFAST_FORCE_LOWSPEED'", "val" = "VX1000_LFAST_FORCE_LOWSPEED"!][!ENDIF!][!//
[!IF "node:exists(VX1000_HSCT_INTERFACES_MASK)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_HSCT_INTERFACES_MASK'", "val" = "VX1000_HSCT_INTERFACES_MASK"!][!ENDIF!][!//
[!IF "node:exists(VX1000_HSCT_LVDSSUPPLY_IS_3V)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_HSCT_LVDSSUPPLY_IS_3V'", "val" = "VX1000_HSCT_LVDSSUPPLY_IS_3V"!][!ENDIF!][!//
[!IF "node:exists(VX1000_HSCT_LVDSSUPPLY_IS_5V)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_HSCT_LVDSSUPPLY_IS_5V'", "val" = "VX1000_HSCT_LVDSSUPPLY_IS_5V"!][!ENDIF!][!//
[!IF "node:exists(VX1000_HSCT_REFCLOCKPIN_USE_3V)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_HSCT_REFCLOCKPIN_USE_3V'", "val" = "VX1000_HSCT_REFCLOCKPIN_USE_3V"!][!ENDIF!][!//
[!IF "node:exists(VX1000_HSCT_REFCLOCKPIN_USE_5V)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_HSCT_REFCLOCKPIN_USE_5V'", "val" = "VX1000_HSCT_REFCLOCKPIN_USE_5V"!][!ENDIF!][!//
[!IF "node:exists(VX1000_HSCT_FORCE_LOWSPEED)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_HSCT_FORCE_LOWSPEED'", "val" = "VX1000_HSCT_FORCE_LOWSPEED"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000PCIe)"!][!//
[!SELECT "VX1000PCIe"!][!//
[!IF "node:exists(VX1000_PCIE_BAR0_START_ADDR)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_PCIE_BAR0_START_ADDR'", "val" = "VX1000_PCIE_BAR0_START_ADDR"!][!ENDIF!][!//
[!IF "node:exists(VX1000_PCIE_BAR0_SIZE_BYTES)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_PCIE_BAR0_SIZE_BYTES'", "val" = "VX1000_PCIE_BAR0_SIZE_BYTES"!][!ENDIF!][!//
[!IF "node:exists(VX1000_PCIE_IS_EXCLUSIVE_FOR_VX)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_PCIE_IS_EXCLUSIVE_FOR_VX'", "val" = "VX1000_PCIE_IS_EXCLUSIVE_FOR_VX"!][!ENDIF!][!//
[!IF "node:exists(VX1000_TRIGGER_DISCOVERING_CB__LINKTYPE)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_TRIGGER_DISCOVERING_CB(LINKTYPE)'", "val" = "VX1000_TRIGGER_DISCOVERING_CB__LINKTYPE"!][!ENDIF!][!//
[!IF "node:exists(VX1000_PCIELINK_IS_SETUP_BY_ECU)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_PCIELINK_IS_SETUP_BY_ECU'", "val" = "VX1000_PCIELINK_IS_SETUP_BY_ECU"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000TargetPlattform)"!][!//
[!SELECT "VX1000TargetPlattform"!][!//
[!IF "node:exists(VX1000_UINT64)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_UINT64'", "val" = "VX1000_UINT64"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000TargetConfiguration)"!][!//
/* ------------------------------------------------------------------------------- */
/* Configurations of the currently used Target                                     */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000TargetConfiguration"!][!//
[!IF "node:exists(VX1000_TARGET)"!][!//
[!IF "string-length(text:replaceAll(string(VX1000_TARGET), '[ \t\r\n]', '')) > 0"!][!//
#define [!"VX1000_TARGET"!]
[!ELSE!][!//
/*#define VX1000_TARGET*/
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_RUNNING_ON_MAINCORE__)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_RUNNING_ON_MAINCORE()'", "val" = "VX1000_RUNNING_ON_MAINCORE__"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_STORE64__A_HI_LO)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_STORE64(A, HI, LO)'", "val" = "VX1000_STORE64__A_HI_LO"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_CURRENT_CORE_IDX__)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_CURRENT_CORE_IDX()'", "val" = "VX1000_CURRENT_CORE_IDX__"!][!//
[!ENDIF!][!//
[!IF "node:exists(Infineon)"!][!//
/* ------------------------------------------------------------------------------- */
/* Settings required for Infineon Tricore targets.                                 */
/* ------------------------------------------------------------------------------- */
[!SELECT "Infineon"!][!//
[!IF "node:exists(VX1000_DERIVATIVE_CLASS)"!][!//
[!CALL "VX1000_EmitVal", "macroName" = "'VX1000_DERIVATIVE_CLASS'", "val" = "VX1000_DERIVATIVE_CLASS"!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000_FORCE_NO_DAP_NO_TRIG)"!][!//
[!CALL "VX1000_EmitBool", "name" = "'VX1000_FORCE_NO_DAP_NO_TRIG'", "val" = "VX1000_FORCE_NO_DAP_NO_TRIG"!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//


[!IF "node:exists(VX1000Features)"!][!//
/* ------------------------------------------------------------------------------- */
/* Configuration of specific features of the VX1000 module.                        */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000Features"!][!//

[!IF "node:exists(VX1000Mailbox)"!][!//
[!SELECT "VX1000Mailbox"!][!//
[!IF "node:exists(VX1000_MAILBOX)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_MAILBOX'", "val" = "VX1000_MAILBOX"!][!ENDIF!][!//
[!IF "node:exists(VX1000_MAILBOX_SLOTS)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_MAILBOX_SLOTS'", "val" = "num:i(VX1000_MAILBOX_SLOTS)"!][!ENDIF!][!//
[!IF "node:exists(VX1000_MAILBOX_SLOT_DWORDS)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_MAILBOX_SLOT_DWORDS'", "val" = "num:i(VX1000_MAILBOX_SLOT_DWORDS)"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000CalPag)"!][!//
[!SELECT "VX1000CalPag"!][!//
[!IF "node:exists(VX1000_OVERLAY)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_OVERLAY'", "val" = "VX1000_OVERLAY"!][!ENDIF!][!//
[!IF "node:exists(VX1000_MAILBOX_OVERLAY_CONTROL)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_MAILBOX_OVERLAY_CONTROL'", "val" = "VX1000_MAILBOX_OVERLAY_CONTROL"!][!ENDIF!][!//
[!IF "node:exists(VX1000_OVL_INVALIDATE_CACHE_CB__)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_OVL_INVALIDATE_CACHE_CB()'", "val" = "VX1000_OVL_INVALIDATE_CACHE_CB__"!][!ENDIF!][!//
[!IF "node:exists(VX1000PagByECUSW)"!][!//
[!SELECT "VX1000PagByECUSW"!][!//
[!IF "node:exists(VX1000_INIT_CAL_PAGE__)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_INIT_CAL_PAGE()'", "val" = "VX1000_INIT_CAL_PAGE__"!][!ENDIF!][!//
[!IF "node:exists(VX1000_GET_CAL_PAGE__seg_mod)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_GET_CAL_PAGE(seg, mod)'", "val" = "VX1000_GET_CAL_PAGE__seg_mod"!][!ENDIF!][!//
[!IF "node:exists(VX1000_SET_CAL_PAGE__seg_pag_mod_startup)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_SET_CAL_PAGE(seg, pag, mod, startup)'", "val" = "VX1000_SET_CAL_PAGE__seg_pag_mod_startup"!][!ENDIF!][!//
[!IF "node:exists(VX1000_COPY_CAL_PAGE__sseg_spag_dseg_dpag)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_COPY_CAL_PAGE(sseg, spag, dseg, dpag)'", "val" = "VX1000_COPY_CAL_PAGE__sseg_spag_dseg_dpag"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!IF "node:exists(VX1000PagByVX1000)"!][!//
[!SELECT "VX1000PagByVX1000"!][!//
[!IF "node:exists(VX1000_OVLENBL_SYNC_PAGESWITCH)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_OVLENBL_SYNC_PAGESWITCH'", "val" = "VX1000_OVLENBL_SYNC_PAGESWITCH"!][!ENDIF!][!//
[!IF "node:exists(VX1000_OVLENBL_USE_VX_EPK_TRANS)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_OVLENBL_USE_VX_EPK_TRANS'", "val" = "VX1000_OVLENBL_USE_VX_EPK_TRANS"!][!ENDIF!][!//
[!IF "node:exists(VX1000_OVLENBL_VALIDATE_PAGESW)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_OVLENBL_VALIDATE_PAGESW'", "val" = "VX1000_OVLENBL_VALIDATE_PAGESW"!][!ENDIF!][!//
[!IF "node:exists(VX1000_OVL_EPK_REFPAGE_ADDR)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_OVL_EPK_REFPAGE_ADDR'", "val" = "VX1000_OVL_EPK_REFPAGE_ADDR"!][!ENDIF!][!//
[!IF "node:exists(VX1000_OVL_EPK_LENGTH)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_OVL_EPK_LENGTH'", "val" = "VX1000_OVL_EPK_LENGTH"!][!ENDIF!][!//
[!IF "node:exists(VX1000_OVERLAY_VX_CONFIGURABLE)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_OVERLAY_VX_CONFIGURABLE'", "val" = "VX1000_OVERLAY_VX_CONFIGURABLE"!][!ENDIF!][!//
[!IF "node:exists(VX1000_SYNCAL_VALIDATE_WP_CB__addr)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_SYNCAL_VALIDATE_WP_CB(addr)'", "val" = "VX1000_SYNCAL_VALIDATE_WP_CB__addr"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000Programming)"!][!//
[!SELECT "VX1000Programming"!][!//
[!IF "node:exists(VX1000_PROGRAM_PREPARE__addr_size)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_PROGRAM_PREPARE(addr, size)'", "val" = "VX1000_PROGRAM_PREPARE__addr_size"!][!ENDIF!][!//
[!IF "node:exists(VX1000_MAILBOX_FLASH)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_MAILBOX_FLASH'", "val" = "VX1000_MAILBOX_FLASH"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000ECUSoftwareIdentification)"!][!//
[!SELECT "VX1000ECUSoftwareIdentification"!][!//
[!IF "node:exists(VX1000_ECUID)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_ECUID'", "val" = "VX1000_ECUID"!][!ENDIF!][!//
[!IF "node:exists(VX1000_ECUID_LEN)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_ECUID_LEN'", "val" = "VX1000_ECUID_LEN"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000Daq)"!][!//
/* ------------------------------------------------------------------------------- */
/* Configuration of the Data Acquisition (DAQ) feature.                            */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000Daq"!][!//
[!IF "node:exists(VX1000_OLDA)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_OLDA'", "val" = "VX1000_OLDA"!][!ENDIF!][!//
[!IF "node:exists(VX1000_SUPPRESS_IPO_API)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_SUPPRESS_IPO_API'", "val" = "VX1000_SUPPRESS_IPO_API"!][!ENDIF!][!//
[!IF "node:exists(VX1000_ENABLE_RADAR_API)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_ENABLE_RADAR_API'", "val" = "VX1000_ENABLE_RADAR_API"!][!ENDIF!][!//
[!IF "node:exists(VX1000_ENABLE_DAQ_STATUS_API)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_ENABLE_DAQ_STATUS_API'", "val" = "VX1000_ENABLE_DAQ_STATUS_API"!][!ENDIF!][!//
[!IF "node:exists(VX1000_IGNORE_MBUF_EVENTMODE)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_IGNORE_MBUF_EVENTMODE'", "val" = "VX1000_IGNORE_MBUF_EVENTMODE"!][!ENDIF!][!//
[!IF "node:exists(VX1000_SUPPRESS_TRACE_SUPPORT)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_SUPPRESS_TRACE_SUPPORT'", "val" = "VX1000_SUPPRESS_TRACE_SUPPORT"!][!ENDIF!][!//
[!IF "node:exists(VX1000_DAQ_STARTED_CB__)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_DAQ_STARTED_CB()'", "val" = "VX1000_DAQ_STARTED_CB__"!][!ENDIF!][!//
[!IF "node:exists(VX1000_SUPPRESS_ITM_SUPPORT)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_SUPPRESS_ITM_SUPPORT'", "val" = "VX1000_SUPPRESS_ITM_SUPPORT"!][!ENDIF!][!//
[!IF "node:exists(VX1000_OLDA_OVERLOAD_DETECTION)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_OLDA_OVERLOAD_DETECTION'", "val" = "VX1000_OLDA_OVERLOAD_DETECTION"!][!ENDIF!][!//
[!IF "node:exists(VX1000Memsync)"!][!//
[!SELECT "VX1000Memsync"!][!//
[!IF "node:exists(VX1000_MEMSYNC_TRIGGER_COUNT)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_MEMSYNC_TRIGGER_COUNT'", "val" = "num:i(VX1000_MEMSYNC_TRIGGER_COUNT)"!][!ENDIF!][!//
[!IF "node:exists(VX1000_MEMSYNC_TRIGGER_PTR)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_MEMSYNC_TRIGGER_PTR'", "val" = "VX1000_MEMSYNC_TRIGGER_PTR"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "node:exists(VX1000Stim)"!][!//
/* ------------------------------------------------------------------------------- */
/* Configuration of the Data Stimulation (STIM) feature.                           */
/* ------------------------------------------------------------------------------- */
[!SELECT "VX1000Stim"!][!//
[!IF "node:exists(VX1000_STIM)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_STIM'", "val" = "VX1000_STIM"!][!ENDIF!][!//
[!IF "node:exists(VX1000_STIM_BENCHMARK)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_STIM_BENCHMARK'", "val" = "VX1000_STIM_BENCHMARK"!][!ENDIF!][!//
[!IF "node:exists(VX1000_STIM_HISTOGRAM)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_STIM_HISTOGRAM'", "val" = "num:i(VX1000_STIM_HISTOGRAM)"!][!ENDIF!][!//
[!IF "node:exists(VX1000_IS_BYPASS_RESUME_ALLOWED__)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_IS_BYPASS_RESUME_ALLOWED()'", "val" = "VX1000_IS_BYPASS_RESUME_ALLOWED__"!][!ENDIF!][!//
[!IF "node:exists(VX1000_FLUSH_TRACE_FOR_STIM)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_FLUSH_TRACE_FOR_STIM'", "val" = "VX1000_FLUSH_TRACE_FOR_STIM"!][!ENDIF!][!//
[!IF "node:exists(VX1000_STIM_EVENT_COUNT)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_STIM_EVENT_COUNT'", "val" = "VX1000_STIM_EVENT_COUNT"!][!ENDIF!][!//
[!IF "node:exists(VX1000_STIM_EVENT_OFFSET)"!][!CALL "VX1000_EmitVal", "macroName" = "'VX1000_STIM_EVENT_OFFSET'", "val" = "VX1000_STIM_EVENT_OFFSET"!][!ENDIF!][!//
[!IF "node:exists(VX1000_STIM_BY_OLDA)"!][!CALL "VX1000_EmitBool", "name" = "'VX1000_STIM_BY_OLDA'", "val" = "VX1000_STIM_BY_OLDA"!][!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//


[!IF "node:exists(VX1000General/VX1000AdditionalCode)"!][!//
[!IF "string-length(text:replaceAll(string(VX1000General/VX1000AdditionalCode), '[ \t\r\n]', '')) > 0"!][!//
/* ------------------------------------------------------------------------------- */
/* Additional user code.                                                           */
/* ------------------------------------------------------------------------------- */
[!"VX1000General/VX1000AdditionalCode"!]
[!ENDIF!][!//
[!ENDIF!][!//


#endif /* !VX1000_CFG_H */
[!ENDSELECT!][!//
