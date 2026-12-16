[!NOCODE!][!//
[!/* Local integration headers (e.g. Brs) without an ASR implementation
     preserve the configurator's pre-existing keyword family and order. */!]
[!VAR "owner" = "substring-before($FileName,'_MemMap.h')"!][!//
[!VAR "ownerUpper" = "text:toupper($owner)"!][!//
[!VAR "Records" = "''"!][!//
[!MACRO "CompanionArea", "classes"="", "sizes"="", "kind"="", "elf"=""!][!//
[!LOOP "text:split($classes,' ')"!][!//
[!VAR "class" = "."!][!//
[!LOOP "text:split($sizes,' ')"!][!//
[!VAR "section" = "$class"!][!//
[!IF ".!='-'"!][!VAR "section" = "concat($class,'_',.)"!][!ENDIF!][!//
[!VAR "entry" = "concat($stem,'_START_SEC_',$section,':',$stem,'_',$section,'_OPEN:',$kind,':',$elf,':- ')"!][!//
[!VAR "Records" = "concat($Records,$entry)"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!VAR "stem" = "$ownerUpper"!][!//
[!VAR "wide" = "'8 16 32 64 8BIT 16BIT 32BIT BOOLEAN UNSPECIFIED'"!][!//
[!VAR "normal" = "'8 16 32 64 BOOLEAN UNSPECIFIED'"!][!//
[!CALL "CompanionArea", "classes"="'CODE APPL_CODE STARTUP_CODE RAM_CODE'", "sizes"="'-'", "kind"="'text'", "elf"="'MSR_CODE'"!][!//
[!CALL "CompanionArea", "classes"="'CONST'", "sizes"="$wide", "kind"="'rodata'", "elf"="'MSR_CONST'"!][!//
[!CALL "CompanionArea", "classes"="'CONST_PBCFG PBCFG PBCFG_ROOT'", "sizes"="'-'", "kind"="'rodata'", "elf"="'MSR_PBCFG_CONST'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_NOINIT'", "sizes"="$wide", "kind"="'bss'", "elf"="'MSR_VAR_NOINIT'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_NO_INIT'", "sizes"="$normal", "kind"="'bss'", "elf"="'MSR_VAR_NOINIT'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_NOCACHE_NO_INIT'", "sizes"="'8 16 32 UNSPECIFIED'", "kind"="'bss'", "elf"="'MSR_VAR_NOINIT'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_CLEARED'", "sizes"="$normal", "kind"="'bss'", "elf"="'MSR_VAR_CLEARED'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_INIT'", "sizes"="$normal", "kind"="'data'", "elf"="'MSR_VAR_INIT'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_ZERO_INIT'", "sizes"="'8 16 32 BOOLEAN UNSPECIFIED'", "kind"="'bss'", "elf"="'MSR_VAR_ZERO_INIT'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_SAVED_ZONE0_UNSPECIFIED'", "sizes"="'-'", "kind"="'bss'", "elf"="'MSR_VAR_SAVED_ZONE'"!][!//
[!CALL "CompanionArea", "classes"="'APPL_DATA'", "sizes"="'-'", "kind"="'data'", "elf"="'MSR_VAR_INIT'"!][!//
[!IF "$owner!=$ownerUpper"!][!//
[!VAR "stem" = "$owner"!][!//
[!CALL "CompanionArea", "classes"="'CODE'", "sizes"="'-'", "kind"="'text'", "elf"="'MSR_CODE'"!][!//
[!CALL "CompanionArea", "classes"="'CONST'", "sizes"="'UNSPECIFIED'", "kind"="'rodata'", "elf"="'MSR_CONST'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_NOINIT'", "sizes"="'UNSPECIFIED'", "kind"="'bss'", "elf"="'MSR_VAR_NOINIT'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_INIT'", "sizes"="'UNSPECIFIED'", "kind"="'data'", "elf"="'MSR_VAR_INIT'"!][!//
[!CALL "CompanionArea", "classes"="'VAR_ZERO_INIT'", "sizes"="'UNSPECIFIED'", "kind"="'bss'", "elf"="'MSR_VAR_ZERO_INIT'"!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
