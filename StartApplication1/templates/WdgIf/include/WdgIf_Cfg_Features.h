[!INCLUDE "WdgIf_Model.m"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: WdgIf_Cfg_Features.h
 *            Module: WdgIf
 *         Generator: AUTOSAR BSW Configurator (EB Template - If_Asr4IfWd 2.03.01)
 *********************************************************************************************************************/

#if !defined (WDGIF_CFG_FEATURES_H)
# define WDGIF_CFG_FEATURES_H
 
/**********************************************************************************************************************
 *  VERSION INFORMATION
 *********************************************************************************************************************/
# define WDGIF_CFG_FEATURE_MAJOR_VERSION (2u) 
# define WDGIF_CFG_FEATURE_MINOR_VERSION (3u) 
# define WDGIF_CFG_FEATURE_PATCH_VERSION (1u) 


/**********************************************************************************************************************
 *  GENERAL DEFINE BLOCK
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *  CONSTANT MACROS
 *********************************************************************************************************************/
# define WDGIF_VERSION_INFO_API                  [!IF "$g_VersionInfoApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define WDGIF_DEV_ERROR_DETECT                  [!IF "$g_DevErrorDetect = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
# define WDGIF_USE_STATECOMBINER                 [!IF "$g_UseStateCombiner = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!IF "$g_StateCombinerUsed = 'true'"!][!//
# define WDGIF_STATECOMBINER_USE_OS_SPIN_LOCK    [!IF "$g_ScUseOsSpinlock = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!ENDIF!][!//

# if (WDGIF_DEV_ERROR_DETECT == STD_ON)
/* PRQA S 3453 2 */ /* MD_MSR_FctLikeMacro */
#  define WdgIf_ReportDet(WdgIf_FunctionId, WdgIf_ErrorCode) \
     ( (void) Det_ReportError( (WDGIF_MODULE_ID), (WDGIF_INSTANCE_ID), (WdgIf_FunctionId), (WdgIf_ErrorCode)) )
# else
#  define WdgIf_ReportDet(WdgIf_FunctionId, WdgIf_ErrorCode)
# endif /* (WDGIF_DEV_ERROR_DETECT == STD_ON) */

#endif /* WDGIF_CFG_FEATURES_H*/

/**********************************************************************************************************************
 *  END OF FILE: WdgIf_Cfg_Features.h
 *********************************************************************************************************************/
