[!NOCODE!][!//
[!/* OsHookModule.buildCoreSystemHooks uses this order within every core.
     The memory section order is independent and sorted by callout name. */!]
[!VAR "systemHooks" = "'Os_CoreInitHook '"!][!//
[!VAR "startup" = "as:modconf('Os')/OsOS/OsHooks/OsStartupHook='true'"!][!//
[!VAR "shutdown" = "as:modconf('Os')/OsOS/OsHooks/OsShutdownHook='true'"!][!//
[!VAR "protection" = "as:modconf('Os')/OsOS/OsHooks/OsProtectionHook='true'"!][!//
[!IF "$startup='true'"!][!VAR "systemHooks" = "concat($systemHooks,'StartupHook ')"!][!ENDIF!][!//
[!IF "$shutdown='true'"!][!VAR "systemHooks" = "concat($systemHooks,'ShutdownHook ')"!][!ENDIF!][!//
[!IF "$withErrorHook='true'"!][!VAR "systemHooks" = "concat($systemHooks,'ErrorHook ')"!][!ENDIF!][!//
[!IF "$protection='true'"!][!VAR "systemHooks" = "concat($systemHooks,'ProtectionHook ')"!][!ENDIF!][!//
[!VAR "hooksPerCore" = "num:i(count(text:split($systemHooks,' ')))"!][!//
[!VAR "systemCallouts" = "$systemHooks"!][!//
[!IF "as:modconf('Os')/OsOS/OsHooks/OsPanicHook='true'"!][!VAR "systemCallouts" = "concat($systemCallouts,'PanicHook ')"!][!ENDIF!][!//
[!IF "as:modconf('Os')/OsOS/OsHooks/OsPreTaskHook='true'"!][!VAR "systemCallouts" = "concat($systemCallouts,'PreTaskHook ')"!][!ENDIF!][!//
[!IF "as:modconf('Os')/OsOS/OsHooks/OsPostTaskHook='true'"!][!VAR "systemCallouts" = "concat($systemCallouts,'PostTaskHook ')"!][!ENDIF!][!//

[!MACRO "HookType"!][!NOCODE!][!//
[!VAR "hook" = "."!][!//
[!VAR "role" = "text:toupper($hook)"!][!//
[!VAR "stackRole" = "substring-before($hook,'Hook')"!][!//
[!VAR "kind" = "'StatusHook'"!][!//
[!VAR "hookCast" = "'STATUSHOOK'"!][!//
[!VAR "wrapper" = "'StatusHook'"!][!//
[!VAR "initial" = "'FALSE'"!][!//
[!VAR "ret" = "'ToCallerTask'"!][!//
[!VAR "trapFunc" = "'Os_TrapHookReturn'"!][!//
[!IF "$hook='Os_CoreInitHook'"!][!//
[!VAR "role" = "'INITHOOK'"!][!//
[!VAR "stackRole" = "'Init'"!][!//
[!VAR "kind" = "'InitHook'"!][!//
[!VAR "wrapper" = "'Os_CoreInitHook'"!][!//
[!VAR "initial" = "'TRUE'"!][!//
[!VAR "ret" = "'BeginScheduling'"!][!//
[!ELSEIF "$hook='StartupHook'"!][!//
[!VAR "kind" = "'Callback'"!][!//
[!VAR "hookCast" = "'CALLBACK'"!][!//
[!VAR "wrapper" = "'Callback'"!][!//
[!ELSEIF "$hook='ErrorHook'"!][!//
[!VAR "ret" = "'WithSchedule'"!][!//
[!ELSEIF "$hook='ProtectionHook'"!][!//
[!VAR "kind" = "'ProtectionHook'"!][!//
[!VAR "hookCast" = "'PROTECTIONHOOK'"!][!//
[!VAR "wrapper" = "'ProtectionHook'"!][!//
[!VAR "trapFunc" = "'0'"!][!//
[!ENDIF!][!//
[!VAR "fullHook" = "concat($hook,'_',$core)"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "CoreHookRefs"!][!//
[!LOOP "text:split($systemHooks,' ')"!][!//
[!CALL "HookType"!][!//
  OS_HOOK_CASTCONFIG_[!"$hookCast"!]_2_HOOK(OsCfg_Hook_[!"$fullHook"!]),
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
