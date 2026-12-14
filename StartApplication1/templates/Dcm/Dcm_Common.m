[!NOCODE!][!//
[!/* Diag_Asr4DcmCore 22.4.0. All counts and symbol references are computed in EB. */!][!//
[!VAR "major" = "22"!][!//
[!VAR "minor" = "4"!][!//
[!VAR "patch" = "0"!][!//
[!/* GeneratorHelpers.getTicksOfTimeOrZero. Convert to integral ms before
     division to avoid rounding an exact tick down due to binary floats. */!]
[!MACRO "Ticks", "seconds"="", "roundUp"=""!][!NOCODE!][!//
[!VAR "ms" = "num:i(round(num:f($seconds)*1000))"!][!//
[!IF "$ms<0 or ($ms>0 and $ms<$taskMs and $roundUp='no')"!][!ERROR!]Time [!"$ms"!] ms is incompatible with DcmTaskTime [!"$taskMs"!] ms.[!ENDERROR!][!ENDIF!][!//
[!IF "$roundUp='yes'"!][!VAR "ticks" = "num:i(ceiling($ms div $taskMs))"!][!//
[!ELSE!][!VAR "ticks" = "num:i(floor($ms div $taskMs))"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!MACRO "DcmVersion", "part"=""!][!//
# define DCM_[!"$part"!]_MAJOR_VERSION [!"num:i($major)"!]u
# define DCM_[!"$part"!]_MINOR_VERSION [!"num:i($minor)"!]u
# define DCM_[!"$part"!]_PATCH_VERSION [!"num:i($patch)"!]u
[!ENDMACRO!][!//

[!MACRO "Prqa"!][!//
#ifdef __PRQA__
#pragma PRQA_MACRO_MESSAGES_OFF "Dcm_UtiGetReqData" 2985
#pragma PRQA_MACRO_MESSAGES_OFF "Dcm_UtiGetResData" 2985
#endif
[!ENDMACRO!][!//
[!MACRO "Switch", "feature"="", "on"=""!][!//
# define DCM_[!"$feature"!] [!IF "$on='true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!ENDMACRO!][!//

[!/* Rows are separated by a semicolon in template variables. The definition
     and extern declaration share the type and the exact same row count. */!]
[!MACRO "Table", "symbol"="", "type"="", "rows"=""!][!//
[!IF "string-length($rows)>0"!][!//
[!VAR "length" = "num:i(count(text:split($rows,';')))"!][!//
[!IF "$emit='size'"!][!//
# define DCM_CFG[!"text:toupper($symbol)"!]_SIZE [!"$length"!]u
[!ELSEIF "$emit='extern'"!][!//
extern CONST([!"$type"!], DCM_CONST) Dcm_Cfg[!"$symbol"!][[!"$length"!]];
[!ELSE!][!//
CONST([!"$type"!], DCM_CONST) Dcm_Cfg[!"$symbol"!][[!"$length"!]] =
{
[!VAR "comma" = "' '"!][!//
[!LOOP "text:split($rows,';')"!][!//
  [!"$comma"!] [!"."!]
[!VAR "comma" = "','"!][!//
[!ENDLOOP!][!//
};
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "Section", "act"="", "section"=""!][!//

#define DCM_[!"$act"!]_SEC_[!"$section"!]
#include "Dcm_MemMap.h"
[!ENDMACRO!][!//

[!/* Each distinct (session, security) bit set occupies a single state row.
     The locked state precedes all configured security levels. */!]
[!MACRO "Access", "sessionRefs"="", "securityRefs"=""!][!NOCODE!][!//
[!VAR "bits" = "0"!][!//
[!VAR "weight" = "1"!][!//
[!LOOP "node:order(as:modconf('Dcm')/DcmConfigSet/DcmDsp/DcmDspSession/DcmDspSessionRow/*,'DcmDspSessionLevel')"!][!//
[!IF "string-length($sessionRefs)=0 or contains(concat($sessionRefs,'|'),concat('/',as:name(.),'|'))"!][!//
[!VAR "bits" = "$bits+$weight"!][!//
[!ENDIF!][!//
[!VAR "weight" = "$weight*2"!][!//
[!ENDLOOP!][!//
[!IF "$bits=0"!][!ERROR!]Dcm session reference unresolved [!"$sessionRefs"!].[!ENDERROR!][!ENDIF!]
[!VAR "sMask" = "concat('0x',text:toupper(substring-after(num:inttohex($bits,num:i($sessionWidth)),'0x')),'u')"!][!//
[!VAR "mask" = "$sMask"!][!//
[!IF "$secCount>0"!][!//
[!VAR "bits" = "0"!][!//
[!IF "string-length($securityRefs)=0"!][!VAR "bits" = "1"!][!ENDIF!][!//
[!VAR "weight" = "2"!][!//
[!LOOP "node:order(as:modconf('Dcm')/DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityRow/*,'DcmDspSecurityLevel')"!][!//
[!IF "string-length($securityRefs)=0 or contains(concat($securityRefs,'|'),concat('/',as:name(.),'|'))"!][!//
[!VAR "bits" = "$bits+$weight"!][!//
[!ENDIF!][!//
[!VAR "weight" = "$weight*2"!][!//
[!ENDLOOP!][!//
[!IF "$bits=0"!][!ERROR!]Dcm security reference unresolved [!"$securityRefs"!].[!ENDERROR!][!ENDIF!]
[!VAR "mask" = "concat($mask,', 0x',text:toupper(substring-after(num:inttohex($bits,num:i($securityWidth)),'0x')),'u')"!][!//
[!ENDIF!][!//
[!VAR "key" = "concat('{ { ',$mask,' } }')"!][!//
[!VAR "preIndex" = "0"!][!//
[!LOOP "text:split($preRows,';')"!][!//
[!IF ".=$key"!][!BREAK!][!ENDIF!][!//
[!VAR "preIndex" = "$preIndex+1"!][!//
[!ENDLOOP!][!//
[!IF "not(contains($preRows,concat($key,';')))"!][!//
[!VAR "preRows" = "concat($preRows,$key,';')"!][!//
[!ENDIF!][!//
[!VAR "preIndex" = "num:i($preIndex)"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
