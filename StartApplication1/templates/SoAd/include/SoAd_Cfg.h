[!INCLUDE "../SoAd_Common.m"!][!//
[!CALL "SoAd_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: SoAd_Cfg.h
 *            Module: SoAd
 *         Generator: Pure EB Template (If_AsrIfSoAd 23.4.0)
 *********************************************************************************************************************/

#if !defined(SOAD_CFG_H)
#define SOAD_CFG_H

/**********************************************************************************************************************
 *  INCLUDE
 *********************************************************************************************************************/
#include "Std_Types.h"


/**********************************************************************************************************************
 *  SYMBOLIC NAME DEFINES (EXTERNAL USE): SOCKET CONNECTION
 *********************************************************************************************************************/
/**
 * \defgroup SoAdHandleIds Handle IDs.
 * \{
 */
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*/SoAdSocketConnection/*, 'SoAdSocketId')"!][!//
#define SoAdConf_SoAdSocketConnection_[!"node:name(.)"!] [!"num:i(SoAdSocketId)"!]u
[!ENDLOOP!][!//
/**\} */

/**********************************************************************************************************************
 *  SYMBOLIC NAME DEFINES (EXTERNAL USE): PDU ROUTE PDU
 *********************************************************************************************************************/
/**
 * \defgroup SoAdHandleIds Handle IDs.
 * \{
 */
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*, 'SoAdTxPduId')"!][!//
#define SoAdConf_SoAdPduRoute_[!"node:name(.)"!] [!"num:i(SoAdTxPduId)"!]u
[!ENDLOOP!][!//
/**\} */

/**********************************************************************************************************************
 *  SYMBOLIC NAME DEFINES (EXTERNAL USE): SOCKET ROUTE PDU
 *********************************************************************************************************************/
/**
 * \defgroup SoAdHandleIds Handle IDs.
 * \{
 */
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*/SoAdSocketRouteDest/*, 'SoAdRxPduId')"!][!//
#define SoAdConf_SoAdSocketRouteDest_[!"node:name(.)"!] [!"num:i(SoAdRxPduId)"!]u
[!ENDLOOP!][!//
/**\} */

/**********************************************************************************************************************
 *  SYMBOLIC NAME DEFINES (EXTERNAL USE): ROUTING GROUP
 *********************************************************************************************************************/
[!IF "$soad_cnt_RouteGrp > 0"!][!//
/**
 * \defgroup SoAdHandleIds Handle IDs.
 * \{
 */
[!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdRoutingGroup/*, 'SoAdRoutingGroupId')"!][!//
#define SoAdConf_SoAdRoutingGroup_[!"node:name(.)"!] [!"num:i(SoAdRoutingGroupId)"!]u
[!ENDLOOP!][!//
/**\} */
[!ENDIF!][!//

/**********************************************************************************************************************
 *  GENERAL DEFINES
 *********************************************************************************************************************/
#define SOAD_VERSION_INFO_API                   [!"$soad_ver_info"!]
#define SOAD_DEV_ERROR_REPORT                   [!"$soad_dev_err_rpt"!]
#define SOAD_DEV_ERROR_DETECT                   [!"$soad_dev_err_det"!]
#define SOAD_RUNTIME_ERROR_REPORT               [!"$soad_rt_err_rpt"!]
#define SOAD_MAIN_FCT_CYCLE_TIME_MS             [!"num:i($soad_period_ms)"!]u
#define SOAD_GET_RESET_MEASUREMENT_DATA_API     STD_OFF
#define SOAD_SECURITY_EVENT_REPORTING           STD_OFF
#define SOAD_BMC_USAGE_ENABLED                  STD_OFF
#define SOAD_MAX_PDU_LENGTH                     [!"$soad_max_pdu_length"!]
#define SOAD_MODE_CHG_QUEUE_ENABLED             [!"$soad_mode_chg_q_en"!]
#define SOAD_RST_FOR_FORCE_RELEASE_ENABLED      [!"$soad_rst_force_rel"!]

/**********************************************************************************************************************
 *  MODULE SPECIFIC DEFINES
 *********************************************************************************************************************/
#ifndef SOAD_USE_DUMMY_STATEMENT
#define SOAD_USE_DUMMY_STATEMENT STD_ON /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef SOAD_DUMMY_STATEMENT
#define SOAD_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef SOAD_DUMMY_STATEMENT_CONST
#define SOAD_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef SOAD_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define SOAD_ATOMIC_BIT_ACCESS_IN_BITFIELD STD_OFF /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef SOAD_ATOMIC_VARIABLE_ACCESS
#define SOAD_ATOMIC_VARIABLE_ACCESS 32u /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef SOAD_PROCESSOR_TONGXIN_THA6206
#define SOAD_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef SOAD_COMP_LLVMHIGHTEC
#define SOAD_COMP_LLVMHIGHTEC
#endif
#ifndef SOAD_GEN_GENERATOR_MSR
#define SOAD_GEN_GENERATOR_MSR
#endif
#ifndef SOAD_CPUTYPE_BITORDER_LSB2MSB
#define SOAD_CPUTYPE_BITORDER_LSB2MSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef SOAD_CONFIGURATION_VARIANT_PRECOMPILE
#define SOAD_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef SOAD_CONFIGURATION_VARIANT_LINKTIME
#define SOAD_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef SOAD_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define SOAD_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef SOAD_CONFIGURATION_VARIANT
#define SOAD_CONFIGURATION_VARIANT SOAD_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef SOAD_POSTBUILD_VARIANT_SUPPORT
#define SOAD_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif


/* User Config File Start */

/* User Config File End */


#define SOAD_SINGLE_MAIN_FUNCTION               [!"$soad_single_main"!]
#define SOAD_TX_DYN_LEN                         [!"$soad_tx_dyn_len"!]
#define SOAD_IPV6                               [!"$soad_ipv6_en"!]
#define SOAD_TCP                                [!"$soad_tcp_en"!]
#define SOAD_DHCPV4_CLIENT_ENABLED              [!"$soad_dhcpv4_en"!]
#define SOAD_DHCPV6_CLIENT_ENABLED              [!"$soad_dhcpv6_en"!]
#define SOAD_MULTI_INSTANCE                     [!"$soad_multi_inst"!]
#define SOAD_MULTI_PARTITION                    [!"$soad_multi_part"!]

#define SOAD_SHUTDOWN_FINISHED_WAIT             [!"num:i($soad_shutdown_wait)"!]u
#define SOAD_N_PDU_UDP_TX_QUEUE_RETRY_CNT_MAIN  [!"num:i($soad_npdu_retry_cnt)"!]u
#define SOAD_RX_BUF_SEG_SIZE_TOTAL              [!"num:i($soad_rx_tcp_seg_max)"!]u
#define SOAD_MAX_PDU_LEN                        [!"$soad_max_pdu_len"!]
#define SOAD_MAX_UDP_PDU_LEN                    [!"$soad_max_udp_pdu_len"!]

#endif /* SOAD_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: SoAd_Cfg.h
 *********************************************************************************************************************/
