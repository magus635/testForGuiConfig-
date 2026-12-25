[!INCLUDE "WdgM_Common.m"!][!//
[!SELECT "as:modconf('WdgM')[1]"!][!//
#define WDGM_CFG_C


/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "WdgM.h"

/**********************************************************************************************************************
 *  VERSION INFORMATION AND CHECK
 *********************************************************************************************************************/
#define [!"$wdgmGenModName"!]_CFG_C_MAJOR_VERSION ([!"num:i($wdgmSwMajor)"!]u)
#define [!"$wdgmGenModName"!]_CFG_C_MINOR_VERSION ([!"num:i($wdgmSwMinor)"!]u)
#define [!"$wdgmGenModName"!]_CFG_C_PATCH_VERSION ([!"num:i($wdgmSwPatch)"!]u)

/* Check the version of WdgM_Cfg header file */
#if ( (WDGM_CFG_MAJOR_VERSION != WDGM_CFG_C_MAJOR_VERSION) \
   || (WDGM_CFG_MINOR_VERSION != WDGM_CFG_C_MINOR_VERSION) \
   || (WDGM_CFG_PATCH_VERSION != WDGM_CFG_C_PATCH_VERSION) )
# error "Version numbers of WdgM_Cfg.c and WdgM_Cfg.h are inconsistent!"
#endif

#if !defined (WDGM_LOCAL) /* COV_WDGM_COMPATIBILITY */
# define WDGM_LOCAL static
#endif

#define WDGM_GLOBAL_SHARED_START_SEC_VAR_NOINIT_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
/* RAM section for global shared data */
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
WDGM_LOCAL VAR(WdgM_DataGSType, WDGM_VAR_NOINIT) StatusGS_core[!"num:i(WdgMMode/WdgMModeCoreAssignment)"!];
[!ENDLOOP!][!//
WDGM_LOCAL VAR(WdgM_EntityGSType, WDGM_VAR_NOINIT) EntityGS [WDGM_NR_OF_ENTITIES];
[!IF "$wdgmHasExtLogicalSup"!][!//
WDGM_LOCAL VAR(WdgM_GlobalTransitionFlagGSType, WDGM_VAR_NOINIT) GlobalTransitionFlagsGS [WDGM_NR_OF_GLOBAL_TRANSITIONS];
[!ENDIF!][!//
#define WDGM_GLOBAL_SHARED_STOP_SEC_VAR_NOINIT_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!VAR "_coreLoopIdx" = "1"!][!//
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
[!VAR "_seId" = "num:i(WdgMSupervisedEntityId)"!][!//
#define WDGM_SE[!"$_seId"!]_START_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
/* RAM section for supervisedEntity '[!"node:name(.)"!]' */
WDGM_LOCAL VAR(WdgM_EntityStatusLType, WDGM_VAR_NOINIT) EntityStatusL_[!"$_seId"!];
#define WDGM_SE[!"$_seId"!]_STOP_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!CALL "WdgM_GetAliveForSe", "seIdVal"="$_seId"!][!//
[!IF "$wdgmAliveFound"!][!//
#define WDGM_SE[!"$_seId"!]_START_SEC_VAR_NOINIT_32BIT_CORE[!"$_coreId"!]_PRIVATE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
/* Local Alive Counters for checkpoint '[!"$wdgmAliveFoundCpName"!]' in '[!"node:name(.)"!]' */
WDGM_LOCAL VAR(WdgM_AliveCounterLType, WDGM_VAR_NOINIT) Alive_CounterL_[!"num:i($wdgmAliveFoundIdx)"!];
#define WDGM_SE[!"$_seId"!]_STOP_SEC_VAR_NOINIT_32BIT_CORE[!"$_coreId"!]_PRIVATE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

#define WDGM_GLOBAL_START_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/* Global Status for Supervised Entities */
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
WDGM_LOCAL VAR(WdgM_EntityStatusGType, WDGM_VAR_NOINIT) EntityStatusG_[!"num:i(WdgMSupervisedEntityId)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//

[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
[!VAR "_seId" = "num:i(WdgMSupervisedEntityId)"!][!//
[!CALL "WdgM_GetAliveForSe", "seIdVal"="$_seId"!][!//
[!IF "$wdgmAliveFound"!][!//
/* Global Alive Counters for checkpoint '[!"$wdgmAliveFoundCpName"!]' in supervised entity '[!"node:name(.)"!]' */
WDGM_LOCAL VAR(WdgM_AliveCounterGType, WDGM_VAR_NOINIT) Alive_CounterG_[!"num:i($wdgmAliveFoundIdx)"!];

[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
/* RAM section for Global Status */
WDGM_LOCAL VAR(WdgM_DataGType, WDGM_VAR_NOINIT) StatusG_core[!"$_coreId"!];

/* Global variables */
WDGM_LOCAL VAR(WdgM_GlobalVariablesType, WDGM_VAR_NOINIT) GlobalVariables_core[!"$_coreId"!];

#define WDGM_GLOBAL_STOP_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!IF "$_coreLoopIdx < $wdgmConfigSetCount"!][!//

[!ENDIF!][!//
[!VAR "_coreLoopIdx" = "$_coreLoopIdx + 1"!][!//
[!ENDLOOP!][!//

#define WDGM_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!IF "$wdgmHasLocalTrans"!][!//
WDGM_LOCAL CONST(WdgM_TransitionType, WDGM_CONST) WdgMTransition[WDGM_NR_OF_LOCAL_TRANSITIONS] =
{
[!VAR "_ltIdx" = "0"!][!//
[!LOOP "node:order(WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!VAR "_sePath" = "node:path(.)"!][!//
[!LOOP "node:order(WdgMCheckpoint/*, 'num:i(WdgMCheckpointId)')"!][!//
[!VAR "_dstCpPath" = "node:path(.)"!][!//
[!LOOP "node:ref($_sePath)/WdgMInternalTransition/*"!][!//
[!IF "node:exists(WdgMInternalTransitionDestRef) and (string-length(string(WdgMInternalTransitionDestRef)) > 0) and (node:path(node:ref(WdgMInternalTransitionDestRef)) = $_dstCpPath)"!][!//
[!VAR "_srcCpNodePath" = "node:path(node:ref(WdgMInternalTransitionSourceRef))"!][!//
[!VAR "_srcSeSym" = "concat('WdgMConf_WdgMSupervisedEntity_', node:name(node:ref($_srcCpNodePath)/../..))"!][!//
[!VAR "_srcCpSym" = "concat('WdgMConf_WdgMCheckpoint_', node:name(node:ref($_srcCpNodePath)))"!][!//
[!VAR "_dlMin" = "0"!][!//
[!VAR "_dlMax" = "0"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMDeadlineSupervision/*"!][!//
[!IF "node:exists(WdgMDeadlineStartRef) and node:exists(WdgMDeadlineStopRef) and (node:path(node:ref(WdgMDeadlineStartRef)) = $_srcCpNodePath) and (node:path(node:ref(WdgMDeadlineStopRef)) = $_dstCpPath)"!][!//
[!VAR "_tps" = "number(../../WdgMTicksPerSecond)"!][!//
[!VAR "_dlMin" = "num:i(num:floor(($_tps * number(WdgMDeadlineMin)) + 0.000000001))"!][!//
[!VAR "_dlMax" = "num:i(num:floor(($_tps * number(WdgMDeadlineMax)) + 0.000000001))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
  {
    [!"$_srcSeSym"!], /* EntitySourceId */
    [!"$_srcCpSym"!], /* CheckpointSourceId */
    [!"num:i($_dlMin)"!]u, /* WdgMDeadlineMin */
    [!"num:i($_dlMax)"!]u /* WdgMDeadlineMax */
  }[!IF "$_ltIdx + 1 < $wdgmNrOfLocalTransitions"!],[!ENDIF!] /* [[!"num:i($_ltIdx)"!]] */
[!VAR "_ltIdx" = "$_ltIdx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};
[!ENDIF!][!//

[!IF "$wdgmHasExtLogicalSup"!][!//
[!/* Build global transition start map: |<srcCpPath>=<gIdx>,<gIdx>,...| and destination start index map */!][!//
[!VAR "_gStartMap" = "'|'"!][!//
[!VAR "_gDstFirstIdx" = "'|'"!][!//
[!VAR "_gtTotal" = "$wdgmNrOfGlobalTransitions"!][!//
WDGM_LOCAL CONST(WdgM_GlobalTransitionType, WDGM_CONST) WdgMGlobalTransition[WDGM_NR_OF_GLOBAL_TRANSITIONS] =
{
[!VAR "_gtIdx" = "0"!][!//
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_modePath" = "node:path(WdgMMode)"!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
[!LOOP "node:order(WdgMCheckpoint/*, 'num:i(WdgMCheckpointId)')"!][!//
[!VAR "_dstCpPath" = "node:path(.)"!][!//
[!LOOP "node:ref($_modePath)/WdgMExternalLogicalSupervision/WdgMExternalTransition/*"!][!//
[!IF "node:exists(WdgMExternalTransitionDestRef) and (string-length(string(WdgMExternalTransitionDestRef)) > 0) and (node:path(node:ref(WdgMExternalTransitionDestRef)) = $_dstCpPath)"!][!//
[!VAR "_srcCpNodePath" = "node:path(node:ref(WdgMExternalTransitionSourceRef))"!][!//
[!VAR "_srcSeSym" = "concat('WdgMConf_WdgMSupervisedEntity_', node:name(node:ref($_srcCpNodePath)/../..))"!][!//
[!VAR "_srcCpSym" = "concat('WdgMConf_WdgMCheckpoint_', node:name(node:ref($_srcCpNodePath)))"!][!//
[!VAR "_dlMin" = "0"!][!//
[!VAR "_dlMax" = "0"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMDeadlineSupervision/*"!][!//
[!IF "node:exists(WdgMDeadlineStartRef) and node:exists(WdgMDeadlineStopRef) and (node:path(node:ref(WdgMDeadlineStartRef)) = $_srcCpNodePath) and (node:path(node:ref(WdgMDeadlineStopRef)) = $_dstCpPath)"!][!//
[!VAR "_tps" = "number(../../WdgMTicksPerSecond)"!][!//
[!VAR "_dlMin" = "num:i(num:floor(($_tps * number(WdgMDeadlineMin)) + 0.000000001))"!][!//
[!VAR "_dlMax" = "num:i(num:floor(($_tps * number(WdgMDeadlineMax)) + 0.000000001))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "not(contains($_gDstFirstIdx, concat('|', $_dstCpPath, '=')))"!][!//
[!VAR "_gDstFirstIdx" = "concat($_gDstFirstIdx, $_dstCpPath, '=', num:i($_gtIdx), '|')"!][!//
[!ENDIF!][!//
[!VAR "_gStartMap" = "concat($_gStartMap, $_srcCpNodePath, '=', num:i($_gtIdx), '|')"!][!//
  {
    [!"$_srcSeSym"!], /* EntitySourceId */
    [!"$_srcCpSym"!], /* CheckpointSourceId */
    [!"num:i($_dlMin)"!]u, /* WdgMDeadlineMin */
    [!"num:i($_dlMax)"!]u, /* WdgMDeadlineMax */
    [!"num:i($_gtIdx)"!]u /* GlobalTransitionFlagId */
  }[!IF "$_gtIdx + 1 < $_gtTotal"!],[!ENDIF!] /* [[!"num:i($_gtIdx)"!]] */
[!VAR "_gtIdx" = "$_gtIdx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};

[!VAR "_emittedStartCp" = "'|'"!][!//
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!LOOP "WdgMMode/WdgMExternalLogicalSupervision/WdgMExternalTransition/*"!][!//
[!IF "node:exists(WdgMExternalTransitionSourceRef) and (string-length(string(WdgMExternalTransitionSourceRef)) > 0)"!][!//
[!VAR "_sCpPath" = "node:path(node:ref(WdgMExternalTransitionSourceRef))"!][!//
[!IF "not(contains($_emittedStartCp, concat('|', $_sCpPath, '|')))"!][!//
[!VAR "_emittedStartCp" = "concat($_emittedStartCp, $_sCpPath, '|')"!][!//
[!VAR "_sSeName" = "node:name(node:ref($_sCpPath)/../..)"!][!//
[!VAR "_sCpName" = "node:name(node:ref($_sCpPath))"!][!//
[!VAR "_sCnt" = "0"!][!//
[!VAR "_gi" = "0"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMExternalLogicalSupervision/WdgMExternalTransition/*"!][!//
[!IF "node:exists(WdgMExternalTransitionSourceRef) and (node:path(node:ref(WdgMExternalTransitionSourceRef)) = $_sCpPath)"!][!//
[!VAR "_sCnt" = "$_sCnt + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
WDGM_LOCAL CONST(WdgM_TransitionIdType, WDGM_CONST) StartsGlobalTransition_[!"$_sSeName"!]_[!"$_sCpName"!][[!"num:i($_sCnt)"!]] = /* PRQA S 0779 */ /* MD_MSR_Rule5.2 */
{
[!VAR "_si" = "0"!][!//
[!VAR "_scanGtIdx" = "0"!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_smPath" = "node:path(WdgMMode)"!][!//
[!VAR "_smSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_smSePaths" = "concat($_smSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_smSePaths, concat('|', node:path(.), '|'))"!][!//
[!LOOP "node:order(WdgMCheckpoint/*, 'num:i(WdgMCheckpointId)')"!][!//
[!VAR "_dCpP" = "node:path(.)"!][!//
[!LOOP "node:ref($_smPath)/WdgMExternalLogicalSupervision/WdgMExternalTransition/*"!][!//
[!IF "node:exists(WdgMExternalTransitionDestRef) and (node:path(node:ref(WdgMExternalTransitionDestRef)) = $_dCpP)"!][!//
[!IF "node:path(node:ref(WdgMExternalTransitionSourceRef)) = $_sCpPath"!][!//
  [!"num:i($_scanGtIdx)"!]u[!IF "$_si + 1 < $_sCnt"!],[!ENDIF!] /* [[!"num:i($_si)"!]] */
[!VAR "_si" = "$_si + 1"!][!//
[!ENDIF!][!//
[!VAR "_scanGtIdx" = "$_scanGtIdx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!ENDIF!][!//

WDGM_LOCAL CONST(WdgM_CheckPointType, WDGM_CONST) WdgMCheckPoint[WDGM_NR_OF_CHECKPOINTS] =
{
[!VAR "_cpFlatIdx" = "0"!][!//
[!VAR "_localTransOffset" = "0"!][!//
[!LOOP "node:order(WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!VAR "_sePath" = "node:path(.)"!][!//
[!VAR "_seName" = "node:name(.)"!][!//
[!VAR "_seId" = "num:i(WdgMSupervisedEntityId)"!][!//
[!LOOP "node:order(WdgMCheckpoint/*, 'num:i(WdgMCheckpointId)')"!][!//
[!VAR "_cpPath" = "node:path(.)"!][!//
[!VAR "_cpName" = "node:name(.)"!][!//
[!VAR "_cpSym" = "concat('WdgMConf_WdgMCheckpoint_', $_cpName)"!][!//
[!/* Internal end checkpoint */!][!//
[!VAR "_isIntEnd" = "false()"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*"!][!//
[!LOOP "WdgMInternallCheckpointFinalRef/*"!][!//
[!IF "(string-length(string(.)) > 0) and (node:path(node:ref(.)) = $_cpPath)"!][!//
[!VAR "_isIntEnd" = "true()"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "node:exists(WdgMInternallCheckpointFinalRef) and (string-length(string(WdgMInternallCheckpointFinalRef)) > 0) and (node:path(node:ref(WdgMInternallCheckpointFinalRef)) = $_cpPath)"!][!//
[!VAR "_isIntEnd" = "true()"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!/* External end checkpoint */!][!//
[!VAR "_isExtEnd" = "false()"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMExternalLogicalSupervision"!][!//
[!LOOP "WdgMExternalCheckpointFinalRef/*"!][!//
[!IF "(string-length(string(.)) > 0) and (node:path(node:ref(.)) = $_cpPath)"!][!//
[!VAR "_isExtEnd" = "true()"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "node:exists(WdgMExternalCheckpointFinalRef) and (string-length(string(WdgMExternalCheckpointFinalRef)) > 0) and (node:path(node:ref(WdgMExternalCheckpointFinalRef)) = $_cpPath)"!][!//
[!VAR "_isExtEnd" = "true()"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!/* Alive supervision */!][!//
[!VAR "_expAlive" = "0"!][!//
[!VAR "_minMargin" = "0"!][!//
[!VAR "_maxMargin" = "0"!][!//
[!VAR "_supRefCyc" = "0"!][!//
[!VAR "_aliveLRef" = "'NULL_PTR'"!][!//
[!VAR "_aliveGRef" = "'NULL_PTR'"!][!//
[!CALL "WdgM_GetAliveForSe", "seIdVal"="$_seId"!][!//
[!IF "$wdgmAliveFound and ($wdgmAliveFoundCpPath = $_cpPath)"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMAliveSupervision/*"!][!//
[!IF "node:exists(WdgMAliveSupervisionCheckpointRef) and (node:path(node:ref(WdgMAliveSupervisionCheckpointRef)) = $_cpPath)"!][!//
[!VAR "_expAlive" = "num:i(WdgMExpectedAliveIndications)"!][!//
[!VAR "_minMargin" = "num:i(WdgMMinMargin)"!][!//
[!VAR "_maxMargin" = "num:i(WdgMMaxMargin)"!][!//
[!VAR "_supRefCyc" = "num:i(WdgMSupervisionReferenceCycle)"!][!//
[!VAR "_aliveLRef" = "concat('&Alive_CounterL_', num:i($wdgmAliveFoundIdx))"!][!//
[!VAR "_aliveGRef" = "concat('&Alive_CounterG_', num:i($wdgmAliveFoundIdx))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!/* Deadline supervision */!][!//
[!VAR "_isDlMon" = "false()"!][!//
[!VAR "_maxOutDl" = "0"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMDeadlineSupervision/*"!][!//
[!VAR "_dlStart" = "node:exists(WdgMDeadlineStartRef) and (node:path(node:ref(WdgMDeadlineStartRef)) = $_cpPath)"!][!//
[!VAR "_dlStop" = "node:exists(WdgMDeadlineStopRef) and (node:path(node:ref(WdgMDeadlineStopRef)) = $_cpPath)"!][!//
[!IF "$_dlStart or $_dlStop"!][!//
[!VAR "_isDlMon" = "true()"!][!//
[!ENDIF!][!//
[!IF "$_dlStart"!][!//
[!VAR "_tps" = "number(../../WdgMTicksPerSecond)"!][!//
[!VAR "_candDl" = "num:i(num:floor(($_tps * number(WdgMDeadlineMax)) + 0.000000001))"!][!//
[!IF "$_candDl > $_maxOutDl"!][!//
[!VAR "_maxOutDl" = "$_candDl"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!/* Local incoming transitions */!][!//
[!VAR "_nrLocalIn" = "0"!][!//
[!LOOP "node:ref($_sePath)/WdgMInternalTransition/*"!][!//
[!IF "node:exists(WdgMInternalTransitionDestRef) and (node:path(node:ref(WdgMInternalTransitionDestRef)) = $_cpPath)"!][!//
[!VAR "_nrLocalIn" = "$_nrLocalIn + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_localTransRef" = "'NULL_PTR'"!][!//
[!IF "$_nrLocalIn > 0"!][!//
[!VAR "_localTransRef" = "concat('&WdgMTransition[', num:i($_localTransOffset), ']')"!][!//
[!VAR "_localTransOffset" = "$_localTransOffset + $_nrLocalIn"!][!//
[!ENDIF!][!//
[!/* Global incoming transitions */!][!//
[!VAR "_nrGlobalIn" = "0"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMExternalLogicalSupervision/WdgMExternalTransition/*"!][!//
[!IF "node:exists(WdgMExternalTransitionDestRef) and (node:path(node:ref(WdgMExternalTransitionDestRef)) = $_cpPath)"!][!//
[!VAR "_nrGlobalIn" = "$_nrGlobalIn + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_globalTransRef" = "'NULL_PTR'"!][!//
[!IF "($_nrGlobalIn > 0) and $wdgmHasExtLogicalSup"!][!//
[!VAR "_firstGIdx" = "num:i(substring-before(substring-after($_gDstFirstIdx, concat('|', $_cpPath, '=')), '|'))"!][!//
[!VAR "_globalTransRef" = "concat('&WdgMGlobalTransition[', num:i($_firstGIdx), ']')"!][!//
[!ENDIF!][!//
[!/* Global outgoing transitions */!][!//
[!VAR "_nrGlobalStart" = "0"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMExternalLogicalSupervision/WdgMExternalTransition/*"!][!//
[!IF "node:exists(WdgMExternalTransitionSourceRef) and (node:path(node:ref(WdgMExternalTransitionSourceRef)) = $_cpPath)"!][!//
[!VAR "_nrGlobalStart" = "$_nrGlobalStart + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_startsGlobal" = "false()"!][!//
[!VAR "_startedGlobalRef" = "'NULL_PTR'"!][!//
[!IF "$_nrGlobalStart > 0"!][!//
[!VAR "_startsGlobal" = "true()"!][!//
[!VAR "_startedGlobalRef" = "concat('StartsGlobalTransition_', $_seName, '_', $_cpName)"!][!//
[!ENDIF!][!//
  {
    [!"$_cpSym"!], /* WdgMCheckpointId */
    [!CALL "WdgM_BoolTF", "val"="$_isIntEnd"!], /* WdgMIsEndCheckpoint */
    [!CALL "WdgM_BoolTF", "val"="$_isExtEnd"!], /* WdgMIsEndCheckpointGlobal */
    [!"num:i($_expAlive)"!]u, /* WdgMExpectedAliveIndications */
    [!"num:i($_minMargin)"!]u, /* WdgMMinMargin */
    [!"num:i($_maxMargin)"!]u, /* WdgMMaxMargin */
    [!"num:i($_supRefCyc)"!]u, /* WdgMSupervisionReferenceCycle */
    [!"$_aliveLRef"!], /* WdgMAliveLRef */
    [!"$_aliveGRef"!], /* WdgMAliveGRef */
    [!CALL "WdgM_BoolTF", "val"="$_isDlMon"!], /* WdgMDeadlineMonitoring */
    [!"num:i($_maxOutDl)"!]u, /* WdgMOutgoingDeadlineMax */
    [!"num:i($_nrLocalIn)"!]u, /* NrOfLocalTransitions */
    [!"$_localTransRef"!], /* WdgMLocalTransitionRef */
    [!"num:i($_nrGlobalIn)"!]u, /* NrOfGlobalTransitions */
    [!"$_globalTransRef"!], /* WdgMGlobalTransitionsRef */
    [!CALL "WdgM_BoolTF", "val"="$_startsGlobal"!], /* WdgMStartsAGlobalTransition */
    [!"num:i($_nrGlobalStart)"!]u, /* NrOfStartedGlobalTransitions */
    [!"$_startedGlobalRef"!] /* WdgMStartedGlobalTransitionIds */
  }[!IF "$_cpFlatIdx + 1 < $wdgmNrOfCheckpoints"!],[!ENDIF!] /* [[!"num:i($_cpFlatIdx)"!]] */
[!VAR "_cpFlatIdx" = "$_cpFlatIdx + 1"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};


WDGM_LOCAL CONST(WdgM_SupervisedEntityType, WDGM_CONST) WdgMSupervisedEntity[WDGM_NR_OF_ENTITIES] =
{
[!VAR "_seLoopIdx" = "0"!][!//
[!VAR "_cpStartIdx" = "0"!][!//
[!LOOP "node:order(WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!VAR "_sePath" = "node:path(.)"!][!//
[!VAR "_seId" = "num:i(WdgMSupervisedEntityId)"!][!//
[!VAR "_seSym" = "concat('WdgMConf_WdgMSupervisedEntity_', node:name(.))"!][!//
[!VAR "_initCpSym" = "concat('WdgMConf_WdgMCheckpoint_', node:name(node:ref(WdgMInternalCheckpointInitialRef)))"!][!//
[!VAR "_seCpCnt" = "count(WdgMCheckpoint/*)"!][!//
[!/* Find matching WdgMLocalStatusParams */!][!//
[!VAR "_lspPath" = "''"!][!//
[!VAR "_entCoreId" = "0"!][!//
[!VAR "_initStatus" = "'WDGM_LOCAL_STATUS_OK'"!][!//
[!VAR "_fAliveTol" = "0"!][!//
[!VAR "_fDlTol" = "0"!][!//
[!VAR "_dlRefCyc" = "0"!][!//
[!VAR "_fPfTol" = "0"!][!//
[!VAR "_pfRefCyc" = "0"!][!//
[!VAR "_isPfMon" = "count(WdgMInternalTransition/*) > 0"!][!//
[!LOOP "as:modconf('WdgM')[1]/WdgMConfigSet/*/WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)) = $_sePath)"!][!//
[!VAR "_lspPath" = "node:path(.)"!][!//
[!VAR "_initStatus" = "string(WdgMSupervisedEntityInitialMode)"!][!//
[!VAR "_fAliveTol" = "num:i(WdgMFailedAliveSupervisionRefCycleTol)"!][!//
[!VAR "_fDlTol" = "num:i(WdgMFailedDeadlineRefCycleTol)"!][!//
[!VAR "_dlRefCyc" = "num:i(WdgMDeadlineReferenceCycle)"!][!//
[!VAR "_fPfTol" = "num:i(WdgMFailedProgramFlowRefCycleTol)"!][!//
[!VAR "_pfRefCyc" = "num:i(WdgMProgramFlowReferenceCycle)"!][!//
[!VAR "_entCoreId" = "num:i(../../WdgMModeCoreAssignment)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_isPfMon"!][!ELSE!][!IF "string-length($_lspPath) > 0"!][!//
[!LOOP "node:ref($_lspPath)/../../WdgMExternalLogicalSupervision/WdgMExternalTransition/*"!][!//
[!IF "node:exists(WdgMExternalTransitionSourceRef) and (node:path(node:ref(WdgMExternalTransitionSourceRef)/../..) = $_sePath)"!][!//
[!VAR "_isPfMon" = "true()"!][!//
[!ENDIF!][!//
[!IF "node:exists(WdgMExternalTransitionDestRef) and (node:path(node:ref(WdgMExternalTransitionDestRef)/../..) = $_sePath)"!][!//
[!VAR "_isPfMon" = "true()"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!ENDIF!][!//
[!VAR "_locNotifFn" = "'NULL_PTR'"!][!//
[!IF "($wdgmStatusMechanism = 'WDGM_USE_MODE_SWITCH_PORTS') or ($wdgmStatusMechanism = 'WDGM_USE_NOTIFICATIONS')"!][!//
[!IF "WdgMReportStatusViaRte = 'true'"!][!//
[!VAR "_locNotifFn" = "concat('WdgM_LocalStatusChangeNotificationSE', num:i($_seId))"!][!//
[!ELSE!][!//
[!IF "node:exists(WdgMLocalStateChangeCbk)"!][!//
[!IF "string-length(normalize-space(string(WdgMLocalStateChangeCbk))) > 0"!][!//
[!VAR "_locNotifFn" = "normalize-space(string(WdgMLocalStateChangeCbk))"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
  {
    [!"$_seSym"!], /* WdgMSupervisedEntity */
    [!CALL "WdgM_BoolTF", "val"="(WdgMEnableEntityDeactivation = 'true')"!], /* WdgMEnableEntityDeactivation */
    [!"$_initCpSym"!], /* WdgMCheckpointLocInitialId */
    [!"num:i($_seCpCnt)"!]u, /* NrOfCheckpoints */
    &WdgMCheckPoint[[!"num:i($_cpStartIdx)"!]], /* WdgMCheckpointRef */
    [!"$_initStatus"!], /* WdgMInitialStatus */
    [!"num:i($_fAliveTol)"!]u, /* WdgMFailedSupervisionRefCycleTol */
    [!"num:i($_fDlTol)"!]u, /* WdgMFailedDeadlineRefCycleTol */
    [!"num:i($_dlRefCyc)"!]u, /* WdgMDeadlineReferenceCycle */
    [!"num:i($_fPfTol)"!]u, /* WdgMFailedProgramFlowRefCycleTol */
    [!"num:i($_pfRefCyc)"!]u, /* WdgMProgramFlowReferenceCycle */
    [!CALL "WdgM_BoolTF", "val"="$_isPfMon"!], /* WdgMProgramFlowMonitoring */
    WDGM_INVALID_OSAPPLICATION, /* OSApplication */
    [!"$_locNotifFn"!], /* WdgM_LocalStatusChangeNotification */
    &EntityStatusL_[!"num:i($_seLoopIdx)"!], /* EntityStatusLRef */
    &EntityStatusG_[!"num:i($_seLoopIdx)"!], /* EntityStatusGRef */
    [!"num:i($_entCoreId)"!]u /* WdgMEntityCoreId */
  }[!IF "$_seLoopIdx + 1 < $wdgmNrOfEntities"!],[!ENDIF!] /* [[!"num:i($_seLoopIdx)"!]] */
[!VAR "_cpStartIdx" = "$_cpStartIdx + $_seCpCnt"!][!//
[!VAR "_seLoopIdx" = "$_seLoopIdx + 1"!][!//
[!ENDLOOP!][!//
};


[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_modePath" = "node:path(WdgMMode)"!][!//
[!VAR "_tps" = "number(WdgMMode/WdgMTicksPerSecond)"!][!//
[!CALL "WdgM_CalcCoreWatchdogs", "modePath"="$_modePath"!][!//
[!VAR "_seenW" = "'|'"!][!//
[!VAR "_wdgIdx" = "0"!][!//
WDGM_LOCAL CONST(WdgM_TriggerModeType, WDGM_CONST) WdgMTriggerMode_core[!"$_coreId"!][WDGM_NR_OF_WATCHDOGS_CORE[!"$_coreId"!] * WDGM_NR_OF_TRIGGER_MODES_CORE[!"$_coreId"!]] =
{
[!VAR "_tmFlatIdx" = "0"!][!//
[!LOOP "WdgMMode/WdgMTrigger/*"!][!//
[!VAR "_wp" = "node:path(node:ref(WdgMTriggerWatchdogRef))"!][!//
[!IF "not(contains($_seenW, concat('|', $_wp, '|')))"!][!//
[!VAR "_seenW" = "concat($_seenW, $_wp, '|')"!][!//
[!VAR "_tmId" = "0"!][!//
[!LOOP "node:order(node:ref($_modePath)/WdgMTrigger/*, 'num:i(WdgMTriggerModeId)')"!][!//
[!IF "node:path(node:ref(WdgMTriggerWatchdogRef)) = $_wp"!][!//
[!VAR "_condVal" = "num:i(WdgMTriggerConditionValue)"!][!//
[!VAR "_timeoutTicks" = "num:i(num:floor((number(WdgMTriggerConditionValue) * $_tps) div 1000))"!][!//
[!VAR "_wdgIfMode" = "string(WdgMWatchdogMode)"!][!//
[!VAR "_devIdx" = "num:i(node:ref(node:ref($_wp)/WdgMWatchdogDeviceRef)/WdgIfDeviceIndex)"!][!//
  {
    [!"num:i($_condVal)"!]u, /*  (condition value)  */ /* WdgMTriggerTimeout */
    [!"num:i($_timeoutTicks)"!]u, /* WdgMTicksPerSecond[Hz]=[!"num:i($_tps)"!] */ /* , WdgMTriggerTimeoutTicks */
    [!"$_wdgIfMode"!], /* WdgMWatchdogMode */
    [!"num:i($_devIdx)"!]u /* WdgMDeviceIndex */
  }[!IF "$_tmFlatIdx + 1 < $wdgmCoreTrigCount"!],[!ENDIF!] /* WdgMTriggerModeId [!"num:i($_tmId)"!] */
[!VAR "_tmId" = "$_tmId + 1"!][!//
[!VAR "_tmFlatIdx" = "$_tmFlatIdx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};

WDGM_LOCAL CONST(WdgM_WatchdogDeviceType, WDGM_CONST) WdgMWatchdogDevice[!"$_coreId"!][WDGM_NR_OF_WATCHDOGS_CORE[!"$_coreId"!]] =
{
[!VAR "_seenW2" = "'|'"!][!//
[!VAR "_wOutIdx" = "0"!][!//
[!VAR "_wOff" = "0"!][!//
[!LOOP "WdgMMode/WdgMTrigger/*"!][!//
[!VAR "_wp" = "node:path(node:ref(WdgMTriggerWatchdogRef))"!][!//
[!IF "not(contains($_seenW2, concat('|', $_wp, '|')))"!][!//
[!VAR "_seenW2" = "concat($_seenW2, $_wp, '|')"!][!//
[!VAR "_wTrigCnt" = "0"!][!//
[!LOOP "node:ref($_modePath)/WdgMTrigger/*"!][!//
[!IF "node:path(node:ref(WdgMTriggerWatchdogRef)) = $_wp"!][!//
[!VAR "_wTrigCnt" = "$_wTrigCnt + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
  {
    &WdgMTriggerMode_core[!"$_coreId"!][[!"num:i($_wOff)"!]] /* WdgMTriggerModeRef */
  }[!IF "$_wOutIdx + 1 < $wdgmCoreWdgCount"!],[!ENDIF!] /* [[!"num:i($_wOutIdx)"!]] */
[!VAR "_wOff" = "$_wOff + $_wTrigCnt"!][!//
[!VAR "_wOutIdx" = "$_wOutIdx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
[!IF "$wdgmConfigSetCount > 1"!][!//

[!ENDIF!][!//
[!ENDLOOP!][!//


WDGM_LOCAL CONST(WdgM_CallersType, WDGM_CONST) WdgMAllowedCallers[WDGM_NR_OF_ALLOWED_CALLERS] =
{
[!VAR "_cIdx" = "0"!][!//
[!LOOP "node:order(WdgMGeneral/WdgMCallerIds/WdgMCallerId/*, 'num:i(.)')"!][!//
  {
    [!"num:i(.)"!]u /* WdgMAllowedCaller */
  }[!IF "$_cIdx + 1 < $wdgmNrOfAllowedCallers"!],[!ENDIF!] /* [[!"num:i($_cIdx)"!]] */
[!VAR "_cIdx" = "$_cIdx + 1"!][!//
[!ENDLOOP!][!//
};

[!IF "$wdgmIsMulticore"!][!//
CONST(WdgM_SupervisedEntityIdType, WDGM_CONST) WdgMNrOfSupervisedEntities = WDGM_NR_OF_ENTITIES;
CONSTP2CONST(WdgM_SupervisedEntityType, WDGM_CONST, WDGM_APPL_CONST) WdgMSupervisedEntity_pt = WdgMSupervisedEntity;
[!ENDIF!][!//

[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_modeId" = "num:i(WdgMMode/WdgMModeId)"!][!//
[!VAR "_initTrigMode" = "num:i(WdgMMode/WdgMInitialTriggerModeId)"!][!//
[!VAR "_expSupTol" = "num:i(WdgMMode/WdgMExpiredSupervisionCycleTol)"!][!//
[!VAR "_globInitSe" = "'WDGM_INVALID_SE_ID'"!][!//
[!VAR "_globInitCp" = "'WDGM_INVALID_CP_ID'"!][!//
[!VAR "_globTransArr" = "'NULL_PTR'"!][!//
[!VAR "_globTransFlags" = "'NULL_PTR'"!][!//
[!IF "node:exists(WdgMMode/WdgMExternalLogicalSupervision/WdgMExternalCheckpointInitialRef)"!][!//
[!IF "string-length(string(WdgMMode/WdgMExternalLogicalSupervision/WdgMExternalCheckpointInitialRef)) > 0"!][!//
[!VAR "_initCpP" = "node:path(node:ref(WdgMMode/WdgMExternalLogicalSupervision/WdgMExternalCheckpointInitialRef))"!][!//
[!VAR "_globInitSe" = "concat('WdgMConf_WdgMSupervisedEntity_', node:name(node:ref($_initCpP)/../..))"!][!//
[!VAR "_globInitCp" = "concat('WdgMConf_WdgMCheckpoint_', node:name(node:ref($_initCpP)))"!][!//
[!VAR "_globTransArr" = "'WdgMGlobalTransition'"!][!//
[!VAR "_globTransFlags" = "'GlobalTransitionFlagsGS'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_globNotifFn" = "'NULL_PTR'"!][!//
[!IF "($wdgmStatusMechanism = 'WDGM_USE_MODE_SWITCH_PORTS') or ($wdgmStatusMechanism = 'WDGM_USE_NOTIFICATIONS')"!][!//
[!IF "WdgMMode/WdgMReportStatusViaRte = 'true'"!][!//
[!VAR "_globNotifFn" = "concat('WdgM_GlobalStatusChangeNotificationCore', $_coreId)"!][!//
[!ELSE!][!//
[!IF "node:exists(WdgMMode/WdgMGlobalStateChangeCbk)"!][!//
[!IF "string-length(normalize-space(string(WdgMMode/WdgMGlobalStateChangeCbk))) > 0"!][!//
[!VAR "_globNotifFn" = "normalize-space(string(WdgMMode/WdgMGlobalStateChangeCbk))"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!CALL "WdgM_CalcCoreChecksum", "modePath"="node:path(WdgMMode)", "coreIdVal"="$_coreId"!][!//
CONST(WdgM_ConfigType, WDGM_CONST) WdgMConfig_Mode[!"$_modeId"!]_core[!"$_coreId"!] =
{
  [!"num:i($wdgmSwMajor)"!]u, /* WdgMConfigMajorVersion */
  [!"num:i($wdgmSwMinor)"!]u, /* WdgMConfigMinorVersion */
  0u, /* WdgMConfigId */
  [!"$_initTrigMode"!]u, /* WdgMInitialTriggerModeId */
  [!"$_expSupTol"!]u, /* WdgMExpiredSupervisionCycleTol */
  [!"$_globInitSe"!], /* WdgMGlobInitialEntityId */
  [!"$_globInitCp"!], /* WdgMGlobInitialCheckpointId */
  WDGM_NR_OF_GLOBAL_TRANSITIONS, /* NrOfGlobalTransitions */
  [!"$_globTransArr"!], /* WdgMGlobalTransitions */
  WDGM_NR_OF_WATCHDOGS_CORE[!"$_coreId"!], /* NrOfWatchdogDevices */
  WDGM_NR_OF_TRIGGER_MODES_CORE[!"$_coreId"!], /* NrOfTriggerModes */
  WdgMWatchdogDevice[!"$_coreId"!], /* WdgMWatchdogDeviceRef */
  WDGM_NR_OF_ALLOWED_CALLERS, /* NrOfAllowedCallers */
  WdgMAllowedCallers, /* WdgMCallersRef */
  WDGM_NR_OF_ENTITIES, /* NrOfSupervisedEntities */
  WdgMSupervisedEntity, /* WdgMSupervisedEntityRef */
  &StatusG_core[!"$_coreId"!], /* DataGRef */
  &StatusGS_core[!"$_coreId"!], /* DataGSRef */
  EntityGS, /* EntityGSRef */
  [!"$_globTransFlags"!], /* GlobalTransitionFlagsGSRef */
  [!"$_globNotifFn"!], /* WdgM_GlobalStatusChangeNotification */
  &GlobalVariables_core[!"$_coreId"!], /* WdgMGlobalVariables */
  [!"$_coreId"!]u, /* WdgMModeCoreAssignment */
[!IF "$wdgmTimebaseSource = 'WDGM_OS_COUNTER_TICK'"!][!//
[!VAR "_osCntName" = "'0'"!][!//
[!VAR "_osCntMax" = "0"!][!//
[!IF "node:exists(WdgMMode/WdgMOsCounterRef)"!][!//
[!IF "string-length(string(WdgMMode/WdgMOsCounterRef)) > 0"!][!//
[!VAR "_osCntName" = "node:name(node:ref(WdgMMode/WdgMOsCounterRef))"!][!//
[!VAR "_osCntMax" = "num:i(node:ref(WdgMMode/WdgMOsCounterRef)/OsCounterMaxAllowedValue)"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
  [!"$_osCntName"!], /* WdgMOsCounter */
  [!"num:inttohex($_osCntMax)"!]u, /* WdgMOsCounterMaxAllowedValue */
[!ENDIF!][!//
  [!"num:i($wdgmChecksum)"!]u /* WdgMConfigChecksum */
};

[!ENDLOOP!][!//

#define WDGM_STOP_SEC_CONST_UNSPECIFIED 
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */


/**********************************************************************************************************************
 *  END OF FILE: WdgM_Cfg.c
 *********************************************************************************************************************/
[!ENDSELECT!][!//
