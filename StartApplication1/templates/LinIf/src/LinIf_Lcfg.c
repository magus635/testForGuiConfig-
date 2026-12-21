[!INCLUDE "LinIf_Csl.m"!][!//
[!CALL "LinIf_InitModel"!][!//
[!CALL "LinIf_FileHeader", "fileName"="'LinIf_Lcfg.c'"!][!//

#define LINIF_LCFG_SOURCE

/**********************************************************************************************************************
 *  MISRA
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *  Includes
 *********************************************************************************************************************/

#include "LinIf.h"
[!IF "$g_OnlyDiagFrames = 'false'"!][!//
#include "PduR_LinIf.h"
[!ENDIF!][!//
#include "LinSM_Cbk.h"
[!IF "$g_TrcvSupported = 'true'"!][!//
#include "LinIf_LinTrcv.h"
[!ENDIF!][!//
#include "LinIf_Int.h"


/**********************************************************************************************************************
  LOCAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA PROTOTYPES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: LOCAL DATA PROTOTYPES
**********************************************************************************************************************/



/**********************************************************************************************************************
  LOCAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: LOCAL DATA
**********************************************************************************************************************/



/**********************************************************************************************************************
  GLOBAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!CALL "LinIf_Emit_Lcfg_PCData"!][!//


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!CALL "LinIf_Emit_Lcfg_LinkData"!][!//


/**********************************************************************************************************************
  Channel main functions
**********************************************************************************************************************/
#define LINIF_START_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_ResolveComMChannel", "refPath"="string(LinIfComMNetworkHandleRef)"!][!//
[!VAR "_sysIdx" = "$g_ComMChId"!][!//
/**********************************************************************************************************************
 *  LinIf_MainFunction_[!"node:name(.)"!]()
 *********************************************************************************************************************/
/*!
 * \internal
 * - #10 Call the channel main function for the corresponding channel
 * \endinternal
 */
FUNC(void, LINIF_CODE) LinIf_MainFunction_[!"node:name(.)"!](void)
{
  /* ----- Implementation ----------------------------------------------- */
  /* #10 Call the channel main function for the corresponding channel */
  LinIf_ChannelMainFunction([!"$_sysIdx"!]);
}

[!CALL "LinIf_IsMasterChannelVar"!][!//
[!IF "$g_SeparatePostProc = 'true' and $g_Ret = 'true'"!][!//
/**********************************************************************************************************************
 *  LinIf_MainFunctionPostProcessing_[!"node:name(.)"!]()
 *********************************************************************************************************************/
/*!
 * \internal
 * - #10 Call the channel post processing main function for the corresponding channel
 * \endinternal
 */
FUNC(void, LINIF_CODE) LinIf_MainFunctionPostProcessing_[!"node:name(.)"!](void)
{
  /* ----- Implementation ----------------------------------------------- */
  /* #10 Call the channel main function for the corresponding channel */
  LinIf_MainFunctionPostProcessingExternal([!"$_sysIdx"!]);
}
[!ENDIF!][!//
[!ENDLOOP!][!//
#define LINIF_STOP_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!IF "$g_DrvDummyMasterReq = 'true'"!][!//

/**********************************************************************************************************************
 *  LIN driver master stub functions definitions
 *********************************************************************************************************************/
#define LINIF_START_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

FUNC(Std_ReturnType, LINIF_CODE) Lin_LinIfDummy_SendFrame(uint8 Channel, P2VAR(Lin_PduType, AUTOMATIC, LINIF_APPL_VAR) PduInfoPtr) /* PRQA S 3673 */ /* MD_MSR_Rule8.13 */
{
  LINIF_DUMMY_STATEMENT(Channel); /* PRQA S 1338, 2983, 3112 */ /* MD_MSR_DummyStmt */
  LINIF_DUMMY_STATEMENT(PduInfoPtr); /* PRQA S 1338, 2983, 3112 */ /* MD_MSR_DummyStmt */
  return E_OK;
}

FUNC(Lin_StatusType, LINIF_CODE) Lin_LinIfDummy_GetStatus(uint8 Channel, P2VAR(Lin_u8PtrType, AUTOMATIC, LINIF_APPL_VAR) Lin_SduPtr) /* PRQA S 3673 */ /* MD_MSR_Rule8.13 */
{
  LINIF_DUMMY_STATEMENT(Channel); /* PRQA S 1338, 2983, 3112 */ /* MD_MSR_DummyStmt */
  LINIF_DUMMY_STATEMENT(Lin_SduPtr); /* PRQA S 1338, 2983, 3112 */ /* MD_MSR_DummyStmt */
  return LIN_CH_SLEEP;
}

FUNC(Std_ReturnType, LINIF_CODE) Lin_LinIfDummy_GoToSleep(uint8 Channel)
{
  LINIF_DUMMY_STATEMENT(Channel); /* PRQA S 1338, 2983, 3112 */ /* MD_MSR_DummyStmt */
  return E_OK;
}

#define LINIF_STOP_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$g_OnlyDiagFrames = 'true'"!][!//

/**********************************************************************************************************************
 *  PduR declarations for to handle diagnostic frames only configuration (only MRF and SRF, LinIf not configured)
 *********************************************************************************************************************/
#define LINIF_START_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

FUNC(void, PDUR_CODE) PduR_LinIfRxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, PDUR_APPL_DATA) PduInfoPtr)
{
  LINIF_DUMMY_STATEMENT(RxPduId);
  LINIF_DUMMY_STATEMENT(PduInfoPtr);
}

FUNC(void, PDUR_CODE) PduR_LinIfTxConfirmation(PduIdType TxPduId)
{
  LINIF_DUMMY_STATEMENT(TxPduId);
}

#define LINIF_STOP_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$g_OnlyDiagFrames = 'true' or $g_PduRTriggerTxEnabled = 'false'"!][!//

#define LINIF_START_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

FUNC(Std_ReturnType, PDUR_CODE) PduR_LinIfTriggerTransmit(PduIdType TxPduId, P2VAR(PduInfoType, AUTOMATIC, PDUR_APPL_DATA) PduInfoPtr)
{
  LINIF_DUMMY_STATEMENT(TxPduId);
  LINIF_DUMMY_STATEMENT(PduInfoPtr);

  return E_OK;
}

#define LINIF_STOP_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//
