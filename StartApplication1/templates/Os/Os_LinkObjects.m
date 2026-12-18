[!NOCODE!][!//
[!/* OsLinkCoreExtJet emits constants and variables in the same object order.
     Object labels retain case. OS_LINK conditions use uppercase names. */!]
[!MACRO "LinkObjectConstants"!][!//
[!LOOP "text:split($objects,' ')"!][!//
[!VAR "objType" = "text:split(.,'|')[1]"!][!//
[!VAR "objName" = "text:split(.,'|')[2]"!][!//
[!VAR "key" = "concat('CONST_',$objType,'_',text:toupper($objName))"!][!//
[!LOOP "text:split('FAR NEAR INIT',' ')"!][!//
#if defined ( OS_LINK_CONST ) || defined ( OS_LINK_CONST_[!"$objType"!] ) || defined ( OS_LINK_[!"$key"!] ) || defined ( OS_LINK_[!"$key"!]_[!"."!] )
[!IF ".='FAR'"!][!//
[!CALL "LinkNormal", "symbol"="concat($objName,'_CONST')"!][!//
[!ELSEIF ".='NEAR'"!][!//
[!CALL "LinkNormal", "symbol"="concat($objName,'_CONST_FAST')"!][!//
[!ENDIF!][!//
#endif
[!ENDLOOP!][!//
[!CALL "LinkUndef", "keys"="concat($key,' ',$key,'_FAR ',$key,'_NEAR ',$key,'_INIT')"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "LinkVars", "key"="", "scope"="", "objName"="", "modes"=""!][!//
[!LOOP "text:split('CACHE NOCACHE',' ')"!][!//
[!VAR "policy" = "."!][!//
[!LOOP "text:split('FAR NEAR',' ')"!][!//
[!VAR "dist" = "."!][!//
[!VAR "rangeKey" = "concat($key,'_',$dist)"!][!//
[!VAR "attrKey" = "concat($rangeKey,'_',$policy)"!][!//
[!LOOP "text:split($modes,' ')"!][!//
#if defined ( OS_LINK_VAR ) || [!IF "string-length($scope)>0"!]defined ( OS_LINK_VAR_[!"$scope"!] ) || [!ENDIF!]defined ( OS_LINK_[!"$key"!] ) || defined ( OS_LINK_[!"$rangeKey"!] ) || defined ( OS_LINK_[!"$attrKey"!] ) || defined ( OS_LINK_[!"$attrKey"!]_[!"."!] )
[!CALL "VarSuffix", "distance"="$dist", "caching"="$policy", "init"="."!][!//
[!CALL "LinkNormal", "symbol"="concat($objName,'_',$suffix)"!][!//
#endif
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "LinkObjectVariables"!][!//
[!LOOP "text:split($objects,' ')"!][!//
[!VAR "objType" = "text:split(.,'|')[1]"!][!//
[!VAR "objName" = "text:split(.,'|')[2]"!][!//
[!VAR "key" = "concat('VAR_',$objType,'_',text:toupper($objName))"!][!//
#ifdef OS_LINK_[!"$key"!]
[!IF "$mpAlign>0"!][!//
. = ALIGN([!"$mpAlign"!]);
[!ENDIF!][!//
_OS_[!"$objName"!]_VAR_ALL_START = ABSOLUTE(.);
#endif
[!CALL "LinkVars", "key"="$key", "scope"="$objType", "objName"="$objName", "modes"="'INIT NOINIT ZERO_INIT'"!][!//
#ifdef OS_LINK_[!"$key"!]
[!IF "$mpAlign>0"!][!//
. = ALIGN([!"$mpAlign"!]);
[!ENDIF!][!//
_OS_[!"$objName"!]_VAR_ALL_END = ABSOLUTE(. - 1);
_OS_[!"$objName"!]_VAR_ALL_LIMIT = ABSOLUTE(.);
# undef OS_LINK_[!"$key"!]
#endif
[!CALL "LinkVariants", "base"="$key", "ranges"="'FAR NEAR'", "initials"="'INIT NOINIT ZERO_INIT'"!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "KernelVars", "group"="", "sectionGroup"="", "policy"=""!][!//
[!LOOP "text:split('FAR NEAR',' ')"!][!//
#if defined ( OS_LINK_KERNEL_[!"$group"!] ) || defined ( OS_LINK_KERNEL_[!"$group"!]_[!"."!] )
[!CALL "VarSuffix", "distance"=".", "caching"="$policy", "init"="'NOINIT'"!][!//
[!CALL "LinkNormal", "symbol"="concat($sectionGroup,'_',$tag,'_',$suffix)"!][!//
#endif
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
