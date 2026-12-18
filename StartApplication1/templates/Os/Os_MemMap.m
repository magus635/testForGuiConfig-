[!/* The OS driver forwards its public include to Os_MemMapInt.h. */!][!//
# ifdef OS_STATIC_CODE_ANALYSIS
#  ifdef MEMMAP_ERROR
#   undef MEMMAP_ERROR
#  endif
# else
#  include "Os_MemMapInt.h"
# endif
