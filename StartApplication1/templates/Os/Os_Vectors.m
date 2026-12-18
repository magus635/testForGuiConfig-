[!NOCODE!][!//
[!/* Generic_CortexR52_ASIMD uses a GICv3. MaxSources is inclusive. */!][!//
[!VAR "irqLast" = "num:i(as:modconf('Os')/OsPublishedInformation/OsDerivativeInformation/*[1]/OsSystemIntCtrl/OsSystemIntCtrlMaxSources)"!][!//
[!IF "$irqLast<31"!][!ERROR "GICv3 requires a valid OsSystemIntCtrlMaxSources"!][!ENDIF!][!//
[!VAR "irqCount" = "num:i($irqLast+1)"!][!//
[!ENDNOCODE!][!//
