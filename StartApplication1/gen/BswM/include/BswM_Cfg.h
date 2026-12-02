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
# include "BswM_ComM.h"
# include "BswM_CanSM.h"
# include "BswM_Dcm.h"
# include "BswM_EcuM.h"
# include "BswM_PduR.h"
# include "Rte_BswM_Type.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define BSWM_CFG_MAJOR_VERSION                    (19u)
# define BSWM_CFG_MINOR_VERSION                    (2u)

#if !defined (BSWM_DUMMY_STATEMENT)
# define BSWM_DUMMY_STATEMENT(statement) (void)statement
#endif

# define BSWM_DEV_ERROR_DETECT                     STD_ON
# define BSWM_DEV_ERROR_REPORT                     STD_ON
# define BSWM_MODE_CHECK                           STD_ON
# define BSWM_VERSION_INFO_API                     STD_OFF
# define BSWM_SAFE_BSW_CHECKS                      STD_OFF

# define BSWM_ENABLE_CANSM                         STD_ON
# define BSWM_ENABLE_FRSM                          STD_OFF
# define BSWM_ENABLE_LINSM                         STD_OFF
# define BSWM_ENABLE_ETHIF                         STD_OFF
# define BSWM_ENABLE_ETHSM                         STD_OFF
# define BSWM_ENABLE_LINTP                         STD_OFF
# define BSWM_ENABLE_DOIP                          STD_OFF
# define BSWM_ENABLE_DOIPINT                       STD_OFF
# define BSWM_ENABLE_DCM                           STD_ON
# define BSWM_ENABLE_NVM                           STD_OFF
# define BSWM_ENABLE_ECUM                          STD_ON
# define BSWM_ENABLE_COMM                          STD_ON
# define BSWM_ENABLE_J1939DCM                      STD_OFF
# define BSWM_ENABLE_J1939NM                       STD_OFF
# define BSWM_ENABLE_SD                            STD_OFF
# define BSWM_ENABLE_NM                            STD_OFF
# define BSWM_ENABLE_PDUR                          STD_ON
# define BSWM_ENABLE_WDGM                          STD_OFF
# define BSWM_ENABLE_RULE_CONTROL                  STD_OFF
# define BSWM_GENERIC_REQUEST_ENABLED              STD_ON
# define BSWM_SCHM_ENABLED                         STD_OFF

# define BSWM_COMM_PNC_SUPPORT                     STD_OFF
# define BSWM_COMM_INITIATE_RESET                  STD_OFF
# define BSWM_ECUM_MODE_HANDLING                   STD_OFF
# define BSWM_MULTIPARTITION                       STD_OFF

# define BSWM_ACTION_LIST_QUEUE_SEARCH_ALGORITHM   LINEAR_SEARCH
# define BSWM_NUM_OF_CONFIG                        (1u)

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
