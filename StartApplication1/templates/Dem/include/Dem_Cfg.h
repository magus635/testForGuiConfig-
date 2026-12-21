[!INCLUDE "Dem_Switches.m"!][!//
[!CALL "Dem_FileHeader", "fileName"="'Dem_Cfg.h'"!][!//

/* configuration, interrupt handling and callback headers use different names
 * for the multiple inclusion protection define, shown in this example. The
 * appropriate names for these files can be taken from this list:
 *
 * Dem_Cfg.h:                   DEM_CFG_H
 * Dem_Lcfg.h:                  DEM_LCFG_H
 * Dem_PBcfg.h:                 DEM_PBFG_H
 * Dem_AdditionalIncludeCfg.h:  DEM_ADDITIONALINCLUDECFG_H
 * Dem_Swc.h:                   DEM_SWC_H
 * Dem_Swc_Types.h:             DEM_SWC_TYPES_H
 */
#if !defined (DEM_CFG_H)
# define DEM_CFG_H

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/* -----------------------------------------------------------------------------
  &&&~ Version Defines
 ----------------------------------------------------------------------------- */
#define DEM_CFG_SW_MAJOR_VERSION                                                                       27u
#define DEM_CFG_SW_MINOR_VERSION                                                                       6u
#define DEM_CFG_SW_PATCH_VERSION                                                                       0u
#define DEM_CFG_AR_RELEASE_MAJOR_VERSION                                                               4u
#define DEM_CFG_AR_RELEASE_MINOR_VERSION                                                               1u
#define DEM_CFG_AR_RELEASE_REVISION_VERSION                                                            2u
#define DEM_CFG_AR_MAJOR_VERSION                                                                       4u
#define DEM_CFG_AR_MINOR_VERSION                                                                       1u
#define DEM_CFG_AR_PATCH_VERSION                                                                       2u
#define DEM_CFG_GEN_MAJOR_VERSION                                                                      27
#define DEM_CFG_GEN_MINOR_VERSION                                                                      6
#define DEM_CFG_GEN_PATCH_VERSION                                                                      2
#define DEM_CFG_GEN_COMPATIBILITY_VERSION                                                              212688u

/* -----------------------------------------------------------------------------
  &&&~ Configuration switches
 ----------------------------------------------------------------------------- */
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_USE_RTE'", "cond"="$g_UseRte"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_VARIANT_PRECOMPILE'", "cond"="$g_IsPrecompile"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_VARIANT_POSTBUILD_LOADABLE'", "cond"="$g_IsPostbuildLoadable"!][!//
[!CALL "Dem_DefineBool", "name"="'DEM_CFG_VARIANT_POSTBUILD_SELECTABLE'", "cond"="$g_IsPostbuildSelectable"!][!//

/* Dem general switches */
[!CALL "Dem_EmitGeneralSwitchesExact"!][!//

/* -----------------------------------------------------------------------------
  &&&~ General Defines (EcuC / vSet)
 ----------------------------------------------------------------------------- */
#ifndef DEM_DEV_ERROR_DETECT
#define DEM_DEV_ERROR_DETECT [!IF "string($g_DevErrorDetect) = 'true' or string($g_DevErrorDetect) = 'True'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!] /* /MICROSAR/Dem/DemGeneral/DemDevErrorDetect */
#endif
#ifndef DEM_DEV_ERROR_REPORT
#define DEM_DEV_ERROR_REPORT [!IF "string($g_DevErrorDetect) = 'true' or string($g_DevErrorDetect) = 'True'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!] /* /MICROSAR/Dem/DemGeneral/DemDevErrorDetect */
#endif
#ifndef DEM_USE_DUMMY_STATEMENT
#define DEM_USE_DUMMY_STATEMENT [!IF "string($g_DummyStatement) = 'true' or string($g_DummyStatement) = 'True'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef DEM_DUMMY_STATEMENT
[!IF "$g_DummyStatementKind = 'SelfAssignment'"!][!//
#define DEM_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */ /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSEIF "$g_DummyStatementKind = 'VoidCast'"!][!//
#define DEM_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */ /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSE!][!//
#define DEM_DUMMY_STATEMENT(v) /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ENDIF!][!//
#endif
#ifndef DEM_DUMMY_STATEMENT_CONST
#define DEM_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */ /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef DEM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define DEM_ATOMIC_BIT_ACCESS_IN_BITFIELD [!IF "string($g_AtomicBitAccess) = 'true' or string($g_AtomicBitAccess) = 'True'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef DEM_ATOMIC_VARIABLE_ACCESS
#define DEM_ATOMIC_VARIABLE_ACCESS [!IF "$g_AtomicVarAccess = 'Atomic32BitAccess'"!]32u[!ELSEIF "$g_AtomicVarAccess = 'Atomic16BitAccess'"!]16u[!ELSE!]8u[!ENDIF!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef [!"$g_ProcessorDefine"!]
#define [!"$g_ProcessorDefine"!]
#endif
#ifndef [!"$g_CompilerDefine"!]
#define [!"$g_CompilerDefine"!]
#endif
#ifndef DEM_GEN_GENERATOR_MSR
#define DEM_GEN_GENERATOR_MSR
#endif
#ifndef DEM_CPUTYPE_BITORDER_LSB2MSB
#define DEM_CPUTYPE_BITORDER_[!IF "$g_BitOrder = 'MSB_to_LSB'"!]MSB2LSB[!ELSE!]LSB2MSB[!ENDIF!] /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef DEM_CONFIGURATION_VARIANT_PRECOMPILE
#define DEM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef DEM_CONFIGURATION_VARIANT_LINKTIME
#define DEM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef DEM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define DEM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef DEM_CONFIGURATION_VARIANT
#define DEM_CONFIGURATION_VARIANT [!IF "string($g_IsPostbuildLoadable) = 'true' or string($g_IsPostbuildLoadable) = 'True'"!]DEM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE[!ELSEIF "string($g_IsPostbuildSelectable) = 'true' or string($g_IsPostbuildSelectable) = 'True'"!]DEM_CONFIGURATION_VARIANT_LINKTIME[!ELSE!]DEM_CONFIGURATION_VARIANT_PRECOMPILE[!ENDIF!]
#endif
#ifndef DEM_POSTBUILD_VARIANT_SUPPORT
#define DEM_POSTBUILD_VARIANT_SUPPORT [!IF "string($g_IsPostbuildSelectable) = 'true' or string($g_IsPostbuildSelectable) = 'True'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#endif

/* -----------------------------------------------------------------------------
  &&&~ OEM & Global Data Defines
 ----------------------------------------------------------------------------- */
#define DEM_CFG_DIAGNOSTIC_OEM                                                                         DEM_OEM_VECTOR
#define DEM_CFG_HAVE_LICENSE_OBDII                                                                     STD_OFF
#define DEM_CFG_HAVE_LICENSE_OBDONUDS                                                                  STD_OFF
#define DEM_CFG_HAVE_LICENSE_WWHOBD                                                                    STD_OFF
#define DEM_CFG_HAVE_LICENSE_J1939                                                                     STD_OFF
#define DEM_CFG_USE_DET                                                                                DEM_DEV_ERROR_REPORT
#define DEM_INIT_DATA                                                                                  DEM_CFG_INIT_DATA
[!IF "$g_UserConfigFile != ''"!][!//
#include "[!"$g_UserConfigFile"!]"
[!ENDIF!][!//

#endif  /* DEM_CFG_H */
