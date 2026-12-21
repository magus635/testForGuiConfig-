[!INCLUDE "Cdd_Common.m"!][!//
[!CALL "Cdd_InitModel"!][!//
[!CALL "Cdd_FileHeader", "fileName"="concat($g_Msn, '.h')"!][!//


#if !defined ([!"$g_MsnUpper"!]_H)
# define [!"$g_MsnUpper"!]_H

/**********************************************************************************************************************
  INCLUDES
**********************************************************************************************************************/
# include "ComStack_Types.h"

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
[!CALL "Cdd_EmitGeneralDefines"!][!//


#define [!"$g_MsnUpper"!]_LOWERLAYERCOMIF_TX  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRLlComIfTx"!]
#define [!"$g_MsnUpper"!]_LOWERLAYERCOMIF_CANCELTX  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRLlIfCancelTx"!]

#define [!"$g_MsnUpper"!]_LOWERLAYERCOMTP_TX  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRLlTpTx"!]
#define [!"$g_MsnUpper"!]_LOWERLAYERCOMTP_CANCELTX  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRLlTpCancelTx"!]
#define [!"$g_MsnUpper"!]_LOWERLAYERCOMTP_RX  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRLlTpRx"!]
#define [!"$g_MsnUpper"!]_LOWERLAYERCOMTP_CANCELRX  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRLlTpCancelRx"!]
#define [!"$g_MsnUpper"!]_LOWERLAYERCOMTP_CHANGERX  [!CALL "Cdd_StdOnOff", "cond"="$g_PduRLlTpChangeRx"!]

[!CALL "Cdd_EmitSnvGroup", "spaceName"="'PduRLowerLayerRx'", "briefDesc"="'CddPduRLowerLayerContribution Rx PDUs'", "entries"="$g_SnvPduRLlRx"!][!//
[!CALL "Cdd_EmitSnvGroup", "spaceName"="'PduRLowerLayerTx'", "briefDesc"="'CddPduRLowerLayerContribution Tx PDUs'", "entries"="$g_SnvPduRLlTx"!][!//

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

[!IF "$g_HasPduRLlComIf = 'true'"!][!//
#if ([!"$g_MsnUpper"!]_LOWERLAYERCOMIF_TX == STD_ON)

/*! \defgroup ProvidedCdd[!"$g_Msn"!]LowerLayerCommunicationInterface Provided [!"$g_Msn"!] lower layer communication interface to the PduR
    \brief    These services have to be provided by the [!"$g_Msn"!] if the Cdd is implemented as lower layer communication interface module. */
/*\{*/

/**********************************************************************************************************************
  [!"$g_Msn"!]_Transmit
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_Transmit(PduIdType TxPduId, P2CONST(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) PduInfoPtr);

#if ([!"$g_MsnUpper"!]_LOWERLAYERCOMIF_CANCELTX == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_CancelTransmit
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_CancelTransmit(PduIdType id);
#endif
/*\}*/

#endif
[!ENDIF!][!//

[!IF "$g_HasPduRLlComTp = 'true'"!][!//
#if ([!"$g_MsnUpper"!]_LOWERLAYERCOMTP_TX == STD_ON)

/*! \defgroup ProvidedCdd[!"$g_Msn"!]LowerLayerTransportProtocol Provided [!"$g_Msn"!] lower layer transport protocol interface to the PduR
    \brief    These services have to be provided by the [!"$g_Msn"!] if the Cdd is implemented as lower layer transport protocol module. */
/*\{*/

/**********************************************************************************************************************
  [!"$g_Msn"!]_Transmit
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_Transmit(PduIdType TxPduId, P2CONST(PduInfoType, AUTOMATIC, [!"$g_MsnUpper"!]_APPL_DATA) PduInfoPtr);

# if ([!"$g_MsnUpper"!]_LOWERLAYERCOMTP_CANCELTX == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_CancelTransmit
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_CancelTransmit(PduIdType id);
# endif
#endif /* ([!"$g_MsnUpper"!]_LOWERLAYERCOMTP_TX == STD_ON) */

#if ([!"$g_MsnUpper"!]_LOWERLAYERCOMTP_RX == STD_ON)
# if ([!"$g_MsnUpper"!]_LOWERLAYERCOMTP_CANCELRX == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_CancelReceive
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_CancelReceive(PduIdType id);
# endif

# if ([!"$g_MsnUpper"!]_LOWERLAYERCOMTP_CHANGERX == STD_ON)
/**********************************************************************************************************************
  [!"$g_Msn"!]_ChangeParameter
**********************************************************************************************************************/
FUNC(Std_ReturnType, [!"$g_MsnUpper"!]_CODE) [!"$g_Msn"!]_ChangeParameter(PduIdType id, TPParameterType parameter, uint16 value);
# endif

/*\}*/
#endif
[!ENDIF!][!//

# define [!"$g_MsnUpper"!]_STOP_SEC_CODE
/*lint -save -esym(961, 19.1) */
# include "[!"$g_Msn"!]_MemMap.h"    /* PRQA S 5087 */       /* MD_MSR_MemMap */
/*lint -restore */

#endif  /* [!"$g_MsnUpper"!]_H */
/**********************************************************************************************************************
  END OF FILE: [!"$g_Msn"!].h
**********************************************************************************************************************/
