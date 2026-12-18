[!NOCODE!][!//
[!/* Original DPA compiler: LlvmHighTec. The workspace exposes the selected
     derivative via vBaseEnv. A standalone Os model has only the CPU group. */!]
[!VAR "device" = "'TONGXIN_THA6206'"!][!//
[!IF "node:exists(as:modconf('vBaseEnv')/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)"!][!//
[!VAR "selected" = "node:ref(as:modconf('vBaseEnv')/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvTestedDerivative"!][!//
[!IF "string-length($selected)>0"!][!VAR "device" = "text:toupper($selected)"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "compiler" = "'LLVMHIGHTEC'"!][!//
[!ENDNOCODE!][!//
