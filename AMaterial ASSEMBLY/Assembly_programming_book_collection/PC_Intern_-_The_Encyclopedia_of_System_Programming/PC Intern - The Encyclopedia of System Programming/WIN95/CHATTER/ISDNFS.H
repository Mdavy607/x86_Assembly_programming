#ifndef __ISDNFS_H
#define __ISDNFS_H

// With Listen to CONNECT_IND
// WITH CONNECT to CONNECT_ACTIVE

#define ERR_TIMEOUT         0xFFF9
#define ERR_INVEAZ          0xFFFA
#define ERR_CANTCONNECT     0xFFFB
#define ERR_CONNECTIONUSED  0xFFFC
#define ERR_NOCONNECTION    0xFFFD
#define ERR_CANTSEND        0xFFFE
#define ERR_CAPI            0xFFFF  

// CAPI.DLL PROTOTYPES
#define CAPI_CONNECT_REQ  0x0200
#define CAPI_CONNECT_CONF 0x0201
#define CAPI_CONNECT_IND  0x0202
#define CAPI_CONNECT_RESP 0x0203
#define CAPI_CONNECT_ACTIVE_IND  0x0302
#define CAPI_CONNECT_ACTIVE_RESP 0x0303
#define CAPI_DISCONNECT_REQ 0x0400
#define CAPI_DISCONNECT_CONF 0x0401
#define CAPI_DISCONNECT_IND 0x0402
#define CAPI_DISCONNECT_RESP 0x0403
#define CAPI_LISTEN_REQ 0x0500
#define CAPI_LISTEN_CONF 0x0501 
#define CAPI_SELECT_B2_PROTOCOL_REQ   0x4000
#define CAPI_SELECT_B2_PROTOCOL_CONF  0x4001
#define CAPI_SELECT_B3_PROTOCOL_REQ   0x8000
#define CAPI_SELECT_B3_PROTOCOL_CONF  0x8001
#define CAPI_LISTEN_B3_REQ  0x8100 
#define CAPI_LISTEN_B3_CONF 0x8101
#define CAPI_CONNECT_B3_REQ 0x8200 
#define CAPI_CONNECT_B3_CONF 0x8201
#define CAPI_CONNECT_B3_IND  0x8202
#define CAPI_CONNECT_B3_RESP 0x8203
#define CAPI_CONNECT_B3_ACTIVE_IND  0x8302
#define CAPI_CONNECT_B3_ACTIVE_RESP 0x8303
#define CAPI_DISCONNECT_B3_REQ 0x8400 
#define CAPI_DISCONNECT_B3_CONF 0x8401
#define CAPI_DISCONNECT_B3_IND  0x8402
#define CAPI_DISCONNECT_B3_RESP 0x8403

#define CAPI_DATA_B3_REQ 0x8600
#define CAPI_DATA_B3_CONF 0x8601
#define CAPI_DATA_B3_IND 0x8602
#define CAPI_DATA_B3_RESP 0x8603

#define CAPI_INFO_REQ 0x0700
#define CAPI_INFO_CONF 0x0701
#define CAPI_INFO_IND 0x0702
#define CAPI_INFO_RESP 0x0703

#define CAPI_GET_PARAMS_REQ 0x0600
#define CAPI_GET_PARAMS_CONF 0x0601

#define CAPI_PLAINMSGSIZE 8   //PLAIN MESSAGE SIZE WITHOUT PARAMETERS
typedef struct tagCAPIMSG
{ 
  WORD wTotalLength;
  WORD wAppID;
  WORD wCommand;
  WORD wMessageNumber;
  char MessageData[ 180 ];
} CAPIMSG;
typedef CAPIMSG FAR *LPCAPIMSG;

#define MAX_ADDRESS 171
typedef struct tagCONNECT_REQ_STRUCT
{
    BYTE bController;
    BYTE bBChannel;
    LONG lInfoMask;
    BYTE bOutgoingService;
    BYTE bOutgoingServiceAdd;
    BYTE bSourceEAZ;
    BYTE bDestinationAddress[MAX_ADDRESS];
} CONNECT_REQ_STRUCT;
typedef CONNECT_REQ_STRUCT FAR *LPCONNECT_REQ_STRUCT;

