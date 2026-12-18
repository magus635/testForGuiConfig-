[!NOCODE!][!//
[!MACRO "ContextRam", "external"=""!][!//
[!LOOP "text:split($systemHooks,' ')"!][!//
[!"$external"!]VAR(Os_Hal_ContextType, OS_VAR_NOINIT) OsCfg_Hal_Context_[!"."!]_[!"$core"!]_Dyn;
[!ENDLOOP!][!//
[!VAR "depth" = "substring-before(substring-after($depths,concat('|',$core,':')),'|')"!][!//
[!FOR "i"="1" TO "$depth"!][!//
[!"$external"!]VAR(Os_Hal_ContextType, OS_VAR_NOINIT) OsCfg_Hal_Context_[!"$core"!]_Isr_Level[!"$i"!]_Dyn;
[!ENDFOR!][!//
[!LOOP "node:order(as:modconf('Os')/OsTask/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!"$external"!]VAR(Os_Hal_ContextType, OS_VAR_NOINIT) OsCfg_Hal_Context_[!"as:name(.)"!]_Dyn;
[!ENDIF!][!//
[!ENDLOOP!][!//
[!"$external"!]VAR(Os_ExceptionContextType, OS_VAR_NOINIT) OsCfg_Hal_Context_[!"$core"!]_ExceptionContext;
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
