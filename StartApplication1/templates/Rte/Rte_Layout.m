[!NOCODE!][!//
[!INCLUDE "Rte_Project.m"!][!//
[!/* A core's initialisation state is shared across SchM and RTE lifecycle functions. */!][!//
[!MACRO "CoreContext"!][!//
[!VAR "core" = "num:i(substring-after(.,'Core'))"!][!//
[!VAR "coreName" = "."!][!//
[!VAR "suffix" = "''"!][!//
[!IF "$core != 0"!][!VAR "suffix" = "concat('_',$core)"!][!ENDIF!][!//
[!VAR "coreApp" = "''"!][!//
[!LOOP "as:modconf('RteModel')/task_schedules/*[core_id=$core]"!][!//
[!VAR "coreApp" = "os_application"!][!BREAK!][!//
[!ENDLOOP!][!//
[!IF "string-length($coreApp) = 0"!][!//
[!LOOP "as:modconf('RteModel')/swc_components/*[core_id=$core]"!][!//
[!VAR "coreApp" = "os_application"!][!BREAK!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "InitStates", "decl"=""!][!//
[!LOOP "as:modconf('RteModel')/os_cores/*"!][!//
[!CALL "CoreContext"!][!//
[!IF "string-length($coreApp) > 0"!][!//
#define RTE_START_SEC_VAR_[!"$coreApp"!]_NOCACHE_ZERO_INIT_8BIT
#include "Rte_MemMap.h"
[!IF "$decl = 'yes'"!]extern [!ENDIF!]volatile VAR(uint8, RTE_VAR_ZERO_INIT_NOCACHE) Rte_InitState[!"$suffix"!][!IF "$decl != 'yes'"!] = RTE_STATE_UNINIT[!ENDIF!];
[!IF "$core = 0"!][!//
[!IF "$decl = 'yes'"!]extern [!ENDIF!]volatile VAR(uint8, RTE_VAR_ZERO_INIT_NOCACHE) Rte_StartTiming_InitState[!IF "$decl != 'yes'"!] = RTE_STATE_UNINIT[!ENDIF!];
[!ENDIF!][!//
#define RTE_STOP_SEC_VAR_[!"$coreApp"!]_NOCACHE_ZERO_INIT_8BIT
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!/* Select a typed record initializer in implementation field order. Never
     assume that a record is zero just because its first field is zero. */!]
[!MACRO "RecordData"!][!NOCODE!][!//
[!VAR "ct" = "c_type"!][!//
[!VAR "recordSource" = "node:current()"!][!//
[!VAR "initializer" = "''"!][!//
[!VAR "joinField" = "''"!][!//
[!VAR "zero" = "'yes'"!][!//
[!VAR "shape" = "as:modconf('RteModel')/rte_type_defs/*[name=$ct]"!][!//
[!VAR "nFields" = "num:i(count($shape/fields/*))"!][!//
[!IF "count(record_values/*)>$nFields"!][!ERROR!]Too many initializer fields for [!"$ct"!].[!ENDERROR!][!ENDIF!][!//
[!LOOP "$shape/fields/*"!][!//
[!VAR "label" = "item0"!][!//
[!VAR "fieldType" = "item1"!][!//
[!VAR "ordinal" = "num:i(node:index(.)+1)"!][!//
[!VAR "raw" = "'0'"!][!//
[!IF "count($recordSource/record_values/*[item0=$label])>0"!][!//
[!VAR "raw" = "$recordSource/record_values/*[item0=$label]/item1"!][!//
[!ELSEIF "count($recordSource/record_values/*)>=$ordinal and string-length($recordSource/record_values/*[$ordinal]/item0)=0"!][!//
[!VAR "raw" = "$recordSource/record_values/*[$ordinal]/item1"!][!//
[!ENDIF!][!//
[!IF "$raw!='0' and $raw!='false' and $raw!='FALSE'"!][!VAR "zero" = "'no'"!][!ENDIF!][!//
[!IF "$fieldType='boolean'"!][!//
[!IF "$raw='0' or $raw='false' or $raw='FALSE'"!][!VAR "literal" = "'FALSE'"!][!ELSE!][!VAR "literal" = "'TRUE'"!][!ENDIF!][!//
[!ELSEIF "starts-with($fieldType,'uint')"!][!//
[!VAR "literal" = "concat($raw,'U')"!][!//
[!ELSEIF "starts-with($fieldType,'sint') or starts-with($fieldType,'float')"!][!//
[!VAR "literal" = "$raw"!][!//
[!ELSEIF "$raw='0'"!][!//
[!VAR "literal" = "as:modconf('RteModel')/const_initializers/*[c_type=$ct]/field_inits/*[$ordinal]"!][!//
[!ELSE!][!VAR "literal" = "$raw"!][!ENDIF!][!//
[!VAR "initializer" = "concat($initializer,$joinField,$literal)"!][!//
[!VAR "joinField" = "', '"!][!//
[!ENDLOOP!][!//
[!IF "$nFields=0"!][!VAR "initializer" = "'0U'"!][!ENDIF!][!//
[!VAR "initial" = "concat('Rte_C_',$ct,'_',var_name)"!][!//
[!IF "$zero='yes'"!][!//
[!VAR "initial" = "concat('Rte_C_',$ct,'_Default')"!][!//
[!LOOP "text:split($zeroRecordAliases,' ')"!][!//
[!IF "substring-before(.,'=')=concat($ct,'/',$nFields)"!][!//
[!VAR "initial" = "concat('Rte_C_',$ct,'_',substring-after(.,'='))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "CompositeDefaults", "decl"=""!][!//
[!IF "count(as:modconf('RteModel')/shared_buffers/*[is_composite='true'])>0"!][!//
#define RTE_START_SEC_CONST_UNSPECIFIED
#include "Rte_MemMap.h"
[!VAR "usedInits" = "'|'"!][!//
[!LOOP "node:order(as:modconf('RteModel')/shared_buffers/*[is_composite='true'],'c_type')"!][!//
[!CALL "RecordData"!][!//
[!IF "not(contains($usedInits,concat('|',$initial,'|')))"!][!//
[!VAR "usedInits" = "concat($usedInits,$initial,'|')"!][!//
[!IF "$decl='yes'"!]extern [!ENDIF!]CONST([!"c_type"!], RTE_CONST) [!"$initial"!][!IF "$decl!='yes'"!] = {
  [!"$initializer"!]
}[!ENDIF!];
[!ENDIF!][!//
[!ENDLOOP!][!//
#define RTE_STOP_SEC_CONST_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "PimStorage", "decl"="", "owner"=""!][!//
[!IF "count(as:modconf('RteModel')/swc_components/*[os_application=$owner]/pims/*)>0"!][!//
#define RTE_START_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED
#include "Rte_MemMap.h"
[!LOOP "as:modconf('RteModel')/swc_components/*[os_application=$owner]"!][!//
[!CALL "ComponentPims", "pimDecl"="$decl"!][!//
[!ENDLOOP!][!//
#define RTE_STOP_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "ComponentPims", "pimDecl"=""!][!//
[!VAR "pimComponent" = "node:current()"!][!//
[!/* Natural alignment, then short name within each component. */!][!//
[!LOOP "text:split('64 32 16 8',' ')"!][!//
[!VAR "align" = "."!][!//
[!LOOP "node:order($pimComponent/pims/*,'short_name')"!][!//
[!VAR "width" = "'8'"!][!//
[!IF "contains(c_type,'64')"!][!VAR "width" = "'64'"!][!//
[!ELSEIF "contains(c_type,'32')"!][!VAR "width" = "'32'"!][!//
[!ELSEIF "contains(c_type,'16')"!][!VAR "width" = "'16'"!][!ENDIF!][!//
[!IF "$align=$width"!][!//
[!IF "$pimDecl='api'"!][!//
#  define Rte_Pim_[!"short_name"!]() \
          (&[!"var_name"!])
[!ELSE!][!//
[!IF "$pimDecl='yes'"!]extern [!ENDIF!]VAR([!"c_type"!], RTE_VAR_DEFAULT_RTE_PIM_GROUP) [!"var_name"!];
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "SharedStorage", "decl"="", "owner"=""!][!//
[!IF "count(as:modconf('RteModel')/shared_buffers/*[owner_os_application=$owner])>0"!][!//
#define RTE_START_SEC_VAR_[!"$owner"!]_INIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!LOOP "as:modconf('RteModel')/shared_buffers/*[owner_os_application=$owner]"!][!//
[!IF "$decl='yes'"!]extern [!ENDIF!]VAR([!"c_type"!], RTE_VAR_INIT) [!"var_name"!][!IF "$decl!='yes'"!] = [!IF "is_composite='true'"!][!CALL "RecordData"!]{
  [!"$initializer"!]
}[!ELSE!][!"init_value"!][!ENDIF!][!ENDIF!];
[!ENDLOOP!][!//
#define RTE_STOP_SEC_VAR_[!"$owner"!]_INIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!IF "count(as:modconf('RteModel')/swc_components/*[os_application=$owner]/irvs/*)>0"!][!//
#define RTE_START_SEC_VAR_[!"$owner"!]_INIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!LOOP "as:modconf('RteModel')/swc_components/*[os_application=$owner]/irvs/*"!][!//
[!IF "$decl='yes'"!]extern [!ENDIF!]VAR([!"c_type"!], RTE_VAR_INIT) [!"var_name"!][!IF "$decl!='yes'"!] = [!"init_value"!][!ENDIF!];
[!ENDLOOP!][!//
#define RTE_STOP_SEC_VAR_[!"$owner"!]_INIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "ModeStorage", "decl"="", "owner"=""!][!//
[!LOOP "as:modconf('RteModel')/swc_components/*[os_application=$owner]/mode_points/*[kind='SWITCH' and has_state_machine='true']"!][!//
#define RTE_START_SEC_VAR_[!"$owner"!]_INIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!IF "$decl='yes'"!]extern [!ENDIF!]VAR([!"mode_c_type"!], RTE_VAR_INIT) [!"state_var_name"!][!IF "$decl!='yes'"!] = RTE_MODE_[!"swc_type_name"!]_[!"mode_decl_group_name"!]_[!"initial_mode"!][!ENDIF!];
#define RTE_STOP_SEC_VAR_[!"$owner"!]_INIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
