[!SELECT "as:modconf('ComM')[1]"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: ComM_PartitionSpecific_Lcfg.c
 *            Module: ComM
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#define COMM_PARTITIONSPECIFIC_LCFG_SOURCE

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "ComM_Private_Cfg.h"
#include "ComM_Util.h"
[!IF "count(ComMConfigSet/ComMChannel/*[ComMBusType = 'COMM_BUS_TYPE_CAN']) > 0"!][!//
#include "CanSM_ComM.h"
#include "CanSM.h"
[!ENDIF!][!//
[!IF "count(ComMConfigSet/ComMChannel/*[ComMBusType = 'COMM_BUS_TYPE_LIN']) > 0"!][!//
#include "LinSM.h"
[!ENDIF!][!//
[!IF "count(ComMConfigSet/ComMChannel/*[ComMBusType = 'COMM_BUS_TYPE_FR']) > 0"!][!//
#include "FrSM.h"
[!ENDIF!][!//
[!IF "count(ComMConfigSet/ComMChannel/*[ComMBusType = 'COMM_BUS_TYPE_ETH']) > 0"!][!//
#include "EthSM.h"
[!ENDIF!][!//
#include "ComM_BusSM.h"
#include "Det.h"

/**********************************************************************************************************************
 *  GLOBAL DATA
 *********************************************************************************************************************/
#define COMM_START_SEC_CODE
#include "ComM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define COMM_STOP_SEC_CODE
#include "ComM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  END OF FILE: ComM_PartitionSpecific_Lcfg.c
 *********************************************************************************************************************/
[!ENDSELECT!][!//
