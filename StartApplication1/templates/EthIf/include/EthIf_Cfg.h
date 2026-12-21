[!INCLUDE "../EthIf_Common.m"!][!//
[!CALL "EthIf_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: EthIf_Cfg.h
 *            Module: EthIf
 *         Generator: Pure EB Template (If_AsrIfEth 18.07.03)
 *********************************************************************************************************************/

#if !defined (ETHIF_CFG_H)
# define ETHIF_CFG_H

/**********************************************************************************************************************
 *  INCLUDE
 *********************************************************************************************************************/
# include "Std_Types.h"

/**********************************************************************************************************************
 *  GENERAL DEFINES
 *********************************************************************************************************************/
#ifndef ETHIF_USE_DUMMY_STATEMENT
#define ETHIF_USE_DUMMY_STATEMENT STD_ON /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef ETHIF_DUMMY_STATEMENT
#define ETHIF_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef ETHIF_DUMMY_STATEMENT_CONST
#define ETHIF_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef ETHIF_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define ETHIF_ATOMIC_BIT_ACCESS_IN_BITFIELD STD_OFF /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef ETHIF_ATOMIC_VARIABLE_ACCESS
#define ETHIF_ATOMIC_VARIABLE_ACCESS 32u /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef ETHIF_PROCESSOR_TONGXIN_THA6206
#define ETHIF_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef ETHIF_COMP_LLVMHIGHTEC
#define ETHIF_COMP_LLVMHIGHTEC
#endif
#ifndef ETHIF_GEN_GENERATOR_MSR
#define ETHIF_GEN_GENERATOR_MSR
#endif
#ifndef ETHIF_CPUTYPE_BITORDER_LSB2MSB
#define ETHIF_CPUTYPE_BITORDER_LSB2MSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef ETHIF_CONFIGURATION_VARIANT_PRECOMPILE
#define ETHIF_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef ETHIF_CONFIGURATION_VARIANT_LINKTIME
#define ETHIF_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef ETHIF_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define ETHIF_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef ETHIF_CONFIGURATION_VARIANT
#define ETHIF_CONFIGURATION_VARIANT ETHIF_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef ETHIF_POSTBUILD_VARIANT_SUPPORT
#define ETHIF_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif


/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of EthIfControllers
 *********************************************************************************************************************/
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
#define EthIfConf_EthIfController_[!"node:name(.)"!] ([!"num:i(EthIfCtrlIdx)"!]u)
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of EthIfPhysControllers
 *********************************************************************************************************************/
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfPhysController/*"!][!//
#define EthIfConf_EthIfPhysController_[!"node:name(.)"!] ([!"num:i(EthIfPhysControllerIdx)"!]u)
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of EthIfClkUnits
 *********************************************************************************************************************/
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfClkUnit/*"!][!//
#define EthIfConf_EthIfClkUnit_[!"node:name(.)"!] ([!"num:i(EthIfClkUnitIdx)"!]u)
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of EthIfSwitchs
 *********************************************************************************************************************/
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfSwitch/*"!][!//
#define EthIfConf_EthIfSwitch_[!"node:name(.)"!] ([!"num:i(EthIfSwitchIdx)"!]u)
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of EthIfSwitchPortGroups
 *********************************************************************************************************************/
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfSwitchPortGroup/*"!][!//
#define EthIfConf_EthIfSwitchPortGroup_[!"node:name(.)"!] ([!"num:i(EthIfSwitchPortGroupIdx)"!]u)
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of EthIfFrameOwnerConfigs
 *********************************************************************************************************************/
[!LOOP "node:order(as:modconf('EthIf')/EthIfConfigSet/EthIfFrameOwnerConfig/*, 'EthIfOwner')"!][!//
#define EthIfConf_EthIfFrameOwnerConfig_[!"node:name(.)"!] ([!"num:i(EthIfOwner)"!]u)
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of EthIfFrameRxPdus
 *********************************************************************************************************************/
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfFrameRxPdu/*"!][!//
#define EthIfConf_EthIfFrameRxPdu_[!"node:name(.)"!] ([!"num:i(EthIfFrameRxPduId)"!]u)
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of EthIfFrameTxPdus
 *********************************************************************************************************************/
[!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfFrameTxPdu/*"!][!//
#define EthIfConf_EthIfFrameTxPdu_[!"node:name(.)"!] ([!"num:i(EthIfFrameTxPduId)"!]u)
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  SNVS (SYMBOLIC NAME DEFINES) of Autosar Version Informations
 *********************************************************************************************************************/
# define ETHIF_AR_4_1_1                            (0u)
# define ETHIF_AR_4_3_0                            (1u)
# define ETHIF_AR_23_11                            (2u)

/**********************************************************************************************************************
 *  FEATURE SWITCHES
 *********************************************************************************************************************/
# define ETHIF_DEV_ERROR_DETECT                       ([!"$ethif_dev_error_detect"!])
# define ETHIF_DEV_ERROR_REPORT                       ([!"$ethif_dev_error_report"!])
# define ETHIF_ENABLE_RX_INTERRUPT                    ([!"$ethif_rx_irq"!])
# define ETHIF_ENABLE_TX_INTERRUPT                    ([!"$ethif_tx_irq"!])
# define ETHIF_VERSION_INFO_API                       ([!"$ethif_version_info"!])
# define ETHIF_ENABLE_UPDATE_PHYS_ADDR_FILTER         ([!"$ethif_upd_phys_filter"!])
# define ETHIF_ENABLE_MAIN_FUNCTION_STATE             ([!"$ethif_main_fn_state"!])
# define ETHIF_ENABLE_SIGNAL_QUALITY_API              ([!"$ethif_sigq_api"!])
# define ETHIF_ENABLE_ZERO_COPY_EXTENSIONS            ([!"$ethif_zc_ext"!])
# define ETHIF_ENABLE_HEADER_ACCESS_API               ([!"$ethif_hdr_access"!])
# define ETHIF_GLOBAL_TIME_SUPPORT                    ([!"$ethif_global_time"!])
# define ETHIF_WAKEUP_SUPPORT                         ([!"$ethif_wakeup"!])
# define ETHIF_DYNAMIC_TRAFFIC_SHAPING_SUPPORT        ([!"$ethif_dts"!])
# define ETHIF_SWT_PORT_GROUP_MODE_REQ_SUPPORT        ([!"$ethif_swt_pg_mode"!])
# define ETHIF_FIREWALL_SUPPORT                       ([!"$ethif_fw"!])
# define ETHIF_MEASUREMENT_DATA_SUPPORT               ([!"$ethif_meas"!])
# define ETHIF_EXTENDED_TRAFFIC_HANDLING_TYPE         ETHIF_NO_EXTENDED_TRAFFIC_HANDLING
# define ETHIF_ENABLE_SECURITY_EVENT_REPORTING        ([!"$ethif_sev"!])
# define ETHIF_MULTI_CORE_SUPPORT                     ([!"$ethif_mc"!])
# define ETHIF_ENABLE_MACSEC_API                      ([!"$ethif_macsec"!])
# define ETHIF_AUTOSAR_CALLBACK_SIGNATURE_VERSION     ETHIF_[!"$ethif_ar_ver"!]
# define ETHIF_PHC_SUPPORT                            ([!"$ethif_phc"!])

/**********************************************************************************************************************
 *  ETHERNET TRANSCEIVER DEFINES
 *********************************************************************************************************************/
# define ETHIF_ETHTRCV_USED                        ([!IF "$ethif_trcv_cnt > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**********************************************************************************************************************
 *  ETHERNET SWITCH DEFINES
 *********************************************************************************************************************/
# define ETHIF_ETHSWT_USED                         ([!IF "$ethif_swt_cnt > 0"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])
# define ETHIF_STORE_CONFIG_API                    (STD_OFF)
# define ETHIF_RESET_CONFIG_API                    (STD_OFF)
# define ETHIF_GET_DROP_COUNT_API                  (STD_OFF)
# define ETHIF_GET_BUFFER_LEVEL_API                (STD_OFF)
# define ETHIF_GET_ARL_TABLE_API                   (STD_OFF)
# define ETHIF_GET_PORT_MAC_ADDR_API               (STD_OFF)
# define ETHIF_SWITCH_UPDATE_MCAST_PORT_ASSIGN_API (STD_OFF)
# define ETHIF_ETHSWT_FRAME_MANAGEMENT_SUPPORT     (STD_OFF)
# define ETHIF_ETHSWT_TIME_STAMP_SUPPORT           (STD_OFF)
# define ETHIF_SWITCH_ENABLE_VLAN_API              (STD_OFF)

/**********************************************************************************************************************
 *  References to security events for the IdsM
 *********************************************************************************************************************/
# define ETHIF_SEV_INVALID                             (0xFFFFu)
# define ETHIF_SEV_DROPPED_UNKNOWN_ETHERTYPE_DATAGRAM  ETHIF_SEV_INVALID
# define ETHIF_SEV_DROPPED_VLAN_DOUBLE_TAG_DATAGRAM    ETHIF_SEV_INVALID
# define ETHIF_SEV_DROPPED_INVALID_CTRLIDX_DATAGRAM    ETHIF_SEV_INVALID
# define ETHIF_SEV_ETH_MAC_COLLISION                   ETHIF_SEV_INVALID


#endif /* ETHIF_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: EthIf_Cfg.h
 *********************************************************************************************************************/
