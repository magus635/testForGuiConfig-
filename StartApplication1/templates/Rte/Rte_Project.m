[!NOCODE!][!//
[!/* Motor's Core1 application integrates TestFrame immediately before task termination.
     These settings are outside the AUTOSAR SWC model. Clear all four to omit the hook. */!]
[!VAR "headerOwner" = "'SystemApplication_OsCore1'"!][!//
[!VAR "appHeader" = "'Test_frame.h'"!][!//
[!VAR "taskWithHook" = "'OsTask_ApplicationInit_Core1'"!][!//
[!VAR "taskHook" = "'HwFcnAndFsmInit'"!][!//
[!/* Existing exported names from TestSuit.map / RecordConstantList.
     The key is a zero-valued record's implementation type and field count.
     Initializer data comes from the configured port, independently of this map. */!]
[!VAR "zeroRecordAliases" = "'AswIoc_MotorStatusType/9=904495498C821C24C0A93E5FF5BD2DEA AswOptCapability_OptCmdType/3=EB217251699589E4AD0C3CB1DD923590'"!][!//
[!ENDNOCODE!][!//
