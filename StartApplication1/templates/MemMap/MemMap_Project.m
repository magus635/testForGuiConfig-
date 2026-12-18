[!NOCODE!][!//
[!/* Integration metadata lost when importing multiple ECUC instances into
     the same package. Only the profile differs between the two workspaces. */!]
[!VAR "extraLibraries" = "'|E2E|'"!][!//
[!VAR "cddInstances" = "''"!][!//
[!VAR "keepDefaultText" = "'MSR_CODE'"!][!//
[!VAR "legacyMcal" = "'true'"!][!//
[!/* The Motor MCAL integration lets unrecognised keywords pass through. */!][!//
[!VAR "passThroughHeaders" = "'|Dio_MemMap.h|Mcu_MemMap.h|Port_MemMap.h|Spi_MemMap.h|'"!][!//
[!VAR "mcalDrivers" = "'Adc Asi Basetimer Busprot Can Core Cpuwdt Fls Gipc Gpt Gtm Itmu Pwm Pwrc Rcc Sac Safewdt Stm Wdg'"!][!//
[!/* The original Fls constant additions were outside the legacy multi-define scan. */!][!//
[!VAR "standaloneConstants" = "'FLS_START_SEC_CONST_ASIL_D_'"!][!//
[!/* Set true to retain the original SDK exception handler's leaked START key. */!][!//
[!VAR "legacySdkException" = "'false'"!][!//
[!ENDNOCODE!][!//