typedef struct tagCONNECT_CONF_STRUCT
{
    WORD PLCI;
    WORD INFO;
} CONNECT_CONF_STRUCT;
typedef CONNECT_CONF_STRUCT FAR *LPCONNECT_CONF_STRUCT;

typedef struct tagCONNECT_IND_STRUCT
{
    WORD PLCI;
    BYTE bController;
    BYTE bRequestedService;
    BYTE bRequestedServiceAdd;
    BYTE bRequestedEAZ;
    BYTE bCallerAddress[MAX_ADDRESS];
} CONNECT_IND_STRUCT;
typedef CONNECT_IND_STRUCT FAR *LPCONNECT_IND_STRUCT;
          
typedef struct tagCONNECT_RESP_STRUCT
{
    WORD PLCI;
    BYTE bReject;
} CONNECT_RESP_STRUCT;
typedef CONNECT_RESP_STRUCT FAR *LPCONNECT_RESP_STRUCT;

typedef struct tagCONNECT_INFO_REQ_STRUCT
{
    WORD PLCI;
    BYTE DestinationAddress[MAX_ADDRESS];
} CONNECT_INFO_REQ_STRUCT;
typedef CONNECT_INFO_REQ_STRUCT FAR *LPCONNECT_INFO_REQ_STRUCT;

typedef struct tagCONNECT_INFO_CONF_STRUCT
{
    WORD PLCI;
    WORD INFO;
} CONNECT_INFO_CONF_STRUCT;
typedef CONNECT_INFO_CONF_STRUCT FAR *LPCONNECT_INFO_CONF_STRUCT;

typedef struct tagCONNECT_ACTIVE_IND_STRUCT
{
    WORD PLCI;
    BYTE bConnectedAddress[MAX_ADDRESS];
} CONNECT_ACTIVE_IND_STRUCT;
typedef CONNECT_ACTIVE_IND_STRUCT FAR *LPCONNECT_ACTIVE_IND_STRUCT;

typedef struct tagCONNECT_ACTIVE_RESP_STRUCT
{
    WORD PLCI;
} CONNECT_ACTIVE_RESP_STRUCT;
typedef CONNECT_ACTIVE_RESP_STRUCT FAR *LPCONNECT_ACTIVE_RESP_STRUCT;

typedef struct tagDISCONNECT_REQ_STRUCT
{
    WORD PLCI;
    BYTE CAUSE;
} DISCONNECT_REQ_STRUCT;
typedef DISCONNECT_REQ_STRUCT FAR *LPDISCONNECT_REQ_STRUCT;

typedef struct tagDISCONNECT_CONF_STRUCT
{
    WORD PLCI;
    WORD INFO;
} DISCONNECT_CONF_STRUCT;
typedef DISCONNECT_CONF_STRUCT FAR *LPDISCONNECT_CONF_STRUCT;

typedef struct tagDISCONNECT_IND_STRUCT
{
    WORD PLCI;
    WORD INFO;
} DISCONNECT_IND_STRUCT;
typedef DISCONNECT_IND_STRUCT FAR *LPDISCONNECT_IND_STRUCT;

typedef struct tagDISCONNECT_RESP_STRUCT
{
    WORD PLCI;
} DISCONNECT_RESP_STRUCT;
typedef DISCONNECT_RESP_STRUCT FAR *LPDISCONNECT_RESP_STRUCT;

typedef struct tagLISTEN_REQ_STRUCT
{
    BYTE bController;
    LONG lInfoMask;
    WORD wServicedEAZMask;
    WORD wServicedSIMask;
} LISTEN_REQ_STRUCT;
typedef LISTEN_REQ_STRUCT FAR *LPLISTEN_REQ_STRUCT;

typedef struct tagLISTEN_CONF_STRUCT
{
    BYTE bController;
    WORD INFO;
} LISTEN_CONF_STRUCT; 
typedef LISTEN_CONF_STRUCT FAR *LPLISTEN_CONF_STRUCT;

typedef struct tagGET_PARAMS_REQ_STRUCT
{
    WORD PLCI;
} GET_PARAMS_REQ_STRUCT;
typedef GET_PARAMS_REQ_STRUCT FAR *LPGET_PARAMS_REQ_STRUCT;

