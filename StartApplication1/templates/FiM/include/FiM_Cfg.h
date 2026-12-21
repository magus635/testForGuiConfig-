[!INCLUDE "FiM_Csl.m"!][!//
[!CALL "FiM_FileHeader", "fileName"="'FiM_Cfg.h'"!][!//

#if !defined(FIM_CFG_H)
#define FIM_CFG_H

/**********************************************************************************************************************
 * Version information
**********************************************************************************************************************/

/* SW version number of BSW-IMPLEMENTATION */
#define FIM_CFG_SW_MAJOR_VERSION                                      11u
#define FIM_CFG_SW_MINOR_VERSION                                      1u
#define FIM_CFG_SW_PATCH_VERSION                                      1u

/* Generator Version Information */
#define FIM_CFG_GEN_MAJOR_VERSION                                      11u
#define FIM_CFG_GEN_MINOR_VERSION                                      1u
#define FIM_CFG_GEN_PATCH_VERSION                                      1u
#define FIM_CFG_GEN_COMPATIBILITY_VERSION                              0u

/**********************************************************************************************************************
 * General Defines
**********************************************************************************************************************/

#define FIM_CFG_USE_DUMMY_STATEMENT                                            [!CALL "FiM_StdOnOff", "cond"="$g_DummyStatement"!]
#define FIM_DATA_FIXED                                                         STD_OFF
#define FIM_CYCLIC_EVENT_EVALUATION                                            STD_OFF
#define FIM_VERSION_INFO_API                                                   [!CALL "FiM_StdOnOff", "cond"="$g_VersionInfoApi"!]
#define FIM_MAXIMUM_FIDS_PER_EVENT_PENDING                                     [!"$g_CalibMaxPendingFidsPerEvent"!]u
#define FIM_FEATURE_OBD                                                        [!CALL "FiM_StdOnOff", "cond"="$g_FeatureOBD"!]
#define FIM_CFG_USE_RTE                                                        [!CALL "FiM_StdOnOff", "cond"="$g_UseRte"!]
#define FIM_CFG_VARIANT_PRECOMPILE                                             [!CALL "FiM_StdOnOff", "cond"="$g_IsPrecompile"!]
#define FIM_CFG_VARIANT_POSTBUILD_LOADABLE                                     [!CALL "FiM_StdOnOff", "cond"="$g_IsPostbuildLoadable"!]
#define FIM_PB_CAL_DATA                                                        [!"$g_PbCalDataSection"!]
#define FIM_DEV_RUNTIME_CHECKS                                                 [!CALL "FiM_StdOnOff", "cond"="$g_SafeBswChecks"!]
#define FIM_SUPPORT_USER_CAS                                                   [!CALL "FiM_StdOnOff", "cond"="$g_UserDefinedCas"!]
#define FIM_SUPPORT_MULTIPLE_SATELLITES                                        [!CALL "FiM_StdOnOff", "cond"="$g_MultiSatellites"!]
#define FIM_SUPPORT_CALIBRATION                                                [!CALL "FiM_StdOnOff", "cond"="$g_Calibration"!]
#define FIM_SUPPORT_CALIBRATION_OF_PENDING_MASK                                [!CALL "FiM_StdOnOff", "cond"="$g_CalibPending"!]
#define FIM_CYCLIC_FID_CALCULATION                                             [!CALL "FiM_StdOnOff", "cond"="$g_CyclicFidCalc"!]
#define FIM_AFFECTED_FIDS_IDENTIFICATION                                       [!CALL "FiM_StdOnOff", "cond"="$g_AffectedFidsId"!]

#if !defined (FiM_TypeDef_ProcessorWordType)
/* Type for processor word (FiM is optimized for 32 bits). */
typedef uint32 FiM_ProcessorWordType;
/*! Number of bits in a processor word. */
#define FIM_BITS_PER_PROCESSORWORD                                             32u
#endif

/* -----------------------------------------------------------------------------
    EcuC and general definitions
   ----------------------------------------------------------------------------- */
#ifndef FIM_DEV_ERROR_DETECT
#define FIM_DEV_ERROR_DETECT [!CALL "FiM_StdOnOff", "cond"="$g_DevErrorDetect"!]
#endif
#ifndef FIM_DEV_ERROR_REPORT
#define FIM_DEV_ERROR_REPORT [!CALL "FiM_StdOnOff", "cond"="$g_DevErrorDetect"!]
#endif
#ifndef FIM_USE_DUMMY_STATEMENT
#define FIM_USE_DUMMY_STATEMENT [!CALL "FiM_StdOnOff", "cond"="$g_DummyStatement"!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef FIM_DUMMY_STATEMENT
[!IF "$g_DummyStatement = 'true'"!][!//
#define FIM_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
[!ELSE!][!//
#define FIM_DUMMY_STATEMENT(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
[!ENDIF!][!//
#endif
#ifndef FIM_DUMMY_STATEMENT_CONST
[!IF "$g_DummyStatement = 'true'"!][!//
#define FIM_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
[!ELSE!][!//
#define FIM_DUMMY_STATEMENT_CONST(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
[!ENDIF!][!//
#endif
#ifndef FIM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define FIM_ATOMIC_BIT_ACCESS_IN_BITFIELD [!CALL "FiM_StdOnOff", "cond"="$g_AtomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef FIM_ATOMIC_VARIABLE_ACCESS
[!IF "$g_AtomicVarAccess = 'Atomic16BitAccess'"!][!//
#define FIM_ATOMIC_VARIABLE_ACCESS 16u
[!ELSEIF "$g_AtomicVarAccess = 'Atomic8BitAccess'"!][!//
#define FIM_ATOMIC_VARIABLE_ACCESS 8u
[!ELSE!][!//
#define FIM_ATOMIC_VARIABLE_ACCESS 32u
[!ENDIF!][!//
#endif
#ifndef [!"$g_ProcessorDefine"!]
#define [!"$g_ProcessorDefine"!]
#endif
#ifndef [!"$g_CompilerDefine"!]
#define [!"$g_CompilerDefine"!]
#endif
#ifndef FIM_GEN_GENERATOR_MSR
#define FIM_GEN_GENERATOR_MSR
#endif
#ifndef FIM_CPUTYPE_BITORDER_LSB2MSB
[!IF "$g_BitOrder = 'MSB_to_LSB'"!][!//
#define FIM_CPUTYPE_BITORDER_MSB2LSB
[!ELSE!][!//
#define FIM_CPUTYPE_BITORDER_LSB2MSB
[!ENDIF!][!//
#endif
#ifndef FIM_CONFIGURATION_VARIANT_PRECOMPILE
#define FIM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef FIM_CONFIGURATION_VARIANT_LINKTIME
#define FIM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef FIM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define FIM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef FIM_CONFIGURATION_VARIANT
[!IF "$g_IsPostbuildLoadable = 'true'"!][!//
#define FIM_CONFIGURATION_VARIANT FIM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
[!ELSE!][!//
#define FIM_CONFIGURATION_VARIANT FIM_CONFIGURATION_VARIANT_PRECOMPILE
[!ENDIF!][!//
#endif
#ifndef FIM_POSTBUILD_VARIANT_SUPPORT
#define FIM_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif

/**********************************************************************************************************************
 * FID Defines
**********************************************************************************************************************/
[!IF "$g_FidOrderIds != ''"!][!//
[!LOOP "text:split($g_FidOrderIds, '|')"!][!//
  [!VAR "_fId" = "string(.)"!][!//
  [!CALL "FiM_MapGetVar", "map"="$g_FidIdToNameMap", "key"="$_fId", "default"="$_fId"!][!//
  [!VAR "_fSym" = "concat('FiMConf_FiMFID_', $g_Ret)"!][!//
[!CALL "FiM_Define", "name"="$_fSym", "value"="concat($_fId, 'u')", "width"="72"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!CALL "FiM_Define", "name"="'FIM_FID_UNUSED'", "value"="concat($g_FidUnusedVal, 'u')", "width"="72"!][!//

/**********************************************************************************************************************
 * CSL Global Defines & Macros
**********************************************************************************************************************/
#define FIM_USE_INIT_POINTER                                           [!CALL "FiM_StdOnOff", "cond"="$g_IsPostbuildLoadable"!]
#define FIM_USE_ECUM_BSW_ERROR_HOOK                                    [!CALL "FiM_StdOnOff", "cond"="$g_IsPostbuildLoadable"!]
#define FIM_FINAL_MAGIC_NUMBER                                         0x0B1Eu

/* ComStackLib constant-column folding (ISDEF / EQ2) */
#define FIM_ISDEF_INHSTATUSBASEPTROFSATELLITEINFOTABLE                 [!"$g_IsDef_SatInhPtr"!]
#define FIM_ISDEF_INHSTATUSSIZEOFSATELLITEINFOTABLE                    [!"$g_IsDef_SatInhSize"!]
#define FIM_ISDEF_INITSTATUSPTROFSATELLITEINFOTABLE                    [!"$g_IsDef_SatInitPtr"!]
#define FIM_ISDEF_APPLICATIONIDOFSATELLITEINFOTABLE                    [!"$g_IsDef_SatAppId"!]
[!IF "$g_IsDef_SatInhPtr = 'STD_ON'"!][!//
#define FIM_EQ2_INHSTATUSBASEPTROFSATELLITEINFOTABLE                   [!"$g_Eq2_SatInhPtr"!]
[!ENDIF!][!//
[!IF "$g_IsDef_SatInhSize = 'STD_ON'"!][!//
#define FIM_EQ2_INHSTATUSSIZEOFSATELLITEINFOTABLE                      [!"$g_Eq2_SatInhSize"!]
[!ENDIF!][!//
[!IF "$g_IsDef_SatInitPtr = 'STD_ON'"!][!//
#define FIM_EQ2_INITSTATUSPTROFSATELLITEINFOTABLE                      [!"$g_Eq2_SatInitPtr"!]
[!ENDIF!][!//
[!IF "$g_IsDef_SatAppId = 'STD_ON'"!][!//
#define FIM_EQ2_APPLICATIONIDOFSATELLITEINFOTABLE                      [!"$g_Eq2_SatAppId"!]
[!ENDIF!][!//

#define FIM_ISDEF_EVENTIDOFEVENTIDTABLE                                [!"$g_IsDef_EvId"!]
#define FIM_ISDEF_EVENTSATIDXOFEVENTIDTABLE                            [!"$g_IsDef_EvSatIdx"!]
#define FIM_ISDEF_SATELLITEINFOTABLEIDXOFEVENTIDTABLE                  [!"$g_IsDef_EvSatInfoIdx"!]
[!IF "$g_IsDef_EvId = 'STD_ON'"!][!//
#define FIM_EQ2_EVENTIDOFEVENTIDTABLE                                  [!"$g_Eq2_EvId"!]
[!ENDIF!][!//
[!IF "$g_IsDef_EvSatIdx = 'STD_ON'"!][!//
#define FIM_EQ2_EVENTSATIDXOFEVENTIDTABLE                              [!"$g_Eq2_EvSatIdx"!]
[!ENDIF!][!//
[!IF "$g_IsDef_EvSatInfoIdx = 'STD_ON'"!][!//
#define FIM_EQ2_SATELLITEINFOTABLEIDXOFEVENTIDTABLE                    [!"$g_Eq2_EvSatInfoIdx"!]
[!ENDIF!][!//

#define FIM_ISDEF_EVENTIDOFEVENTIDPENDINGTABLE                         [!"$g_IsDef_PendEvId"!]
[!IF "$g_IsDef_PendEvId = 'STD_ON'"!][!//
#define FIM_EQ2_EVENTIDOFEVENTIDPENDINGTABLE                           [!"$g_Eq2_PendEvId"!]
[!ENDIF!][!//
[!IF "$g_CalibPending = 'false'"!][!//
#define FIM_ISDEF_EVENTTOFIDPENDINGTABLEIDXOFEVENTIDPENDINGTABLE       [!"$g_IsDef_PendIdx"!]
[!IF "$g_IsDef_PendIdx = 'STD_ON'"!][!//
#define FIM_EQ2_EVENTTOFIDPENDINGTABLEIDXOFEVENTIDPENDINGTABLE         [!"$g_Eq2_PendIdx"!]
[!ENDIF!][!//
[!ENDIF!][!//
#define FIM_ISDEF_EVENTTOFIDPENDINGTABLE                               [!"$g_IsDef_EvToFidPend"!]
[!IF "$g_IsDef_EvToFidPend = 'STD_ON'"!][!//
#define FIM_EQ2_EVENTTOFIDPENDINGTABLE                                 [!"$g_Eq2_EvToFidPend"!]
[!ENDIF!][!//

#define FIM_ISDEF_INHCONFIGTABLESTARTIDXOFFIDTABLE                     [!"$g_IsDef_FidStart"!]
#define FIM_ISDEF_INHCONFIGTABLEENDIDXOFFIDTABLE                       [!"$g_IsDef_FidEnd"!]
[!IF "$g_IsDef_FidStart = 'STD_ON'"!][!//
#define FIM_EQ2_INHCONFIGTABLESTARTIDXOFFIDTABLE                       [!"$g_Eq2_FidStart"!]
[!ENDIF!][!//
[!IF "$g_IsDef_FidEnd = 'STD_ON'"!][!//
#define FIM_EQ2_INHCONFIGTABLEENDIDXOFFIDTABLE                         [!"$g_Eq2_FidEnd"!]
[!ENDIF!][!//
#define FIM_NO_INHCONFIGTABLESTARTIDXOFFIDTABLE                        [!"$g_NoInhCfgIdxVal"!]
#define FIM_NO_INHCONFIGTABLEENDIDXOFFIDTABLE                          [!"$g_NoInhCfgIdxVal"!]

#define FIM_ISDEF_EVENTIDTABLEIDXOFINHCONFIGTABLE                      [!"$g_IsDef_InhEvIdx"!]
#define FIM_ISDEF_INHCODEOFINHCONFIGTABLE                              [!"$g_IsDef_InhCode"!]
[!IF "$g_IsDef_InhEvIdx = 'STD_ON'"!][!//
#define FIM_EQ2_EVENTIDTABLEIDXOFINHCONFIGTABLE                        [!"$g_Eq2_InhEvIdx"!]
[!ENDIF!][!//
[!IF "$g_IsDef_InhCode = 'STD_ON'"!][!//
#define FIM_EQ2_INHCODEOFINHCONFIGTABLE                                [!"$g_Eq2_InhCode"!]
[!ENDIF!][!//

[!IF "$g_AffectedFidsId = 'true' and $g_Calibration = 'false'"!][!//
#define FIM_ISDEF_EVENTTOFIDTABLE                                      [!"$g_IsDef_EvToFid"!]
#define FIM_ISDEF_EVENTTOFIDIDXTABLE                                   [!"$g_IsDef_EvToFidIdx"!]
[!IF "$g_IsDef_EvToFid = 'STD_ON'"!][!//
#define FIM_EQ2_EVENTTOFIDTABLE                                        [!"$g_Eq2_EvToFid"!]
[!ENDIF!][!//
[!IF "$g_IsDef_EvToFidIdx = 'STD_ON'"!][!//
#define FIM_EQ2_EVENTTOFIDIDXTABLE                                     [!"$g_Eq2_EvToFidIdx"!]
[!ENDIF!][!//
[!ENDIF!][!//

/**********************************************************************************************************************
 * FUNCTIONS
**********************************************************************************************************************/
#define FiM_GetSizeOfSatelliteInfoTable()                              [!"$g_NumSatellites"!]u
[!IF "$g_IsPostbuildLoadable = 'true'"!][!//
#define FiM_GetMaxHandledFidsPerCycle()                                FiM_ConfigDataPtr->MaxHandledFidsPerCycleOfPBConfig
#define FiM_GetGeneratorCompatibilityVersion()                         FiM_ConfigDataPtr->GeneratorCompatibilityVersionOfPBConfig
#define FiM_GetFinalMagicNumber()                                      FiM_ConfigDataPtr->FinalMagicNumberOfPBConfig
[!ELSE!][!//
#define FiM_GetMaxHandledFidsPerCycle()                                [!"$g_MaxHandledFidsPerCycle"!]u
[!ENDIF!][!//

[!IF "$g_UserConfigFile != ''"!][!//
#include "[!"$g_UserConfigFile"!]"
[!ENDIF!][!//

#endif /* FIM_CFG_H */
