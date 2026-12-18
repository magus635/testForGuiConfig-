[!NOCODE!][!//
[!/* LLVM HighTec sections. The public section macro keeps its alignment
     suffix. Several public macros can share one linker input section. */!]
[!MACRO "MapSection", "section"="", "area"="", "label"="", "data"="", "resetData"=""!][!//
#ifdef OS_START_SEC_[!"$section"!]
# ifdef OS_MEMMAP_SECTION_OPEN
#  error A MemMap section is already open. Nesting is not supported.
# endif
# define OS_MEMMAP_SECTION_OPEN
# define OS_[!"$section"!]_OPEN
# pragma clang section [!"$area"!] = ".OS_[!"$label"!]"
[!IF "string-length($data)>0"!][!//
# pragma clang section data = ".OS_[!"$data"!]"
[!ENDIF!][!//
# undef OS_START_SEC_[!"$section"!]
# undef MEMMAP_ERROR
#endif

#ifdef OS_STOP_SEC_[!"$section"!]
# ifndef OS_MEMMAP_SECTION_OPEN
#  error No MemMap section is currently opened.
# endif
# undef OS_MEMMAP_SECTION_OPEN
# ifndef OS_[!"$section"!]_OPEN
#  error Section OS_[!"$section"!] is currently not opened and so cannot be closed.
# endif
# undef OS_[!"$section"!]_OPEN
# pragma clang section [!"$area"!] = ""
[!IF "string-length($data)>0 or $resetData='true'"!][!//
# pragma clang section data = ""
[!ENDIF!][!//
# undef OS_STOP_SEC_[!"$section"!]
# undef MEMMAP_ERROR
#endif

[!ENDMACRO!][!//

[!MACRO "MapCode", "symbol"=""!][!//
[!CALL "MapSection", "section"="$symbol", "area"="'text'", "label"="$symbol", "data"="''", "resetData"="'false'"!][!//
[!ENDMACRO!][!//

[!MACRO "MapConst", "symbol"=""!][!//
[!CALL "MapSection", "section"="concat($symbol,'_UNSPECIFIED')", "area"="'rodata'", "label"="$symbol", "data"="''", "resetData"="'false'"!][!//
[!ENDMACRO!][!//

[!MACRO "MapBss", "symbol"=""!][!//
[!CALL "MapSection", "section"="concat($symbol,'_UNSPECIFIED')", "area"="'bss'", "label"="$symbol", "data"="''", "resetData"="'false'"!][!//
[!ENDMACRO!][!//

[!MACRO "MapVar", "symbol"="", "base"=""!][!//
[!CALL "MapSection", "section"="concat($symbol,'_NOINIT_UNSPECIFIED')", "area"="'bss'", "label"="concat($base,'_NOINIT')", "data"="$base", "resetData"="'true'"!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
