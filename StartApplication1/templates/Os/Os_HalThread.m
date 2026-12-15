[!NOCODE!][!//
[!MACRO "HalThread", "thread"="", "stackName"="", "initial"="", "function"="", "trap"=""!][!//
CONST(Os_Hal_ContextConfigType, OS_CONST) OsCfg_Hal_Context_[!"$thread"!] =
{
  (uint32)(OS_STACK_GETLIMIT(OsCfg_Stack_[!"$stackName"!]_Dyn)),
  (uint32)Os_Hal_ProcessorMode_System,
  (uint32)[!"$initial"!],
  (uint32)&[!"$function"!],
  (uint32)[!IF "$trap='0'"!]0[!ELSE!]&[!"$trap"!][!ENDIF!],
  (uint32)0uL,
  0uL,
};
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
