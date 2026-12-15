[!NOCODE!][!//
[!MACRO "IocChannel"!][!NOCODE!][!//
[!VAR "channel" = "as:name(.)"!][!//
[!VAR "ctype" = "text:split(OsIocDataProperties/*[1]/OsIocDataTypeRef,'/')[last()]"!][!//
[!IF "string-length($ctype)=0"!][!VAR "ctype" = "OsIocDataProperties/*[1]/OsIocDataType"!][!ENDIF!][!//
[!VAR "initial" = "OsIocDataProperties/*[1]/OsIocInitValue"!][!//
[!VAR "sender" = "as:name(node:ref(OsIocSenderProperties/*[1]/OsIocSendingOsApplicationRef))"!][!//
[!VAR "receiver" = "as:name(node:ref(OsIocReceiverProperties/*[1]/OsIocReceivingOsApplicationRef))"!][!//
[!VAR "sendCore" = "substring-before(substring-after($appCores,concat('|',$sender,':')),'|')"!][!//
[!VAR "recvCore" = "substring-before(substring-after($appCores,concat('|',$receiver,':')),'|')"!][!//
[!VAR "spin" = "as:name(node:ref(OsIocSpinlock))"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