typedef struct tagGET_PARAMS_CONF_STRUCT
{
    WORD PLCI;
    BYTE Controller;
    BYTE B_Channel;
    WORD INFO;
    BYTE B3_Link_Count;
    BYTE Service;
    BYTE ServiceAdd;
    BYTE ServicedEAZ;
    BYTE ConnectedAddress[MAX_ADDRESS]; 
} GET_PARAMS_CONF_STRUCT;
typedef GET_PARAMS_CONF_STRUCT FAR *LPGET_PARAMS_CONF_STRUCT;

typedef struct tagINFO_REQ_STRUCT
{
    WORD PLCI;
    LONG lInfoMask;
} INFO_REQ_STRUCT;
typedef INFO_REQ_STRUCT FAR *LPINFO_REQ_STRUCT;

typedef struct tagINFO_CONF_STRUCT
{
    WORD PLCI;
    WORD INFO; 
} INFO_CONF_STRUCT;
typedef INFO_CONF_STRUCT FAR *LPINFO_CONF_STRUCT;

typedef struct tagINFO_IND_STRUCT
{
    WORD PLCI;
    WORD wInfoNumber;
    BYTE bInfoElement[176];
} INFO_IND_STRUCT;
typedef INFO_IND_STRUCT FAR *LPINFO_IND_STRUCT;

typedef struct tagINFO_RESP_STRUCT
{
    WORD PLCI;
} INFO_RESP_STRUCT;
typedef INFO_RESP_STRUCT FAR *LPINFO_RESP_STRUCT;

typedef struct tagDATA_REQ_STRUCT
{
    WORD PLCI;
    BYTE UserData[ 178 ];
} DATA_REQ_STRUCT;
typedef DATA_REQ_STRUCT FAR *LPDATA_REQ_STRUCT;

typedef struct tagDATA_CONF_STRUCT
{
    WORD PLCI;
    WORD INFO;
} DATA_CONF_STRUCT;
typedef DATA_CONF_STRUCT FAR *LPDATA_CONF_STRUCT;

typedef struct tagDATA_IND_STRUCT
{
    WORD PLCI;
    BYTE UserData[ 178 ];
} DATA_IND_STRUCT;
typedef DATA_IND_STRUCT FAR *LPDATA_IND_STRUCT;

typedef struct tagDATA_RESP_STRUCT
{
    WORD PLCI;
} DATA_RESP_STRUCT;
typedef DATA_RESP_STRUCT FAR *LPDATA_RESP_STRUCT;

typedef struct tagXID_STRUCT
{
    BYTE XID_Len;
    BYTE Data[180 - 10];  // sizeof(DLPD) - PLCI - B2 Prot
} XID_STRUCT;
typedef XID_STRUCT FAR *LPXID_STRUCT;

typedef struct tagDLPD
{
    BYTE DLPD_Len;
    WORD wDataLength;
    BYTE bLinkAddressA;
    BYTE bLinkAddressB;
    BYTE bModuloMode;
    BYTE bWindowSize;
    XID_STRUCT XID;
} DLPD;
typedef DLPD FAR *LPDLPD;

typedef struct tagSELECT_B2_PROTOCOL_REQ_STRUCT
{
    WORD PLCI;
    BYTE bB2_Protocol;
    DLPD DLPD;
} SELECT_B2_PROTOCOL_REQ_STRUCT;
typedef SELECT_B2_PROTOCOL_REQ_STRUCT FAR *LPSELECT_B2_PROTOCOL_REQ_STRUCT;

typedef struct tagSELECT_B2_PROTOCOL_CONF_STRUCT
{
    WORD PLCI;
    WORD INFO;
} SELECT_B2_PROTOCOL_CONF_STRUCT;
typedef SELECT_B2_PROTOCOL_CONF_STRUCT FAR *LPSELECT_B2_PROTOCOL_CONF_STRUCT;

typedef struct tagNCPD_STRUCT
{
    BYTE NCPD_Len;
    WORD wLIC;
    WORD wHIC;
    WORD wLTC;
    WORD wHTC;
    WORD wLOC;
    WORD wHOC;
    BYTE bModuloMode;
} NCPD;
typedef NCPD FAR *LPNCPD;

