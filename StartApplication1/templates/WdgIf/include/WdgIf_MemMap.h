[!INCLUDE "WdgIf_Model.m"!][!//
[!IF "$g_UseStateCombiner = 'false'"!][!//
/*
 * This header file is intentionally left empty!
 *
 * (WDGIF_USE_STATECOMBINER set to STD_OFF)
 */

/**********************************************************************************************************************
 *  END OF FILE: WdgIf_MemMap.h
 *********************************************************************************************************************/
[!ELSE!][!//
[!NOCODE!][!//
[!IF "$g_ScMasterAppName = 'Invalid_Application'"!][!//
  [!VAR "_mmStartPfx" = "'WDGIF_START_SEC'"!][!//
  [!VAR "_mmStopPfx" = "'WDGIF_STOP_SEC'"!][!//
[!ELSEIF "$g_IsOs421 = 'true'"!][!//
  [!VAR "_mmStartPfx" = "concat('OS_START_SEC_', $g_ScMasterAppName)"!][!//
  [!VAR "_mmStopPfx" = "concat('OS_STOP_SEC_', $g_ScMasterAppName)"!][!//
[!ELSE!][!//
  [!VAR "_mmStartPfx" = "concat($g_ScMasterAppName, '_START_SEC')"!][!//
  [!VAR "_mmStopPfx" = "concat($g_ScMasterAppName, '_STOP_SEC')"!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
/**********************************************************************************************************************
 *  Memory sections for the state combiner master
 *********************************************************************************************************************/
[!LOOP "text:split('8BIT|16BIT|32BIT', '|')"!][!//
[!VAR "_bw" = "string(.)"!][!//
#ifdef WDGIF_START_SEC_VAR_INIT_[!"$_bw"!]
# undef WDGIF_START_SEC_VAR_INIT_[!"$_bw"!] /* PRQA S 0841 */ /* MD_MSR_19.6 */
# define [!"$_mmStartPfx"!]_VAR_INIT_[!"$_bw"!]
#endif /* ifdef WDGIF_START_SEC_VAR_INIT_[!"$_bw"!] */

#ifdef WDGIF_STOP_SEC_VAR_INIT_[!"$_bw"!]
# undef WDGIF_STOP_SEC_VAR_INIT_[!"$_bw"!] /* PRQA S 0841 */ /* MD_MSR_19.6 */
# define [!"$_mmStopPfx"!]_VAR_INIT_[!"$_bw"!]
#endif /* ifdef WDGIF_STOP_SEC_VAR_INIT_[!"$_bw"!] */


[!ENDLOOP!][!//
/**********************************************************************************************************************
 *  Memory sections for global shared data section, read and writen by all modules
 *********************************************************************************************************************/
#ifdef WDGIF_GLOBAL_SHARED_START_SEC_VAR_UNSPECIFIED
# undef WDGIF_GLOBAL_SHARED_START_SEC_VAR_UNSPECIFIED /* PRQA S 0841 */ /* MD_MSR_19.6 */
[!IF "$g_IsOs421 = 'true'"!][!//
# define OS_START_SEC_GLOBALSHARED_VAR_NOCACHE_UNSPECIFIED /* Variables which are accessed by multiple cores must not be cached. */
[!ELSE!][!//
# define GlobalShared_START_SEC_VAR_UNSPECIFIED
[!ENDIF!][!//
#endif /* ifdef WDGIF_GLOBAL_SHARED_START_SEC_VAR_UNSPECIFIED */
#ifdef WDGIF_GLOBAL_SHARED_STOP_SEC_VAR_UNSPECIFIED
# undef WDGIF_GLOBAL_SHARED_STOP_SEC_VAR_UNSPECIFIED /* PRQA S 0841 */ /* MD_MSR_19.6 */
[!IF "$g_IsOs421 = 'true'"!][!//
# define OS_STOP_SEC_GLOBALSHARED_VAR_NOCACHE_UNSPECIFIED /* Variables which are accessed by multiple cores must not be cached. */
[!ELSE!][!//
# define GlobalShared_STOP_SEC_VAR_UNSPECIFIED
[!ENDIF!][!//
#endif /* ifdef WDGIF_GLOBAL_SHARED_STOP_SEC_VAR_UNSPECIFIED */

/**********************************************************************************************************************
 *  END OF FILE: WdgIf_MemMap.h
 *********************************************************************************************************************/
[!ENDIF!][!//
