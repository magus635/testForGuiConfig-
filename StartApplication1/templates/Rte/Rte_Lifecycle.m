[!NOCODE!][!//
[!MACRO "AlarmControl", "bsw"="", "start"=""!][!//
[!LOOP "node:order(as:modconf('RteModel')/os_activations/*[core_id=$core and is_bsw=$bsw],'name')"!][!//
[!IF "string-length(alarm_name)>0"!][!//
[!IF "$start='yes'"!][!//
[!IF "period_ms<=0 or offset_ms<0 or string-length(counter_name)=0"!][!//
[!ERROR!]Invalid activation timing or unresolved counter for [!"alarm_name"!].[!ENDERROR!]
[!ENDIF!][!//
[!VAR "timeUnit" = "'MSEC'"!][!//
[!VAR "factor" = "1"!][!//
[!IF "period_ms>=1000 and (period_ms mod 1000)=0 and (offset_ms mod 1000)=0"!][!//
[!VAR "timeUnit" = "'SEC'"!][!//
[!VAR "factor" = "0.001"!][!//
[!ELSEIF "period_ms!=round(period_ms) or offset_ms!=round(offset_ms)"!][!//
[!VAR "timeUnit" = "'USEC'"!][!//
[!VAR "factor" = "1000"!][!//
[!ENDIF!][!//
[!VAR "toTicks" = "concat('RTE_',$timeUnit,'_',counter_name)"!][!//
[!IF "$bsw='true'"!]  [!ELSE!]    [!ENDIF!](void)SetRelAlarm([!"alarm_name"!], [!"$toTicks"!]([!"num:i(round(offset_ms * $factor))"!]U) + (TickType)1U, [!"$toTicks"!]([!"num:i(round(period_ms * $factor))"!]U));
[!ELSE!][!//
    (void)CancelAlarm([!"alarm_name"!]);
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "tables" = "'|'"!][!//
[!LOOP "node:order(as:modconf('RteModel')/os_activations/*[core_id=$core and is_bsw=$bsw],'schedule_table_name')"!][!//
[!IF "string-length(schedule_table_name)>0 and not(contains($tables,concat('|',schedule_table_name,'|')))"!][!//
[!VAR "tables" = "concat($tables,schedule_table_name,'|')"!][!//
[!IF "$start='yes'"!][!//
[!IF "$bsw='true'"!]  [!ELSE!]    [!ENDIF!](void)StartScheduleTableRel([!"schedule_table_name"!], (TickType)1U);
[!ELSE!][!//
    (void)StopScheduleTable([!"schedule_table_name"!]);
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "Activate", "bsw"=""!][!//
[!LOOP "as:modconf('RteModel')/task_schedules/*[core_id=$core]"!][!//
[!IF "(is_init_task='true' or count(os_events/*)>0) and count(calls/*[is_service=$bsw])>0"!][!//
[!IF "$bsw='true' or count(calls/*[is_service='true'])=0"!][!//
    (void)ActivateTask([!"task_name"!]);
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "QueueInit"!][!//
[!IF "count(as:modconf('RteModel')/swc_components/*[core_id=$core]/reads/*[is_queued='true'])>0"!][!//
    Rte_QInit[!"$coreName"!]();
[!LOOP "as:modconf('RteModel')/os_applications/*"!][!//
[!VAR "localApp" = "."!][!//
[!IF "count(../../swc_components/*[os_application=$localApp and core_id=$core]/reads/*[is_queued='true'])>0"!][!//
    Rte_[!"$localApp"!]_QOverflowInit();
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//

[!LOOP "text:split('Start Init StartTiming',' ')"!][!//
[!VAR "phase" = "."!][!//
FUNC(void, RTE_CODE) SchM_[!"$phase"!](void)
{
  uint32 id = GetCoreID();
[!LOOP "as:modconf('RteModel')/os_cores/*"!][!//
[!CALL "CoreContext"!][!//
[!IF "string-length($coreApp)>0"!][!//
  if (id == OS_CORE_ID_[!"$core"!])
  {
[!IF "$phase='StartTiming'"!][!//
    SchM_StartTiming[!"$coreName"!]();
[!ELSE!][!//
[!IF "$phase='Init'"!][!CALL "Activate", "bsw"="'true'"!][!ENDIF!][!//
    Rte_InitState[!"$suffix"!] = RTE_STATE_SCHM_[!"text:toupper($phase)"!];
[!ENDIF!][!//
  }
[!ENDIF!][!//
[!ENDLOOP!][!//
}

[!ENDLOOP!][!//
[!LOOP "os_cores/*"!][!//
[!CALL "CoreContext"!][!//
FUNC(void, RTE_CODE) SchM_StartTiming[!"$coreName"!](void)
{
[!CALL "AlarmControl", "bsw"="'true'", "start"="'yes'"!][!//
}

[!ENDLOOP!][!//
FUNC(Std_ReturnType, RTE_CODE) Rte_Start(void)
{
  uint32 id = GetCoreID();
[!LOOP "os_cores/*"!][!//
[!CALL "CoreContext"!][!//
[!IF "string-length($coreApp)>0"!][!//
  if (id == OS_CORE_ID_[!"$core"!])
  {
[!CALL "QueueInit"!][!//
[!CALL "Activate", "bsw"="'false'"!][!//
[!CALL "AlarmControl", "bsw"="'false'", "start"="'yes'"!][!//
[!IF "$core=0"!][!//
    Rte_StartTiming_InitState = RTE_STATE_INIT;
[!ENDIF!][!//
    Rte_InitState[!"$suffix"!] = RTE_STATE_INIT;
  }
[!ENDIF!][!//
[!ENDLOOP!][!//
  return RTE_E_OK;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Stop(void)
{
  uint32 id = GetCoreID();
[!LOOP "os_cores/*"!][!//
[!CALL "CoreContext"!][!//
[!IF "string-length($coreApp)>0"!][!//
  if (id == OS_CORE_ID_[!"$core"!])
  {
[!IF "$core=0"!][!//
    Rte_StartTiming_InitState = RTE_STATE_UNINIT;
[!ENDIF!][!//
[!CALL "AlarmControl", "bsw"="'false'", "start"="'no'"!][!//
    Rte_InitState[!"$suffix"!] = RTE_STATE_SCHM_INIT;
  }
[!ENDIF!][!//
[!ENDLOOP!][!//
  return RTE_E_OK;
}

FUNC(void, RTE_CODE) SchM_Deinit(void)
{
  uint32 id = GetCoreID();
[!LOOP "os_cores/*"!][!//
[!CALL "CoreContext"!][!//
[!IF "string-length($coreApp)>0"!][!//
  if (id == OS_CORE_ID_[!"$core"!])
  {
[!CALL "AlarmControl", "bsw"="'true'", "start"="'no'"!][!//
    Rte_InitState[!"$suffix"!] = RTE_STATE_UNINIT;
  }
[!ENDIF!][!//
[!ENDLOOP!][!//
}

[!IF "meta/disable_rte_init_memory!='true'"!][!//
FUNC(void, RTE_CODE) Rte_InitMemory(void)
{
  uint32 id;
  id = GetCoreID();
[!VAR "firstCore" = "'yes'"!][!//
[!LOOP "os_cores/*"!][!//
[!CALL "CoreContext"!][!//
[!IF "string-length($coreApp)>0"!][!//
  [!IF "$firstCore!='yes'"!]else [!ENDIF!]if (id == OS_CORE_ID_[!"$core"!])
  {
[!VAR "firstCore" = "'no'"!][!//
    Rte_InitState[!"$suffix"!] = RTE_STATE_UNINIT;
[!IF "$core=0"!][!//
    Rte_StartTiming_InitState = RTE_STATE_UNINIT;
[!ENDIF!][!//
[!LOOP "as:modconf('RteModel')/os_applications/*"!][!//
[!VAR "localApp" = "."!][!//
[!IF "count(../../task_schedules/*[core_id=$core and os_application=$localApp]) + count(../../swc_components/*[core_id=$core and os_application=$localApp]) > 0"!][!//
    Rte_InitMemory_[!"$localApp"!]();
[!ENDIF!][!//
[!ENDLOOP!][!//
  }
[!ENDIF!][!//
[!ENDLOOP!][!//
}
[!ENDIF!][!//
