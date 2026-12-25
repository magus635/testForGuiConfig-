[!INCLUDE "Wdg_30_Sbc_Common.m"!][!//
#define [!"$apiPrefixUC"!]_CFG_SOURCE

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "[!"$apiPrefix"!]_Cfg.h"


/**********************************************************************************************************************
 *  GLOBAL DATA
 *********************************************************************************************************************/
#define [!"$apiPrefixUC"!]_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!CALL "SymName", "refPath"="WdgDemEventParameterRefs/WDG_E_MODE_FAILED", "ar4Prefix"="'DemConf_DemEventParameter_'"!][!//
[!VAR "symModeFailed" = "$symNameOut"!][!//
[!CALL "SymName", "refPath"="WdgDemEventParameterRefs/WDG_E_DISABLE_REJECTED", "ar4Prefix"="'DemConf_DemEventParameter_'"!][!//
[!VAR "symDisableRejected" = "$symNameOut"!][!//
[!VAR "sbcRefPath" = "string(WdgGeneral/WdgSbcRef)"!][!//
[!VAR "trigLoc" = "string(WdgGeneral/WdgTriggerLocation)"!][!//
CONST([!"$apiPrefix"!]_ConfigType, [!"$apiPrefixUC"!]_CONST) [!"$apiPrefix"!]_Runtime[[!"$numSettings"!]] =
{
[!VAR "curIdx" = "num:i(0)"!][!//
[!LOOP "WdgSettingsConfig"!][!//
[!VAR "defMode" = "string(WdgDefaultMode)"!][!//
[!CALL "SymName", "refPath"="WdgGptChannelParameterRef/WdgTriggerTimer", "ar4Prefix"="'GptConf_GptChannelConfiguration_'"!][!//
[!VAR "symTimer" = "$symNameOut"!][!//
[!VAR "timerFreq" = "num:f(WdgGptChannelParameterRef/WdgTriggerTimerFreq)"!][!//
[!CALL "CalcWdgTiming", "freqHz"="$timerFreq", "sbcRefPath"="$sbcRefPath"!][!//
  { /* [!"node:name(.)"!] */
    [!"$symModeFailed"!],
    [!"$symDisableRejected"!],
    [!"$defMode"!],
    [!"$sbcPrefix"!]_Wdg_SetMode,
    [!"$trigLoc"!],
    { /* Trigger cycle duration values */
      [!"$slowMs"!]u, /* slow mode (ms) */
      [!"$fastMs"!]u  /* fast mode (ms) */
    },
    [!"$symTimer"!],
    { /* Trigger timer counter values */
      [!"$slowTicks"!]uL, /* slow mode (ticks) */
      [!"$fastTicks"!]uL  /* fast mode (ticks) */
    }
  }[!IF "$curIdx + 1 < $numSettings"!],[!ENDIF!]
[!VAR "curIdx" = "num:i($curIdx + 1)"!][!//
[!ENDLOOP!][!//
};

#define [!"$apiPrefixUC"!]_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
