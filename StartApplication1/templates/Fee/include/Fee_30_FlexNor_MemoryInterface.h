[!INCLUDE "Fee_30_FlexNor_Model.m"!][!//
[!CALL "Fee_FileHeader", "fileName"="'Fee_30_FlexNor_MemoryInterface.h'"!][!//


#if !defined (FEE_30_FLEXNOR_MEMORYINTERFACE_H)
# define FEE_30_FLEXNOR_MEMORYINTERFACE_H

# include "[!"$g_MemoryIncludeFile"!]"

[!IF "$g_HasMemAccAreaId = 'true'"!][!//
# define FEE_30_FLEXNOR_MEMACC_ADDRESSAREAID [!"$g_MemAccAreaId"!]
[!ENDIF!][!//


[!IF "$g_IsMemAcc = 'true'"!][!//
#define FEE_30_FLEXNOR_MEMORY_GETSTATUS() MemAcc_GetJobStatus(FEE_30_FLEXNOR_MEMACC_ADDRESSAREAID) 
#define FEE_30_FLEXNOR_MEMORY_GETJOBRESULT() MemAcc_GetJobResult(FEE_30_FLEXNOR_MEMACC_ADDRESSAREAID) 
#define FEE_30_FLEXNOR_MEMORY_READ(address, dataPtr, length) MemAcc_Read(FEE_30_FLEXNOR_MEMACC_ADDRESSAREAID, address, dataPtr, length) 
#define FEE_30_FLEXNOR_MEMORY_BLANKCHECK(address, length) MemAcc_BlankCheck(FEE_30_FLEXNOR_MEMACC_ADDRESSAREAID, address, length) 
#define FEE_30_FLEXNOR_MEMORY_WRITE(address, dataPtr, length) MemAcc_Write(FEE_30_FLEXNOR_MEMACC_ADDRESSAREAID, address, dataPtr, length) 
#define FEE_30_FLEXNOR_MEMORY_ERASE(address, length) MemAcc_Erase(FEE_30_FLEXNOR_MEMACC_ADDRESSAREAID, address, length) 
#define FEE_30_FLEXNOR_MEMORY_CANCEL() MemAcc_Cancel(FEE_30_FLEXNOR_MEMACC_ADDRESSAREAID) 
#define FEE_30_FLEXNOR_MEMORY_ADDRESS_TYPE MemAcc_AddressType 
#define FEE_30_FLEXNOR_MEMORY_LENGTH_TYPE MemAcc_LengthType 
[!ELSEIF "$g_IsFlsApi = 'true'"!][!//
#define FEE_30_FLEXNOR_MEMORY_GETSTATUS() [!"$g_FlsApiGetStatus"!]() 
#define FEE_30_FLEXNOR_MEMORY_GETJOBRESULT() [!"$g_FlsApiGetJobResult"!]() 
#define FEE_30_FLEXNOR_MEMORY_READ(address, dataPtr, length) [!"$g_FlsApiRead"!](address, dataPtr, length) 
#define FEE_30_FLEXNOR_MEMORY_BLANKCHECK(address, length) [!"$g_FlsApiBlankCheck"!](address, length) 
#define FEE_30_FLEXNOR_MEMORY_WRITE(address, dataPtr, length) [!"$g_FlsApiWrite"!](address, dataPtr, length) 
#define FEE_30_FLEXNOR_MEMORY_ERASE(address, length) [!"$g_FlsApiErase"!](address, length) 
#define FEE_30_FLEXNOR_MEMORY_CANCEL() [!"$g_FlsApiCancel"!]() 
#define FEE_30_FLEXNOR_MEMORY_ADDRESS_TYPE [!"$g_FlsApiAddressType"!] 
#define FEE_30_FLEXNOR_MEMORY_LENGTH_TYPE [!"$g_FlsApiLengthType"!] 
[!ELSE!][!//
#define FEE_30_FLEXNOR_MEMORY_GETSTATUS() [!"$g_FlsModulePrefix"!]_GetStatus() 
#define FEE_30_FLEXNOR_MEMORY_GETJOBRESULT() [!"$g_FlsModulePrefix"!]_GetJobResult() 
#define FEE_30_FLEXNOR_MEMORY_READ(address, dataPtr, length) [!"$g_FlsModulePrefix"!]_Read(address, dataPtr, length) 
#define FEE_30_FLEXNOR_MEMORY_BLANKCHECK(address, length) [!"$g_FlsModulePrefix"!]_BlankCheck(address, length) 
#define FEE_30_FLEXNOR_MEMORY_WRITE(address, dataPtr, length) [!"$g_FlsModulePrefix"!]_Write(address, dataPtr, length) 
#define FEE_30_FLEXNOR_MEMORY_ERASE(address, length) [!"$g_FlsModulePrefix"!]_Erase(address, length) 
#define FEE_30_FLEXNOR_MEMORY_CANCEL() [!"$g_FlsModulePrefix"!]_Cancel() 
#define FEE_30_FLEXNOR_MEMORY_ADDRESS_TYPE [!"$g_FlsModulePrefix"!]_AddressType 
#define FEE_30_FLEXNOR_MEMORY_LENGTH_TYPE [!"$g_FlsModulePrefix"!]_LengthType 
[!ENDIF!][!//


#endif  /* FEE_30_FLEXNOR_MEMORYINTERFACE_H */
/**********************************************************************************************************************
  END OF FILE: Fee_30_FlexNor_MemoryInterface.h
**********************************************************************************************************************/
