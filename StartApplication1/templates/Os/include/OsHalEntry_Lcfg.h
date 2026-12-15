[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Vectors.m"!][!//
#ifndef OS_HAL_ENTRY_LCFG_H
# define OS_HAL_ENTRY_LCFG_H
# include "Std_Types.h"
# include "Os_Hal_Core_Types.h"
# include "Os_Hal_Compiler.h"
[!MACRO "VectorLabels", "vec"=""!][!//
[!CALL "Section", "action"="'START'", "part"="$vec"!][!//
extern uint8 _OS_[!"$vec"!]_START[];
extern uint8 _OS_[!"$vec"!]_END[];
[!CALL "Section", "action"="'STOP'", "part"="$vec"!][!//
[!ENDMACRO!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!LOOP "text:split('Exception Vector FiqVector',' ')"!][!//
[!VAR "type" = "'Vector'"!][!VAR "count" = "$irqCount"!][!VAR "part" = "concat('INTVEC_',$tag,'_CONST_UNSPECIFIED')"!][!//
[!IF ".='Exception'"!][!VAR "part" = "concat('EXCVEC_',$tag,'_CONST_UNSPECIFIED')"!][!VAR "type" = "'Exception'"!][!VAR "count" = "8"!][!//
[!ELSEIF ".='FiqVector'"!][!VAR "count" = "32"!][!ENDIF!][!//
[!CALL "Section", "action"="'START'", "part"="$part"!][!//
extern CONST(Os_Hal_[!"$type"!]TableEntryType, OS_CONST) OsCfg_Hal_Core_[!"$core"!]_[!"."!]Table[[!"num:i($count)"!]];
[!CALL "Section", "action"="'STOP'", "part"="$part"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!CALL "VectorLabels", "vec"="'INTVEC_CODE'"!][!//
[!LOOP "$cores"!][!CALL "Core"!][!//
[!CALL "VectorLabels", "vec"="concat('EXCVEC_',$tag,'_CODE')"!][!//
[!CALL "VectorLabels", "vec"="concat('INTVEC_',$tag,'_CODE')"!][!//
[!ENDLOOP!][!//
#endif /* OS_HAL_ENTRY_LCFG_H */
