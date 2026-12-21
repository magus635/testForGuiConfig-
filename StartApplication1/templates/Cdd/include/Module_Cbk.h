[!INCLUDE "Cdd_Common.m"!][!//
[!CALL "Cdd_InitModel"!][!//
[!CALL "Cdd_FileHeader", "fileName"="concat($g_Msn, '_Cbk.h')"!][!//


#if !defined ([!"$g_MsnUpper"!]_CBK_H)
# define [!"$g_MsnUpper"!]_CBK_H

/**********************************************************************************************************************
  INCLUDES
**********************************************************************************************************************/
# include "ComStack_Types.h"
[!IF "$g_HasJ1939Rm = 'true'"!][!//
# include "J1939Rm_Types.h"
[!ENDIF!][!//


/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
[!CALL "Cdd_EmitGeneralDefines"!][!//


#define [!"$g_MsnUpper"!]_COMIF  [!CALL "Cdd_StdOnOff", "cond"="$g_HasComIfCdd"!]
#define [!"$g_MsnUpper"!]_COMIF_RX  [!CALL "Cdd_StdOnOff", "cond"="$g_ComIfRx"!]
#define [!"$g_MsnUpper"!]_COMIF_TX  [!CALL "Cdd_StdOnOff", "cond"="$g_ComIfTx"!]
#define [!"$g_MsnUpper"!]_COMIF_TRIGGERTRANSMIT  [!CALL "Cdd_StdOnOff", "cond"="$g_ComIfTriggerTransmit"!]

#define [!"$g_MsnUpper"!]_PDUR_UL_COMIF  [!CALL "Cdd_StdOnOff", "cond"="$g_HasPduRUlComIf"!]
#define [!"$g_MsnUpper"!]_PDUR_UL_COMIF_TRIGGERTRANSMIT  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRUlComIfTriggerTransmit"!]

#define [!"$g_MsnUpper"!]_PDUR_UL_COMTP  [!CALL "Cdd_StdOnOff", "cond"="$g_HasPduRUlComTp"!]

#define [!"$g_MsnUpper"!]_PDUR_LL_COMIF  [!CALL "Cdd_StdOnOff", "cond"="$g_HasPduRLlComIf"!]
#define [!"$g_MsnUpper"!]_PDUR_LL_COMIF_TRIGGERTRANSMIT  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRLlComIfTriggerTransmit"!]

#define [!"$g_MsnUpper"!]_PDUR_LL_COMTP  [!CALL "Cdd_StdOnOff", "cond"="$g_HasPduRLlComTp"!]

#define [!"$g_MsnUpper"!]_SOADUL_COMIF_RX  [!CALL "Cdd_StdOnOff", "cond"="$g_SoAdUlComIfRx"!]
#define [!"$g_MsnUpper"!]_SOADUL_COMIF_TRIGGERTRANSMIT  [!CALL "Cdd_StdOnOff", "cond"="$g_SoAdUlComIfTriggerTransmit"!]
#define [!"$g_MsnUpper"!]_SOADUL_COMIF_TXCONFIRMATION   [!CALL "Cdd_StdOnOff", "cond"="$g_SoAdUlComIfTxConfirmation"!]

#define [!"$g_MsnUpper"!]_SOADUL_COMTP_RX  [!CALL "Cdd_StdOnOff", "cond"="$g_SoAdUlComTpRx"!]
#define [!"$g_MsnUpper"!]_SOADUL_COMTP_TX  [!CALL "Cdd_StdOnOff", "cond"="$g_SoAdUlComTpTx"!]



[!CALL "Cdd_EmitSnvGroup", "spaceName"="'ComIfUpperLayerRx'", "briefDesc"="'CddComIfUpperLayerContribution Rx PDUs'", "entries"="$g_SnvComIfRx"!][!//
[!CALL "Cdd_EmitSnvGroup", "spaceName"="'ComIfUpperLayerTx'", "briefDesc"="'CddComIfUpperLayerContribution Tx PDUs'", "entries"="$g_SnvComIfTx"!][!//
[!CALL "Cdd_EmitSnvGroup", "spaceName"="'PduRUpperLayerRx'", "briefDesc"="'CddPduRUpperLayerContribution Rx PDUs'", "entries"="$g_SnvPduRUlRx"!][!//
[!CALL "Cdd_EmitSnvGroup", "spaceName"="'PduRUpperLayerTx'", "briefDesc"="'CddPduRUpperLayerContribution Tx PDUs'", "entries"="$g_SnvPduRUlTx"!][!//
[!CALL "Cdd_EmitSnvGroup", "spaceName"="'SoAdUpperLayerIfRx'", "briefDesc"="'CddSoAdUpperLayerContribution communication interface Rx PDUs'", "entries"="$g_SnvSoAdIfRx"!][!//
[!CALL "Cdd_EmitSnvGroup", "spaceName"="'SoAdUpperLayerIfTx'", "briefDesc"="'CddSoAdUpperLayerContribution communication interface Tx PDUs'", "entries"="$g_SnvSoAdIfTx"!][!//
[!CALL "Cdd_EmitSnvGroup", "spaceName"="'SoAdUpperLayerTpRx'", "briefDesc"="'CddSoAdUpperLayerContribution transport protocol Rx PDUs'", "entries"="$g_SnvSoAdTpRx"!][!//
[!CALL "Cdd_EmitSnvGroup", "spaceName"="'SoAdUpperLayerTpTx'", "briefDesc"="'CddSoAdUpperLayerContribution transport protocol Tx PDUs'", "entries"="$g_SnvSoAdTpTx"!][!//

/**********************************************************************************************************************
  GLOBAL FUNCTION MACROS
**********************************************************************************************************************/

/**********************************************************************************************************************
  GLOBAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/

/**********************************************************************************************************************
  GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/

/**********************************************************************************************************************
  GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/
# define [!"$g_MsnUpper"!]_START_SEC_CODE
/*lint -save -esym(961, 19.1) */
# include "[!"$g_Msn"!]_MemMap.h"    /* PRQA S 5087 */       /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$g_HasComIfCdd = 'true'"!][!//

/*! \defgroup ProvidedCdd[!"$g_Msn"!]CommunicationInterface Provided [!"$g_Msn"!] interface to a communication hardware abstraction layer
    \brief    These services have to be provided by the [!"$g_Msn"!] if a communication hardware abstraction layer is used as lower layer. */
/*\{*/

#if ([!"$g_MsnUpper"!]_COMIF_RX == STD_ON)
/**********************************************************************************************************************
  [!"$g_ComIfRxIndication"!]
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_ComIfRxIndication"!](PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) PduInfoPtr);
#endif

#if ([!"$g_MsnUpper"!]_COMIF_TX == STD_ON)
[!IF "$g_ComIfTxConfirmation != ''"!][!//
/**********************************************************************************************************************
  [!"$g_ComIfTxConfirmation"!]
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_ComIfTxConfirmation"!](PduIdType TxPduId);
[!ELSE!][!//
/* there is no confirmation function configured in the communication hardware abstraction layer  */
[!ENDIF!][!//
#endif

#if ([!"$g_MsnUpper"!]_COMIF_TRIGGERTRANSMIT == STD_ON)
[!IF "$g_ComIfTxTriggerTransmit != ''"!][!//
/**********************************************************************************************************************
  [!"$g_ComIfTxTriggerTransmit"!]
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_ComIfTxTriggerTransmit"!](PduIdType TxPduId, CONSTP2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) PduInfoPtr);
[!ELSE!][!//
/* there is no TriggerTransmit function configured in the communication hardware abstraction layer  */
[!ENDIF!][!//
#endif

/*\}*/
[!ENDIF!][!//

[!IF "$g_HasPduRUlComIf = 'true'"!][!//

/*! \defgroup ProvidedCdd[!"$g_Msn"!]UpperLayerComIf2PduR Provided [!"$g_Msn"!] communication interface to PduR
    \brief    These services have to be provided by the [!"$g_Msn"!] if the CDD is an upper layer for the PduR. */
/*\{*/

/**********************************************************************************************************************
  [!"$g_Msn"!]_RxIndication
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_RxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) PduInfoPtr);

/**********************************************************************************************************************
  [!"$g_Msn"!]_TxConfirmation
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_TxConfirmation(PduIdType TxPduId);

#if ([!"$g_MsnUpper"!]_PDUR_UL_COMIF_TRIGGERTRANSMIT == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_TriggerTransmit
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_TriggerTransmit(PduIdType TxPduId, P2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) PduInfoPtr);
#endif

/*\}*/
[!ENDIF!][!//

[!IF "$g_HasSoAdUl = 'true'"!][!//

/*! \defgroup ProvidedCdd[!"$g_Msn"!]UpperLayerInterface2SoAd Provided [!"$g_Msn"!] communication interface to SoAd
    \brief    These services have to be provided by the [!"$g_Msn"!] if the CDD is an upper layer for the SoAd. */
/*\{*/

# if ([!"$g_MsnUpper"!]_SOADUL_COMIF_RX == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlIfTypeInfix"!]RxIndication
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlIfTypeInfix"!]RxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) PduInfoPtr);
# endif

# if ([!"$g_MsnUpper"!]_SOADUL_COMIF_TXCONFIRMATION == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlIfTypeInfix"!]TxConfirmation
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlIfTypeInfix"!]TxConfirmation(PduIdType TxPduId);
# endif

# if ([!"$g_MsnUpper"!]_SOADUL_COMIF_TRIGGERTRANSMIT == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlIfTypeInfix"!]TriggerTransmit
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlIfTypeInfix"!]TriggerTransmit(PduIdType TxPduId, P2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) PduInfoPtr);
# endif
/*\}*/

/*! \defgroup ProvidedCdd[!"$g_Msn"!]UpperLayerInterface2SoAd Provided [!"$g_Msn"!] transport protocol interface to SoAd
    \brief    These services have to be provided by the [!"$g_Msn"!] if the CDD is an upper layer for the SoAd. */
/*\{*/

# if ([!"$g_MsnUpper"!]_SOADUL_COMTP_RX == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]StartOfReception
**********************************************************************************************************************/
FUNC(BufReq_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]StartOfReception(PduIdType id, P2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) info, PduLengthType TpSduLength, P2VAR(PduLengthType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) bufferSizePtr);

/**********************************************************************************************************************
  [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]CopyRxData
**********************************************************************************************************************/
FUNC(BufReq_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]CopyRxData(PduIdType id, P2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) info, P2VAR(PduLengthType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) bufferSizePtr);

/**********************************************************************************************************************
  [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]RxIndication
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]RxIndication(PduIdType id, Std_ReturnType result);
# endif

# if ([!"$g_MsnUpper"!]_SOADUL_COMTP_TX == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]CopyTxData
**********************************************************************************************************************/
FUNC(BufReq_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]CopyTxData(PduIdType id, P2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) info, P2VAR(RetryInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) retry, P2VAR(PduLengthType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) availableDataPtr);

/**********************************************************************************************************************
  [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]TxConfirmation
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_[!"$g_SoAdUlCallerInfix"!][!"$g_SoAdUlTpTypeInfix"!]TxConfirmation(PduIdType id, Std_ReturnType result);
# endif

/*\}*/
[!ENDIF!][!//

[!IF "$g_HasPduRUlComTp = 'true'"!][!//

/*! \defgroup ProvidedCdd[!"$g_Msn"!]TransportProtocol Provided [!"$g_Msn"!] transport protocol interface to PduR
    \brief    These services have to be provided by the [!"$g_Msn"!] if the CDD is an upper layer for the PduR. */
/*\{*/

/**********************************************************************************************************************
  [!"$g_Msn"!]_StartOfReception
**********************************************************************************************************************/
FUNC(BufReq_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_StartOfReception(PduIdType id, P2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) info, PduLengthType TpSduLength, P2VAR(PduLengthType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) bufferSizePtr);

/**********************************************************************************************************************
  [!"$g_Msn"!]_CopyRxData
**********************************************************************************************************************/
FUNC(BufReq_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_CopyRxData(PduIdType id, P2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) info, P2VAR(PduLengthType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) bufferSizePtr);

/**********************************************************************************************************************
  [!"$g_Msn"!]_TpRxIndication
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_TpRxIndication(PduIdType id, Std_ReturnType result);

/**********************************************************************************************************************
  [!"$g_Msn"!]_CopyTxData
**********************************************************************************************************************/
FUNC(BufReq_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_CopyTxData(PduIdType id, P2VAR(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) info, P2VAR(RetryInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) retry, P2VAR(PduLengthType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) availableDataPtr);

/**********************************************************************************************************************
  [!"$g_Msn"!]_TpTxConfirmation
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_TpTxConfirmation(PduIdType id, Std_ReturnType result);

/*\}*/
[!ENDIF!][!//

[!IF "$g_HasJ1939Rm = 'true'"!][!//

/*! \defgroup ProvidedCdd[!"$g_Msn"!]J1939Rm Provided [!"$g_Msn"!] interface to the J1939Rm module.
    \brief    These services have to be provided by the [!"$g_Msn"!] if the Cdd is implemented as upper layer of the J1939Rm module. */
/*\{*/

[!IF "$g_J1939RmReqInd = 'true'"!][!//
/**********************************************************************************************************************
  [!"$g_Msn"!]_RequestIndication
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_RequestIndication(uint8 node, NetworkHandleType channel, uint32 requestedPgn, P2CONST(J1939Rm_ExtIdInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) extIdInfo, uint8 sourceAddress, uint8 destAddress, uint8 priority);
[!ENDIF!][!//

[!IF "$g_J1939RmAckInd = 'true'"!][!//
/**********************************************************************************************************************
  [!"$g_Msn"!]_AckIndication
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_AckIndication(uint8 node, NetworkHandleType channel, uint32 ackPgn, P2CONST(J1939Rm_ExtIdInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) extIdInfo, J1939Rm_AckCode ackCode, uint8 ackAddress, uint8 sourceAddress, uint8 priority);
[!ENDIF!][!//

[!IF "$g_J1939RmReqTimeoutInd = 'true'"!][!//
/**********************************************************************************************************************
  [!"$g_Msn"!]_RequestTimeoutIndication
**********************************************************************************************************************/
FUNC(void, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_RequestTimeoutIndication(uint8 node, NetworkHandleType channel, uint32 requestedPgn, P2CONST(J1939Rm_ExtIdInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) extIdInfo, uint8 destAddress);
[!ENDIF!][!//

/*\}*/
[!ENDIF!][!//

# define [!"$g_MsnUpper"!]_STOP_SEC_CODE
/*lint -save -esym(961, 19.1) */
# include "[!"$g_Msn"!]_MemMap.h"    /* PRQA S 5087 */       /* MD_MSR_MemMap */
/*lint -restore */

#endif  /* [!"$g_MsnUpper"!]_CBK_H */
/**********************************************************************************************************************
  END OF FILE: [!"$g_Msn"!]_Cbk.h
**********************************************************************************************************************/
