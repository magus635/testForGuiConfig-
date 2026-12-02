/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: vBRS_Cfg.h
 *            Module: vBRS
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#if !defined (VBRS_CFG_H)
# define VBRS_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define VBRS_CFG_MAJOR_VERSION                    (2u)
# define VBRS_CFG_MINOR_VERSION                    (22u)

# define VBRS_ENABLE_SUPPORT_LE_DS                        STD_OFF
# define VBRS_ENABLE_SAFE_CONTEXT_SUPPORT                 STD_OFF
# define VBRS_ENABLE_MULTI_CORE_SUPPORT                   STD_ON
# define VBRS_ENABLE_SUPPORT_TOGGLE_WD_PIN                STD_OFF
# define VBRS_ENABLE_SUPPORT_TOGGLE_CUSTOM_PIN            STD_OFF
# define VBRS_ENABLE_ECU_M_STUB_GENERATION                STD_OFF
# define VBRS_DISABLE_SETUP_SUPPORT                       STD_OFF
# define VBRS_ENABLE_SCHM_STUB_GENERATION                 STD_OFF
# define VBRS_ENABLE_SCHM_STUB_SUPPORT_DRV_CAN_AN         STD_OFF
# define VBRS_ENABLE_SCHM_STUB_EMPTY_EXCLUSIVE_AREA_HANDLING STD_OFF
# define VBRS_EXECUTION_INSTANCE                          Application
# define VBRS_FIRST_INSTANCE                              STD_ON
# define VBRS_ENABLE_CORE_SPECIFIC_V_LINK_GEN_CONFIG      STD_ON
# define VBRS_FBL_SUPPORT_ECU_M_INIT                      STD_OFF
# define VBRS_FBL_SUPPORT_EXCEPTION_TABLE_IN_RAM          STD_OFF
# define VBRS_ENABLE_SMALL_DEVICES_OPTIMIZATION           STD_OFF
# define VBRS_HYPERVISOR_GUEST                            STD_OFF
# define VBRS_OSC_CLOCK                                   ((25000000u))
# define VBRS_TIMEBASE_CLOCK                              ((400000000u))
# define VBRS_PERIPH_CLOCK                                ((25000000u))
# define VBRS_ENABLE_PORT_HANDLING                        STD_OFF
# define VBRS_ENABLE_WATCHDOG_HANDLING                    STD_OFF
# define VBRS_ENABLE_PLL_CLOCKS_HANDLING                  STD_OFF
# define VBRS_COMPILER_INSTRUCTION_SET                    ARM
# define VBRS_COMPILER_ENABLE_FPU                         STD_ON
# define VBRS_PREFER_PLL_WATCHDOG_INIT                    STD_OFF
# define VBRS_ENABLE_DRIVER_HANDLING_LIN                  STD_ON
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL0                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL1                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL2                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL3                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL4                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL5                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL6                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL7                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL8                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL9                STD_OFF
# define VBRS_DRIVER_HANDLING_LIN__CLOCK                  (0u)
# define VBRS_DRIVER_HANDLING_LIN__PERIPHERAL_CLOCK       STD_ON
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL10               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL11               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL12               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL13               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL14               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL15               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL16               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL17               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL18               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL19               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL20               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL21               STD_OFF
# define VBRS_DRIVER_HANDLING_LIN_CHANNEL22               STD_OFF
# define VBRS_ENABLE_DRIVER_HANDLING_FLEXRAY              STD_ON
# define VBRS_DRIVER_HANDLING_FLEXRAY_CHANNEL0_A          STD_OFF
# define VBRS_DRIVER_HANDLING_FLEXRAY_CHANNEL0_B          STD_OFF
# define VBRS_DRIVER_HANDLING_FLEXRAY_CHANNEL1_A          STD_OFF
# define VBRS_DRIVER_HANDLING_FLEXRAY_CHANNEL1_B          STD_OFF
# define VBRS_DRIVER_HANDLING_FLEXRAY__PERIPHERAL_CLOCK   STD_ON
# define VBRS_DRIVER_HANDLING_FLEXRAY__CLOCK              (0u)
# define VBRS_ENABLE_DRIVER_HANDLING_HYPERBUS             STD_ON
# define VBRS_DRIVER_HANDLING_HYPERBUS_CHANNEL0           STD_OFF
# define VBRS_DRIVER_HANDLING_HYPERBUS_CHANNEL1           STD_OFF
# define VBRS_DRIVER_HANDLING_HYPERBUS__PERIPHERAL_CLOCK  STD_ON
# define VBRS_DRIVER_HANDLING_HYPERBUS__CLOCK             (0u)
# define VBRS_ENABLE_DRIVER_HANDLING_I2_C                 STD_ON
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL0               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL1               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C__PERIPHERAL_CLOCK      STD_ON
# define VBRS_DRIVER_HANDLING_I2_C__CLOCK                 (0u)
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL2               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL3               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL4               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL5               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL6               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL7               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL8               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL9               STD_OFF
# define VBRS_DRIVER_HANDLING_I2_C_CHANNEL10              STD_OFF
# define VBRS_ENABLE_DRIVER_HANDLING_SPI                  STD_ON
# define VBRS_DRIVER_HANDLING_SPI_CHANNEL0                STD_OFF
# define VBRS_DRIVER_HANDLING_SPI__PERIPHERAL_CLOCK       STD_ON
# define VBRS_DRIVER_HANDLING_SPI__CLOCK                  (0u)
# define VBRS_ENABLE_TESTSUITE_SUPPORT                    STD_ON
# define VBRS_INIT_PATTERN_BLOCKS                         ((0u))
# define VBRS_INIT_PATTERN_HARD_RESET_BLOCKS              ((0u))
# define VBRS_INIT_PATTERN_AREAS                          ((0u))
# define VBRS_INIT_PATTERN_HARD_RESET_AREAS               ((0u))
# define VBRS_INIT_ENABLE64_BIT_INIT_PATTERN              STD_OFF
# define VBRS_DISABLE_MEMORY_INIT_GLOBALLY                STD_OFF
# define VBRS_NUM_OF_OVERRIDE_INIT_PHASE                  (0u)
# define VBRS_NUM_OF_DRIVER_HANDLING_CAN                  (0u)
# define VBRS_NUM_OF_DRIVER_HANDLING_ETHERNET             (0u)
# define VBRS_NUM_OF_EVAL_BOARD_INFO                      (2u)
# define VBRS_NUM_OF_VE_HAAS_ASSEMBLY_INFO                (0u)

#endif /* VBRS_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: vBRS_Cfg.h
 *********************************************************************************************************************/
