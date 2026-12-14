[!NOCODE!][!//
[!MACRO "TypeDeclaration"!][!//
# define Rte_TypeDef_[!"name"!]
[!IF "category='STRUCTURE' or category='UNION'"!][!//
typedef [!IF "category='STRUCTURE'"!]struct[!ELSE!]union[!ENDIF!]
{
[!LOOP "fields/*"!][!//
  [!"item1"!] [!"item0"!][!IF "item2 > 0"!][[!"item2"!]][!ENDIF!];
[!ENDLOOP!][!//
} [!"name"!];
[!ELSEIF "category='ARRAY'"!][!//
typedef [!"c_type"!] [!"name"!][[!"array_size"!]];
[!ELSE!][!//
typedef [!"c_type"!] [!"name"!];
[!ENDIF!][!//
[!ENDMACRO!][!//

[!/* Revisit deferred types after their dependencies have been emitted. */!][!//
[!MACRO "TypeGroup", "active"=""!][!//
[!VAR "pending" = "count(rte_type_defs/*[referenced=$active])"!][!//
[!VAR "limit" = "$pending"!][!//
[!VAR "errorTypes" = "concat('|',text:join(swc_components/*/calls/*/arguments/*[name='ErrorCode']/c_type,'|'),'|')"!][!//
[!FOR "pass" = "1" TO "$limit"!][!//
[!VAR "previous" = "$pending"!][!//
[!VAR "prior" = "$definedTypes"!][!//
[!LOOP "text:split('DATA_REFERENCE ARRAY STRUCTURE UNION VALUE TYPE_REFERENCE ENUM',' ')"!][!//
[!VAR "class" = "."!][!//
[!LOOP "node:order(as:modconf('RteModel')/rte_type_defs/*[referenced=$active and (category=$class or ($class='ENUM' and category='TYPE_REFERENCE'))],'name')"!][!//
[!IF "not(contains($definedTypes,concat('|',name,'|')))"!][!//
[!VAR "ready" = "'yes'"!][!//
[!IF "$class='ENUM' and count(enum_literals/*)=0"!][!VAR "ready" = "'no'"!][!ENDIF!][!//
[!IF "$class='TYPE_REFERENCE' and $active='true' and count(enum_literals/*)>0 and not(contains($errorTypes,concat('|',name,'|')))"!][!VAR "ready" = "'no'"!][!ENDIF!][!//
[!LOOP "dependencies/*"!][!//
[!IF "not(contains($definedTypes,concat('|',.,'|')))"!][!VAR "ready" = "'no'"!][!ENDIF!][!//
[!IF "($class='STRUCTURE' or $class='UNION') and not(contains($prior,concat('|',.,'|')))"!][!VAR "ready" = "'no'"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$ready = 'yes'"!][!//
[!CALL "TypeDeclaration"!][!//
[!VAR "definedTypes" = "concat($definedTypes,name,'|')"!][!//
[!VAR "pending" = "$pending - 1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!IF "$pending=0"!][!BREAK!][!ENDIF!][!//
[!IF "$pending=$previous"!][!ERROR!]Cyclic or unresolved RTE type dependencies in [!"num:i($pending)"!] type(s).[!ENDERROR!][!ENDIF!]
[!ENDFOR!][!//
[!ENDMACRO!][!//

[!MACRO "QueueTypes"!][!//
[!VAR "size" = "num:i(count(queue_buffers/*))"!][!//
[!IF "$size > 0"!][!//
typedef struct
{
  P2VAR(void, TYPEDEF, RTE_VAR_NOINIT) Rte_BasePtr;
  uint16 Rte_BytesPerElement;
  uint8_least Rte_MaxElements;
} Rte_QRomInfoType;
typedef struct
{
  uint8 Rte_ReadCtr;
  uint8 Rte_WriteCtr;
  uint8 Rte_ElementCtr;
} Rte_QRamInfoType;
#  define RTE_START_SEC_VAR_NOINIT_UNSPECIFIED
#  include "Rte_MemMap.h"
extern VAR(Rte_QRamInfoType, RTE_VAR_NOINIT) Rte_QRamInfo[[!"$size"!]];
#  define RTE_STOP_SEC_VAR_NOINIT_UNSPECIFIED
#  include "Rte_MemMap.h"
#  define RTE_START_SEC_CONST_UNSPECIFIED
#  include "Rte_MemMap.h"
extern CONST(Rte_QRomInfoType, RTE_CONST) Rte_QRomInfo[[!"$size"!]];
#  define RTE_STOP_SEC_CONST_UNSPECIFIED
#  include "Rte_MemMap.h"
[!LOOP "os_applications/*"!][!//
[!VAR "qOwner" = "."!][!//
[!VAR "owned" = "count(../../queue_buffers/*[owner_os_application=$qOwner])"!][!//
[!IF "$owned > 0"!][!//
typedef struct
{
[!FOR "i" = "0" TO "$owned - 1"!][!//
  uint8 Rte_b[!"$i"!];
[!ENDFOR!][!//
} Rte_[!"$qOwner"!]_QOverflowType;
#  define RTE_START_SEC_VAR_[!"$qOwner"!]_NOINIT_UNSPECIFIED
#  include "Rte_MemMap.h"
extern VAR(Rte_[!"$qOwner"!]_QOverflowType, RTE_VAR_NOINIT) Rte_[!"$qOwner"!]_QOverflow;
#  define RTE_STOP_SEC_VAR_[!"$qOwner"!]_NOINIT_UNSPECIFIED
#  include "Rte_MemMap.h"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
