[!NOCODE!][!//
[!INCLUDE "Rte_Layout.m"!][!//
[!INCLUDE "Rte_Api.m"!][!//
[!INCLUDE "Rte_ExclusiveArea.m"!][!//
[!INCLUDE "Rte_Queue.m"!][!//
[!VAR "qCount" = "num:i(count(queue_buffers/*))"!][!//
[!VAR "hasMemory" = "count(queue_buffers/*) + count(swc_components/*/reads/*[is_array='true']) + count(swc_components/*/writes/*[is_array='true'])"!][!//

[!MACRO "RuntimeIncludes"!][!//
#define RTE_CORE
#include "Os.h"
#include "Rte_Type.h"
#include "Rte_Main.h"
[!LOOP "swc_components/*"!][!//
#include "Rte_[!"swc_type_name"!].h"
[!ENDLOOP!][!//
[!LOOP "bsw_modules/*[integration_order=0]"!][!//
#include "SchM_[!"api_name"!].h"
[!ENDLOOP!][!//
#include "Rte_Hook.h"
[!IF "string-length($appHeader)>0 and $partition=$headerOwner"!][!//
#include "[!"$appHeader"!]"
[!ENDIF!][!//
[!IF "has_com='true'"!][!//
#include "Com.h"
#if defined(IL_ASRCOM_VERSION)
# define RTE_USE_COM_TXSIGNAL_RDACCESS
#endif
[!IF "$partition='' or count(swc_components/*[os_application=$partition]/reads/*[binding_kind='COM']) + count(swc_components/*[os_application=$partition]/writes/*[binding_kind='COM'])>0"!][!//
#include "Rte_Cbk.h"
[!ENDIF!][!//
[!ENDIF!][!//

#if !defined (RTE_LOCAL)
# define RTE_LOCAL static
#endif
#if defined(osDisableGlobalKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_DisableAllInterrupts() osDisableGlobalKM()
#else
# define Rte_DisableAllInterrupts() DisableAllInterrupts()
#endif
#if defined(osEnableGlobalKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_EnableAllInterrupts() osEnableGlobalKM()
#else
# define Rte_EnableAllInterrupts() EnableAllInterrupts()
#endif
#if defined(osDisableLevelKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_DisableOSInterrupts() osDisableLevelKM()
#else
# define Rte_DisableOSInterrupts() SuspendOSInterrupts()
#endif
#if defined(osEnableLevelKM) && !defined(RTE_DISABLE_ENHANCED_INTERRUPT_LOCK_API)
# define Rte_EnableOSInterrupts() osEnableLevelKM()
#else
# define Rte_EnableOSInterrupts() ResumeOSInterrupts()
#endif
[!ENDMACRO!][!//

[!MACRO "ComProxy"!][!//
[!IF "has_com='true'"!][!//
#define RTE_COM_SENDSIGNALPROXY_NOCHANGE   (0U)
#define RTE_COM_SENDSIGNALPROXY_SEND       (1U)
#define RTE_COM_SENDSIGNALPROXY_INVALIDATE (2U)
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "RuntimePrototypes"!][!//
[!IF "$hasMemory>0 or count(swc_components/*/mode_points/*[kind='SWITCH' and has_state_machine='true'])>0"!][!//
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"
[!IF "$hasMemory>0"!][!//
FUNC(void, RTE_CODE) Rte_MemClr(P2VAR(void, AUTOMATIC, RTE_VAR_NOINIT) ptr, uint32_least num);
FUNC(void, RTE_CODE) Rte_MemCpy(P2VAR(void, AUTOMATIC, RTE_APPL_VAR) destination, P2CONST(void, AUTOMATIC, RTE_APPL_DATA) source, uint32_least num);
FUNC(void, RTE_CODE) Rte_MemCpy32(P2VAR(void, AUTOMATIC, RTE_APPL_VAR) destination, P2CONST(void, AUTOMATIC, RTE_APPL_DATA) source, uint32_least num);
[!ENDIF!][!//
[!LOOP "swc_components/*/mode_points/*[kind='SWITCH' and has_state_machine='true']"!][!//
FUNC(uint8, RTE_CODE) Rte_GetInternalModeIndex_[!"swc_type_name"!]_[!"mode_decl_group_name"!]([!"mode_c_type"!] mode);
[!ENDLOOP!][!//
#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!ENDMACRO!][!//

[!/* Public mode values need not be contiguous or sorted like the internal index. */!][!//
[!MACRO "ModeIndices"!][!//
[!LOOP "swc_components/*/mode_points/*[kind='SWITCH' and has_state_machine='true']"!][!//
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_GetInternalModeIndex_[!"swc_type_name"!]_[!"mode_decl_group_name"!]([!"mode_c_type"!] mode)
{
  uint8 ret;
[!LOOP "mode_values/*"!][!//
[!VAR "valueName" = "item0"!][!//
[!VAR "index" = "0"!][!//
[!LOOP "node:order(../*,'item0')"!][!//
[!IF "item0=$valueName"!][!BREAK!][!ENDIF!][!//
[!VAR "index" = "$index+1"!][!//
[!ENDLOOP!][!//
  [!IF "node:index(.)>0"!]else [!ENDIF!]if (mode == [!"item1"!]U)
  {
    ret = [!"num:i($index)"!]U;
  }
[!ENDLOOP!][!//
  else
  {
    ret = [!"num:i(count(mode_values/*))"!]U;
  }
  return ret;
}
#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "TickValue", "unit"="", "scale"=""!][!NOCODE!][!//
[!VAR "counter" = "../../counter_name"!][!//
[!VAR "seconds" = "as:modconf('Os')/OsCounter/*[as:name(.)=$counter]/OsSecondsPerTick"!][!//
[!IF "not($seconds>0)"!][!ERROR!]Missing positive OsSecondsPerTick for [!"$counter"!].[!ENDERROR!][!ENDIF!]
[!VAR "ticks" = "num:i(round(num:f(.) div ($seconds * $scale)))"!][!//
[!ENDNOCODE!][!//
#define RTE_CONST_[!"$unit"!]_[!"$counter"!]_[!"."!]U ([!"$ticks"!]UL)
[!ENDMACRO!][!//

[!MACRO "CounterMacros"!][!//
[!LOOP "counter_tick_macros/*"!][!//
[!VAR "counter" = "counter_name"!][!//
[!LOOP "text:split('USEC:US MSEC:MS SEC:SEC',' ')"!][!//
[!VAR "osTicks" = "concat('OS_',substring-after(.,':'),'2TICKS_',$counter)"!][!//
[!VAR "unitName" = "concat(substring-before(.,':'),'_',$counter)"!][!//
#if defined [!"$osTicks"!]
# define RTE_[!"$unitName"!] [!"$osTicks"!]
#else
# define RTE_[!"$unitName"!](val) ((TickType)RTE_CONST_[!"$unitName"!]_##val)
#endif
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!/* Order tick constants by the decimal text of their macro suffix. */!][!//
[!VAR "lastValue" = "'-'"!][!//
[!LOOP "text:order(counter_tick_macros/*/msec_values/*)"!][!//
[!VAR "value" = "."!][!//
[!IF "$value!=$lastValue"!][!//
[!LOOP "as:modconf('RteModel')/counter_tick_macros/*/msec_values/*[.=$value]"!][!//
[!CALL "TickValue", "unit"="'MSEC'", "scale"="1000"!][!//
[!ENDLOOP!][!//
[!VAR "lastValue" = "$value"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "lastValue" = "'-'"!][!//
[!LOOP "text:order(counter_tick_macros/*/sec_values/*)"!][!//
[!VAR "value" = "."!][!//
[!IF "$value!=$lastValue"!][!//
[!LOOP "as:modconf('RteModel')/counter_tick_macros/*/sec_values/*[.=$value]"!][!//
[!CALL "TickValue", "unit"="'SEC'", "scale"="1"!][!//
[!ENDLOOP!][!//
[!VAR "lastValue" = "$value"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "lastValue" = "'-'"!][!//
[!LOOP "text:order(counter_tick_macros/*/usec_values/*)"!][!//
[!VAR "value" = "."!][!//
[!IF "$value!=$lastValue"!][!//
[!LOOP "as:modconf('RteModel')/counter_tick_macros/*/usec_values/*[.=$value]"!][!//
[!CALL "TickValue", "unit"="'USEC'", "scale"="1000000"!][!//
[!ENDLOOP!][!//
[!VAR "lastValue" = "$value"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
#define RTE_TASK_TIMEOUT_EVENT_MASK   ((EventMaskType)0x01)
#define RTE_TASK_WAITPOINT_EVENT_MASK ((EventMaskType)0x02)
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
