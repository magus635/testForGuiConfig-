[!INCLUDE "Os_Common.m"!][!//
#include "Os_Cfg.h"
#if defined(OS_CFG_COMPILER_IAR)
# include "Os_Hal_Entry_IAR.inc"
#elif defined(OS_CFG_COMPILER_ARM6) || defined(OS_CFG_COMPILER_ARM)
# include "Os_Hal_Entry_ARM6.inc"
#else
# include "Os_Hal_Entry.inc"
#endif

  OS_HAL_ASM_ARM_CODE
  OS_HAL_ASM_CODE_SECTION(OS_CODE)
  OS_HAL_ASM_IMPORT(Os_Hal_IrqHandler2)
  OS_HAL_ASM_EXPORT(Os_Hal_IrqHandler1)
  OS_HAL_ASM_FUNCTION_BEGIN(Os_Hal_IrqHandler1)
  Os_Hal_IsrEntry_Interrupt_Gic[!IF "contains($derivative,'ASIMD')"!]_ASIMD[!ENDIF!] Os_Hal_IrqHandler2
  OS_HAL_ASM_FUNCTION_END(Os_Hal_IrqHandler1)

[!VAR "imports" = "'|'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!VAR "reset" = "OsCoreEntrySymbol"!][!//
[!IF "string-length($reset)=0"!][!VAR "reset" = "node:ref(OsCorePhysicalCoreRef)/OsPhysicalCoreDefaultEntrySymbol"!][!ENDIF!][!//
[!IF "not(contains($imports,concat('|',$reset,'|')))"!][!//
  OS_HAL_ASM_IMPORT([!"$reset"!])
[!VAR "imports" = "concat($imports,$reset,'|')"!][!//
[!ENDIF!][!//
  OS_HAL_ASM_CODE_SECTION(OS_EXCVEC_[!"$tag"!]_CODE)
  OS_HAL_ASM_EXPORT(OsCfg_Hal_Core_[!"$core"!]_ExceptionTable)
  OS_HAL_ASM_DEFINE_LABEL(OsCfg_Hal_Core_[!"$core"!]_ExceptionTable)
[!FOR "idx"="0" TO "7"!][!//
  ldr pc,[pc,#0x18]
[!ENDFOR!][!//

[!VAR "idx" = "0"!][!//
[!VAR "functions" = "concat($reset,' Os_Hal_UndefinedInstructionExceptionEntry Os_Hal_UnhandledSysCallExceptionEntry Os_Hal_PrefetchAbortExceptionEntry Os_Hal_DataAbortExceptionEntry Os_Hal_UnhandledExceptionEntry Os_Hal_IrqHandler1 Os_Hal_UnhandledExceptionEntry')"!][!//
[!LOOP "text:split($functions,' ')"!][!//
  OS_HAL_ASM_DEFINE_LABEL(Os_Hal_Core_[!"$cid"!]_Exception_[!"num:i($idx)"!]_Address)
  OS_HAL_ASM_DEFINE_WORD([!"."!])
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//

[!ENDLOOP!][!//
  OS_HAL_ASM_MODULE_END
