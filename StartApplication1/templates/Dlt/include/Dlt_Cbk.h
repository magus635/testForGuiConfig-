[!INCLUDE "Dlt_Model.m"!][!//
/* Dlt transport protocol callback declarations. */
#if !defined (DLT_CBK_H)
# define DLT_CBK_H
# include "Dlt_Types.h"
# if (DLT_COM_LAYER == DLT_PDUR)
# define DLT_CONTROL_REQUEST 0x1u
# define DLT_CONTROL_RESPONSE 0x2u
# define DLT_START_SEC_CODE
# include "Dlt_MemMap.h"
[!IF "$measurement='true'"!][!//
uint32 [!"DltGeneral/DltGetMeasurementTimestampFct"!](void);
[!ENDIF!][!//
FUNC(void, DLT_CODE) Dlt_TpRxIndication(PduIdType RxPduId, Std_ReturnType Result);
FUNC(void, DLT_CODE) Dlt_TpTxConfirmation(PduIdType TxPduId, Std_ReturnType Result);
FUNC(BufReq_ReturnType, DLT_CODE) Dlt_StartOfReception(PduIdType id,
P2VAR(PduInfoType, AUTOMATIC, DLT_APPL_VAR) info,
PduLengthType TpSduLength,
P2VAR(PduLengthType, AUTOMATIC, DLT_APPL_VAR) bufferSizePtr);
FUNC(BufReq_ReturnType, DLT_CODE) Dlt_CopyRxData(PduIdType id,
P2VAR(PduInfoType, AUTOMATIC, DLT_APPL_VAR) info,
P2VAR(PduLengthType, AUTOMATIC, DLT_APPL_VAR) bufferSizePtr);
FUNC(BufReq_ReturnType, DLT_CODE) Dlt_CopyTxData(PduIdType id,
P2VAR(PduInfoType, AUTOMATIC, DLT_APPL_VAR) info,
P2VAR(RetryInfoType, AUTOMATIC, DLT_APPL_VAR) retry,
P2VAR(PduLengthType, AUTOMATIC, DLT_APPL_VAR) availableDataPtr);
# define DLT_STOP_SEC_CODE
# include "Dlt_MemMap.h"
# endif
#endif
