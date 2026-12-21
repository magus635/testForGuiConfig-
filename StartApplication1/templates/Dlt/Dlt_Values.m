[!NOCODE!][!//
[!MACRO "Std", "value"=""!][!IF "$value='true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ENDMACRO!]
[!MACRO "Bool", "value"=""!][!IF "$value='true'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!ENDMACRO!]
[!MACRO "Hex", "v"="", "w"="2"!]0x[!"text:toupper(substring(num:inttohex(num:i($v),num:i($w)),3))"!]u[!ENDMACRO!]
[!MACRO "Type", "v"=""!][!IF "num:i($v)>65535"!]uint32[!ELSEIF "num:i($v)>255"!]uint16[!ELSE!]uint8[!ENDIF!][!ENDMACRO!]
[!MACRO "SizedHex", "v"="", "max"=""!][!IF "num:i($max)>65535"!][!CALL "Hex","v"="$v","w"="8"!][!ELSEIF "num:i($max)>255"!][!CALL "Hex","v"="$v","w"="4"!][!ELSE!][!CALL "Hex","v"="$v","w"="2"!][!ENDIF!][!ENDMACRO!][!//
[!MACRO "Class", "n"=""!][!IF "num:i($n)=0"!]ZERO[!ELSEIF "num:i($n)=1"!]ONE[!ELSE!]MANY[!ENDIF!][!ENDMACRO!]
[!MACRO "Coverage", "n"=""!][!IF "num:i($n)=0"!]ZERO[!ELSEIF "num:i($n)=$contextCount"!]ALL[!ELSE!]SOME[!ENDIF!][!ENDMACRO!]
[!MACRO "Level", "level"=""!][!NOCODE!][!//
[!IF "$level='DLT_LOG_OFF'"!][!VAR "levelIndex" = "0"!][!//
[!ELSEIF "$level='DLT_LOG_FATAL'"!][!VAR "levelIndex" = "1"!][!//
[!ELSEIF "$level='DLT_LOG_ERROR'"!][!VAR "levelIndex" = "2"!][!//
[!ELSEIF "$level='DLT_LOG_WARN'"!][!VAR "levelIndex" = "3"!][!//
[!ELSEIF "$level='DLT_LOG_INFO'"!][!VAR "levelIndex" = "4"!][!//
[!ELSEIF "$level='DLT_LOG_DEBUG'"!][!VAR "levelIndex" = "5"!][!//
[!ELSEIF "$level='DLT_LOG_VERBOSE'"!][!VAR "levelIndex" = "6"!][!//
[!ELSE!][!ERROR!]Invalid Dlt log level [!"$level"!].[!ENDERROR!][!ENDIF!]
[!ENDNOCODE!][!CALL "Hex","v"="$levelIndex","w"="2"!][!ENDMACRO!][!//
[!/* DLT codes carry four ASCII bytes in network order. Compute them
     here so the target compiler never sees a multi-character literal. */!]
[!MACRO "Id", "id"=""!][!NOCODE!][!//
[!VAR "encoded" = "'0x'"!][!//
[!IF "string-length($id)>4 or string-length($id)=0"!][!ERROR!]Invalid DLT identifier [!"$id"!].[!ENDERROR!][!ENDIF!]
[!FOR "pos" = "1" TO "4"!][!//
[!VAR "ch" = "substring($id,$pos,1)"!][!//
[!VAR "charCode" = "0"!][!//
[!IF "$pos<=string-length($id)"!][!//
[!IF "contains('0123456789',$ch)"!][!VAR "charCode" = "48+string-length(substring-before('0123456789',$ch))"!][!//
[!ELSEIF "contains('ABCDEFGHIJKLMNOPQRSTUVWXYZ',$ch)"!][!VAR "charCode" = "65+string-length(substring-before('ABCDEFGHIJKLMNOPQRSTUVWXYZ',$ch))"!][!//
[!ELSEIF "contains('abcdefghijklmnopqrstuvwxyz',$ch)"!][!VAR "charCode" = "97+string-length(substring-before('abcdefghijklmnopqrstuvwxyz',$ch))"!][!//
[!ELSEIF "contains('()*+,-./',$ch)"!][!VAR "charCode" = "40+string-length(substring-before('()*+,-./',$ch))"!][!//
[!ELSEIF "contains(':;<=>?@',$ch)"!][!VAR "charCode" = "58+string-length(substring-before(':;<=>?@',$ch))"!][!//
[!ELSEIF "contains('[]^_',$ch)"!][!VAR "charCode" = "92+string-length(substring-before('[]^_',$ch))"!][!IF "$ch='['"!][!VAR "charCode" = "91"!][!ENDIF!][!//
[!ELSEIF "contains('{|}~',$ch)"!][!VAR "charCode" = "123+string-length(substring-before('{|}~',$ch))"!][!//
[!ELSEIF "$ch=' '"!][!VAR "charCode" = "32"!][!//
[!ELSEIF "contains('#$%&',$ch)"!][!VAR "charCode" = "35+string-length(substring-before('#$%&',$ch))"!][!//
[!ELSEIF "$ch='!'"!][!VAR "charCode" = "33"!][!//
[!ELSE!][!ERROR!]Unsupported character in Dlt ID [!"$id"!].[!ENDERROR!][!ENDIF!]
[!ENDIF!][!//
[!VAR "encoded" = "concat($encoded,text:toupper(substring(num:inttohex(num:i($charCode),2),3)))"!][!//
[!ENDFOR!][!//
[!ENDNOCODE!][!"$encoded"!]u[!ENDMACRO!]
[!ENDNOCODE!][!//
