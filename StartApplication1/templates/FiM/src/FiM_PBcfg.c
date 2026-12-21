[!INCLUDE "FiM_Csl.m"!][!//
[!CALL "FiM_FileHeader", "fileName"="'FiM_PBcfg.c'"!][!//

#define FIM_PBCFG_SOURCE

/**********************************************************************************************************************
  INCLUDES
**********************************************************************************************************************/
#include "Dem.h"
#include "FiM.h"

/**********************************************************************************************************************
 *  LOCAL DATA
**********************************************************************************************************************/
[!IF "$g_IsPrecompile = 'true'"!][!//
typedef uint8 FiM_PBcfgAvoidEmptyTranslationUnit;
[!ENDIF!][!//

/**********************************************************************************************************************
 *  GLOBAL DATA
**********************************************************************************************************************/
[!IF "$g_IsPostbuildLoadable = 'true'"!][!//
[!CALL "FiM_EmitRomData", "memClass"="'FIM_PBCFG'", "secPrefix"="'FIM_START_SEC_PBCFG'", "secStop"="'FIM_STOP_SEC_PBCFG'"!][!//

#define FIM_START_SEC_PBCFG_ROOT
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(FiM_ConfigType, FIM_PBCFG) FiM_Config = {
  [!IF "$g_EmitEventIdPendingTable = 'true'"!]FiM_EventIdPendingTable[!ELSE!]NULL_PTR[!ENDIF!],
  [!IF "$g_EmitEventIdTable = 'true'"!]FiM_EventIdTable[!ELSE!]NULL_PTR[!ENDIF!],
  [!IF "$g_EmitEventToFidPendingTable = 'true'"!]FiM_EventToFidPendingTable[!ELSE!]NULL_PTR[!ENDIF!],
  [!IF "$g_EmitFidTable = 'true'"!]FiM_FidTable[!ELSE!]NULL_PTR[!ENDIF!],
  [!IF "$g_EmitInhConfigTable = 'true'"!]FiM_InhConfigTable[!ELSE!]NULL_PTR[!ENDIF!],
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
  [!IF "$g_EmitEvToFidTable = 'true'"!]FiM_EventToFidTable[!ELSE!]NULL_PTR[!ENDIF!],
  [!IF "$g_EmitEvToFidIdxTable = 'true'"!]FiM_EventToFidIdxTable[!ELSE!]NULL_PTR[!ENDIF!],
[!ENDIF!][!//
  0u, /* GeneratorCompatibilityVersionOfPBConfig */
  FIM_FINAL_MAGIC_NUMBER, /* FinalMagicNumberOfPBConfig */
  [!"$g_MaxHandledFidsPerCycle"!]u, /* MaxHandledFidsPerCycleOfPBConfig */
  [!"$g_EventIdPendingTableSize"!]u, /* SizeOfEventIdPendingTableOfPBConfig */
  [!"$g_EventIdTableSize"!]u, /* SizeOfEventIdTableOfPBConfig */
  [!"$g_EventToFidPendingTableSize"!]u, /* SizeOfEventToFidPendingTableOfPBConfig */
  [!"$g_NumFids"!]u, /* SizeOfFidTableOfPBConfig */
  [!"$g_InhConfigTableSize"!]u[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!],[!ENDIF!] /* SizeOfInhConfigTableOfPBConfig */
[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
  [!"$g_EventToFidTableSize"!]u, /* SizeOfEventToFidTableOfPBConfig */
  [!"$g_EventToFidIdxTableSize"!]u /* SizeOfEventToFidIdxTableOfPBConfig */
[!ENDIF!][!//
};
#define FIM_STOP_SEC_PBCFG_ROOT
#include "FiM_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//

/**********************************************************************************************************************
 * FUNCTIONS
**********************************************************************************************************************/
