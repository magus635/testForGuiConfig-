[!NOCODE!][!//
[!/* RteExclusiveAreaGenerateFunction forces a function. Otherwise the
     implementation variant and EcuC library mode decide macro eligibility. */!]
[!MACRO "BswProtection"!][!//
[!VAR "eaApi" = "api_name"!][!//
[!VAR "eaExternal" = "0"!][!//
[!IF "configuration_variant='VARIANT-POST-BUILD' or configuration_variant='VARIANT-POST-BUILD-LOADABLE' or as:modconf('EcuC')/EcucGeneral/EcucBswImplementationCodeType='EcuCLibrary'"!][!//
[!VAR "eaExternal" = "1"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "EaOperation", "enter"=""!][!//
[!IF "mechanism = 'ALL_INTERRUPT_BLOCKING'"!][!IF "$enter = 'Enter'"!]Suspend[!ELSE!]Resume[!ENDIF!]AllInterrupts()[!//
[!ELSEIF "mechanism = 'OS_INTERRUPT_BLOCKING'"!][!IF "$enter = 'Enter'"!]Suspend[!ELSE!]Resume[!ENDIF!]OSInterrupts()[!//
[!ELSEIF "mechanism = 'OS_RESOURCE'"!](void)[!IF "$enter = 'Enter'"!]Get[!ELSE!]Release[!ENDIF!]Resource([!"os_resource"!])[!//
[!ELSEIF "mechanism = 'OS_SPINLOCK'"!](void)[!IF "$enter = 'Enter'"!]Get[!ELSE!]Release[!ENDIF!]Spinlock([!"os_spinlock"!])[!//
[!ELSEIF "mechanism = 'NONE' or mechanism = 'COOPERATIVE_RUNNABLE_PLACEMENT'"!]((void)0)[!//
[!ELSE!][!ERROR!]Missing implementation for [!"mechanism"!] on [!"short_name"!].[!ENDERROR!][!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "BswExclusiveFunctions", "declare"=""!][!//
[!LOOP "exclusive_areas/*[generate_function='true' or $eaExternal > 0 or mechanism='CUSTOM']"!][!//
[!IF "$declare = 'yes'"!][!//
FUNC(void, RTE_CODE) SchM_Enter_[!"$eaApi"!]_[!"short_name"!](void);
FUNC(void, RTE_CODE) SchM_Exit_[!"$eaApi"!]_[!"short_name"!](void);
[!ELSEIF "mechanism != 'CUSTOM'"!][!//
FUNC(void, RTE_CODE) SchM_Enter_[!"$eaApi"!]_[!"short_name"!](void)
{
  [!CALL "EaOperation", "enter"="'Enter'"!];
}
FUNC(void, RTE_CODE) SchM_Exit_[!"$eaApi"!]_[!"short_name"!](void)
{
  [!CALL "EaOperation", "enter"="'Exit'"!];
}
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
