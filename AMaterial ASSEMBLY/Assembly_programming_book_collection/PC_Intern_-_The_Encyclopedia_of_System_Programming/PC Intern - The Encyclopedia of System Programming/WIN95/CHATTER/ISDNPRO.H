#ifndef _ISND_PROTOS_H
#define _ISDN_PROTOS_H

VOID FAR PASCAL __export CAPI_CALLBACK( void );
BOOL FAR PASCAL __export ISDN_DispatchMsg( UINT msg );
WORD FAR PASCAL __export ISDN_AllocApp( HWND hWnd, LPCAPIAPP FAR *lpAPP );
void FAR PASCAL __export ISDN_FreeApp( LPCAPIAPP FAR *lpAPP );
void FAR PASCAL __export ISDN_DChannelDisconnect( LPDCHANNEL lpDChannel );
void FAR PASCAL __export ISDN_BChannelDisconnect( LPBCHANNEL lpBChannel );
LPDCHANNEL FAR PASCAL __export ISDN_AllocDChannel( LPCAPIAPP lpApp );
void AppendDChannel( LPCAPIAPP lpAPP, LPDCHANNEL lpDChannel );
void FAR PASCAL __export ISDN_FreeDChannel( LPDCHANNEL lpDChannel );
void FAR PASCAL __export ISDN_InitBChannel(  LPBCHANNEL lpBChannel );
void FAR PASCAL __export ISDN_InitDChannel(  LPDCHANNEL lpDChannel, 
                                              LONG (FAR PASCAL __export *lpCallback)( int iType, LONG UserData, LPVOID lpDChannelNC ),                             
                                              LONG lUserData,
                                              BOOL bListen,
                                              BYTE bController,
                                              BYTE bBChannel,
                                              LONG lInfoMask,
                                              BYTE bOutgoingService, 
                                              BYTE bOutgoingServiceAdd,
                                              BYTE bSourceEAZ,
                                              WORD wServicedEAZMask, 
                                              WORD wServicedSIMask,
                                              LPSTR lpDestAddress,
                                              BYTE bB2Protocol, // 00 = Default
                                              LPDLPD lpDLPD,
                                              LPSTR lpB2XID,
                                              WORD   B2XIDLen,
                                              BYTE bB3Protocol, // 00 = Default
                                              LPNCPD lpBChannelPD
                                           );
LPBCHANNEL FAR PASCAL __export ISDN_AllocBChannel( LPDCHANNEL lpDChannel );
void AppendBChannel( LPDCHANNEL lpDChannel, LPBCHANNEL lpBChannel );
void FAR PASCAL __export ISDN_FreeBChannel( LPBCHANNEL lpBChannel );
WORD GetNextMessageNumber( LPCAPIAPP lpApp );
LPVOID BuildCM( LPCAPIMSG lpMsg, LPCAPIAPP lpApp, WORD wCmd );    
WORD capiInfoReq( LPDCHANNEL lpDChannel );        
WORD capiInfoResp( LPDCHANNEL lpDChannel );
WORD capiConnectReq( LPDCHANNEL lpDChannel );    
WORD capiConnectResp( LPDCHANNEL lpDChannel );
WORD capiListenReq( LPDCHANNEL lpDChannel );     
WORD capiDisconnectReq( LPDCHANNEL lpDChannel );
WORD capiDisconnectResp( LPDCHANNEL lpDChannel );
WORD capiConnectActiveResp( LPDCHANNEL lpDChannel );
WORD capiListenB3Req( LPDCHANNEL lpDChannel );
WORD capiConnectB3Req( LPBCHANNEL lpBChannel );   
WORD capiConnectB3Resp( LPBCHANNEL lpBChannel );
WORD capiDisconnectB3Resp( LPBCHANNEL lpBChannel );
WORD capiDisconnectB3Req( LPBCHANNEL lpBChannel );
WORD capiConnectB3ActiveResp( LPBCHANNEL lpBChannel );
WORD capiDataB3Req( LPBCHANNEL lpBChannel );
WORD capiDataB3Resp( LPBCHANNEL lpBChannel );
WORD capiGetParamsReq( LPDCHANNEL lpDChannel );
WORD capiSelectB2ProtocolReq( LPDCHANNEL lpDChannel );
WORD capiSelectB3ProtocolReq( LPDCHANNEL lpDChannel );
void SendDChannelMsg( LPDCHANNEL lpDChannel );
WORD ProcessDChannelMsg( LPDCHANNEL lpDChannel, LPCAPIMSG lpMsg );
WORD ProcessBChannelMsg( LPBCHANNEL lpBChannel, LPCAPIMSG lpMsg );
void SendBChannelMsg( LPBCHANNEL lpBChannel );                                                                        
void ProcessAppMsg( LPCAPIAPP lpApp );        
void FireDChannelError( WORD iErr, LPDCHANNEL lpDChannel );        
void FireBChannelError( WORD iErr, LPBCHANNEL lpBChannel );
void FAR PASCAL __export ISDN_GetErrorMsg( WORD iErr, LPSTR lpBuffer, int iBufLen );
WORD FAR PASCAL __export ISDN_Listen( LPDCHANNEL lpDChannel );
WORD FAR PASCAL __export ISDN_Connect( LPDCHANNEL lpDChannel );
WORD FAR PASCAL __export ISDN_InfoMask( LPDCHANNEL lpDChannel, LONG lInfoMask );
WORD FAR PASCAL __export ISDN_SendData( LPBCHANNEL lpBChannel, 
                                        LPSTR lpData, 
                                        WORD wDataLen );
BOOL FAR PASCAL __export ISDN_CanSend( LPBCHANNEL lpBChannel );
LPSTR FAR PASCAL __export ISDN_CallerAddress( LPDCHANNEL lpDChannel );                                        
LPSTR FAR PASCAL __export ISDN_ReceivedData( LPBCHANNEL lpBChannel );
WORD FAR PASCAL __export ISDN_ReceivedDataLen( LPBCHANNEL lpBChannel );
WORD FAR PASCAL __export ISDN_DChannelErr( LPDCHANNEL lpDChannel );
WORD FAR PASCAL __export ISDN_BChannelErr( LPBCHANNEL lpBChannel );
#endif
