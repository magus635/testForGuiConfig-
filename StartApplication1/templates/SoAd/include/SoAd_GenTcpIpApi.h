[!INCLUDE "../SoAd_Common.m"!][!//
[!CALL "SoAd_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: SoAd_GenTcpIpApi.h
 *            Module: SoAd
 *         Generator: Pure EB Template (If_AsrIfSoAd 23.4.0)
 *********************************************************************************************************************/

#if !defined (SOAD_GEN_TCPIP_API_H)
# define SOAD_GEN_TCPIP_API_H

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
# include "[!"$soad_api_pfx"!].h"

/**********************************************************************************************************************
 *  GLOBAL DATA TYPES AND STRUCTURES
 *********************************************************************************************************************/

# define SoAd_TcpIpApiSoAdGetSocket(DOMAIN, PROTOCOL, SOCKETIDPTR) \
  [!"$soad_api_pfx"!]_SoAdGetSocket((DOMAIN), (PROTOCOL), (SOCKETIDPTR))

# define SoAd_TcpIpApiChangeParameter(SOCKETID, PARAMETERID, PARAMETERVALUE) \
  [!"$soad_api_pfx"!]_ChangeParameter((SOCKETID), (PARAMETERID), (PARAMETERVALUE))

# define SoAd_TcpIpApiBind(SOCKETID, LOCALADDRID, PORTPTR) \
  [!"$soad_api_pfx"!]_Bind((SOCKETID), (LOCALADDRID), (PORTPTR))

# define SoAd_TcpIpApiTcpListen(SOCKETID, MAXCHANNELS) \
  [!"$soad_api_pfx"!]_TcpListen((SOCKETID), (MAXCHANNELS))

# define SoAd_TcpIpApiTcpConnect(SOCKETID, REMOTEADDRPTR) \
  [!"$soad_api_pfx"!]_TcpConnect((SOCKETID), (REMOTEADDRPTR))

# define SoAd_TcpIpApiTcpTransmit(SOCKETID, DATAPTR, AVAILABLELENGTH, FORCERETRIEVE) \
  [!"$soad_api_pfx"!]_TcpTransmit((SOCKETID), (DATAPTR), (AVAILABLELENGTH), (FORCERETRIEVE))

# define SoAd_TcpIpApiUdpTransmit(SOCKETID, DATAPTR, REMOTEADDRPTR, TOTALLENGTH) \
  [!"$soad_api_pfx"!]_UdpTransmit((SOCKETID), (DATAPTR), (REMOTEADDRPTR), (TOTALLENGTH))

# define SoAd_TcpIpApiTcpReceived(SOCKETID, LENGTH) \
  [!"$soad_api_pfx"!]_TcpReceived((SOCKETID), (LENGTH))

# define SoAd_TcpIpApiClose(SOCKETID, ABORT) \
  [!"$soad_api_pfx"!]_Close((SOCKETID), (ABORT))

# define SoAd_TcpIpApiRequestIpAddrAssignment(LOCALADDRID, TYPE, LOCALIPADDRPTR, NETMASK, DEFAULTROUTERPTR) \
  [!"$soad_api_pfx"!]_RequestIpAddrAssignment((LOCALADDRID), (TYPE), (LOCALIPADDRPTR), (NETMASK), (DEFAULTROUTERPTR))

# define SoAd_TcpIpApiReleaseIpAddrAssignment(LOCALADDRID) \
  [!"$soad_api_pfx"!]_ReleaseIpAddrAssignment((LOCALADDRID))
  
# define SoAd_TcpIpApiGetIpAddr(LOCALADDRID, IPADDRPTR, NETMASKPTR, DEFAULTROUTERPTR) \
  [!"$soad_api_pfx"!]_GetIpAddr((LOCALADDRID), (IPADDRPTR), (NETMASKPTR), (DEFAULTROUTERPTR))

# define SoAd_TcpIpApiGetCtrlIdx(LOCALADDRID, CTRLIDXPTR) \
  [!"$soad_api_pfx"!]_GetCtrlIdx((LOCALADDRID), (CTRLIDXPTR))

# define SoAd_TcpIpApiGetRemotePhysAddr(CTRLIDX, IPADDRPTR, PHYSADDRPTR, INITRES) \
  [!"$soad_api_pfx"!]_GetRemotePhysAddr((CTRLIDX), (IPADDRPTR), (PHYSADDRPTR), (INITRES))

# define SoAd_TcpIpApiGetPhysAddr(LOCALADDRID, PHYSADDRPTR) \
  [!"$soad_api_pfx"!]_GetPhysAddr((LOCALADDRID), (PHYSADDRPTR))

# define SoAd_TcpIpApiDhcpReadOption(LOCALADDRID, OPTION, DATALENGTH, DATAPTR) \
  [!"$soad_api_pfx"!]_DhcpReadOption((LOCALADDRID), (OPTION), (DATALENGTH), (DATAPTR))

# define SoAd_TcpIpApiDhcpWriteOption(LOCALADDRID, OPTION, DATALENGTH, DATAPTR) \
  [!"$soad_api_pfx"!]_DhcpWriteOption((LOCALADDRID), (OPTION), (DATALENGTH), (DATAPTR))

# define SoAd_TcpIpApiDhcpV6ReadOption(LOCALADDRID, OPTION, DATALENGTH, DATAPTR) \
  [!"$soad_api_pfx"!]_DhcpV6ReadOption((LOCALADDRID), (OPTION), (DATALENGTH), (DATAPTR))

# define SoAd_TcpIpApiDhcpV6WriteOption(LOCALADDRID, OPTION, DATALENGTH, DATAPTR) \
  [!"$soad_api_pfx"!]_DhcpV6WriteOption((LOCALADDRID), (OPTION), (DATALENGTH), (DATAPTR))

#endif /* SOAD_GEN_TCPIP_API_H */

/**********************************************************************************************************************
 *  END OF FILE: SoAd_GenTcpIpApi.h
 *********************************************************************************************************************/
