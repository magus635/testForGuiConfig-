[!INCLUDE "../TcpIp_Common.m"!][!//
[!CALL "TcpIp_CollectModel"!][!//
[!INCLUDE "../TcpIp_Csl.m"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: TcpIp_Lcfg.h
 *            Module: TcpIp
 *         Generator: Pure EB Template (Tp_AsrTpTcpIp 17.08.01.0)
 *********************************************************************************************************************/

#if !defined (TCPIP_LCFG_H)
#define TCPIP_LCFG_H

/* PRQA S 0784 EOF */ /* MD_TEST_Rule5.5_Wrapper */
/* PRQA S 0789 EOF */ /* MD_TCPIP_CERT-DCL40-C_0789 */
/* PRQA S 2842 EOF */ /* MD_TCPIP_CERT-ARR30-C_2842 */
/* PRQA S 0777, 0779 EOF */ /* MD_MSR_5.1 */
/* PRQA S 0759 EOF */ /* MD_MSR_Union */

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "Std_Types.h"
#include "IpBase.h"
#include "TcpIp_Cfg.h"
#include "TcpIp_Types.h"
[!IF "$tcpip_dem_present = 'true'"!][!//
#include "Dem.h"
[!ENDIF!][!//
#include "[!"$tcpip_lower_layer"!].h"

/**********************************************************************************************************************
 *  GLOBAL FUNCTION MACROS
 *********************************************************************************************************************/
#define TCPIP_LL_GetPhysAddr          [!"$tcpip_lower_layer"!]_GetPhysAddr
#define TCPIP_LL_UpdatePhysAddrFilter [!"$tcpip_lower_layer"!]_UpdatePhysAddrFilter
#define TCPIP_LL_Transmit             [!"$tcpip_lower_layer"!]_Transmit
#define TCPIP_LL_ProvideTxBuffer      [!"$tcpip_lower_layer"!]_ProvideTxBuffer

/**********************************************************************************************************************
 *  CSM API Access Indirection
 *********************************************************************************************************************/
#define TCPIP_CSM_AEADDecrypt            [!"$tcpip_csm_pfx"!]_AEADDecrypt
#define TCPIP_CSM_AEADEncrypt            [!"$tcpip_csm_pfx"!]_AEADEncrypt
#define TCPIP_CSM_Decrypt                [!"$tcpip_csm_pfx"!]_Decrypt
#define TCPIP_CSM_Encrypt                [!"$tcpip_csm_pfx"!]_Encrypt
#define TCPIP_CSM_Hash                   [!"$tcpip_csm_pfx"!]_Hash
#define TCPIP_CSM_KeyElementCopy         [!"$tcpip_csm_pfx"!]_KeyElementCopy
#define TCPIP_CSM_KeyElementCopyPartial  [!"$tcpip_csm_pfx"!]_KeyElementCopyPartial
#define TCPIP_CSM_KeyElementGet          [!"$tcpip_csm_pfx"!]_KeyElementGet
#define TCPIP_CSM_KeyElementSet          [!"$tcpip_csm_pfx"!]_KeyElementSet
#define TCPIP_CSM_KeyExchangeCalcPubVal  [!"$tcpip_csm_pfx"!]_KeyExchangeCalcPubVal
#define TCPIP_CSM_KeyExchangeCalcSecret  [!"$tcpip_csm_pfx"!]_KeyExchangeCalcSecret
#define TCPIP_CSM_KeySetValid            [!"$tcpip_csm_pfx"!]_KeySetValid
#define TCPIP_CSM_MacGenerate            [!"$tcpip_csm_pfx"!]_MacGenerate
#define TCPIP_CSM_MacVerify              [!"$tcpip_csm_pfx"!]_MacVerify
#define TCPIP_CSM_RandomGenerate         [!"$tcpip_csm_pfx"!]_RandomGenerate
#define TCPIP_CSM_SignatureGenerate      [!"$tcpip_csm_pfx"!]_SignatureGenerate
#define TCPIP_CSM_SignatureVerify        [!"$tcpip_csm_pfx"!]_SignatureVerify
#define TCPIP_CSM_JobKeyDerive           [!"$tcpip_csm_pfx"!]_JobKeyDerive

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
#define TCPIP_IPV4_ADDR_ASSIGNMENT_FLAG_LIFETIME_STORE    0x80u
#define TCPIP_IPV4_ADDR_ASSIGNMENT_FLAG_AUTO_TRIGGER      0x40u

#define IPV6_DHCPV6_MODE_DISABLED                0U
#define IPV6_DHCPV6_MODE_MANUAL                  1U
#define IPV6_DHCPV6_MODE_AUTOMATIC               2U

#define TCPIP_DHCPV6_DUID_MAX_LEN             130U
#define TCPIP_DHCPV6_OPT_STACK_SIZE             2U

#define TCPIP_IPV6GENERAL_IDX              0
#define TCPIP_IPV4GENERAL_IDX              0
#define TCPIP_UDP_TX_RETRY_QUEUE_POOL_IDX  0
#define TCPIP_TCPCONFIG_IDX                0
#define TCPIP_UDPCONFIG_IDX                0
#define TCPIP_ICMPV4CONFIG_IDX             0
#define TCPIP_IDSMEVENT_IDX                0

#define TcpIp_GetRandomNumber() TcpIp_GetRandomNumberFctPtr()()

#define TCPIP_INV_DEM_ID 0xFFu

#define TCPIP_DHCPV4SERVER_ANY_SWITCH_OR_PORT_IDX   0xFFU

[!CALL "TcpIp_EmitLcfgHBody"!][!//

/**********************************************************************************************************************
 *  USER FUNCTIONS
 *********************************************************************************************************************/
#define TCPIP_START_SEC_CODE
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/* TcpIp_<Up>GetSocket ----------------------------------------------------- */
[!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpSocketOwnerConfig/TcpIpSocketOwner/*, 'TcpIpSocketOwnerId')"!][!//
extern FUNC(Std_ReturnType, TCPIP_CODE) TcpIp_[!"node:name(.)"!]GetSocket(
    TcpIp_DomainType                                      Domain,
    TcpIp_ProtocolType                                    Protocol,
    P2VAR(TcpIp_SocketIdType, AUTOMATIC, TCPIP_APPL_DATA) SocketIdPtr);
[!ENDLOOP!][!//

#if (TCPIP_SUPPORT_ASRTLS_ERROR_INDICATION == STD_ON)
extern FUNC(void, TCPIP_CODE) TcpIp_Tls_ErrorIndicationCalloutFunction(
  TcpIp_SocketIdType SocketId,
  TcpIp_Tls_ErrorIndicationType ErrorIndication,
  TcpIp_TlsAlertDescriptionType AlertDescription);
#endif

#define TCPIP_STOP_SEC_CODE
#include "TcpIp_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

#endif  /* TCPIP_LCFG_H */

/**********************************************************************************************************************
 *  END OF FILE: TcpIp_Lcfg.h
 *********************************************************************************************************************/
