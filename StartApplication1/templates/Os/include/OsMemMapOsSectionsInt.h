[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Sections.m"!][!//
[!INCLUDE "Os_Shared.m"!][!//
[!CALL "MapCode", "symbol"="'INTVEC_CODE'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "MapCode", "symbol"="concat('INTVEC_',$tag,'_CODE')"!][!//
[!CALL "MapCode", "symbol"="concat('EXCVEC_',$tag,'_CODE')"!][!//
[!ENDLOOP!][!//

[!CALL "MapConst", "symbol"="'CONST'"!][!//
[!CALL "MapConst", "symbol"="'INTVEC_CONST'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "MapConst", "symbol"="concat($tag,'_CONST')"!][!//
[!CALL "MapConst", "symbol"="concat('INTVEC_',$tag,'_CONST')"!][!//
[!CALL "MapConst", "symbol"="concat('EXCVEC_',$tag,'_CONST')"!][!//
[!ENDLOOP!][!//

[!CALL "MapVar", "symbol"="'VAR_NOCACHE'", "base"="'VAR_NOCACHE'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "MapVar", "symbol"="concat($tag,'_VAR')", "base"="concat($tag,'_VAR')"!][!//
[!CALL "MapBss", "symbol"="concat('CORESTATUS_',$tag,'_VAR_NOCACHE_NOINIT')"!][!//
[!CALL "MapVar", "symbol"="concat($tag,'_VAR_FAST')", "base"="concat($tag,'_VAR')"!][!//
[!CALL "MapVar", "symbol"="concat($tag,'_VAR_NOCACHE')", "base"="concat($tag,'_VAR_NOCACHE')"!][!//
[!CALL "MapBss", "symbol"="concat('PUBLIC_',$tag,'_VAR_NOINIT')"!][!//
[!CALL "MapBss", "symbol"="concat('BARRIER_',$tag,'_VAR_NOCACHE_NOINIT')"!][!//
[!ENDLOOP!][!//
[!LOOP "text:order(text:split($coreShared,' '))"!][!//
[!CALL "MapBss", "symbol"="concat(.,'_VAR_NOCACHE_NOINIT')"!][!//
[!ENDLOOP!][!//
[!LOOP "text:order(text:split($appShared,' '))"!][!//
[!CALL "MapBss", "symbol"="concat(.,'_VAR_NOCACHE_NOINIT')"!][!//
[!ENDLOOP!][!//