typedef struct tagSELECT_B3_PROTOCOL_REQ_STRUCT
{
    WORD PLCI;
    BYTE  bB3_Protocol;
    NCPD NCPD;
} SELECT_B3_PROTOCOL_REQ_STRUCT;
typedef SELECT_B3_PROTOCOL_REQ_STRUCT FAR *LPSELECT_B3_PROTOCOL_REQ_STRUCT;

typedef struct tagSELECT_B3_PROTOCOL_CONF_STRUCT
{
    WORD PLCI;
    WORD INFO;
} SELECT_B3_PROTOCOL_CONF_STRUCT;
typedef SELECT_B3_PROTOCOL_CONF_STRUCT FAR *LPSELECT_B3_PROTOCOL_CONF_STRUCT;

typedef struct tagLISTEN_B3_REQ_STRUCT
{
    WORD PLCI;
} LISTEN_B3_REQ_STRUCT;
typedef LISTEN_B3_REQ_STRUCT FAR *LPLISTEN_B3_REQ_STRUCT;

typedef struct tagLISTEN_B3_CONF_STRUCT
{
    WORD PLCI;
    WORD INFO;
} LISTEN_B3_CONF_STRUCT;
typedef LISTEN_B3_CONF_STRUCT FAR *LPLISTEN_B3_CONF_STRUCT;

typedef struct tagNCPI
{
    BYTE NCPI_Len;
    BYTE Data[176]; 
} NCPI;
typedef NCPI FAR *LPNCPI;

typedef struct tagCONNECT_B3_REQ_STRUCT
{
    WORD PLCI;
    NCPI NCPI;
} CONNECT_B3_REQ_STRUCT;
typedef CONNECT_B3_REQ_STRUCT FAR *LPCONNECT_B3_REQ_STRUCT;

typedef struct tagCONNECT_B3_CONF_STRUCT
{
    WORD PLCI;
    WORD NCCI;
    WORD INFO;
} CONNECT_B3_CONF_STRUCT;
typedef CONNECT_B3_CONF_STRUCT FAR *LPCONNECT_B3_CONF_STRUCT;

typedef struct tagCONNECT_B3_IND_STRUCT
{
    WORD NCCI;
    WORD PLCI;
    NCPI NCPI;
} CONNECT_B3_IND_STRUCT;
typedef CONNECT_B3_IND_STRUCT FAR *LPCONNECT_B3_IND_STRUCT;

typedef struct tagCONNECT_B3_RESP_STRUCT
{
    WORD NCCI;
    BYTE bReject;
    NCPI NCPI;
} CONNECT_B3_RESP_STRUCT;
typedef CONNECT_B3_RESP_STRUCT FAR *LPCONNECT_B3_RESP_STRUCT;

typedef struct tagCONNECT_B3_ACTIVE_IND_STRUCT
{
    WORD NCCI;
    NCPI NCPI;
} CONNECT_B3_ACTIVE_IND_STRUCT;
typedef CONNECT_B3_ACTIVE_IND_STRUCT FAR *LPCONNECT_B3_ACTIVE_IND_STRUCT;

typedef struct tagCONNECT_B3_ACTIVE_RESP_STRUCT
{
    WORD NCCI;
} CONNECT_B3_ACTIVE_RESP_STRUCT;
typedef CONNECT_B3_ACTIVE_RESP_STRUCT FAR *LPCONNECT_B3_ACTIVE_RESP_STRUCT;

typedef struct tagDISCONNECT_B3_REQ_STRUCT
{
    WORD NCCI;
    NCPI NCPI;
} DISCONNECT_B3_REQ_STRUCT;
typedef DISCONNECT_B3_REQ_STRUCT FAR *LPDISCONNECT_B3_REQ_STRUCT;

typedef struct tagDISCONNECT_B3_CONF_STRUCT
{
    WORD NCCI;
    WORD INFO; 
} DISCONNECT_B3_CONF_STRUCT;
typedef DISCONNECT_B3_CONF_STRUCT FAR *LPDISCONNECT_B3_CONF_STRUCT;

typedef struct tagDISCONNECT_B3_IND_STRUCT
{
    WORD NCCI;
    WORD INFO;
    NCPI NCPI;
} DISCONNECT_B3_IND_STRUCT;
typedef DISCONNECT_B3_IND_STRUCT FAR *LPDISCONNECT_B3_IND_STRUCT;

