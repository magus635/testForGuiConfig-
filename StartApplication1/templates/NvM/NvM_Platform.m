[!NOCODE!][!//
[!/* TemplateUtil.getModuleNameWithAPIInfix reads the selected device's
     module definition, e.g. /MICROSAR/Fee_30_FlexNor/Fee. */!][!//
[!VAR "feeApi" = "'Fee'"!][!//
[!VAR "eaApi" = "'Ea'"!][!//
[!LOOP "as:modconf('MemIf')/MemIfMemHwA/*"!][!//
[!VAR "deviceRef" = "node:ref(MemIfMemHwARef)/../DEFINITION-REF"!][!//
[!/* A renamed FeeGeneral or EaGeneral instance has an extra grouping
     node. Resolve its module in the same way as MemIf_Model.m. */!]
[!IF "node:ref(MemIfMemHwARef)/../DEFINITION-NAME=node:ref(MemIfMemHwARef)/DEFINITION-NAME"!][!//
[!VAR "deviceRef" = "node:ref(MemIfMemHwARef)/../../DEFINITION-REF"!][!//
[!ENDIF!][!//
[!VAR "deviceModule" = "text:split($deviceRef,'/')[last()]"!][!//
[!VAR "deviceApi" = "$deviceModule"!][!//
[!VAR "infix" = "substring-before(substring-after($deviceRef,concat('/',$deviceModule,'_')),'/')"!][!//
[!IF "string-length($infix)>0"!][!VAR "deviceApi" = "concat($deviceModule,'_',$infix)"!][!ENDIF!][!//
[!IF "$deviceModule='Fee'"!][!VAR "feeApi" = "$deviceApi"!][!ENDIF!][!//
[!IF "$deviceModule='Ea'"!][!VAR "eaApi" = "$deviceApi"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!/* LLVM HighTec was selected in the original Vector workspace. */!][!//
[!VAR "compiler" = "'LLVMHIGHTEC'"!][!//
[!VAR "processor" = "'TONGXIN_THA6206'"!][!//
[!IF "node:exists(as:modconf('vBaseEnv')/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)"!][!//
[!VAR "part" = "node:ref(as:modconf('vBaseEnv')/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvTestedDerivative"!][!//
[!IF "string-length($part)>0"!][!VAR "processor" = "text:toupper($part)"!][!ENDIF!][!//
[!ENDIF!][!//

[!MACRO "PlatformDefines"!][!//
[!IF "count(as:modconf('EcuC'))>0"!][!//
[!VAR "atomic" = "32"!][!//
[!VAR "order" = "'LSB2MSB'"!][!//
[!VAR "dummyKind" = "'SelfAssignment'"!][!//
[!IF "as:modconf('EcuC')/EcucGeneral/BitOrder='MSB_to_LSB' or as:modconf('vSet')/vSetPlatform/vSetBitOrder='MSB_to_LSB'"!][!VAR "order" = "'MSB2LSB'"!][!ENDIF!][!//
[!IF "node:exists(as:modconf('vSet')/vSetGeneral/vSetDummyStatementKind)"!][!//
[!VAR "dummyKind" = "as:modconf('vSet')/vSetGeneral/vSetDummyStatementKind"!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')/EcucGeneral/DummyStatementKind)"!][!//
[!VAR "dummyKind" = "as:modconf('EcuC')/EcucGeneral/DummyStatementKind"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')/EcucGeneral/AtomicVariableAccess)"!][!//
[!VAR "atomic" = "substring-before(substring-after(as:modconf('EcuC')/EcucGeneral/AtomicVariableAccess,'Atomic'),'BitAccess')"!][!//
[!ENDIF!][!//
#ifndef NVM_USE_DUMMY_STATEMENT
#define NVM_USE_DUMMY_STATEMENT [!CALL "Std", "value"="as:modconf('EcuC')/EcucGeneral/DummyStatement='true'"!]
#endif
#ifndef NVM_DUMMY_STATEMENT
#define NVM_DUMMY_STATEMENT(v) [!IF "$dummyKind='SelfAssignment'"!](v)=(v)[!ELSE!](void)(v)[!ENDIF!]
#endif
#ifndef NVM_DUMMY_STATEMENT_CONST
#define NVM_DUMMY_STATEMENT_CONST(v) (void)(v)
#endif
#ifndef NVM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define NVM_ATOMIC_BIT_ACCESS_IN_BITFIELD [!CALL "Std", "value"="as:modconf('EcuC')/EcucGeneral/AtomicBitAccessInBitfield='true'"!]
#endif
#ifndef NVM_ATOMIC_VARIABLE_ACCESS
#define NVM_ATOMIC_VARIABLE_ACCESS [!"num:i($atomic)"!]u
#endif
#ifndef NVM_PROCESSOR_[!"$processor"!]
#define NVM_PROCESSOR_[!"$processor"!]
#endif
#ifndef NVM_COMP_[!"$compiler"!]
#define NVM_COMP_[!"$compiler"!]
#endif
#ifndef NVM_GEN_GENERATOR_MSR
#define NVM_GEN_GENERATOR_MSR
#endif
#ifndef NVM_CPUTYPE_BITORDER_[!"$order"!]
#define NVM_CPUTYPE_BITORDER_[!"$order"!]
#endif
#ifndef NVM_CONFIGURATION_VARIANT_PRECOMPILE
#define NVM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef NVM_CONFIGURATION_VARIANT_LINKTIME
#define NVM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef NVM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define NVM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef NVM_CONFIGURATION_VARIANT
#define NVM_CONFIGURATION_VARIANT NVM_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef NVM_POSTBUILD_VARIANT_SUPPORT
#define NVM_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif
[!ELSE!][!//
#ifndef NVM_DUMMY_STATEMENT
# define NVM_DUMMY_STATEMENT(v) (void)(v)
#endif
#ifndef NVM_DUMMY_STATEMENT_CONST
# define NVM_DUMMY_STATEMENT_CONST(v) (void)(v)
#endif
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
