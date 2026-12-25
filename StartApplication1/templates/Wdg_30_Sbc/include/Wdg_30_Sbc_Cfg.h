[!INCLUDE "Wdg_30_Sbc_Common.m"!][!//
#if !(defined [!"$apiPrefixUC"!]_CFG_H)
#define [!"$apiPrefixUC"!]_CFG_H


/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "Std_Types.h"
#include "WdgIf_Types.h"
#include "Dem.h"
#include "Gpt.h"
#include "[!"$sbcPrefix"!].h"
[!IF "string-length(text:replaceAll(string($userConfigFile), '[ \t\r\n]', '')) > 0"!][!//

/**********************************************************************************************************************
 *  USER CONFIG FILE
 *********************************************************************************************************************/
#include "[!"$userConfigFile"!]"
[!ENDIF!][!//

/**********************************************************************************************************************
 *  GENERAL DEFINE BLOCK
 *********************************************************************************************************************/
#ifndef [!"$apiPrefixUC"!]_USE_DUMMY_STATEMENT
#define [!"$apiPrefixUC"!]_USE_DUMMY_STATEMENT [!IF "$dummyKind = 'None'"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!] /* [!"$dummyKindOrigin"!] */
#endif
#ifndef [!"$apiPrefixUC"!]_DUMMY_STATEMENT
[!IF "$dummyKind = 'SelfAssignment'"!][!//
#define [!"$apiPrefixUC"!]_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* [!"$dummyKindOrigin"!] */
[!ELSEIF "$dummyKind = 'CastToVoid'"!][!//
#define [!"$apiPrefixUC"!]_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* [!"$dummyKindOrigin"!] */
[!ELSE!][!//
#define [!"$apiPrefixUC"!]_DUMMY_STATEMENT(v) /* [!"$dummyKindOrigin"!] */
[!ENDIF!][!//
#endif
#ifndef [!"$apiPrefixUC"!]_DUMMY_STATEMENT_CONST
[!IF "$dummyKind = 'None'"!][!//
#define [!"$apiPrefixUC"!]_DUMMY_STATEMENT_CONST(v) /* [!"$dummyKindOrigin"!] */
[!ELSE!][!//
#define [!"$apiPrefixUC"!]_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* [!"$dummyKindOrigin"!] */
[!ENDIF!][!//
#endif
#ifndef [!"$apiPrefixUC"!]_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define [!"$apiPrefixUC"!]_ATOMIC_BIT_ACCESS_IN_BITFIELD [!"$atomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef [!"$apiPrefixUC"!]_ATOMIC_VARIABLE_ACCESS
#define [!"$apiPrefixUC"!]_ATOMIC_VARIABLE_ACCESS [!"$atomicVarAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef [!"$apiPrefixUC"!]_CPUTYPE_BITORDER_LSB2MSB
[!IF "$bitOrder = 'MSB_to_LSB'"!][!//
#define [!"$apiPrefixUC"!]_CPUTYPE_BITORDER_MSB2LSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
[!ELSE!][!//
#define [!"$apiPrefixUC"!]_CPUTYPE_BITORDER_LSB2MSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
[!ENDIF!][!//
#endif
#ifndef [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT_PRECOMPILE
#define [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT_LINKTIME
#define [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT
#define [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT [!"$apiPrefixUC"!]_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef [!"$apiPrefixUC"!]_POSTBUILD_VARIANT_SUPPORT
#define [!"$apiPrefixUC"!]_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif

/**********************************************************************************************************************
*  INTEGER DEFINES
*********************************************************************************************************************/
/*! \brief Version defines of generator version */
#define [!"$apiPrefixUC"!]_CFG_MAJOR_VERSION        2u
#define [!"$apiPrefixUC"!]_CFG_MINOR_VERSION        2u
#define [!"$apiPrefixUC"!]_CFG_PATCH_VERSION        3u

/*! \brief Version defines that are used to check the compatibility of the generated data */
#define [!"$apiPrefixUC"!]_CFG_COMP_MAJOR_VERSION   2u
#define [!"$apiPrefixUC"!]_CFG_COMP_MINOR_VERSION   2u
#define [!"$apiPrefixUC"!]_CFG_COMP_PATCH_VERSION   3u

/*! \brief Maximum timeout (in ms) to which the watchdog trigger condition can be set */
#define [!"$apiPrefixUC"!]_MAX_TIMEOUT              [!"$maxTimeoutMs"!]u

/*! \brief Initial timeout (in ms) for the trigger condition */
#define [!"$apiPrefixUC"!]_INITIAL_TIMEOUT          [!"$initialTimeoutMs"!]u

[!IF "$asr3Compat = 'STD_ON'"!][!//
/*! \brief Timeout (in ms) passed from ASR3-compatibility wrapper function [!"$apiPrefix"!]Trigger to [!"$apiPrefix"!]_SetTriggerCondition */
#define [!"$apiPrefixUC"!]_ASR3X_TIMEOUT            [!"$asr3TimeoutMs"!]u
[!ENDIF!][!//

/*! \brief Supported modes of the device */
#define [!"$apiPrefixUC"!]_SUPPORTED_MODES          [!"$supportedModes"!]

#define [!"$apiPrefixUC"!]_WDG_PERIPHERAL_ID    [!"$wdgPeripheralId"!]u

/**********************************************************************************************************************
*  SWITCH DEFINES
*********************************************************************************************************************/
/*! \brief Enables / disables development error detection */
#ifndef [!"$apiPrefixUC"!]_DEV_ERROR_DETECT
#define [!"$apiPrefixUC"!]_DEV_ERROR_DETECT         [!"$devErrorDetect"!]
#endif

/*! \brief Enables / disables development error reporting (enabled whenever error detection is configured) */
#ifndef [!"$apiPrefixUC"!]_DEV_ERROR_REPORT
#define [!"$apiPrefixUC"!]_DEV_ERROR_REPORT         [!"$devErrorReport"!]
#endif

/*! \brief Allow / forbid disabling the watchdog during runtime */
#define [!"$apiPrefixUC"!]_DISABLE_ALLOWED          [!"$disableAllowed"!]

/* \brief Enables / disables the version information API ([!"$apiPrefixUC"!]_GetVersionInfo) */
#define [!"$apiPrefixUC"!]_VERSION_INFO_API         [!"$versionInfoApi"!]

/* \brief Enables / disables ASR3 compatibile trigger API (provide wrapper API [!"$apiPrefixUC"!]_Trigger) */
#define [!"$apiPrefixUC"!]_ASR3X_COMPATIBILITY      [!"$asr3Compat"!]

/**********************************************************************************************************************
  GLOBAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
typedef struct
{
  Dem_EventIdType EModeFailed;
  Dem_EventIdType EDisableRejected;
  WdgIf_ModeType DefaultMode;
  Std_ReturnType (*SbcSetModeFctPtr)(Sbc_PeripheralIdType PeripheralId, Sbc_WdgModeType WdgMode);
  Std_ReturnType (*SbcTriggerFctPtr)(Sbc_PeripheralIdType PeripheralId);
  uint16 TriggerCycleDuration[2u];
  Gpt_ChannelType TriggerTimer;
  Gpt_ValueType TriggerTimerCounter[2u];
} [!"$apiPrefix"!]_ConfigType;

/**********************************************************************************************************************
 * GLOBAL CONFIGURATION DATA
 *********************************************************************************************************************/

/**********************************************************************************************************************
  [!"$apiPrefix"!]_Runtime
**********************************************************************************************************************/
#define [!"$apiPrefixUC"!]_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**
  \var    [!"$apiPrefix"!]_Runtime
  \brief  Stores configuration(s) for hardware watchdog.
*/
extern CONST([!"$apiPrefix"!]_ConfigType, [!"$apiPrefixUC"!]_CONST) [!"$apiPrefix"!]_Runtime[[!"$numSettings"!]];

#define [!"$apiPrefixUC"!]_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define [!"$apiPrefixUC"!]_START_SEC_VAR_NOINIT_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**
  \var    [!"$apiPrefix"!]_ConfigPtr
  \brief  Stores a pointer to the components initialized configuration.
*/
extern P2CONST([!"$apiPrefix"!]_ConfigType, [!"$apiPrefixUC"!]_VAR_NOINIT, [!"$apiPrefixUC"!]_CONST) [!"$apiPrefix"!]_ConfigPtr;

#define [!"$apiPrefixUC"!]_STOP_SEC_VAR_NOINIT_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/*! \brief Access macros for the configuration(s) */
[!VAR "cfgIdx" = "num:i(0)"!][!//
[!LOOP "WdgSettingsConfig"!][!//
#define [!"$apiPrefix"!]_Config_Ptr[!"$cfgIdx"!]       &[!"$apiPrefix"!]_Runtime[[!"$cfgIdx"!]]
[!VAR "cfgIdx" = "num:i($cfgIdx + 1)"!][!//
[!ENDLOOP!][!//


/**********************************************************************************************************************
 * GLOBAL MACROS
 *********************************************************************************************************************/
#define [!"$apiPrefixUC"!]_MODE_INDEX(X)        (uint8)(X)-1u /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */


/**********************************************************************************************************************
* SBC CONFIG MAPPING
**********************************************************************************************************************/
#if ([!"$sbcPrefixUC"!]_WDG_OFF_MODE_ALLOWED == STD_ON)
# define [!"$apiPrefixUC"!]_OFF_MODE_ALLOWED      STD_ON
#else
# define [!"$apiPrefixUC"!]_OFF_MODE_ALLOWED      STD_OFF
#endif

[!IF "$hasSbcSlowMode = 'true'"!][!//
#if ([!"$sbcPrefixUC"!]_WDG_SLOW_MODE_ALLOWED == STD_ON)
# define [!"$apiPrefixUC"!]_SLOW_MODE_ALLOWED     STD_ON
#else
# define [!"$apiPrefixUC"!]_SLOW_MODE_ALLOWED     STD_OFF
#endif
[!ELSE!][!//
# define [!"$apiPrefixUC"!]_SLOW_MODE_ALLOWED     STD_OFF
[!ENDIF!][!//

#if ([!"$sbcPrefixUC"!]_WDG_MODE_CHANGE_ASYNC == STD_ON)
# define [!"$apiPrefixUC"!]_MODE_CHANGE_ASYNC     STD_ON
#else
# define [!"$apiPrefixUC"!]_MODE_CHANGE_ASYNC     STD_OFF
#endif

#if ([!"$sbcPrefixUC"!]_WDG_INITIAL_TRIGGER == STD_ON)
# define [!"$apiPrefixUC"!]_INITIAL_TRIGGER       STD_ON
#else
# define [!"$apiPrefixUC"!]_INITIAL_TRIGGER       STD_OFF
#endif

#if ([!"$sbcPrefixUC"!]_WDG_MODE_CHANGE_TRIGGER == STD_ON)
# define [!"$apiPrefixUC"!]_MODE_CHANGE_TRIGGER   STD_ON
#else
# define [!"$apiPrefixUC"!]_MODE_CHANGE_TRIGGER   STD_OFF
#endif

#endif /* [!"$apiPrefixUC"!]_CFG_H */
