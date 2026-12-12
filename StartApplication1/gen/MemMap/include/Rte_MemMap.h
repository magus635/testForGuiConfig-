/* AUTOSAR BSW Configurator generated Memory Mapping header (no include guard by design) */
#ifndef MICROSAR_DISABLE_MEMMAP
# define MEMMAP_ERROR
#if defined RTE_START_SEC_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CODE_OPEN
#  error Using RTE_STOP_SEC_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_STARTUP_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_STARTUP_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_STARTUP_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_STARTUP_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_STARTUP_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_STARTUP_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_STARTUP_CODE_OPEN
#  error Using RTE_STOP_SEC_STARTUP_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_STARTUP_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_STARTUP_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_RAM_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_RAM_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_RAM_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_RAM_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_RAM_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_RAM_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_RAM_CODE_OPEN
#  error Using RTE_STOP_SEC_RAM_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_RAM_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_RAM_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_8
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_8 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_8_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_8
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_8
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_8 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_8_OPEN
#  error Using RTE_STOP_SEC_CONST_8 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_8_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_8
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_16
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_16 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_16_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_16
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_16
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_16 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_16_OPEN
#  error Using RTE_STOP_SEC_CONST_16 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_16_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_16
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_32
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_32 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_32_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_32
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_32
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_32 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_32_OPEN
#  error Using RTE_STOP_SEC_CONST_32 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_32_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_32
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_64
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_64 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_64_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_64
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_64
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_64 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_64_OPEN
#  error Using RTE_STOP_SEC_CONST_64 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_64_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_64
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_8BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_8BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_8BIT_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_8BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_8BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_8BIT_OPEN
#  error Using RTE_STOP_SEC_CONST_8BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_8BIT_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_16BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_16BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_16BIT_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_16BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_16BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_16BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_16BIT_OPEN
#  error Using RTE_STOP_SEC_CONST_16BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_16BIT_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_16BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_32BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_32BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_32BIT_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_32BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_32BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_32BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_32BIT_OPEN
#  error Using RTE_STOP_SEC_CONST_32BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_32BIT_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_32BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_BOOLEAN
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_BOOLEAN is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_BOOLEAN_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_BOOLEAN
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_BOOLEAN is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_BOOLEAN_OPEN
#  error Using RTE_STOP_SEC_CONST_BOOLEAN is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_BOOLEAN_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_UNSPECIFIED_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef RTE_START_SEC_CONST_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_CONST_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_UNSPECIFIED_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_CONST_PBCFG
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_CONST_PBCFG is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_CONST_PBCFG_OPEN
# pragma clang section rodata = ".MSR_PBCFG_CONST"
# undef RTE_START_SEC_CONST_PBCFG
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_CONST_PBCFG
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_CONST_PBCFG is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_CONST_PBCFG_OPEN
#  error Using RTE_STOP_SEC_CONST_PBCFG is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_CONST_PBCFG_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_CONST_PBCFG
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_PBCFG
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_PBCFG is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_PBCFG_OPEN
# pragma clang section rodata = ".MSR_PBCFG_CONST"
# undef RTE_START_SEC_PBCFG
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_PBCFG
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_PBCFG is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_PBCFG_OPEN
#  error Using RTE_STOP_SEC_PBCFG is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_PBCFG_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_PBCFG
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_PBCFG_ROOT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_PBCFG_ROOT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_PBCFG_ROOT_OPEN
# pragma clang section rodata = ".MSR_PBCFG_CONST"
# undef RTE_START_SEC_PBCFG_ROOT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_PBCFG_ROOT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_PBCFG_ROOT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_PBCFG_ROOT_OPEN
#  error Using RTE_STOP_SEC_PBCFG_ROOT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_PBCFG_ROOT_OPEN
# pragma clang section rodata = ""
# undef RTE_STOP_SEC_PBCFG_ROOT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_8
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_8 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_8_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_8
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_8
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_8 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_8_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_8 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_8_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_8
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_16
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_16 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_16_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_16
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_16
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_16 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_16_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_16 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_16_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_16
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_32
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_32 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_32_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_32
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_32
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_32 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_32_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_32 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_32_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_32
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_64
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_64 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_64_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_64
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_64
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_64 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_64_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_64 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_64_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_64
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_8BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_8BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_8BIT_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_8BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_8BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_8BIT_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_8BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_8BIT_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_16BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_16BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_16BIT_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_16BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_16BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_16BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_16BIT_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_16BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_16BIT_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_16BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_32BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_32BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_32BIT_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_32BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_32BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_32BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_32BIT_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_32BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_32BIT_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_32BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_BOOLEAN
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_BOOLEAN is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_BOOLEAN_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_BOOLEAN
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_BOOLEAN is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_BOOLEAN_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_BOOLEAN is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_BOOLEAN_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOINIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOINIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOINIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOINIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_NOINIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NO_INIT_8
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NO_INIT_8 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NO_INIT_8_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NO_INIT_8
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NO_INIT_8
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_8 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NO_INIT_8_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_8 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NO_INIT_8_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NO_INIT_8
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NO_INIT_16
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NO_INIT_16 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NO_INIT_16_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NO_INIT_16
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NO_INIT_16
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_16 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NO_INIT_16_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_16 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NO_INIT_16_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NO_INIT_16
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NO_INIT_32
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NO_INIT_32 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NO_INIT_32_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NO_INIT_32
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NO_INIT_32
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_32 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NO_INIT_32_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_32 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NO_INIT_32_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NO_INIT_32
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NO_INIT_64
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NO_INIT_64 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NO_INIT_64_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NO_INIT_64
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NO_INIT_64
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_64 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NO_INIT_64_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_64 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NO_INIT_64_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NO_INIT_64
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NO_INIT_BOOLEAN
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NO_INIT_BOOLEAN is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NO_INIT_BOOLEAN_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NO_INIT_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NO_INIT_BOOLEAN
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_BOOLEAN is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NO_INIT_BOOLEAN_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_BOOLEAN is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NO_INIT_BOOLEAN_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NO_INIT_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NO_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_NO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOCACHE_NO_INIT_8
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOCACHE_NO_INIT_8 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOCACHE_NO_INIT_8_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOCACHE_NO_INIT_8
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_8
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_8 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOCACHE_NO_INIT_8_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_8 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOCACHE_NO_INIT_8_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_8
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOCACHE_NO_INIT_16
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOCACHE_NO_INIT_16 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOCACHE_NO_INIT_16_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOCACHE_NO_INIT_16
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_16
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_16 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOCACHE_NO_INIT_16_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_16 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOCACHE_NO_INIT_16_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_16
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOCACHE_NO_INIT_32
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOCACHE_NO_INIT_32 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOCACHE_NO_INIT_32_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOCACHE_NO_INIT_32
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_32
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_32 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOCACHE_NO_INIT_32_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_32 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOCACHE_NO_INIT_32_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_32
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOCACHE_NO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOCACHE_NO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOCACHE_NO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOCACHE_NO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOCACHE_NO_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOCACHE_NO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOCACHE_NO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_CLEARED_8
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_CLEARED_8 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_CLEARED_8_OPEN
# pragma clang section bss = ".MSR_VAR_CLEARED"
# undef RTE_START_SEC_VAR_CLEARED_8
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_CLEARED_8
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_8 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_CLEARED_8_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_8 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_CLEARED_8_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_CLEARED_8
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_CLEARED_16
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_CLEARED_16 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_CLEARED_16_OPEN
# pragma clang section bss = ".MSR_VAR_CLEARED"
# undef RTE_START_SEC_VAR_CLEARED_16
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_CLEARED_16
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_16 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_CLEARED_16_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_16 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_CLEARED_16_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_CLEARED_16
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_CLEARED_32
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_CLEARED_32 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_CLEARED_32_OPEN
# pragma clang section bss = ".MSR_VAR_CLEARED"
# undef RTE_START_SEC_VAR_CLEARED_32
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_CLEARED_32
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_32 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_CLEARED_32_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_32 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_CLEARED_32_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_CLEARED_32
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_CLEARED_64
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_CLEARED_64 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_CLEARED_64_OPEN
# pragma clang section bss = ".MSR_VAR_CLEARED"
# undef RTE_START_SEC_VAR_CLEARED_64
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_CLEARED_64
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_64 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_CLEARED_64_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_64 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_CLEARED_64_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_CLEARED_64
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_CLEARED_BOOLEAN
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_CLEARED_BOOLEAN is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_CLEARED_BOOLEAN_OPEN
# pragma clang section bss = ".MSR_VAR_CLEARED"
# undef RTE_START_SEC_VAR_CLEARED_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_CLEARED_BOOLEAN
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_BOOLEAN is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_CLEARED_BOOLEAN_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_BOOLEAN is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_CLEARED_BOOLEAN_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_CLEARED_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_CLEARED_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_CLEARED_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_CLEARED_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_CLEARED"
# undef RTE_START_SEC_VAR_CLEARED_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_CLEARED_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_CLEARED_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_CLEARED_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_CLEARED_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_CLEARED_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_INIT_8
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_INIT_8 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_INIT_8_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_INIT_8
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_INIT_8
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_8 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_INIT_8_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_8 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_INIT_8_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_INIT_8
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_INIT_16
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_INIT_16 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_INIT_16_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_INIT_16
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_INIT_16
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_16 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_INIT_16_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_16 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_INIT_16_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_INIT_16
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_INIT_32
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_INIT_32 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_INIT_32_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_INIT_32
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_INIT_32
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_32 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_INIT_32_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_32 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_INIT_32_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_INIT_32
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_INIT_64
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_INIT_64 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_INIT_64_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_INIT_64
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_INIT_64
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_64 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_INIT_64_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_64 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_INIT_64_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_INIT_64
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_INIT_BOOLEAN
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_INIT_BOOLEAN is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_INIT_BOOLEAN_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_INIT_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_INIT_BOOLEAN
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_BOOLEAN is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_INIT_BOOLEAN_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_BOOLEAN is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_INIT_BOOLEAN_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_INIT_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_ZERO_INIT_8
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_ZERO_INIT_8 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_ZERO_INIT_8_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_ZERO_INIT_8
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_ZERO_INIT_8
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_8 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_ZERO_INIT_8_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_8 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_ZERO_INIT_8_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_ZERO_INIT_8
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_ZERO_INIT_16
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_ZERO_INIT_16 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_ZERO_INIT_16_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_ZERO_INIT_16
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_ZERO_INIT_16
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_16 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_ZERO_INIT_16_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_16 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_ZERO_INIT_16_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_ZERO_INIT_16
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_ZERO_INIT_32
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_ZERO_INIT_32 is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_ZERO_INIT_32_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_ZERO_INIT_32
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_ZERO_INIT_32
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_32 is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_ZERO_INIT_32_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_32 is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_ZERO_INIT_32_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_ZERO_INIT_32
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_ZERO_INIT_BOOLEAN
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_ZERO_INIT_BOOLEAN is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_ZERO_INIT_BOOLEAN_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_ZERO_INIT_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_ZERO_INIT_BOOLEAN
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_BOOLEAN is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_ZERO_INIT_BOOLEAN_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_BOOLEAN is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_ZERO_INIT_BOOLEAN_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_ZERO_INIT_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_ZERO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_ZERO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_ZERO_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SAVED_ZONE0_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_SAVED_ZONE"
# undef RTE_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SAVED_ZONE0_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SAVED_ZONE0_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_APPL_DATA
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_APPL_DATA is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_APPL_DATA_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_APPL_DATA
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_APPL_DATA
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_APPL_DATA is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_APPL_DATA_OPEN
#  error Using RTE_STOP_SEC_APPL_DATA is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_APPL_DATA_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_APPL_DATA
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_ZERO_INIT_8BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_ZERO_INIT_8BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_ZERO_INIT_8BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_8BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_ZERO_INIT_8BIT_OPEN
#  error Using RTE_STOP_SEC_VAR_ZERO_INIT_8BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOCACHE_ZERO_INIT_8BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOCACHE_ZERO_INIT_8BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOCACHE_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_NOCACHE_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOCACHE_ZERO_INIT_8BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_ZERO_INIT_8BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOCACHE_ZERO_INIT_8BIT_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_ZERO_INIT_8BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOCACHE_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOCACHE_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOCACHE_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOCACHE_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOCACHE_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_NOCACHE_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOCACHE_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOCACHE_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOCACHE_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_NOCACHE_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOCACHE_NOINIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOCACHE_NOINIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOCACHE_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_NOCACHE_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOCACHE_NOINIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NOINIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOCACHE_NOINIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_NOINIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOCACHE_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOCACHE_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_NOCACHE_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT_OPEN
#  error Using RTE_STOP_SEC_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_GLOBALSHARED_NOCACHE_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_SYSTEMAPPLICATION_OSCORE0_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_SYSTEMAPPLICATION_OSCORE0_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_SYSTEMAPPLICATION_OSCORE0_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_SYSTEMAPPLICATION_OSCORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE0_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE0_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_SYSTEMAPPLICATION_OSCORE0_CODE_OPEN
#  error Using RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE0_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_SYSTEMAPPLICATION_OSCORE0_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore0_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore0_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore0_NOCACHE_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_SYSTEMAPPLICATION_OSCORE1_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_SYSTEMAPPLICATION_OSCORE1_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_SYSTEMAPPLICATION_OSCORE1_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_SYSTEMAPPLICATION_OSCORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE1_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE1_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_SYSTEMAPPLICATION_OSCORE1_CODE_OPEN
#  error Using RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE1_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_SYSTEMAPPLICATION_OSCORE1_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_SYSTEMAPPLICATION_OSCORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore1_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore1_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_8BIT
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef RTE_START_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
#  error Using RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef RTE_STOP_SEC_VAR_SystemApplication_OsCore1_NOCACHE_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_DEFAULT_INIT_TASK_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_DEFAULT_INIT_TASK_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_DEFAULT_INIT_TASK_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_DEFAULT_INIT_TASK_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_DEFAULT_INIT_TASK_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_DEFAULT_INIT_TASK_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_DEFAULT_INIT_TASK_CODE_OPEN
#  error Using RTE_STOP_SEC_DEFAULT_INIT_TASK_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_DEFAULT_INIT_TASK_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_DEFAULT_INIT_TASK_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_DEFAULT_INIT_TASK_CORE1_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_DEFAULT_INIT_TASK_CORE1_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_DEFAULT_INIT_TASK_CORE1_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_DEFAULT_INIT_TASK_CORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_DEFAULT_INIT_TASK_CORE1_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_DEFAULT_INIT_TASK_CORE1_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_DEFAULT_INIT_TASK_CORE1_CODE_OPEN
#  error Using RTE_STOP_SEC_DEFAULT_INIT_TASK_CORE1_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_DEFAULT_INIT_TASK_CORE1_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_DEFAULT_INIT_TASK_CORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE_OPEN
#  error Using RTE_STOP_SEC_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_DEFAULT_INIT_TASK_CORE1_TRUSTED_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_DEFAULT_INIT_TASK_TRUSTED_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_DEFAULT_INIT_TASK_TRUSTED_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_DEFAULT_INIT_TASK_TRUSTED_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_DEFAULT_INIT_TASK_TRUSTED_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_DEFAULT_INIT_TASK_TRUSTED_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_DEFAULT_INIT_TASK_TRUSTED_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_DEFAULT_INIT_TASK_TRUSTED_CODE_OPEN
#  error Using RTE_STOP_SEC_DEFAULT_INIT_TASK_TRUSTED_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_DEFAULT_INIT_TASK_TRUSTED_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_DEFAULT_INIT_TASK_TRUSTED_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_IDLETASK_OSCORE0_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_IDLETASK_OSCORE0_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_IDLETASK_OSCORE0_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_IDLETASK_OSCORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_IDLETASK_OSCORE0_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_IDLETASK_OSCORE0_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_IDLETASK_OSCORE0_CODE_OPEN
#  error Using RTE_STOP_SEC_IDLETASK_OSCORE0_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_IDLETASK_OSCORE0_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_IDLETASK_OSCORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_IDLETASK_OSCORE1_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_IDLETASK_OSCORE1_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_IDLETASK_OSCORE1_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_IDLETASK_OSCORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_IDLETASK_OSCORE1_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_IDLETASK_OSCORE1_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_IDLETASK_OSCORE1_CODE_OPEN
#  error Using RTE_STOP_SEC_IDLETASK_OSCORE1_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_IDLETASK_OSCORE1_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_IDLETASK_OSCORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OSTASK_1000MS_CORE0_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OSTASK_1000MS_CORE0_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OSTASK_1000MS_CORE0_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OSTASK_1000MS_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OSTASK_1000MS_CORE0_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OSTASK_1000MS_CORE0_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OSTASK_1000MS_CORE0_CODE_OPEN
#  error Using RTE_STOP_SEC_OSTASK_1000MS_CORE0_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OSTASK_1000MS_CORE0_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OSTASK_1000MS_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OSTASK_100MS_CORE0_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OSTASK_100MS_CORE0_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OSTASK_100MS_CORE0_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OSTASK_100MS_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OSTASK_100MS_CORE0_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OSTASK_100MS_CORE0_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OSTASK_100MS_CORE0_CODE_OPEN
#  error Using RTE_STOP_SEC_OSTASK_100MS_CORE0_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OSTASK_100MS_CORE0_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OSTASK_100MS_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OSTASK_10MS_CORE0_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OSTASK_10MS_CORE0_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OSTASK_10MS_CORE0_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OSTASK_10MS_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OSTASK_10MS_CORE0_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OSTASK_10MS_CORE0_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OSTASK_10MS_CORE0_CODE_OPEN
#  error Using RTE_STOP_SEC_OSTASK_10MS_CORE0_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OSTASK_10MS_CORE0_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OSTASK_10MS_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OSTASK_10MS_CORE1_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OSTASK_10MS_CORE1_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OSTASK_10MS_CORE1_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OSTASK_10MS_CORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OSTASK_10MS_CORE1_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OSTASK_10MS_CORE1_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OSTASK_10MS_CORE1_CODE_OPEN
#  error Using RTE_STOP_SEC_OSTASK_10MS_CORE1_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OSTASK_10MS_CORE1_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OSTASK_10MS_CORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OSTASK_5MS_CORE0_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OSTASK_5MS_CORE0_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OSTASK_5MS_CORE0_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OSTASK_5MS_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OSTASK_5MS_CORE0_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OSTASK_5MS_CORE0_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OSTASK_5MS_CORE0_CODE_OPEN
#  error Using RTE_STOP_SEC_OSTASK_5MS_CORE0_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OSTASK_5MS_CORE0_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OSTASK_5MS_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OSTASK_APPLICATIONINIT_CORE0_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OSTASK_APPLICATIONINIT_CORE0_CODE_OPEN
#  error Using RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OSTASK_APPLICATIONINIT_CORE0_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE0_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OSTASK_APPLICATIONINIT_CORE1_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OSTASK_APPLICATIONINIT_CORE1_CODE_OPEN
#  error Using RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OSTASK_APPLICATIONINIT_CORE1_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OSTASK_APPLICATIONINIT_CORE1_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_ASWTESTAPPLICATION_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_ASWTESTAPPLICATION_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_ASWTESTAPPLICATION_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_ASWTESTAPPLICATION_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_ASWTESTAPPLICATION_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_ASWTESTAPPLICATION_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_ASWTESTAPPLICATION_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_ASWTESTAPPLICATION_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_ASWTESTAPPLICATION_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_ASWTESTAPPLICATION_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_ASW_USERTEST_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_ASW_USERTEST_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_ASW_USERTEST_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_ASW_USERTEST_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_ASW_USERTEST_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_ASW_USERTEST_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_ASW_USERTEST_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_ASW_USERTEST_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_ASW_USERTEST_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_ASW_USERTEST_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_ASW_USERTESTCORE1_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_ASW_USERTESTCORE1_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_ASW_USERTESTCORE1_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_ASW_USERTESTCORE1_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_ASW_USERTESTCORE1_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_ASW_USERTESTCORE1_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_ASW_USERTESTCORE1_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_ASW_USERTESTCORE1_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_ASW_USERTESTCORE1_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_ASW_USERTESTCORE1_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_BSWM_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_BSWM_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_BSWM_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_BSWM_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_BSWM_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_BSWM_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_BSWM_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_BSWM_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_BSWM_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_BSWM_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_COMM_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_COMM_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_COMM_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_COMM_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_COMM_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_COMM_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_COMM_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_COMM_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_COMM_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_COMM_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_DCM_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_DCM_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_DCM_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_DCM_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_DCM_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_DCM_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_DCM_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_DCM_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_DCM_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_DCM_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_DEMMASTER_INVALID_OSAPPLICATION_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_DEMSATELLITE_INVALID_OSAPPLICATION_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_DET_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_DET_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_DET_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_DET_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_DET_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_DET_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_DET_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_DET_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_DET_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_DET_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_ECUM_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_ECUM_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_ECUM_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_ECUM_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_ECUM_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_ECUM_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_ECUM_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_ECUM_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_ECUM_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_ECUM_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_INVERTER_ASW_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_INVERTER_ASW_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_INVERTER_ASW_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_INVERTER_ASW_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_INVERTER_ASW_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_INVERTER_ASW_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_INVERTER_ASW_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_INVERTER_ASW_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_INVERTER_ASW_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_INVERTER_ASW_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_INVERTER_BSW_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_INVERTER_BSW_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_INVERTER_BSW_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_INVERTER_BSW_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_INVERTER_BSW_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_INVERTER_BSW_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_INVERTER_BSW_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_INVERTER_BSW_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_INVERTER_BSW_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_INVERTER_BSW_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_MCUCOMPLEXDRVCOMPONENT_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_MCUCOMPLEXDRVCOMPONENT_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_MCUCOMPLEXDRVCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_MCUCOMPLEXDRVCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_MCUCOMPLEXDRVCOMPONENT_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_MCUCOMPLEXDRVCOMPONENT_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_MCUCOMPLEXDRVCOMPONENT_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_MCUCOMPLEXDRVCOMPONENT_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_MCUCOMPLEXDRVCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_MCUCOMPLEXDRVCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_MCUFAULTDETECTIONCOMPONENT_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_MCUFAULTDETECTIONCOMPONENT_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_MCUFAULTDETECTIONCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_MCUFAULTDETECTIONCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_MCUFAULTDETECTIONCOMPONENT_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_MCUFAULTDETECTIONCOMPONENT_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_MCUFAULTDETECTIONCOMPONENT_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_MCUFAULTDETECTIONCOMPONENT_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_MCUFAULTDETECTIONCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_MCUFAULTDETECTIONCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_MCUFSMCOMPONENT_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_MCUFSMCOMPONENT_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_MCUFSMCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_MCUFSMCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_MCUFSMCOMPONENT_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_MCUFSMCOMPONENT_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_MCUFSMCOMPONENT_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_MCUFSMCOMPONENT_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_MCUFSMCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_MCUFSMCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_MCUIOCCORE0COMPONENT_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_MCUIOCCORE0COMPONENT_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_MCUIOCCORE0COMPONENT_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_MCUIOCCORE0COMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_MCUIOCCORE0COMPONENT_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_MCUIOCCORE0COMPONENT_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_MCUIOCCORE0COMPONENT_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_MCUIOCCORE0COMPONENT_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_MCUIOCCORE0COMPONENT_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_MCUIOCCORE0COMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_MCUIOCCORE1COMPONENT_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_MCUIOCCORE1COMPONENT_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_MCUIOCCORE1COMPONENT_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_MCUIOCCORE1COMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_MCUIOCCORE1COMPONENT_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_MCUIOCCORE1COMPONENT_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_MCUIOCCORE1COMPONENT_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_MCUIOCCORE1COMPONENT_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_MCUIOCCORE1COMPONENT_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_MCUIOCCORE1COMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_MCUOPTCAPABILITYCOMPONENT_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_MCUOPTCAPABILITYCOMPONENT_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_MCUOPTCAPABILITYCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_MCUOPTCAPABILITYCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_MCUOPTCAPABILITYCOMPONENT_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_MCUOPTCAPABILITYCOMPONENT_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_MCUOPTCAPABILITYCOMPONENT_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_MCUOPTCAPABILITYCOMPONENT_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_MCUOPTCAPABILITYCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_MCUOPTCAPABILITYCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_MCUSAFETYCHECKCOMPONENT_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_MCUSAFETYCHECKCOMPONENT_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_MCUSAFETYCHECKCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_MCUSAFETYCHECKCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_MCUSAFETYCHECKCOMPONENT_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_MCUSAFETYCHECKCOMPONENT_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_MCUSAFETYCHECKCOMPONENT_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_MCUSAFETYCHECKCOMPONENT_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_MCUSAFETYCHECKCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_MCUSAFETYCHECKCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_MCUSAMPLEPROCESSINGCOMPONENT_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OS_OSCORE0_SWC_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OS_OSCORE0_SWC_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OS_OSCORE0_SWC_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OS_OSCORE0_SWC_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OS_OSCORE0_SWC_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OS_OSCORE0_SWC_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OS_OSCORE0_SWC_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_OS_OSCORE0_SWC_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OS_OSCORE0_SWC_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OS_OSCORE0_SWC_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_OS_OSCORE1_SWC_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_OS_OSCORE1_SWC_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_OS_OSCORE1_SWC_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_OS_OSCORE1_SWC_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_OS_OSCORE1_SWC_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_OS_OSCORE1_SWC_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_OS_OSCORE1_SWC_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_OS_OSCORE1_SWC_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_OS_OSCORE1_SWC_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_OS_OSCORE1_SWC_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_STARTAPPLICATION_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_STARTAPPLICATION_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_STARTAPPLICATION_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_STARTAPPLICATION_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_STARTAPPLICATION_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_STARTAPPLICATION_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_STARTAPPLICATION_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_STARTAPPLICATION_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_STARTAPPLICATION_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_STARTAPPLICATION_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_START_SEC_STARTAPPLICATIONETH_APPL_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using RTE_START_SEC_STARTAPPLICATIONETH_APPL_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define RTE_STARTAPPLICATIONETH_APPL_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef RTE_START_SEC_STARTAPPLICATIONETH_APPL_CODE
# undef MEMMAP_ERROR
#elif defined RTE_STOP_SEC_STARTAPPLICATIONETH_APPL_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using RTE_STOP_SEC_STARTAPPLICATIONETH_APPL_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef RTE_STARTAPPLICATIONETH_APPL_CODE_OPEN
#  error Using RTE_STOP_SEC_STARTAPPLICATIONETH_APPL_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef RTE_STARTAPPLICATIONETH_APPL_CODE_OPEN
# pragma clang section text = ""
# undef RTE_STOP_SEC_STARTAPPLICATIONETH_APPL_CODE
# undef MEMMAP_ERROR
#elif defined Rte_START_SEC_CODE
# ifdef MEMMAP_SECTION_OPEN
#  error Using Rte_START_SEC_CODE is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define Rte_CODE_OPEN
# pragma clang section text = ".MSR_CODE"
# undef Rte_START_SEC_CODE
# undef MEMMAP_ERROR
#elif defined Rte_STOP_SEC_CODE
# ifndef MEMMAP_SECTION_OPEN
#  error Using Rte_STOP_SEC_CODE is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef Rte_CODE_OPEN
#  error Using Rte_STOP_SEC_CODE is not possible as the corresponding memory section has not been opened.
# endif
# undef Rte_CODE_OPEN
# pragma clang section text = ""
# undef Rte_STOP_SEC_CODE
# undef MEMMAP_ERROR
#elif defined Rte_START_SEC_CONST_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using Rte_START_SEC_CONST_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define Rte_CONST_UNSPECIFIED_OPEN
# pragma clang section rodata = ".MSR_CONST"
# undef Rte_START_SEC_CONST_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined Rte_STOP_SEC_CONST_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using Rte_STOP_SEC_CONST_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef Rte_CONST_UNSPECIFIED_OPEN
#  error Using Rte_STOP_SEC_CONST_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef Rte_CONST_UNSPECIFIED_OPEN
# pragma clang section rodata = ""
# undef Rte_STOP_SEC_CONST_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined Rte_START_SEC_VAR_NOINIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using Rte_START_SEC_VAR_NOINIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define Rte_VAR_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_NOINIT"
# undef Rte_START_SEC_VAR_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined Rte_STOP_SEC_VAR_NOINIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using Rte_STOP_SEC_VAR_NOINIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef Rte_VAR_NOINIT_UNSPECIFIED_OPEN
#  error Using Rte_STOP_SEC_VAR_NOINIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef Rte_VAR_NOINIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef Rte_STOP_SEC_VAR_NOINIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined Rte_START_SEC_VAR_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using Rte_START_SEC_VAR_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define Rte_VAR_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ".MSR_VAR_INIT"
# undef Rte_START_SEC_VAR_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined Rte_STOP_SEC_VAR_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using Rte_STOP_SEC_VAR_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef Rte_VAR_INIT_UNSPECIFIED_OPEN
#  error Using Rte_STOP_SEC_VAR_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef Rte_VAR_INIT_UNSPECIFIED_OPEN
# pragma clang section data = ""
# undef Rte_STOP_SEC_VAR_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined Rte_START_SEC_VAR_ZERO_INIT_UNSPECIFIED
# ifdef MEMMAP_SECTION_OPEN
#  error Using Rte_START_SEC_VAR_ZERO_INIT_UNSPECIFIED is not possible as a memory section has already been opened.
# endif
# define MEMMAP_SECTION_OPEN
# define Rte_VAR_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ".MSR_VAR_ZERO_INIT"
# undef Rte_START_SEC_VAR_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined Rte_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED
# ifndef MEMMAP_SECTION_OPEN
#  error Using Rte_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED is not possible as no memory section has been opened.
# endif
# undef MEMMAP_SECTION_OPEN
# ifndef Rte_VAR_ZERO_INIT_UNSPECIFIED_OPEN
#  error Using Rte_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED is not possible as the corresponding memory section has not been opened.
# endif
# undef Rte_VAR_ZERO_INIT_UNSPECIFIED_OPEN
# pragma clang section bss = ""
# undef Rte_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED
# undef MEMMAP_ERROR
#endif /* section match */
#ifdef MEMMAP_ERROR
# error "Error in Rte_MemMap.h: MemMap section not mapped"
#endif
#endif /* MICROSAR_DISABLE_MEMMAP */