typedef struct tagDISCONNECT_B3_RESP_STRUCT
{
    WORD NCCI;
} DISCONNECT_B3_RESP_STRUCT;
typedef DISCONNECT_B3_RESP_STRUCT FAR *LPDISCONNECT_B3_RESP_STRUCT;

typedef struct tagGET_B3_PARAMS_REQ_STRUCT
{
    WORD NCCI;
} GET_B3_PARAMS_REQ_STRUCT;
typedef GET_B3_PARAMS_REQ_STRUCT FAR *LPGET_B3_PARAMS_REQ_STRUCT;

typedef struct tagGET_B3_PARAMS_CONF_STRUCT
{
    WORD NCCI;
    WORD PLCI;
    WORD INFO;
} GET_B3_PARAMS_CONF_STRUCT;
typedef GET_B3_PARAMS_CONF_STRUCT FAR *LPGET_B3_PARAMS_CONF_STRUCT;

typedef struct tagDATA_B3_REQ_STRUCT
{
    WORD NCCI;
    WORD wDataLen;
    LPSTR lpData;
    BYTE bNumber;
    WORD wFlags;
} DATA_B3_REQ_STRUCT;
typedef DATA_B3_REQ_STRUCT FAR *LPDATA_B3_REQ_STRUCT;

typedef struct tagDATA_B3_CONF_STRUCT
{
    WORD NCCI;
    BYTE bNumber;
    WORD INFO;
} DATA_B3_CONF_STRUCT;
typedef DATA_B3_CONF_STRUCT FAR *LPDATA_B3_CONF_STRUCT;

typedef struct tagDATA_B3_IND_STRUCT
{
    WORD NCCI;
    WORD wDataLen;
    LPSTR lpData;
    BYTE bNumber;
    WORD wFlags;
} DATA_B3_IND_STRUCT;
typedef DATA_B3_IND_STRUCT FAR *LPDATA_B3_IND_STRUCT;

typedef struct tagDATA_B3_RESP_STRUCT
{
    WORD NCCI;
    BYTE bNumber;
} DATA_B3_RESP_STRUCT;
typedef DATA_B3_RESP_STRUCT FAR *LPDATA_B3_RESP_STRUCT;

typedef struct tagRESET_B3_REQ_STRUCT
{
    WORD NCCI;
} RESET_B3_REQ_STRUCT;
typedef RESET_B3_REQ_STRUCT FAR *LPRESET_B3_REQ_STRUCT;

typedef struct tagRESET_B3_CONF_STRUCT
{
    WORD NCCI;
    WORD INFO;
} RESET_B3_CONF_STRUCT;
typedef RESET_B3_CONF_STRUCT FAR *LPRESET_B3_CONF_STRUCT;

typedef struct tagRESET_B3_IND_STRUCT
{
    WORD NCCI;
} RESET_B3_IND_STRUCT;
typedef RESET_B3_IND_STRUCT FAR *LPRESET_B3_IND_STRUCT;

typedef struct tagRESET_B3_RESP_STRUCT
{
    WORD NCCI;
} RESET_B3_RESP_STRUCT;
typedef RESET_B3_RESP_STRUCT FAR *LPRESET_B3_RESP_STRUCT;

typedef struct tagHANDSET_IND_STRUCT
{
    WORD PLCI;
    BYTE Controller;
    BYTE Status;
} HANDSET_IND_STRUCT;
typedef HANDSET_IND_STRUCT FAR *LPHANDSET_IND_STRUCT;

typedef struct tagHANDSET_RESP_STRUCT
{
    WORD PLCI;
} HANDSET_RESP_STRUCT;
typedef HANDSET_RESP_STRUCT FAR *LPHANDSET_RESP_STRUCT;

struct tagDCHANNEL; // FORWARDING....
typedef struct tagCAPIAPP
{ 
  struct tagCAPIAPP FAR *lpNext;
  WORD wMsgNum;
  HWND hWnd; // The CAPI Notifications are sent here
  WORD wAppID;
  HGLOBAL hMyMem; /* Handle of my memory */
  HGLOBAL hMessageBuffer;
  UINT    selMessageBuffer; // Selector of Dos-Alloc 
  LPBYTE  lpMessageBuffer;
  struct tagDCHANNEL FAR *lpDChannels;
} CAPIAPP;
typedef CAPIAPP FAR *LPCAPIAPP;

