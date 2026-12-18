[!NOCODE!][!//
[!/* OsAbstractLinker and OsLinkerHighTec use byte alignment values
     published by the selected derivative. A zero omits the leading ALIGN. */!]
[!SELECT "as:modconf('Os')/OsPublishedInformation/OsDerivativeInformation/*[1]"!][!//
[!VAR "mpAlign" = "num:i(OsMpuAlignment)"!][!//
[!VAR "intAlign" = "num:i(OsInterruptVectorTableAlignment)"!][!//
[!VAR "excAlign" = "num:i(OsExceptionVectorTableAlignment)"!][!//
[!ENDSELECT!][!//

[!MACRO "LinkSection", "label"="", "alignment"="", "keep"=""!][!//
[!IF "$alignment>0"!][!//
. = ALIGN([!"$alignment"!]);
[!ENDIF!][!//
_OS_[!"$label"!]_START = ABSOLUTE(.);
[!IF "$keep='true'"!][!//
KEEP(*(*.OS_[!"$label"!]))
[!ELSE!][!//
*(*.OS_[!"$label"!])
[!ENDIF!][!//
[!IF "$mpAlign>0"!][!//
. = ALIGN([!"$mpAlign"!]);
[!ENDIF!][!//
_OS_[!"$label"!]_END = ABSOLUTE(. - 1);
_OS_[!"$label"!]_LIMIT = ABSOLUTE(.);
[!ENDMACRO!][!//

[!MACRO "LinkNormal", "symbol"=""!][!//
[!CALL "LinkSection", "label"="$symbol", "alignment"="$mpAlign", "keep"="'false'"!][!//
[!ENDMACRO!][!//

[!MACRO "LinkUndef", "keys"=""!][!//
[!LOOP "text:split($keys,' ')"!][!//
#ifdef OS_LINK_[!"."!]
# undef OS_LINK_[!"."!]
#endif
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "LinkVariants", "base"="", "ranges"="", "initials"=""!][!//
[!LOOP "text:split($ranges,' ')"!][!//
[!VAR "range" = "concat($base,'_',.)"!][!//
[!CALL "LinkUndef", "keys"="$range"!][!//
[!LOOP "text:split('CACHE NOCACHE',' ')"!][!//
[!VAR "cache" = "concat($range,'_',.)"!][!//
[!CALL "LinkUndef", "keys"="$cache"!][!//
[!LOOP "text:split($initials,' ')"!][!//
[!CALL "LinkUndef", "keys"="concat($cache,'_',.)"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "VarSuffix", "distance"="", "caching"="", "init"=""!][!NOCODE!][!//
[!VAR "suffix" = "'VAR'"!][!//
[!IF "$distance='NEAR'"!][!VAR "suffix" = "concat($suffix,'_FAST')"!][!ENDIF!][!//
[!IF "$caching='NOCACHE'"!][!VAR "suffix" = "concat($suffix,'_NOCACHE')"!][!ENDIF!][!//
[!IF "$init!='INIT'"!][!VAR "suffix" = "concat($suffix,'_',$init)"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
