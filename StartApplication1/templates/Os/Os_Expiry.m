[!NOCODE!][!//
[!MACRO "PointConfig"!][!//
[!VAR "nextPoint" = "substring-before(substring-after($sequence,concat('|',$suffix,'|')),'|')"!][!//
[!VAR "nextCast" = "'SCHTEXPO'"!][!//
[!VAR "pointKind" = "'EXECUTE'"!][!//
[!VAR "delta" = "0"!][!//
[!IF "string-length($nextPoint)>0"!][!//
[!IF "contains($shorten,concat('|',$nextPoint,':'))"!][!VAR "nextCast" = "'SCHTEXPOSYNC'"!][!ENDIF!][!//
[!VAR "fromTick" = "substring-before(substring-after($ticks,concat('|',$suffix,':')),'|')"!][!//
[!VAR "toTick" = "substring-before(substring-after($ticks,concat('|',$nextPoint,':')),'|')"!][!//
[!VAR "delta" = "$toTick - $fromTick"!][!//
[!IF "$adjust='true'"!][!VAR "pointKind" = "'EXECUTE_SYNC'"!][!//
[!ELSEIF "$tableKind='EXPLICIT'"!][!VAR "pointKind" = "'EXECUTE_SYNC_ZERO'"!][!ENDIF!][!//
[!ELSEIF "$repeat='true'"!][!VAR "pointKind" = "'EXECUTE_CYCLIC'"!][!//
[!ELSE!][!VAR "pointKind" = "'EXECUTE_SINGLE_SHOT'"!][!ENDIF!][!//
[!IF "$actionTasks>0"!][!//
OS_LOCAL CONST(Os_SchTExPoActionTaskConfigType, OS_CONST) OsCfg_ExPo_[!"$point"!]_Tasks[[!"$countPrefix"!]_TASKS] =
{
[!VAR "actionIdx" = "0"!][!//
[!LOOP "node:order(OsScheduleTableTaskActivation/*,'0 - num:i(node:ref(OsScheduleTableActivateTaskRef)/OsTaskPriority)')"!][!//
[!VAR "actionIdx" = "$actionIdx+1"!][!//
  { &OsCfg_Task_[!"as:name(node:ref(OsScheduleTableActivateTaskRef))"!] }[!IF "$actionIdx<$actionTasks"!],[!ENDIF!]
[!ENDLOOP!][!//
};
[!ENDIF!][!//
[!IF "$actionEvents>0"!][!//
OS_LOCAL CONST(Os_SchTExPoActionEventConfigType, OS_CONST) OsCfg_ExPo_[!"$point"!]_Events[[!"$countPrefix"!]_EVENTS] =
{
[!VAR "actionIdx" = "0"!][!//
[!LOOP "node:order(OsScheduleTableEventSetting/*,'0 - num:i(node:ref(OsScheduleTableSetEventTaskRef)/OsTaskPriority)')"!][!//
[!VAR "actionIdx" = "$actionIdx+1"!][!//
  { &OsCfg_Task_[!"as:name(node:ref(OsScheduleTableSetEventTaskRef))"!], [!"as:name(node:ref(OsScheduleTableSetEventRef))"!] }[!IF "$actionIdx<$actionEvents"!],[!ENDIF!]
[!ENDLOOP!][!//
};
[!ENDIF!][!//
OS_LOCAL CONST(Os_[!"$pointType"!]ConfigType, OS_CONST) OsCfg_ExPo_[!"$point"!] =
[!IF "$adjust='true'"!][!//
{
[!ENDIF!][!//
{
[!IF "string-length($nextPoint)>0"!][!//
  OS_SCHT_CASTCONFIG_[!"$nextCast"!]_2_SCHTEXPO(OsCfg_ExPo_[!"$tableName"!]_[!"$nextPoint"!]),
[!ELSE!][!//
  NULL_PTR,
[!ENDIF!][!//
  OS_SCHT_EXPO_KIND_[!"$pointKind"!],
  [!IF "$actionTasks>0"!]OsCfg_ExPo_[!"$point"!]_Tasks[!ELSE!]NULL_PTR[!ENDIF!],
  [!"$countPrefix"!]_TASKS,
  [!IF "$actionEvents>0"!]OsCfg_ExPo_[!"$point"!]_Events[!ELSE!]NULL_PTR[!ENDIF!],
  [!"$countPrefix"!]_EVENTS,
  ((Os_TickType)[!"num:i($delta)"!])
[!IF "$adjust='true'"!][!//
},
  ((Os_TickType)-[!"substring-before(substring-after($shorten,concat('|',$suffix,':')),'|')"!]),
  ((Os_TickType)[!"substring-before(substring-after($lengthen,concat('|',$suffix,':')),'|')"!])
[!ENDIF!][!//
};
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
