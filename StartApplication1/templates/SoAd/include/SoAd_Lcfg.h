[!INCLUDE "../SoAd_Common.m"!][!//
[!CALL "SoAd_CollectModel"!][!//
[!INCLUDE "../SoAd_Csl.m"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: SoAd_Lcfg.h
 *            Module: SoAd
 *         Generator: Pure EB Template (If_AsrIfSoAd 23.4.0)
 *********************************************************************************************************************/

#if !defined (SOAD_LCFG_H)
# define SOAD_LCFG_H

/**********************************************************************************************************************
 * MISRA JUSTIFICATION
 *********************************************************************************************************************/
/* PRQA S 0777, 0779 EOF */ /* MD_MSR_5.1 */

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
# include "SoAd_Types.h"

[!CALL "SoAd_EmitLcfgHBody"!][!//

/**********************************************************************************************************************
 * GLOBAL CUSTOM TYPES
 *********************************************************************************************************************/
 /*! Partition config index data type. */
typedef SoAd_PCPartitionConfigIdxOfPartitionIdentifiersType SoAd_PartitionConfigIdxType;

/**********************************************************************************************************************
 * GLOBAL CUSTOM DEFINES
 *********************************************************************************************************************/
# define SOAD_NO_OS_APPL_MAPPED 65535u
 
 /*! Macros for indirections to routing group socket connection flags. */
# define SoAd_AtomicSetFlagsOfRouteGrpSoConDyn(FLAGSPTR, FLAGS)    (*FLAGSPTR = FLAGS)
# define SoAd_NonAtomicSetSentFlagOfRouteGrpSoConDyn(FLAGSPTR)     (*FLAGSPTR |= SOAD_ROUTEGRPSOCON_MASK_SENT)
# define SoAd_NonAtomicIsTriggeredFlagOfRouteGrpSoConDyn(FLAGSPTR) ((boolean)(((uint8)((*FLAGSPTR) & SOAD_ROUTEGRPSOCON_MASK_TRIGGERED)) == SOAD_ROUTEGRPSOCON_MASK_TRIGGERED))
# define SoAd_NonAtomicIsSentFlagOfRouteGrpSoConDyn(FLAGSPTR)      ((boolean)(((uint8)((*FLAGSPTR) & SOAD_ROUTEGRPSOCON_MASK_SENT)) == SOAD_ROUTEGRPSOCON_MASK_SENT))

/**********************************************************************************************************************
 *  GLOBAL DATA
 *********************************************************************************************************************/
 
# define SOAD_START_SEC_VAR_CLEARED_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
# include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

extern P2CONST(SoAd_ConfigType, SOAD_VAR_CLEARED, SOAD_PBCFG) SoAd_ConfigDataPtr;

# define SOAD_STOP_SEC_VAR_CLEARED_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
# include "SoAd_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
 
#endif /* SOAD_LCFG_H */

/**********************************************************************************************************************
 *  END OF FILE: SoAd_Lcfg.h
 *********************************************************************************************************************/
