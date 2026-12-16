[!SELECT "as:modconf('vBRS')[1]"!][!//
[!VAR "exec" = "node:value(vBRSGeneral/vBRSExecutionInstance)"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: vBrsCfg.h
 *            Module: vBRS
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#ifndef _VBRSCFG_H_
#define _VBRSCFG_H_

/**********************************************************************************************************************
  INCLUDES
**********************************************************************************************************************/
#if !defined (BRS_INCLUDED_BY_ASM_FILE)
# include "Std_Types.h"
#endif

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
#define BASIC_RUNTIME_SYSTEM_TYPE_MSR4

#define BRS_GENERATED_HW_CONFIG_VERSION 404U

/*******************************************************************************
 Standard BRS configuration
*******************************************************************************/
/*******************************************************************************
 Generic TestSuite Support
 *******************************************************************************/
/* Enable support of the Generic TestSuite connection.
   Via the define BRS_ENABLE_TESTSUITE_SUPPORT, the Generic TestSuite concept
   headerfile BrsTestsuite.h will be included and the Generic Testsuite init
   function BrsTestsuiteInit() will be called within BrsMain.c. */
[!IF "vBRSTestsuiteSupport/vBRSEnableTestsuiteSupport = 'true'"!]#define BRS_ENABLE_TESTSUITE_SUPPORT[!ELSE!]/* Testsuite support is disabled (#define BRS_ENABLE_TESTSUITE_SUPPORT) */[!ENDIF!]

[!IF "vBRSGeneral/vBRSEnableSupportLEDs = 'true'"!]#define BRS_ENABLE_SUPPORT_LEDS[!ELSE!]/* LED support is disabled (#define BRS_ENABLE_SUPPORT_LEDS) */[!ENDIF!]

[!IF "vBRSGeneral/vBRSEnableSupportToggleCustomPin = 'true'"!]#define BRS_ENABLE_SUPPORT_TOGGLE_CUSTOM_PIN[!ELSE!]/* Toggle custom pin support is disabled (#define BRS_ENABLE_SUPPORT_TOGGLE_CUSTOM_PIN) */[!ENDIF!]

[!IF "vBRSGeneral/vBRSEnableSupportToggleWdPin = 'true'"!]#define BRS_ENABLE_SUPPORT_TOGGLE_WD_PIN[!ELSE!]/* Toggle watchdog pin support is disabled (#define BRS_ENABLE_SUPPORT_TOGGLE_WD_PIN) */[!ENDIF!]


/*******************************************************************************
 First execution instance of BRS
 *******************************************************************************/
/* Configure, if this executable is the first instance of the system.
   Set this parameter to enabled, if this instance should contain the
   brsStartupEntry and initialize the core.
   Only one single executable of a system with several executables should be the
   first instance. All other executables are starting with Brs_ApplicationEntry().
   E.g. in a FBL UseCase with standalone BM, the BM is the first executable and
   the FBL, Updater, MSR-Application are not.
   If there is only a single executable in the system, of course this application
   is also the first one. */
[!IF "vBRSGeneral/vBRSFirstInstance = 'true'"!]#define BRS_FIRST_EXECUTION_INSTANCE[!ELSE!]/* Not the first execution instance of BRS within the system.
   (#define BRS_FIRST_EXECUTION_INSTANCE) */[!ENDIF!]

[!IF "vBRSGeneral/vBRSHypervisorGuest = 'true'"!]#define BRS_HYPERVISOR_GUEST_EXECUTION_INSTANCE[!ELSE!]/* Not a hypervisor guest execution instance of BRS within the system.
   (#define BRS_HYPERVISOR_GUEST_EXECUTION_INSTANCE) */[!ENDIF!]

/*******************************************************************************
 Additional BRS support features
*******************************************************************************/
/* Enable support of SafeContext OS (used for OS partitioning UseCase). */
[!IF "vBRSGeneral/vBRSEnableSafeContextSupport = 'true'"!]#define BRS_ENABLE_SAFECTXSUPPORT[!ELSE!]/* SafeContext support is disabled (#define BRS_ENABLE_SAFECTXSUPPORT) */[!ENDIF!]

/* Enable support of MultiCore OS. */
[!IF "vBRSGeneral/vBRSEnableMultiCoreSupport = 'true'"!]#define BRS_ENABLE_OS_MULTICORESUPPORT[!ELSE!]/* MultiCore OS support is disabled (#define BRS_ENABLE_OS_MULTICORESUPPORT) */[!ENDIF!]

/* Switches to enable support of FlashBootLoader and to define the FBL Type. */
[!IF "($exec = 'FBL') or ($exec = 'FBL_Updater') or ($exec = 'BM_FBL') or ($exec = 'FlashDriver')"!]#define BRS_ENABLE_FBL_SUPPORT[!ELSE!]/* FlashBootLoader support is disabled (#define BRS_ENABLE_FBL_SUPPORT) */[!ENDIF!]

/* Switch to enable support of Hardware Security Module (HSM). */
[!IF "$exec = 'HSM'"!]#define BRS_ENABLE_HSM_SUPPORT[!ELSE!]/* HSM support is disabled (#define BRS_ENABLE_HSM_SUPPORT) */[!ENDIF!]

/* Switch to enable support of Hardware Security Module (HSM) Updater. */
[!IF "$exec = 'HSM_Updater'"!]#define BRS_ENABLE_HSM_UPDATER_SUPPORT[!ELSE!]/* HSM Updater support is disabled (#define BRS_ENABLE_HSM_UPDATER_SUPPORT) */[!ENDIF!]

/* Switch to enable support of OS UseCase "Interrupt Only". */
/* OS UseCase "Interrupt Only" is disabled (#define BRS_ENABLE_OS_INTERRUPT_ONLY) */

/* Switch to enable Hypervisor support. */
[!IF "$exec = 'Hypervisor'"!]#define BRS_ENABLE_HYPERVISOR_SUPPORT[!ELSE!]/* Hypervisor support is disabled (#define BRS_ENABLE_HYPERVISOR_SUPPORT) */[!ENDIF!]

/*******************************************************************************
 BRS hardware configuration constants
*******************************************************************************/
/* Frequency of the board specific external oscillator. */
/* Main Oscillator Clock (MHz) */
#define BRS_OSC_CLK [!num:i(vBRSHwConfig/vBRSOscClock div 1000000)!]

/* Frequency, used for PLL calculation (normally used as CPU core clock). */
/* Timebase Clock (MHz) */
#define BRS_TIMEBASE_CLOCK [!num:i(vBRSHwConfig/vBRSTimebaseClock div 1000000)!]

/* Frequency of the controller peripherals, at least for the default timer, used by the OS.
   This frequency value is used to calculate the proper value of the TicksPerBase value inside
   the OS configuration.
   If the frequencies for communication peripherals differ from this peripheral clock,
   they could be configured within the depending communictaion channel configuration
   (e.g. vBRSHwConfig/vBRSDriverHandlingCAN/vBRSDriverHandlingCAN_Clock). */
/* Peripheral Clock (MHz) */
#define BRS_PERIPH_CLOCK [!num:i(vBRSHwConfig/vBRSPeriphClock div 1000000)!]

/*******************************************************************************
 Tested Derivative: [!node:ref(as:modconf('vBaseEnv')[1]/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvTestedDerivativeDescription!]
*******************************************************************************/
#define BRS_DERIVATIVE_[!node:ref(as:modconf('vBaseEnv')[1]/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvTestedDerivative!]

/*******************************************************************************
 CPU Core
 possible values are:
 BRS_CPU_CORE_ARC_EM22FS: DesignWare ARC EM22FS
 BRS_CPU_CORE_ARC_EM4: DesignWare ARC EM4
 BRS_CPU_CORE_ARC_EM6: DesignWare ARC EM6
 BRS_CPU_CORE_CORTEX_M0: Arm Cortex M0
 BRS_CPU_CORE_CORTEX_M0PLUS: Arm Cortex M0+
 BRS_CPU_CORE_CORTEX_M3: Arm Cortex M3
 BRS_CPU_CORE_CORTEX_M33: Arm Cortex M33
 BRS_CPU_CORE_CORTEX_M4: Arm Cortex M4
 BRS_CPU_CORE_CORTEX_M4F: Arm Cortex M4F
 BRS_CPU_CORE_CORTEX_M7: Arm Cortex M7
 BRS_CPU_CORE_CORTEX_R4: Arm Cortex R4
 BRS_CPU_CORE_CORTEX_R4F: Arm Cortex R4F
 BRS_CPU_CORE_CORTEX_R5: ARM Cortex R5
 BRS_CPU_CORE_CORTEX_R52: Arm Cortex R52
 BRS_CPU_CORE_CORTEX_R5F: Arm Cortex R5F
 BRS_CPU_CORE_CORTEX_R7: ARM Cortex R7
 BRS_CPU_CORE_E200Z0: NXP/ST PowerPC RISC Core e200z0
 BRS_CPU_CORE_E200Z210: NXP/ST PowerPC RISC Core e200z210
 BRS_CPU_CORE_E200Z215: NXP/ST PowerPC RISC Core e200z215
 BRS_CPU_CORE_E200Z225: NXP/ST PowerPC RISC Core e200z225
 BRS_CPU_CORE_E200Z410: NXP/ST PowerPC RISC Core e200z410
 BRS_CPU_CORE_E200Z420: NXP/ST PowerPC RISC Core e200z420
 BRS_CPU_CORE_E200Z425: NXP/ST PowerPC RISC Core e200z425
 BRS_CPU_CORE_E200Z710: NXP/ST PowerPC RISC Core e200z710
 BRS_CPU_CORE_E200Z720: NXP/ST PowerPC RISC Core e200z720
 BRS_CPU_CORE_E200Z726: NXP/ST PowerPC RISC Core e200z726
 BRS_CPU_CORE_E200Z759: NXP/ST PowerPC RISC Core e200z759
 BRS_CPU_CORE_G3K: Renesas G3K
 BRS_CPU_CORE_G3KH: Renesas G3KH
 BRS_CPU_CORE_G3M: Renesas G3M
 BRS_CPU_CORE_G4KH: Renesas G4KH
 BRS_CPU_CORE_G4MH: Renesas G4MH
 BRS_CPU_CORE_OTHER: Generic value for cores with no specific value
 BRS_CPU_CORE_RISCV32: RiscV RV32I
 BRS_CPU_CORE_TC161: Infineon TriCore Aurix Core
 BRS_CPU_CORE_TC162: Infineon TriCore AurixPlus Core
 BRS_CPU_CORE_TC18: Infineon TriCore Aurix 3G (TC4xx)
*******************************************************************************/
#define BRS_CPU_CORE_[!node:ref(as:modconf('vBaseEnv')[1]/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvCpuCore!]

/*******************************************************************************
 CPU Max Frequency (MHz)
*******************************************************************************/
/* Configure the maximum frequency of this derivative.
   This value is used to validate the vBRS PLL configuration. */
#define BRS_CPU_MAX_FREQUENCY [!num:i(node:ref(as:modconf('vBaseEnv')[1]/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvCpuMaxFrequency div 1000000)!]

/*******************************************************************************
 CPU Core Amount (number of cores)
*******************************************************************************/
/* Configure the amount of cores, available on this derivative. */
#define BRS_CPU_CORE_AMOUNT [!node:ref(as:modconf('vBaseEnv')[1]/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvCpuCoreAmount!]

/*******************************************************************************
 Instruction Set
 possible values are:
 BRS_INSTRUCTION_SET_THUMB: Thumb Mode for Arm core controllers
 BRS_INSTRUCTION_SET_ARM: Arm Mode for Arm core controllers
 BRS_INSTRUCTION_SET_VLE: Vle Mode for PPC core controllers
 BRS_INSTRUCTION_SET_BOOKE: Book-E Mode for PPC core controllers
 BRS_INSTRUCTION_SET_RV32I: RISC-V RV32I base integer instruction set
*******************************************************************************/
/* Select the platform dependent Instruction Set for compile/link of the project.
   Note: not all platforms are supporting different instruction sets. */
#define BRS_INSTRUCTION_SET_[!vBRSHwConfig/vBRSCompilerInstructionSet!]

/*******************************************************************************
 Floating Point Unit (FPU)
*******************************************************************************/
/* Enable FPU usage on the controller. This has effect on the compiler/linker
   options.
   Note: not all platforms are supporting enabling/disabling of FPU usage. */
[!IF "vBRSHwConfig/vBRSCompilerEnableFPU = 'true'"!]#define BRS_FPU_USED[!ELSE!]/* FPU usage is disabled (#define BRS_FPU_USED) */[!ENDIF!]

/*******************************************************************************
 Init Patterns
*******************************************************************************/
[!IF "vBRSMemoryInit/vBRSInitEnable64BitInitPattern = 'true'"!]/* Switch to enable 64-Bit mode for memory init pattern. */
#define BRS_ENABLE_64BIT_INIT_PATTERN[!ELSE!]/* Switch to enable 64-Bit mode for memory init pattern. 
  64-bit mode is disabled, all init patterns will be interpreted as 32-bit integers
   (#define BRS_ENABLE_64BIT_INIT_PATTERN) */[!ENDIF!]

[!IF "vBRSMemoryInit/vBRSDisableMemoryInitGlobally = 'true'"!]#define BRS_DISABLE_MEMORY_INIT_GLOBALLY[!ELSE!]/* Switch to disable the memory init globally in Brs_ApplicationEntry().
   (#define BRS_DISABLE_MEMORY_INIT_GLOBALLY) */[!ENDIF!]

/* Configure the init pattern for the Brs_MemoryZeroInit() call within
   Brs_ApplicationEntry().
   This value is for the blocks, configured with "Init Policy" = ZERO_INIT and
   a "Init Stage" from ZERO up to THREE within the vLinkGen configuration.
   The pattern must be 32-bit aligned. Default value is 0x0. */
#define BRS_INIT_PATTERN_BLOCKS ([!num:inttohex(num:i(vBRSMemoryInit/vBRSInitPatternBlocks))!]UL)

/* Configure the init pattern for the Brs_MemoryZeroInit() call within
   Brs_ApplicationEntry().
   This value is for the blocks, configured with "Init Policy" = ZERO_INIT and
   the "Init Stage" HARD_RESET_ONLY within the vLinkGen configuration.
   The pattern must be 32-bit aligned. Default value is 0x0. */
#define BRS_INIT_PATTERN_HARDRESET_BLOCKS ([!num:inttohex(num:i(vBRSMemoryInit/vBRSInitPatternHardResetBlocks))!]UL)

/* Configure the init pattern for the Brs_MemoryZeroInit() call within
   Brs_ApplicationEntry().
   This value is for the groups, configured with "Init Policy" = ZERO_INIT and
   a "Init Stage" from ZERO up to THREE within the vLinkGen configuration.
   The pattern must be 32-bit aligned. Default value is 0x0. */
#define BRS_INIT_PATTERN_AREAS ([!num:inttohex(num:i(vBRSMemoryInit/vBRSInitPatternAreas))!]UL)

/* Configure the init pattern for the Brs_MemoryZeroInit() call within
   Brs_ApplicationEntry().
   This value is for the groups, configured with "Init Policy" = ZERO_INIT and
   the "Init Stage" HARD_RESET_ONLY within the vLinkGen configuration.
   The pattern must be 32-bit aligned. Default value is 0x0. */
#define BRS_INIT_PATTERN_HARDRESET_AREAS ([!num:inttohex(num:i(vBRSMemoryInit/vBRSInitPatternHardResetAreas))!]UL)

#endif /*_VBRSCFG_H_*/

[!ENDSELECT!][!//
