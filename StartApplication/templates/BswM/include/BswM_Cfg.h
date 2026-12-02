[!SELECT "as:modconf('BswM')[1]"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: BswM_Cfg.h
 *            Module: BswM
 *         Generator: AUTOSAR BSW Configurator (EB Template - aligned with SysService_Asr4BswMCfg5.jar)
 *********************************************************************************************************************/

#if !defined(BSWM_CFG_H)
#define BSWM_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"
# include "ComStack_Types.h"
[!IF "node:exists(BswMGeneral/BswMComMEnabled) and (BswMGeneral/BswMComMEnabled = 'true')"!][!//
# include "BswM_ComM.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMCanSMEnabled) and (BswMGeneral/BswMCanSMEnabled = 'true')"!][!//
# include "BswM_CanSM.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMFrSMEnabled) and (BswMGeneral/BswMFrSMEnabled = 'true')"!][!//
# include "BswM_FrSM.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMLinSMEnabled) and (BswMGeneral/BswMLinSMEnabled = 'true')"!][!//
# include "BswM_LinSM.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMEthIfEnabled) and (BswMGeneral/BswMEthIfEnabled = 'true')"!][!//
# include "BswM_EthIf.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMEthSMEnabled) and (BswMGeneral/BswMEthSMEnabled = 'true')"!][!//
# include "BswM_EthSM.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMDcmEnabled) and (BswMGeneral/BswMDcmEnabled = 'true')"!][!//
# include "BswM_Dcm.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMDoIPEnabled) and (BswMGeneral/BswMDoIPEnabled = 'true')"!][!//
# include "BswM_DoIP.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMDoIPIntEnabled) and (BswMGeneral/BswMDoIPIntEnabled = 'true')"!][!//
# include "BswM_DoIPInt.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMEcuMEnabled) and (BswMGeneral/BswMEcuMEnabled = 'true')"!][!//
# include "BswM_EcuM.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMLinTPEnabled) and (BswMGeneral/BswMLinTPEnabled = 'true')"!][!//
# include "BswM_LinTp.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMNvMEnabled) and (BswMGeneral/BswMNvMEnabled = 'true')"!][!//
# include "BswM_NvM.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMSdEnabled) and (BswMGeneral/BswMSdEnabled = 'true')"!][!//
# include "BswM_Sd.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMJ1939DcmEnabled) and (BswMGeneral/BswMJ1939DcmEnabled = 'true')"!][!//
# include "BswM_J1939Dcm.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMJ1939NmEnabled) and (BswMGeneral/BswMJ1939NmEnabled = 'true')"!][!//
# include "BswM_J1939Nm.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMNmEnabled) and (BswMGeneral/BswMNmEnabled = 'true')"!][!//
# include "BswM_Nm.h"
[!ENDIF!][!//
[!IF "node:exists(BswMGeneral/BswMPduREnabled) and (BswMGeneral/BswMPduREnabled = 'true')"!][!//
# include "BswM_PduR.h"
[!ENDIF!][!//
# include "Rte_BswM_Type.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define BSWM_CFG_MAJOR_VERSION                    (19u)
# define BSWM_CFG_MINOR_VERSION                    (2u)

#if !defined (BSWM_DUMMY_STATEMENT)
# define BSWM_DUMMY_STATEMENT(statement) (void)statement
#endif

# define BSWM_DEV_ERROR_DETECT                     [!IF "not(node:exists(BswMGeneral/BswMDevErrorDetect)) or (BswMGeneral/BswMDevErrorDetect = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_DEV_ERROR_REPORT                     [!IF "not(node:exists(BswMGeneral/BswMDevErrorDetect)) or (BswMGeneral/BswMDevErrorDetect = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_MODE_CHECK                           [!IF "not(node:exists(BswMGeneral/BswMModeCheck)) or (BswMGeneral/BswMModeCheck = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_VERSION_INFO_API                     [!IF "node:exists(BswMGeneral/BswMVersionInfoApi) and (BswMGeneral/BswMVersionInfoApi = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_SAFE_BSW_CHECKS                      [!IF "node:exists(BswMGeneral/BswMSafeBswChecks) and (BswMGeneral/BswMSafeBswChecks = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

# define BSWM_ENABLE_CANSM                         [!IF "node:exists(BswMGeneral/BswMCanSMEnabled) and (BswMGeneral/BswMCanSMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_FRSM                          [!IF "node:exists(BswMGeneral/BswMFrSMEnabled) and (BswMGeneral/BswMFrSMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_LINSM                         [!IF "node:exists(BswMGeneral/BswMLinSMEnabled) and (BswMGeneral/BswMLinSMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_ETHIF                         [!IF "node:exists(BswMGeneral/BswMEthIfEnabled) and (BswMGeneral/BswMEthIfEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_ETHSM                         [!IF "node:exists(BswMGeneral/BswMEthSMEnabled) and (BswMGeneral/BswMEthSMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_LINTP                         [!IF "node:exists(BswMGeneral/BswMLinTPEnabled) and (BswMGeneral/BswMLinTPEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_DOIP                          [!IF "node:exists(BswMGeneral/BswMDoIPEnabled) and (BswMGeneral/BswMDoIPEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_DOIPINT                       [!IF "node:exists(BswMGeneral/BswMDoIPIntEnabled) and (BswMGeneral/BswMDoIPIntEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_DCM                           [!IF "node:exists(BswMGeneral/BswMDcmEnabled) and (BswMGeneral/BswMDcmEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_NVM                           [!IF "node:exists(BswMGeneral/BswMNvMEnabled) and (BswMGeneral/BswMNvMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_ECUM                          [!IF "node:exists(BswMGeneral/BswMEcuMEnabled) and (BswMGeneral/BswMEcuMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_COMM                          [!IF "node:exists(BswMGeneral/BswMComMEnabled) and (BswMGeneral/BswMComMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_J1939DCM                      [!IF "node:exists(BswMGeneral/BswMJ1939DcmEnabled) and (BswMGeneral/BswMJ1939DcmEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_J1939NM                       [!IF "node:exists(BswMGeneral/BswMJ1939NmEnabled) and (BswMGeneral/BswMJ1939NmEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_SD                            [!IF "node:exists(BswMGeneral/BswMSdEnabled) and (BswMGeneral/BswMSdEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_NM                            [!IF "node:exists(BswMGeneral/BswMNmEnabled) and (BswMGeneral/BswMNmEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_PDUR                          [!IF "node:exists(BswMGeneral/BswMPduREnabled) and (BswMGeneral/BswMPduREnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_WDGM                          [!IF "node:exists(BswMGeneral/BswMWdgMEnabled) and (BswMGeneral/BswMWdgMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_ENABLE_RULE_CONTROL                  [!IF "node:exists(BswMGeneral/BswMRuleControlEnabled) and (BswMGeneral/BswMRuleControlEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_GENERIC_REQUEST_ENABLED              [!IF "node:exists(BswMGeneral/BswMGenericRequestEnabled) and (BswMGeneral/BswMGenericRequestEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define BSWM_SCHM_ENABLED                         [!IF "node:exists(BswMGeneral/BswMSchMEnabled) and (BswMGeneral/BswMSchMEnabled = 'true')"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]

# define BSWM_COMM_PNC_SUPPORT                     STD_OFF
# define BSWM_COMM_INITIATE_RESET                  STD_OFF
# define BSWM_ECUM_MODE_HANDLING                   STD_OFF
# define BSWM_MULTIPARTITION                       STD_OFF

# define BSWM_ACTION_LIST_QUEUE_SEARCH_ALGORITHM   [!IF "node:exists(BswMGeneral/BswMActionListQueueSearchAlgorithm)"!][!"BswMGeneral/BswMActionListQueueSearchAlgorithm"!][!ELSE!]LINEAR_SEARCH[!ENDIF!]
# define BSWM_NUM_OF_CONFIG                        ([!"num:i(count(BswMConfig/*))"!]u)

/**********************************************************************************************************************
 *  GLOBAL DATA TYPES AND STRUCTURES
 *********************************************************************************************************************/
typedef uint16 BswM_HandleType;
typedef uint8 BswM_PCPartitionConfigIdxOfPartitionIdentifiersType;
typedef uint32 BswM_SyncValueType;

typedef P2FUNC (void, BSWM_CODE, BswM_InitGenVarAndInitALType)(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx);
typedef P2FUNC (BswM_HandleType, BSWM_CODE, BswM_RuleTableFctPtrType)(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx);
typedef P2FUNC (Std_ReturnType, BSWM_CODE, BswM_ActionListFuncType)(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx);
typedef P2FUNC (uint8, BSWM_CODE, BswM_ExpressionFuncType)(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx);
typedef P2FUNC (Std_ReturnType, BSWM_CODE, BswM_ActionFuncType)(BswM_HandleType handleId, BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx);
typedef P2FUNC (void, BSWM_CODE, BswM_PartitionFunctionType)(void);
typedef P2FUNC (void, BSWM_CODE, BswM_CoreSyncType)(BswM_PCPartitionConfigIdxOfPartitionIdentifiersType partitionIdx, BswM_SyncValueType coreSyncValue);

/**********************************************************************************************************************
 *  GLOBAL DATA PROTOTYPES
 *********************************************************************************************************************/
/* PRQA S 3449, 3451 EXTERNDECLARATIONS */ /* MD_BSWM_3449, MD_BSWM_3451 */
#define BSWM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "BswM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

extern VAR(boolean, BSWM_VAR_NO_INIT) BswM_PreInitialized;

#define BSWM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "BswM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
/* PRQA L:EXTERNDECLARATIONS */

#endif /* BSWM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: BswM_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