struct tagBCHANNEL; // FORWARDING...
#define NO_PLCI 0xFFFF 
#define NO_NCCI 0xFFFF

// Callback Types
#define CBT_CAPI_REJECTCALL       0   // lp1 = lpDChannel
#define CBT_CAPI_DISCONNECT       1   // lp1 = lpDChannel
#define CBT_CAPI_CONNECT          2   // lp1 = lpDChannel
#define CBT_CAPI_GETPARAMS        3   // lp1 = lpDChannel
#define CBT_CAPI_INFOELEMENT      4   // lp1 = lpDChannel
#define CBT_CAPI_DATASENT         5   // lp1 = lpBChannel
#define CBT_CAPI_ERRORDCHANNEL    6   // lp1 = lpDChannel
#define CBT_CAPI_ERRORBCHANNEL    7   // lp1 = lpBChannel
#define CBT_CAPI_DATARECEIVED     8   // lp1 = lpBChannel
#define CBT_CAPI_DISCONNECTB3     9   // lp1 = lpBChannel
#define CBT_CAPI_CONNECTB3        10  // lp1 = lpBChannel

#define STATE_WAITFORDISCONNECTIND 1

typedef struct tagDCHANNEL
{ 
  struct tagDCHANNEL  FAR *lpNext;
  struct tagBCHANNEL FAR *lpBChannels;
  HGLOBAL hMyMem;
  LPCAPIAPP   lpApp;
  WORD                wMsgStack[ 20 ];  // for sending the right MsgNumbers
  WORD                wMsgPtr; 
  WORD                iCmd;          // current state

  WORD                iErr;
  BOOL                bListen;

  BYTE                bController;  // set before LISTEN_REQ
  BYTE                bBChannel;
  LONG                lInfoMask;    // set before LISTEN_REQ
    
  BYTE                bOutgoingService; 
  BYTE                bOutgoingServiceAdd;
  BYTE                bSourceEAZ;
  BYTE                bDestinationAddress[178];
  
  // The following fields are only valid when bListen = TRUE
  
  WORD                wServicedEAZMask; // set before LISTEN_REQ
  WORD                wServicedSIMask;  // set before LISTEN_REQ
  BYTE                bReject;            // reject the call?
  
  BYTE                bRequestedService; 
  BYTE                bRequestedServiceAdd;       
  BYTE                bRequestedEAZ;
  BYTE                bCallerAddress[178];
      
  BYTE                bCAUSE; // for DISCONNECT
  WORD                PLCI;

  BYTE                bB2_Protocol;
  DLPD                B2_DLPD;
  
  BYTE                bB3_Protocol;
  NCPD                B3_NCPD;

  LONG                lUserData;
  LONG (FAR PASCAL *Callback)( int iType, LONG UserData, LPVOID lp1 );
} DCHANNEL;
typedef DCHANNEL FAR *LPDCHANNEL;

#define MAX_DATA_PACKETS 5 

typedef struct tagBCHANNEL
{
  struct tagBCHANNEL FAR *lpNext;
  LPDCHANNEL               lpDChannel;  
  HGLOBAL hMyMem;
  WORD                wMsgStack[ 20 ];  // for sending the right MsgNumbers
  WORD                wMsgPtr; 
  WORD NCCI;
  WORD iCmd;
  WORD iErr;
  NCPI NCPI;

  BYTE  bReject;
  BOOL  bSend; // Send allowed? or channel busy sending
  WORD  wPendingDataMsg[ MAX_DATA_PACKETS ];
  UINT  selDataSlot; /* GlobalDosAlloc */ 
  HGLOBAL hDataSlot; /* GlobalDosAlloc */
  LPSTR lpDataSlot[ MAX_DATA_PACKETS ]; 
  LPSTR lpSendData;
  BYTE  bSendNumber;
  WORD  wSendDataLen;
  WORD  wSendFlags;
  
  LPSTR lpReceivedData;
  BYTE  bReceivedNumber;
  WORD  wReceivedDataLen;
  WORD  wReceivedFlags;
} BCHANNEL;
typedef BCHANNEL FAR * LPBCHANNEL;

#include "isdnpro.h"

#endif


