[!NOCODE!][!//
[!/* OsSchTModule builds an ordered expiry chain. The optional endpoint
     objects have no actions. An adjustable point modifies its predecessor. */!]
[!MACRO "ScheduleKind"!][!NOCODE!][!//
[!VAR "tableName" = "as:name(.)"!][!//
[!VAR "tableKind" = "'NON'"!][!//
[!VAR "tableType" = "'SchT'"!][!//
[!IF "OsScheduleTableSync/OsScheduleTblSyncStrategy='IMPLICIT'"!][!VAR "tableKind" = "'IMPLICIT'"!][!//
[!ELSEIF "OsScheduleTableSync/OsScheduleTblSyncStrategy='EXPLICIT'"!][!//
[!VAR "tableKind" = "'EXPLICIT'"!][!//
[!VAR "tableType" = "'SchTSync'"!][!//
[!ENDIF!][!//
[!VAR "tableCast" = "text:toupper($tableType)"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "TablePlan"!][!NOCODE!][!//
[!CALL "ScheduleKind"!][!//
[!VAR "duration" = "num:i(OsScheduleTableDuration)"!][!//
[!VAR "repeat" = "OsScheduleTableRepeating='true'"!][!//
[!VAR "points" = "node:order(OsScheduleTableExpiryPoint/*,'OsScheduleTblExpPointOffset')"!][!//
[!VAR "sequence" = "'|'"!][!//
[!VAR "ticks" = "'|DummyFirst:0|'"!][!//
[!VAR "shorten" = "'|'"!][!//
[!VAR "lengthen" = "'|'"!][!//
[!VAR "idx" = "0"!][!//
[!VAR "lastTick" = "-1"!][!//
[!VAR "previous" = "'DummyFirst'"!][!//
[!LOOP "$points"!][!//
[!VAR "tick" = "num:i(OsScheduleTblExpPointOffset)"!][!//
[!IF "$tick<=$lastTick or $tick>$duration"!][!ERROR!]Invalid expiry offset in [!"$tableName"!].[!ENDERROR!][!ENDIF!]
[!IF "$idx=0 and $tick>0"!][!VAR "sequence" = "'|DummyFirst|'"!][!ENDIF!][!//
[!IF "$tableKind='EXPLICIT' and $tick>0 and node:exists(OsScheduleTblAdjustableExpPoint)"!][!//
[!VAR "shorten" = "concat($shorten,$previous,':',num:i(OsScheduleTblAdjustableExpPoint/OsScheduleTableMaxShorten),'|')"!][!//
[!VAR "lengthen" = "concat($lengthen,$previous,':',num:i(OsScheduleTblAdjustableExpPoint/OsScheduleTableMaxLengthen),'|')"!][!//
[!ENDIF!][!//
[!VAR "idx" = "num:i($idx+1)"!][!//
[!VAR "sequence" = "concat($sequence,$idx,'|')"!][!//
[!VAR "ticks" = "concat($ticks,$idx,':',$tick,'|')"!][!//
[!VAR "lastTick" = "$tick"!][!//
[!VAR "previous" = "$idx"!][!//
[!ENDLOOP!][!//
[!IF "$idx=0"!][!ERROR!]No expiry point for [!"$tableName"!].[!ENDERROR!][!ENDIF!]
[!IF "$lastTick<$duration"!][!//
[!VAR "sequence" = "concat($sequence,'DummyLast|')"!][!//
[!VAR "ticks" = "concat($ticks,'DummyLast:',$duration,'|')"!][!//
[!ENDIF!][!//
[!VAR "first" = "substring-before(substring-after($sequence,'|'),'|')"!][!//
[!VAR "firstCast" = "'SCHTEXPO'"!][!//
[!IF "contains($shorten,concat('|',$first,':'))"!][!VAR "firstCast" = "'SCHTEXPOSYNC'"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "EachPoint", "purpose"=""!][!//
[!CALL "TablePlan"!][!//
[!IF "$first='DummyFirst'"!][!CALL "Point", "suffix"="'DummyFirst'"!][!ENDIF!][!//
[!VAR "idx" = "0"!][!//
[!LOOP "$points"!][!//
[!VAR "idx" = "num:i($idx+1)"!][!//
[!CALL "Point", "suffix"="$idx"!][!//
[!ENDLOOP!][!//
[!IF "$lastTick<$duration"!][!CALL "Point", "suffix"="'DummyLast'"!][!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "Point", "suffix"=""!][!//
[!VAR "point" = "concat($tableName,'_',$suffix)"!][!//
[!VAR "countPrefix" = "concat('OS_CFG_NUM_EXPO_',text:toupper($point))"!][!//
[!VAR "actionTasks" = "num:i(count(OsScheduleTableTaskActivation/*))"!][!//
[!VAR "actionEvents" = "num:i(count(OsScheduleTableEventSetting/*))"!][!//
[!IF "starts-with($suffix,'Dummy')"!][!VAR "actionTasks" = "num:i(0)"!][!VAR "actionEvents" = "num:i(0)"!][!ENDIF!][!//
[!VAR "adjust" = "contains($shorten,concat('|',$suffix,':'))"!][!//
[!VAR "pointType" = "'SchTExPo'"!][!//
[!IF "$adjust='true'"!][!VAR "pointType" = "'SchTExPoSync'"!][!ENDIF!][!//
[!IF "$purpose='sizes'"!][!//
# define [!"$countPrefix"!]_TASKS ([!"$actionTasks"!])
# define [!"$countPrefix"!]_EVENTS ([!"$actionEvents"!])
[!ELSEIF "$purpose='declare'"!][!//
OS_LOCAL CONST(Os_[!"$pointType"!]ConfigType, OS_CONST) OsCfg_ExPo_[!"$point"!];
[!ELSE!][!//
[!CALL "PointConfig"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
