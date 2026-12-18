[!NOCODE!][!//
[!/* OsTraceConstants.SERVICES: service ID and published ORTI name. */!]
[!VAR "traceServices" = "''"!][!//
[!VAR "traceServices" = "concat($traceServices,'02:GetApplicationID 04:GetISRID 06:CallTrustedFunction 08:CheckISRMemoryAccess 0A:CheckTaskMemoryAccess 0C:CheckObjectAccess ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'0E:CheckObjectOwnership 10:StartScheduleTableRel 12:StartScheduleTableAbs 14:StopScheduleTable 16:NextScheduleTable 18:StartScheduleTableSynchron ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'1A:SyncScheduleTable 1C:SetScheduleTableAsync 1E:GetScheduleTableStatus 20:IncrementCounter 22:GetCounterValue 24:GetElapsedValue ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'26:TerminateApplication 28:AllowAccess 2A:GetApplicationState 2C:GetNumberOfActivatedCores 2E:GetCoreID 30:StartCore ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'32:StartNonAutosarCore 34:GetSpinlock 36:ReleaseSpinlock 38:TryToGetSpinlock 3A:ShutdownAllCores 3C:ControlIdle ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'3E:IocSend 40:IocWrite 42:IocSendGroup 44:IocWriteGroup 46:IocReceive 48:IocRead ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'4A:IocReceiveGroup 4C:IocReadGroup 4E:IocEmptyQueue 50:GetCurrentApplicationID 52:CallNonTrustedFunction 54:GetTaskStackUsage ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'56:GetISRStackUsage 58:GetKernelStackUsage 5A:GetStartupHookStackUsage 5C:GetErrorHookStackUsage 5E:GetShutdownHookStackUsage 60:GetProtectionHookStackUsage ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'62:GetSemaphore 64:ReleaseSemaphore 66:StartOS 68:GetActiveApplicationMode 6A:DisableAllInterrupts 6C:EnableAllInterrupts ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'6E:SuspendAllInterrupts 70:ResumeAllInterrupts 72:SuspendOSInterrupts 74:ResumeOSInterrupts 76:ActivateTask 78:TerminateTask ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'7A:ChainTask 7C:GetTaskID 7E:GetTaskState 80:Schedule 82:SetEvent 84:ClearEvent ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'86:GetEvent 88:WaitEvent 8A:GetAlarmBase 8C:GetAlarm 8E:SetRelAlarm 90:SetAbsAlarm ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'92:CancelAlarm 94:GetResource 96:ReleaseResource 98:GetVersionInfo 9E:EnterPreStartTask A0:ShutdownOS ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'A2:GetUnhandledIrq A4:GetUnhandledExc A6:DisableOSInterrupts A8:EnableOSInterrupts AA:ReadPeripheral8 AC:ReadPeripheral16 ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'AE:ReadPeripheral32 B0:WritePeripheral8 B2:WritePeripheral16 B4:WritePeripheral32 B6:ModifyPeripheral8 B8:ModifyPeripheral16 ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'BA:ModifyPeripheral32 BC:GetDetailedError BE:OSErrorGetServiceId C0:DisableInterruptSource C2:EnableInterruptSource C4:ClearPendingInterrupt ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'C6:IsInterruptSourceEnabled C8:IsInterruptPending CA:CallFastTrustedFunction CC:BarrierSynchronize CE:GetExceptionContext D0:SetExceptionContext ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'D2:InitialEnableInterruptSources D4:GetCoreStartState D6:GetExceptionAddress D8:GetNonTrustedFunctionStackUsage DA:EnableInterruptsPreStart DC:GetInitHookStackUsage ')"!][!//
[!VAR "traceServices" = "concat($traceServices,'DE:ActivateTaskAsyn E0:SetEventAsyn ')"!][!//
[!ENDNOCODE!][!//
