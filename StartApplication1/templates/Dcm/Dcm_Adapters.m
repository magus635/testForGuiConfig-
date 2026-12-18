[!NOCODE!][!//
[!/* Direction of transmission for each integer. The selectors describe the
     order of the bytes on the diagnostic connection, independent of CPU order. */!]
[!MACRO "ByteOrder", "width"="", "order"=""!][!NOCODE!][!//
[!VAR "bytes" = "'Byte'"!][!//
[!IF "$width=2"!][!//
[!IF "$order='BIG_ENDIAN'"!][!VAR "bytes" = "'Hi Lo'"!][!ELSE!][!VAR "bytes" = "'Lo Hi'"!][!ENDIF!][!//
[!ELSEIF "$width=4"!][!//
[!IF "$order='BIG_ENDIAN'"!][!VAR "bytes" = "'HiHi HiLo LoHi LoLo'"!][!ELSE!][!VAR "bytes" = "'LoLo LoHi HiLo HiHi'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "DidRead"!][!//
{
  Std_ReturnType stdReturn;
  [!"$ctype"!] lReadData[!IF "$array='true'"!][[!"$elements"!]][!ENDIF!];
  DCM_IGNORE_UNREF_PARAM(DID);
[!IF "$asynchronous='false'"!][!//
  DCM_IGNORE_UNREF_PARAM(opStatus);
[!ENDIF!][!//
  stdReturn = Rte_Call_DataServices_[!"$method"!]([!IF "$asynchronous='true'"!]opStatus, [!ENDIF!]&lReadData[!IF "$array='true'"!][0][!ENDIF!]);
  if (stdReturn == E_OK)
  {
[!VAR "expr" = "'lReadData'"!][!//
[!IF "$array='true'"!][!//
[!VAR "expr" = "'lReadData[lIndex]'"!][!//
    Dcm_MsgLenType lIndex;
    for (lIndex = 0; lIndex < [!"$elements"!]u; ++lIndex)
    {
[!ENDIF!][!//
[!CALL "ByteOrder", "width"="$unit", "order"="$byteOrder"!][!//
[!LOOP "text:split($bytes,' ')"!][!//
    [!IF "$array='true'"!]  [!ENDIF!]Dcm_UtiProvideDataAsU8(pDataContext, [!IF ".='Byte'"!][!"$expr"!][!ELSE!]Dcm_UtiGet[!"."!]Byte([!"$expr"!])[!ENDIF!]);
[!ENDLOOP!][!//
[!IF "$array='true'"!][!//
    }
[!ENDIF!][!//
  }
  return stdReturn;
}
[!ENDMACRO!][!//

[!MACRO "DidWrite"!][!//
{
[!IF "$array='true' and $unit>1"!][!//
  [!"$ctype"!] lWriteData[[!"$elements"!]];
  Dcm_UtiConvertToUint[!"num:i($unit*8)"!]Array(data,
[!IF "starts-with($ctype,'sint')"!][!//
    ((P2VAR(uint[!"num:i($unit*8)"!], AUTOMATIC, DCM_VAR_NOINIT))(&lWriteData[0])),
[!ELSE!][!//
    &lWriteData[0],
[!ENDIF!][!//
    [!"$elements"!],
    DCM_[!"$byteOrder"!]
  );
[!ENDIF!][!//
[!IF "$asynchronous='false'"!][!//
  DCM_IGNORE_UNREF_PARAM(opStatus);
[!ENDIF!][!//
  return Rte_Call_DataServices_[!"$method"!](
[!IF "$array='true' and $unit>1"!][!//
    &lWriteData[0],
[!ELSEIF "$array='true'"!][!//
    ((P2CONST([!"$ctype"!], AUTOMATIC, DCM_VAR_NOINIT))(data)),
[!ELSEIF "$unit=1"!][!//
    (([!"$ctype"!])(data[0])),
[!ELSE!][!//
    (([!"$ctype"!])(Dcm_UtiMake[!"num:i($unit*8)"!]Bit([!FOR "b"="0" TO "$unit - 1"!][!IF "$b>0"!], [!ENDIF!]data[[!IF "$byteOrder='BIG_ENDIAN'"!][!"$b"!][!ELSE!][!"num:i($unit - $b - 1)"!][!ENDIF!]][!ENDFOR!]))),
[!ENDIF!][!//
[!IF "$asynchronous='true'"!][!//
    opStatus,
[!ENDIF!][!//
    ErrorCode
  );
}
[!ENDMACRO!][!//

[!MACRO "DidAdapters"!][!//
[!LOOP "text:split($didWrappers,';')"!][!//
[!VAR "method" = "text:split(.,':')[1]"!][!//
[!VAR "action" = "text:split(.,':')[2]"!][!//
[!VAR "format" = "text:split(.,':')[3]"!][!//
[!VAR "length" = "num:i(text:split(.,':')[4])"!][!//
[!VAR "byteOrder" = "text:split(.,':')[5]"!][!//
[!VAR "asynchronous" = "text:split(.,':')[6]"!][!//
[!VAR "array" = "contains($format,'_N')"!][!//
[!VAR "ctype" = "text:tolower(substring-before(concat($format,'_'),'_'))"!][!//
[!VAR "unit" = "1"!][!//
[!IF "contains($format,'16')"!][!VAR "unit" = "2"!][!ELSEIF "contains($format,'32')"!][!VAR "unit" = "4"!][!ENDIF!][!//
[!IF "$length mod $unit != 0"!][!ERROR!]Signal width incompatible with [!"$format"!] on [!"$method"!].[!ENDERROR!][!ENDIF!]
[!VAR "elements" = "num:i($length div $unit)"!][!//
DCM_LOCAL FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_DidMgr_[!"$method"!](
[!IF "$action='ReadData'"!][!//
  uint16 DID,
  Dcm_OpStatusType opStatus,
  Dcm_DiagDataContextPtrType pDataContext
[!ELSE!][!//
  P2CONST(uint8, AUTOMATIC, DCM_VAR_NOINIT) data,
  Dcm_OpStatusType opStatus,
  Dcm_NegativeResponseCodePtrType ErrorCode
[!ENDIF!][!//
  )[!"$term"!]
[!IF "$emit='impl'"!][!//
[!IF "$action='ReadData'"!][!CALL "DidRead"!][!ELSE!][!CALL "DidWrite"!][!ENDIF!][!//

[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "RidAdapters"!][!//
[!LOOP "text:split($ridWrappers,';')"!][!//
[!VAR "ridName" = "text:split(.,':')[1]"!][!//
[!VAR "ridCall" = "text:split(.,':')[2]"!][!//
[!VAR "inputs" = "text:split(.,':')[3]"!][!//
[!VAR "outputs" = "text:split(.,':')[4]"!][!//
DCM_LOCAL FUNC(Std_ReturnType, DCM_CALLOUT_CODE) [!"$ridName"!](
  Dcm_OpStatusType OpStatus,
  Dcm_MsgContextPtrType pMsgContext,
  Dcm_RidMgrRidLengthPtrType DataLength,
  Dcm_NegativeResponseCodePtrType ErrorCode
  )[!"$term"!]
[!IF "$emit='impl'"!][!//
{
[!IF "$inputs!='-'"!][!//
[!LOOP "text:split($inputs,'|')"!][!//
  [!"text:split(.,'/')[2]"!] dataIn[!"text:split(.,'/')[1]"!];
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$outputs!='-'"!][!//
[!LOOP "text:split($outputs,'|')"!][!//
  [!"text:split(.,'/')[2]"!] dataOut[!"text:split(.,'/')[1]"!];
[!ENDLOOP!][!//
[!ENDIF!][!//
  Std_ReturnType stdReturn;
[!IF "$inputs!='-'"!][!//
[!LOOP "text:split($inputs,'|')"!][!//
[!VAR "base" = "num:i(text:split(.,'/')[5])"!][!//
[!VAR "width" = "num:i(text:split(.,'/')[3])"!][!//
[!VAR "endian" = "text:split(.,'/')[4]"!][!//
  dataIn[!"text:split(.,'/')[1]"!] = (([!"text:split(.,'/')[2]"!])([!IF "$width>1"!]Dcm_UtiMake[!"num:i($width*8)"!]Bit([!ENDIF!][!FOR "i" = "0" TO "$width - 1"!][!IF "$i>0"!], [!ENDIF!]Dcm_UtiGetReqDataAsU8Rel(pMsgContext, [!IF "$endian='LITTLE_ENDIAN'"!][!"num:i($base+$width - $i - 1)"!][!ELSE!][!"num:i($base+$i)"!][!ENDIF!]u)[!ENDFOR!][!IF "$width>1"!])[!ENDIF!]));
[!ENDLOOP!][!//
[!ENDIF!][!//
  DCM_IGNORE_UNREF_PARAM(DataLength);
  stdReturn = [!"$ridCall"!](
[!IF "$inputs!='-'"!][!//
[!LOOP "text:split($inputs,'|')"!][!//
    dataIn[!"text:split(.,'/')[1]"!],
[!ENDLOOP!][!//
[!ENDIF!][!//
    OpStatus,
[!IF "$outputs!='-'"!][!//
[!LOOP "text:split($outputs,'|')"!][!//
    &dataOut[!"text:split(.,'/')[1]"!],
[!ENDLOOP!][!//
[!ENDIF!][!//
    ErrorCode
  );
[!IF "$outputs!='-'"!][!//
  if (E_OK == stdReturn)
  {
[!LOOP "text:split($outputs,'|')"!][!//
[!VAR "arg" = "concat('dataOut',text:split(.,'/')[1])"!][!//
[!VAR "base" = "num:i(text:split(.,'/')[5])"!][!//
[!CALL "ByteOrder", "width"="text:split(.,'/')[3]", "order"="text:split(.,'/')[4]"!][!//
    {
[!LOOP "text:split($bytes,' ')"!][!//
      Dcm_UtiSetResDataAsU8Rel(pMsgContext, [!"num:i($base)"!]u, [!IF ".='Byte'"!][!"$arg"!][!ELSE!]Dcm_UtiGet[!"."!]Byte([!"$arg"!])[!ENDIF!]);
[!VAR "base" = "$base+1"!][!//
[!ENDLOOP!][!//
    }
[!ENDLOOP!][!//
  }
[!ENDIF!][!//
  return stdReturn;
}

[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
