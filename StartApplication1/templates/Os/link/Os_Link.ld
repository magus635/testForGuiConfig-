[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
[!INCLUDE "Os_Linker.m"!][!//
[!INCLUDE "Os_Shared.m"!][!//
#if defined ( OS_LINK_CODE )
[!CALL "LinkNormal", "symbol"="'CODE'"!][!//
#endif
#if defined ( OS_LINK_INTVEC_CODE )
[!CALL "LinkSection", "label"="'INTVEC_CODE'", "alignment"="$intAlign", "keep"="'true'"!][!//
#endif
#if defined ( OS_LINK_CALLOUT_CODE )
[!LOOP "text:order(text:split(text:toupper($systemCallouts),' '))"!][!//
[!CALL "LinkNormal", "symbol"="concat(.,'_CODE')"!][!//
[!ENDLOOP!][!//
#endif
[!CALL "LinkUndef", "keys"="'CODE INTVEC_CODE CALLOUT_CODE'"!][!//

[!LOOP "text:split('FAR NEAR',' ')"!][!//
#if defined ( OS_LINK_CONST ) || defined ( OS_LINK_CONST_GLOBALSHARED ) || defined ( OS_LINK_CONST_GLOBALSHARED_[!"."!] )
[!VAR "constName" = "'CONST'"!][!//
[!IF ".='NEAR'"!][!VAR "constName" = "'CONST_FAST'"!][!ENDIF!][!//
[!CALL "LinkNormal", "symbol"="$constName"!][!//
[!CALL "LinkNormal", "symbol"="concat('GLOBALSHARED_',$constName)"!][!//
#endif
[!ENDLOOP!][!//
[!/* OsLinkerHighTec has no separate load label for these init constants. */!][!//
[!LOOP "text:split('NEAR FAR',' ')"!][!//
[!VAR "range" = "concat('OS_LINK_CONST_GLOBALSHARED_',.)"!][!//
[!LOOP "text:split('INIT ZERO_INIT',' ')"!][!//
#if defined ( OS_LINK_CONST ) || defined ( OS_LINK_CONST_GLOBALSHARED ) || defined ( [!"$range"!] ) || defined ( [!"$range"!]_[!"."!] )
#endif
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!LOOP "text:split('NEAR FAR',' ')"!][!//
#if defined ( OS_LINK_CONST ) || defined ( OS_LINK_CONST_[!"."!] ) || defined ( OS_LINK_CONST_[!"."!]_INIT )
#endif
[!ENDLOOP!][!//
#if defined ( OS_LINK_INTVEC_CONST )
[!CALL "LinkNormal", "symbol"="'INTVEC_CONST'"!][!//
#endif
[!CALL "LinkUndef", "keys"="'CONST CONST_GLOBALSHARED CONST_GLOBALSHARED_NEAR CONST_GLOBALSHARED_FAR CONST_GLOBALSHARED_NEAR_INIT CONST_GLOBALSHARED_FAR_INIT CONST_GLOBALSHARED_NEAR_ZERO_INIT CONST_GLOBALSHARED_FAR_ZERO_INIT CONST_NEAR_INIT CONST_FAR_INIT INTVEC_CONST'"!][!//

[!LOOP "text:split('FAR NEAR',' ')"!][!//
[!VAR "dist" = "."!][!//
[!LOOP "text:split('INIT NOINIT',' ')"!][!//
#if defined ( OS_LINK_VAR ) || defined ( OS_LINK_VAR_KERNEL ) || defined ( OS_LINK_VAR_KERNEL_[!"$dist"!] ) || defined ( OS_LINK_VAR_KERNEL_[!"$dist"!]_[!"."!] )
[!CALL "VarSuffix", "distance"="$dist", "caching"="'NOCACHE'", "init"="."!][!//
[!CALL "LinkNormal", "symbol"="$suffix"!][!//
#endif
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!CALL "LinkUndef", "keys"="'VAR_KERNEL VAR_KERNEL_FAR VAR_KERNEL_FAR_INIT VAR_KERNEL_FAR_NOINIT VAR_KERNEL_NEAR VAR_KERNEL_NEAR_INIT VAR_KERNEL_NEAR_NOINIT'"!][!//

[!LOOP "text:split('FAR NEAR',' ')"!][!//
[!VAR "dist" = "."!][!//
[!VAR "range" = "concat('OS_LINK_VAR_GLOBALSHARED_',$dist)"!][!//
[!LOOP "text:split('INIT NOINIT ZERO_INIT',' ')"!][!//
[!VAR "initMode" = "."!][!//
[!LOOP "text:split('CACHE NOCACHE',' ')"!][!//
[!VAR "variant" = "concat($range,'_',.)"!][!//
#if defined ( OS_LINK_VAR ) || defined ( OS_LINK_VAR_GLOBALSHARED ) || defined ( [!"$range"!] ) || defined ( [!"$variant"!] ) || defined ( [!"$variant"!]_[!"$initMode"!] )
[!CALL "VarSuffix", "distance"="$dist", "caching"=".", "init"="$initMode"!][!//
[!CALL "LinkNormal", "symbol"="concat('GLOBALSHARED_',$suffix)"!][!//
#endif
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!CALL "LinkUndef", "keys"="'VAR_GLOBALSHARED'"!][!//
[!CALL "LinkVariants", "base"="'VAR_GLOBALSHARED'", "ranges"="'NEAR FAR'", "initials"="'INIT NOINIT ZERO_INIT'"!][!//

[!MACRO "SharedSections", "category"="", "groups"=""!][!//
[!LOOP "text:order(text:split($groups,' '))"!][!//
[!VAR "groupName" = "."!][!//
[!VAR "groupKey" = "concat('VAR_',$groupName)"!][!//
[!LOOP "text:split('FAR NEAR',' ')"!][!//
#if defined ( OS_LINK_VAR ) || defined ( OS_LINK_VAR_[!"$category"!] ) || defined ( OS_LINK_[!"$groupKey"!] ) || defined ( OS_LINK_[!"$groupKey"!]_[!"."!] )
[!CALL "VarSuffix", "distance"=".", "caching"="'NOCACHE'", "init"="'NOINIT'"!][!//
[!CALL "LinkNormal", "symbol"="concat($groupName,'_',$suffix)"!][!//
#endif
[!ENDLOOP!][!//
[!CALL "LinkUndef", "keys"="concat($groupKey,'_NEAR ',$groupKey,'_FAR ',$groupKey)"!][!//
[!ENDLOOP!][!//
[!CALL "LinkUndef", "keys"="concat('VAR_',$category)"!][!//
[!ENDMACRO!][!//
[!CALL "SharedSections", "category"="'CORESHARED'", "groups"="$coreShared"!][!//
[!CALL "SharedSections", "category"="'APPSHARED'", "groups"="$appShared"!][!//
[!CALL "LinkUndef", "keys"="'VAR'"!][!//
