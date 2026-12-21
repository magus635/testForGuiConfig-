[!INCLUDE "WdgIf_Model.m"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: WdgIf_Lcfg.c
 *            Module: WdgIf
 *         Generator: AUTOSAR BSW Configurator (EB Template - If_Asr4IfWd 2.03.01)
 *********************************************************************************************************************/

#define WDGIF_LCFG_C


/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
[!IF "$g_IncludeFiles != ''"!][!//
[!LOOP "text:split($g_IncludeFiles, '|')"!][!//
#include "[!"string(.)"!]"
[!ENDLOOP!][!//
[!ENDIF!][!//
#include "WdgIf_Lcfg.h"
#include "WdgIf.h"


/**********************************************************************************************************************
 *  VERSION INFORMATION AND CHECK
 *********************************************************************************************************************/
#define WDGIF_LCFG_C_MAJOR_VERSION (2u) 
#define WDGIF_LCFG_C_MINOR_VERSION (3u) 
#define WDGIF_LCFG_C_PATCH_VERSION (1u) 

/* Check the version of WdgIf header file */
#if ( (WDGIF_SW_MAJOR_VERSION != (5u)) \
   || (WDGIF_SW_MINOR_VERSION != (5u)) )
# error "Version numbers of WdgIf_Lcfg.c and WdgIf.h are inconsistent!"
#endif

/* Check the version of WdgIf_Lcfg header file */
#if ( (WDGIF_LCFG_MAJOR_VERSION != WDGIF_LCFG_C_MAJOR_VERSION) \
   || (WDGIF_LCFG_MINOR_VERSION != WDGIF_LCFG_C_MINOR_VERSION) \
   || (WDGIF_LCFG_PATCH_VERSION != WDGIF_LCFG_C_PATCH_VERSION) )
# error "Version numbers of WdgIf_Lcfg.c and WdgIf_Lcfg.h are inconsistent!"
#endif

#if !defined (WDGIF_LOCAL) /* COV_WDGIF_COMPATIBILITY */
# define WDGIF_LOCAL static
#endif

[!IF "$g_StateCombinerUsed = 'true'"!][!//
#define WDGIF_GLOBAL_SHARED_START_SEC_VAR_UNSPECIFIED 
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_19.1 */

WDGIF_LOCAL WdgIf_StateCombinerSharedMemory wdgif_statecombiner_shared_memory [WDGIF_NUMBER_OF_SLAVES] =
{
[!IF "num:i($g_NumSlaves) > 0"!][!//
[!FOR "_si" = "1" TO "num:i($g_NumSlaves)"!][!//
  {
    0u /* SlaveCounterValue */,
    ~((uint32) 0u) /* SlaveCounterValue_INV */
  }[!IF "$_si < num:i($g_NumSlaves)"!],[!ENDIF!]
[!ENDFOR!][!//
[!ENDIF!][!//
};

#define WDGIF_GLOBAL_SHARED_STOP_SEC_VAR_UNSPECIFIED 
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_19.1 */

[!ENDIF!][!//
#define WDGIF_START_SEC_CONST_UNSPECIFIED 
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_19.1 */

[!IF "$g_FuncStructRows != ''"!][!//
[!LOOP "text:split($g_FuncStructRows, ';')"!][!//
[!VAR "_fr" = "string(.)"!][!//
[!VAR "_fnLower" = "text:split($_fr, '|')[1]"!][!//
[!VAR "_fnMode" = "text:split($_fr, '|')[2]"!][!//
[!VAR "_fnTrig" = "text:split($_fr, '|')[3]"!][!//
[!VAR "_fnTgt" = "text:split($_fr, '|')[4]"!][!//
WDGIF_LOCAL const WdgIf_InterfaceFunctionsType [!"$_fnLower"!]_functions = 
{
  [!"$_fnMode"!] /*  Wdg_SetMode  */ , 
  [!"$_fnTrig"!] /*  Wdg_SetTriggerCondition  */ 
}; /* [!"$_fnTgt"!] */ 

[!ENDLOOP!][!//
[!ENDIF!][!//

[!IF "$g_StateCombinerUsed = 'true'"!][!//
[!IF "$g_SlaveConfigRows != ''"!][!//
[!LOOP "text:split($g_SlaveConfigRows, ';')"!][!//
[!VAR "_sr" = "string(.)"!][!//
[!VAR "_sOrd" = "text:split($_sr, '|')[1]"!][!//
[!VAR "_sRc" = "text:split($_sr, '|')[2]"!][!//
[!VAR "_sMin" = "text:split($_sr, '|')[3]"!][!//
[!VAR "_sMax" = "text:split($_sr, '|')[4]"!][!//
WDGIF_LOCAL const WdgIf_StateCombinerSlaveTriggerPatternType wdgif_statecombiner_config_slave[!"$_sOrd"!]=
{
  [!"$_sRc"!] /* WdgIfStateCombinerReferenceCycle */,
  [!"$_sMin"!] /* WdgIfStateCombinerSlaveIncrementsMin */,
  [!"$_sMax"!] /* WdgIfStateCombinerSlaveIncrementsMax */
};
[!ENDLOOP!][!//
[!ENDIF!][!//

WDGIF_LOCAL const WdgIf_StateCombinerSlaveTriggerPatternType * const wdgif_statecombiner_slave_trigger_pattern [WDGIF_NUMBER_OF_SLAVES] =
{
[!IF "num:i($g_NumSlaves) > 0"!][!//
[!FOR "_si" = "1" TO "num:i($g_NumSlaves)"!][!//
  &wdgif_statecombiner_config_slave[!"$_si"!] /* [[!"num:i($_si - 1)"!]] */[!IF "$_si < num:i($g_NumSlaves)"!],[!ENDIF!]
[!ENDFOR!][!//
[!ENDIF!][!//
};

WDGIF_LOCAL const WdgIf_StateCombinerConfigType wdgif_statecombiner_config = /* PRQA S 1297 3 */ /* MD_WdgIf_1297 */
{
  WDGIF_NUMBER_OF_SLAVES /* WdgIfStateCombinerNumberOfSlaves */,
  [!"$g_ScSpinlockExpr"!] /* WdgIfStateCombinerSpinlockId */,
  [!"$g_ScStartUpSyncCycles"!]u /* WdgIfStateCombinerStartUpSyncCycles */,
  &[!"$g_MasterDeviceLower"!]_functions /* WdgIfWdgIfStateCombinerFunctions */,
  wdgif_statecombiner_shared_memory /* WdgIfStateCombinerSData */,
  wdgif_statecombiner_slave_trigger_pattern /* WdgIfStateCombinerSlaveTriggerPattern */
};

[!ENDIF!][!//
WDGIF_LOCAL const WdgIf_InterfaceFunctionsPerWdgDeviceType WdgIf_FunctionsPerWdg [WDGIF_NUMBER_OF_WDGIFDEVICES] =
{
[!IF "$g_SortedDeviceRows != ''"!][!//
[!VAR "_di" = "num:i(0)"!][!//
[!LOOP "text:split($g_SortedDeviceRows, ';')"!][!//
[!VAR "_dr" = "string(.)"!][!//
[!VAR "_dIdx" = "text:split($_dr, '|')[1]"!][!//
[!VAR "_dLow" = "text:split($_dr, '|')[2]"!][!//
[!VAR "_dKind" = "text:split($_dr, '|')[3]"!][!//
[!VAR "_dTgt" = "text:split($_dr, '|')[4]"!][!//
[!VAR "_dSOrd" = "text:split($_dr, '|')[5]"!][!//
  {
[!IF "$_dKind = 'MASTER'"!][!//
    NULL_PTR /* WdgFunctions */,
    0u /* [!"$_dTgt"!] */ /* WdgInstance */
[!ELSEIF "$_dKind = 'SLAVE'"!][!//
    NULL_PTR /* WdgFunctions */,
    [!"$_dSOrd"!]u /* [!"$_dTgt"!] */ /* WdgInstance */
[!ELSE!][!//
[!IF "$g_StateCombinerUsed = 'true'"!][!//
    &[!"$_dLow"!]_functions /*  WdgFunctions  */,
    0u /* [!"$_dTgt"!] */ /* , WdgInstance, Not used */
[!ELSE!][!//
    &[!"$_dLow"!]_functions /*  WdgFunctions  */ 
[!ENDIF!][!//
[!ENDIF!][!//
  }[!IF "$_di + 1 < num:i($g_NumWdgIfDevices)"!],[!ENDIF!] /*  [[!"$_dIdx"!]]  */ 
[!VAR "_di" = "num:i($_di + 1)"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
};

const WdgIf_InterfaceType WdgIf_Interface =
{
  WDGIF_NUMBER_OF_WDGIFDEVICES /*  NumOfWdgs  */ , 
  WdgIf_FunctionsPerWdg /*  WdgFunctionsPerDevice  */[!IF "$g_StateCombinerUsed = 'true'"!],
  &wdgif_statecombiner_config /* WdgIfStateCombinerConfig */[!ENDIF!] 
};

#define WDGIF_STOP_SEC_CONST_UNSPECIFIED 
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_19.1 */

/* Justification for module-specific MISRA deviations:
  MD_WdgIf_1297: rule 10.3
    Reason:     In case OSSpinlock is used there is the possibility to define explicit the ID which will be forwarded.
                In this case the forwarded OSSpinlock ID is of integer type instead of an OS provided enum type.
    Risk:       None
    Prevention: User must ensure that the explicit configured ID will match with the related OS Spinlock ID (Safety-Manual Item: SMI-522).

*/

/**********************************************************************************************************************
 *  END OF FILE: WdgIf_Lcfg.c
 *********************************************************************************************************************/
