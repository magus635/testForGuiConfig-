[!INCLUDE "Rte_Api.m"!][!//
[!INCLUDE "Rte_ExclusiveArea.m"!][!//
[!INCLUDE "Rte_Layout.m"!][!//
[!NOCODE!][!//
[!CALL "SwcContext"!][!//
[!VAR "section" = "text:toupper($app)"!][!//
[!VAR "hasData" = "0"!][!//
[!VAR "hasInit" = "0"!][!//
[!VAR "hasApi" = "count(calls/*) + count(mode_points/*) + count(exclusive_areas/*) + count(pims/*) + count(irvs/*)"!][!//
[!VAR "hasFunctions" = "count(mode_points/*)"!][!//
[!LOOP "calls/*"!][!//
[!CALL "CallContext"!][!//
[!IF "$callFunction='yes'"!][!VAR "hasFunctions" = "1"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "reads/* | writes/*"!][!//
[!IF "is_composite='false' and has_init_value='true'"!][!VAR "hasInit" = "1"!][!ENDIF!][!//
[!IF "is_accessed='true'"!][!//
[!VAR "hasApi" = "1"!][!//
[!CALL "Endpoint"!][!//
[!IF "$functional='yes'"!][!VAR "hasFunctions" = "1"!][!//
[!ELSEIF "binding_kind='INTER_SWC'"!][!VAR "hasData" = "1"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
#ifndef RTE_[!"$upper"!]_H
# define RTE_[!"$upper"!]_H
# ifndef RTE_CORE
#  ifdef RTE_APPLICATION_HEADER_FILE
#   error Multiple application header files included.
#  endif
#  define RTE_APPLICATION_HEADER_FILE
#  ifndef RTE_PTR2ARRAYBASETYPE_PASSING
#   define RTE_PTR2ARRAYBASETYPE_PASSING
#  endif
# endif
# ifdef __cplusplus
extern "C"
{
# endif
[!IF "starts-with($swc,'Os_')"!][!//
# include "Os.h"
[!ENDIF!][!//
# include "Rte_[!"$swc"!]_Type.h"
# include "Rte_DataHandleType.h"
[!IF "count(exclusive_areas/*)>0"!][!//
# include "Rte_Hook.h"
[!ENDIF!][!//

[!IF "$hasData>0"!][!//
# ifndef RTE_CORE
#  define RTE_START_SEC_VAR_[!"$app"!]_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"
[!VAR "declared" = "'|'"!][!//
[!LOOP "writes/* | reads/*"!][!//
[!IF "binding_kind='INTER_SWC' and is_accessed='true' and is_composite='false' and not(contains($declared,concat('|',shared_var_name,'|')))"!][!//
[!VAR "declared" = "concat($declared,shared_var_name,'|')"!][!//
extern VAR([!"c_type"!], RTE_VAR_INIT) [!"shared_var_name"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
#  define RTE_STOP_SEC_VAR_[!"$app"!]_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"
# endif
[!ENDIF!][!//
[!IF "$hasInit>0"!][!//
# ifndef RTE_CORE
[!LOOP "node:order(reads/* | writes/*,'port_name')"!][!//
[!IF "is_composite='false' and has_init_value='true'"!][!//
[!VAR "dataType" = "c_type"!][!//
#  define Rte_InitValue_[!"port_name"!]_[!"data_element_name"!] ([!IF "c_type='boolean' or count(as:modconf('RteModel')/rte_type_defs/*[name=$dataType and c_type='boolean'])>0"!][!IF "init_value='0U' or init_value='0' or init_value='FALSE'"!]FALSE[!ELSE!]TRUE[!ENDIF!][!ELSE!][!"init_value"!][!ENDIF!])
[!ENDIF!][!//
[!ENDLOOP!][!//
# endif
[!ENDIF!][!//
[!IF "count(irvs/*)>0"!][!//
# ifndef RTE_CORE
#  define RTE_START_SEC_VAR_[!"$app"!]_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"
[!LOOP "irvs/*"!][!//
extern VAR([!"c_type"!], RTE_VAR_INIT) [!"var_name"!];
[!ENDLOOP!][!//
#  define RTE_STOP_SEC_VAR_[!"$app"!]_INIT_UNSPECIFIED
#  include "Rte_MemMap.h"
# endif
[!ENDIF!][!//

[!IF "$hasFunctions>0"!][!//
# define RTE_START_SEC_[!"$section"!]_CODE
# include "Rte_MemMap.h"
[!LOOP "reads/* | writes/*[is_queued='true'] | writes/*[is_queued='false']"!][!//
[!IF "is_accessed='true'"!][!//
[!CALL "Endpoint"!][!//
[!IF "$functional='yes'"!][!//
FUNC(Std_ReturnType, RTE_CODE) [!"$api"!]([!"$argument"!]);
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "mode_points/*"!][!//
[!CALL "ModeContext"!][!//
[!CALL "ModeSignature"!];
[!IF "mode_switch_ack='true'"!][!//
FUNC(Std_ReturnType, RTE_CODE) Rte_SwitchAck_[!"$swc"!]_[!"port_name"!]_[!"mode_group_name"!](void);
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "calls/*"!][!//
[!CALL "CallContext"!][!//
[!IF "$callFunction='yes'"!][!//
[!CALL "OperationSignature", "runnable"="'no'", "prototype"="'yes'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
# define RTE_STOP_SEC_[!"$section"!]_CODE
# include "Rte_MemMap.h"
[!ENDIF!][!//

[!IF "$hasApi>0"!][!//
# ifndef RTE_CORE
[!LOOP "reads/* | writes/*[is_queued='true'] | writes/*[is_queued='false']"!][!//
[!IF "is_accessed='true'"!][!//
[!CALL "Endpoint"!][!//
[!CALL "EndpointAlias"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "mode_points/*"!][!//
[!CALL "ModeContext"!][!//
#  define [!"$modeShort"!] [!"$modeApi"!]
[!IF "mode_switch_ack='true'"!][!//
#  define Rte_SwitchAck_[!"port_name"!]_[!"mode_group_name"!] Rte_SwitchAck_[!"$swc"!]_[!"port_name"!]_[!"mode_group_name"!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "calls/*"!][!//
[!CALL "CallContext"!][!//
[!IF "$callFunction='yes'"!][!//
#  define [!"$callShort"!] [!"$callApi"!]
[!ELSE!][!//
#  define [!"$callShort"!]([!LOOP "arguments/*"!][!IF "node:index(.)>0"!], [!ENDIF!]arg[!"num:i(node:index(.)+1)"!][!ENDLOOP!]) (RTE_E_UNCONNECTED)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "exclusive_areas/*"!][!//
#  define Rte_Enter_[!"short_name"!]() [!CALL "EaOperation", "enter"="'Enter'"!]
#  define Rte_Exit_[!"short_name"!]() [!CALL "EaOperation", "enter"="'Exit'"!]
[!ENDLOOP!][!//
[!IF "count(irvs/*)>0"!][!//
[!LOOP "node:order(runnables/*,'short_name')"!][!//
[!VAR "run" = "short_name"!][!//
[!LOOP "../../irvs/*"!][!//
[!IF "count(reader_runnables/*[.=$run])>0"!][!//
#  define Rte_IrvRead_[!"$run"!]_[!"short_name"!]() \
          [!"var_name"!]
[!ENDIF!][!//
[!IF "count(writer_runnables/*[.=$run])>0"!][!//
#  define Rte_IrvWrite_[!"$run"!]_[!"short_name"!](data) \
          ([!"var_name"!] = (data))
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "count(pims/*)>0"!][!//
#  ifndef RTE_MICROSAR_PIM_EXPORT
#   define RTE_START_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED
#   include "Rte_MemMap.h"
[!CALL "ComponentPims", "pimDecl"="'yes'"!][!//
#   define RTE_STOP_SEC_VAR_DEFAULT_RTE_PIM_GROUP_UNSPECIFIED
#   include "Rte_MemMap.h"
#  endif
[!CALL "ComponentPims", "pimDecl"="'api'"!][!//
[!ENDIF!][!//
# endif /* !RTE_CORE */
[!ENDIF!][!//

[!IF "count(runnables/*)>0"!][!//
# define [!"$swc"!]_START_SEC_CODE
# include "[!"memmap_header"!]"
# ifndef RTE_CORE
[!LOOP "node:order(runnables/*,'short_name')"!][!//
#  define RTE_RUNNABLE_[!"short_name"!] [!"entry_name"!]
[!ENDLOOP!][!//
# endif
[!LOOP "node:order(runnables/*,'short_name')"!][!//
[!CALL "OperationSignature", "runnable"="'yes'", "prototype"="'yes'"!][!//
[!ENDLOOP!][!//
# define [!"$swc"!]_STOP_SEC_CODE
# include "[!"memmap_header"!]"
[!ENDIF!][!//
[!IF "count(app_errors/*)>0"!][!//
# ifndef RTE_CORE
[!LOOP "app_errors/*"!][!//
#  define [!"item0"!] ([!"item1"!]U)
[!ENDLOOP!][!//
# endif
[!ENDIF!][!//
# ifdef __cplusplus
}
# endif
#endif /* RTE_[!"$upper"!]_H */
