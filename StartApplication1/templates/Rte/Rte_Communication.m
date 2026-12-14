[!NOCODE!][!//
[!MACRO "InitializePartition"!][!//
[!IF "meta/disable_rte_init_memory!='true'"!][!//
FUNC(void, RTE_CODE) Rte_InitMemory_[!"$partition"!](void)
{
[!LOOP "shared_buffers/*[owner_os_application=$partition]"!][!//
[!IF "is_composite='true'"!][!//
[!CALL "RecordData"!][!//
  [!"var_name"!] = [!"$initial"!];
[!ELSE!][!//
  [!"var_name"!] = [!"init_value"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "swc_components/*[os_application=$partition]/irvs/*"!][!//
  [!"var_name"!] = [!"init_value"!];
[!ENDLOOP!][!//
[!LOOP "swc_components/*[os_application=$partition]/mode_points/*[kind='SWITCH' and has_state_machine='true']"!][!//
  [!"state_var_name"!] = RTE_MODE_[!"swc_type_name"!]_[!"mode_decl_group_name"!]_[!"initial_mode"!];
[!ENDLOOP!][!//
}
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "OnWrite"!][!//
[!LOOP "trigger_targets/*"!][!//
[!IF "string-length(os_event)>0"!][!//
  (void)SetEvent([!"task_name"!], [!"os_event"!]);
[!ELSE!][!//
  (void)ActivateTask([!"task_name"!]);
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "QueueSend"!][!//
[!VAR "binding" = "queue_var_name"!][!//
[!LOOP "as:modconf('RteModel')/swc_components/*/reads/*[queue_var_name=$binding and is_queued='true']"!][!//
[!CALL "QueueIdentity"!][!//
  if (Rte_QAddElement[!"$partition"!](RTE_Q_[!"$qid"!], (P2CONST(void, AUTOMATIC, RTE_APPL_DATA))([!IF "is_composite!='true'"!]&[!ENDIF!]data)) == RTE_Q_FULL)
  {
    Rte_QOverflow_[!"$qid"!] = 1U;
    ret = RTE_E_LIMIT;
  }
[!ENDLOOP!][!//
[!CALL "OnWrite"!][!//
[!ENDMACRO!][!//

[!MACRO "QueueReceive"!][!//
[!CALL "QueueIdentity"!][!//
  {
    Std_ReturnType lost_data = RTE_E_OK;
    Rte_QReturnType retQueue;
    if (Rte_QOverflow_[!"$qid"!] == 1U)
    {
      Rte_QOverflow_[!"$qid"!] = 0U;
      lost_data = RTE_E_LOST_DATA;
    }
    retQueue = Rte_QUnqueueElement[!"$partition"!](RTE_Q_[!"$qid"!], (P2VAR(void, AUTOMATIC, RTE_APPL_VAR))(data));
    if (retQueue == RTE_Q_EMPTY)
    {
      ret = RTE_E_NO_DATA;
    }
    ret |= lost_data;
  }
[!ENDMACRO!][!//

[!/* A composite operation needs an OS interrupt lock if another task can
     preempt this access on the same core. Do not lock two accesses in one task. */!]
[!MACRO "SharedProtection"!][!NOCODE!][!//
[!VAR "protect" = "'no'"!][!//
[!VAR "buffer" = "shared_var_name"!][!//
[!VAR "side" = "direction"!][!//
[!VAR "ownPort" = "port_name"!][!//
[!VAR "ownInstance" = "component_name"!][!//
[!VAR "ownLow" = "65536"!][!//
[!VAR "otherHigh" = "-1"!][!//
[!VAR "cpu" = "../../core_id"!][!//
[!LOOP "as:modconf('RteModel')/swc_components/*/reads/*[shared_var_name=$buffer] | as:modconf('RteModel')/swc_components/*/writes/*[shared_var_name=$buffer]"!][!//
[!VAR "component" = "component_name"!][!//
[!VAR "port" = "port_name"!][!//
[!VAR "access" = "direction"!][!//
[!IF "$access!=$side or ($component=$ownInstance and $port=$ownPort)"!][!//
[!LOOP "../../runnables/*"!][!//
[!IF "($access='TX' and count(written_ports/*[.=$port])>0) or ($access='RX' and count(read_ports/*[.=$port])>0)"!][!//
[!VAR "entry" = "entry_name"!][!//
[!LOOP "as:modconf('RteModel')/task_schedules/*/calls/*[owner_name=$component and symbol=$entry]"!][!//
[!IF "../../core_id!=$cpu"!][!ERROR!]Cross-core buffer [!"$buffer"!] needs an IOC binding.[!ENDERROR!][!ENDIF!]
[!IF "$access=$side and ../../priority<$ownLow"!][!VAR "ownLow" = "num:i(../../priority)"!][!ENDIF!][!//
[!IF "$access!=$side and ../../priority>$otherHigh"!][!VAR "otherHigh" = "num:i(../../priority)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$ownLow=65536 or $otherHigh<0 or $otherHigh>$ownLow"!][!VAR "protect" = "'yes'"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "DataFunction"!][!//
[!CALL "Endpoint"!][!//
[!IF "$functional='yes'"!][!//
FUNC(Std_ReturnType, RTE_CODE) [!"$api"!]([!"$argument"!])
{
[!IF "binding_kind='UNCONNECTED'"!][!//
[!IF "direction='RX'"!][!//
  *data = [!"init_value"!];
  return RTE_E_UNCONNECTED;
[!ELSE!][!//
  (void)data;
  return RTE_E_OK;
[!ENDIF!][!//
[!ELSE!][!//
  Std_ReturnType ret = RTE_E_OK;
[!IF "is_queued='true' and direction='TX'"!][!//
[!CALL "QueueSend"!][!//
[!ELSEIF "is_queued='true'"!][!//
[!CALL "QueueReceive"!][!//
[!ELSEIF "binding_kind='COM' and direction='TX'"!][!//
  ret |= Com_SendSignal([!"com_signal_macro"!], ([!IF "is_composite='false'"!]&[!ENDIF!]data));
[!ELSEIF "binding_kind='COM'"!][!//
  {
    [!"c_type"!] local[!"com_signal_name"!] = [!"init_value"!];
    ret = Com_ReceiveSignal([!"com_signal_macro"!], &local[!"com_signal_name"!]);
    *((data)) = local[!"com_signal_name"!];
  }
[!ELSEIF "binding_kind='INTER_SWC'"!][!//
[!CALL "SharedProtection"!][!//
[!IF "$protect='yes'"!][!//
  Rte_DisableOSInterrupts();
[!ENDIF!][!//
[!IF "direction='TX'"!][!//
  [!"shared_var_name"!] = [!IF "is_composite='true'"!]*([!ENDIF!]data[!IF "is_composite='true'"!])[!ENDIF!];
[!ELSE!][!//
  *(data) = [!"shared_var_name"!];
[!ENDIF!][!//
[!IF "$protect='yes'"!][!//
  Rte_EnableOSInterrupts();
[!ENDIF!][!//
[!IF "direction='TX'"!][!CALL "OnWrite"!][!ENDIF!][!//
[!ELSE!][!ERROR!]Unresolved binding [!"binding_kind"!] on [!"$api"!].[!ENDERROR!][!ENDIF!]
  return ret;
[!ENDIF!][!//
}
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "ServerCall"!][!NOCODE!][!//
[!VAR "server" = "server_symbol"!][!//
[!VAR "serverInstance" = "server_component_name"!][!//
[!VAR "serverPath" = "as:modconf('RteModel')/swc_components/*[instance_name=$serverInstance]/runnables/*[entry_name=$server]"!][!//
[!IF "not(node:exists($serverPath))"!][!ERROR!]Unresolved server [!"$serverInstance"!]/[!"$server"!].[!ENDERROR!][!ENDIF!]
[!VAR "voidReturn" = "$serverPath/return_type='void'"!][!//
[!VAR "actuals" = "''"!][!//
[!VAR "comma" = "''"!][!//
[!IF "string-length(server_instance_handle)>0"!][!//
[!VAR "actuals" = "server_instance_handle"!][!VAR "comma" = "', '"!][!//
[!ENDIF!][!//
[!LOOP "port_defined_args/*"!][!//
[!VAR "pos" = "num:i(node:index(.)+1)"!][!//
[!VAR "cast" = "$serverPath/port_arg_types/*[$pos]"!][!//
[!VAR "literal" = "."!][!//
[!IF "contains(.,'U') and num:isnumber(substring-before(.,'U'))"!][!VAR "literal" = "substring-before(.,'U')"!][!ENDIF!][!//
[!VAR "actuals" = "concat($actuals,$comma,'(',$cast,')',$literal)"!][!//
[!VAR "comma" = "', '"!][!//
[!ENDLOOP!][!//
[!LOOP "arguments/*"!][!//
[!VAR "actuals" = "concat($actuals,$comma,name)"!][!//
[!VAR "comma" = "', '"!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
[!IF "$voidReturn='true'"!][!//
  Std_ReturnType ret = RTE_E_OK;
  [!"$server"!]([!"$actuals"!]);
[!ELSE!][!//
  Std_ReturnType ret;
  ret = [!"$server"!]([!"$actuals"!]);
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "OperationFunction"!][!//
[!CALL "CallContext"!][!//
[!IF "$callFunction='yes'"!][!//
[!CALL "OperationSignature", "runnable"="'no'", "prototype"="'no'"!][!//
{
[!IF "connected='true'"!][!//
[!CALL "ServerCall"!][!//
[!ELSE!][!//
  Std_ReturnType ret = RTE_E_UNCONNECTED;
[!LOOP "arguments/*"!][!//
  [!"name"!] = [!"name"!];
[!ENDLOOP!][!//
[!ENDIF!][!//
  return ret;
}
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "ModeFunction"!][!//
[!CALL "ModeContext"!][!//
[!CALL "ModeSignature"!]
{
[!IF "kind='SWITCH'"!][!//
  Std_ReturnType ret = RTE_E_OK;
[!IF "has_state_machine='true'"!][!//
  uint8 internalIndexNextMode = Rte_GetInternalModeIndex_[!"$modeId"!](nextMode);
  uint8 internalIndexCurrentMode;
  [!"mode_c_type"!] currentMode;
  SuspendOSInterrupts();
  currentMode = [!"state_var_name"!];
  internalIndexCurrentMode = Rte_GetInternalModeIndex_[!"$modeId"!](currentMode);
  if (internalIndexNextMode >= [!"num:i(count(mode_values/*))"!]U)
  {
    ResumeOSInterrupts();
    ret = RTE_E_LIMIT;
  }
  else if (internalIndexCurrentMode >= [!"num:i(count(mode_values/*))"!]U)
  {
    ResumeOSInterrupts();
    ret = RTE_E_LIMIT;
  }
  else
  {
    [!"state_var_name"!] = nextMode;
    ResumeOSInterrupts();
  }
[!ELSE!][!//
  nextMode = nextMode;
[!ENDIF!][!//
  return ret;
[!ELSE!][!//
  [!"mode_c_type"!] curMode;
  curMode = [!IF "has_state_machine='true'"!][!"state_var_name"!][!ELSE!]RTE_MODE_[!"$modeId"!]_[!"initial_mode"!][!ENDIF!];
  return curMode;
[!ENDIF!][!//
}
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
