[!NOCODE!][!//
[!/* The contract and the partition source share all API names and signatures. */!][!//
[!MACRO "SwcContext"!][!NOCODE!][!//
[!VAR "swc" = "swc_type_name"!][!//
[!VAR "inst" = "instance_name"!][!//
[!VAR "service" = "is_service"!][!//
[!VAR "upper" = "text:toupper($swc)"!][!//
[!VAR "app" = "os_application"!][!//
[!VAR "appCode" = "concat('RTE_',text:toupper($app),'_CODE')"!][!//
[!VAR "varClass" = "concat('RTE_',$upper,'_APPL_VAR')"!][!//
[!VAR "dataClass" = "concat('RTE_',$upper,'_APPL_DATA')"!][!//
[!VAR "arrayTypes" = "concat('|',text:join(as:modconf('RteModel')/rte_type_defs/*[category='ARRAY']/name,'|'),'|')"!][!//
[!VAR "complexTypes" = "concat('|',text:join(as:modconf('RteModel')/rte_type_defs/*[category='STRUCTURE' or category='UNION']/name,'|'),'|')"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "Endpoint"!][!NOCODE!][!//
[!VAR "op" = "'Read'"!][!//
[!IF "direction='TX'"!][!VAR "op" = "'Write'"!][!ENDIF!][!//
[!IF "is_queued='true'"!][!//
[!IF "direction='TX'"!][!VAR "op" = "'Send'"!][!ELSE!][!VAR "op" = "'Receive'"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "endpoint" = "concat(port_name,'_',data_element_name)"!][!//
[!VAR "shortApi" = "concat('Rte_',$op,'_',$endpoint)"!][!//
[!VAR "api" = "concat('Rte_',$op,'_',$swc,'_',$endpoint)"!][!//
[!VAR "functional" = "'no'"!][!//
[!IF "$service='true' or binding_kind='COM' or is_queued='true' or is_composite='true'"!][!//
[!VAR "functional" = "'yes'"!][!//
[!ENDIF!][!//
[!IF "direction='RX'"!][!//
[!VAR "argument" = "concat('P2VAR(',c_type,', AUTOMATIC, ',$varClass,') data')"!][!//
[!ELSEIF "is_composite='true'"!][!//
[!VAR "argument" = "concat('P2CONST(',c_type,', AUTOMATIC, ',$dataClass,') data')"!][!//
[!ELSE!][!//
[!VAR "argument" = "concat(c_type,' data')"!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "EndpointAlias"!][!//
#  define [!"$shortApi"!] [!"$api"!]
[!IF "$functional='no'"!][!//
[!IF "binding_kind='INTER_SWC' and direction='TX'"!][!//
#  define [!"$api"!](data) ([!"shared_var_name"!] = (data), ((Std_ReturnType)RTE_E_OK))
[!ELSEIF "binding_kind='INTER_SWC'"!][!//
#  define [!"$api"!](data) (*(data) = [!"shared_var_name"!], ((Std_ReturnType)RTE_E_OK))
[!ELSEIF "direction='TX'"!][!//
#  define [!"$api"!](data) (RTE_E_OK)
[!ELSE!][!//
#  define [!"$api"!](data) (*(data) = [!"init_value"!], ((Std_ReturnType)RTE_E_UNCONNECTED))
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "CallContext"!][!NOCODE!][!//
[!VAR "callShort" = "concat('Rte_Call_',port_name,'_',operation_name)"!][!//
[!VAR "callApi" = "concat('Rte_Call_',$swc,'_',port_name,'_',operation_name)"!][!//
[!VAR "callFunction" = "'yes'"!][!//
[!IF "connected='false' and $service='false'"!][!VAR "callFunction" = "'no'"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "ModeContext"!][!NOCODE!][!//
[!VAR "modeOp" = "'Mode'"!][!//
[!IF "kind='SWITCH'"!][!VAR "modeOp" = "'Switch'"!][!ENDIF!][!//
[!VAR "modeApi" = "concat('Rte_',$modeOp,'_',$swc,'_',port_name,'_',mode_group_name)"!][!//
[!VAR "modeShort" = "concat('Rte_',$modeOp,'_',port_name,'_',mode_group_name)"!][!//
[!VAR "modeId" = "concat($swc,'_',mode_decl_group_name)"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "ModeSignature"!][!IF "kind='SWITCH'"!]FUNC(Std_ReturnType, RTE_CODE) [!"$modeApi"!]([!"mode_c_type"!] nextMode)[!ELSE!]FUNC([!"mode_c_type"!], RTE_CODE) [!"$modeApi"!](void)[!ENDIF!][!ENDMACRO!]

[!/* port_arg_types precede operation arguments. Array types have two ABI forms. */!][!//
[!MACRO "Parameters", "arrayBase"="", "runnable"=""!][!NOCODE!][!//
[!VAR "params" = "''"!][!//
[!VAR "sep" = "''"!][!//
[!VAR "hasArray" = "'no'"!][!//
[!IF "$runnable='yes'"!][!//
[!LOOP "port_arg_types/*"!][!//
[!VAR "params" = "concat($params,$sep,.,' parg',num:i(node:index(.)))"!][!//
[!VAR "sep" = "', '"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!LOOP "arguments/*"!][!//
[!VAR "argType" = "c_type"!][!//
[!VAR "argRef" = "'no'"!][!//
[!IF "contains($arrayTypes,concat('|',$argType,'|'))"!][!//
[!VAR "hasArray" = "'yes'"!][!//
[!VAR "argRef" = "'yes'"!][!//
[!IF "$arrayBase='yes'"!][!//
[!VAR "argType" = "as:modconf('RteModel')/rte_type_defs/*[name=$argType]/c_type"!][!//
[!ENDIF!][!//
[!ELSEIF "contains($complexTypes,concat('|',$argType,'|'))"!][!//
[!VAR "argRef" = "'yes'"!][!//
[!ENDIF!][!//
[!IF "direction!='IN'"!][!//
[!VAR "argType" = "concat('P2VAR(',$argType,', AUTOMATIC, ',$varClass,')')"!][!//
[!ELSEIF "$argRef='yes'"!][!//
[!VAR "argType" = "concat('P2CONST(',$argType,', AUTOMATIC, ',$dataClass,')')"!][!//
[!ENDIF!][!//
[!VAR "params" = "concat($params,$sep,$argType,' ',name)"!][!//
[!VAR "sep" = "', '"!][!//
[!ENDLOOP!][!//
[!IF "string-length($params)=0"!][!VAR "params" = "'void'"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "OperationSignature", "runnable"="", "prototype"=""!][!NOCODE!][!//
[!IF "$runnable='yes'"!][!//
[!VAR "signature" = "concat('FUNC(',return_type,', ',$swc,'_CODE) ',entry_name)"!][!//
[!ELSE!][!//
[!VAR "signature" = "concat('FUNC(Std_ReturnType, RTE_CODE) ',$callApi)"!][!//
[!ENDIF!][!//
[!VAR "term" = "''"!][!//
[!IF "$prototype='yes'"!][!VAR "term" = "';'"!][!ENDIF!][!//
[!CALL "Parameters", "runnable"="$runnable", "arrayBase"="'yes'"!][!//
[!ENDNOCODE!][!//
[!IF "$hasArray='yes' and $prototype='yes'"!][!//
# ifndef RTE_PTR2ARRAYTYPE_PASSING
[!"$signature"!]([!"$params"!])[!"$term"!]
# else
[!CALL "Parameters", "runnable"="$runnable", "arrayBase"="'no'"!][!//
[!"$signature"!]([!"$params"!])[!"$term"!]
# endif
[!ELSE!][!//
[!"$signature"!]([!"$params"!])[!"$term"!]
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
