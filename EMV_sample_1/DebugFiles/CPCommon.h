/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   CPCommon.h
 * Author: Louis Lu
 *
 * Created on 2017年6月20日, 下午2:30
 */

#ifndef __H_CPCOMMON__
#define __H_CPCOMMON__

#include "../SRC/StdafxHead.h"
#include <time.h>


#define _IN_
#define _OUT_
#define _IN_OUT_

// Communication Types
#define COMM_TYPE_BT            0x8000
#define COMM_TYPE_ETH           0x4000
#define COMM_TYPE_WIFI          0x2000
#define COMM_TYPE_RS232         0x1000
#define COMM_TYPE_GPRS          0x0800
#define COMM_TYPE_USB           0x0400
#define COMM_TYPE_MODEM         0x0200
#define COMM_TYPE_GSM           0x0100

#define DATA_LENGTH_LEN             2
#define MSG_HEADER_LEN              5
#define RECV_DATA_LONG_TIMEOUT      200     // timeout for receving data with other communication types
#define RECV_DATA_SHORT_TIMEOUT     50      // timeout for receving data with USB, RS232, BT 
#define RECV_DATA_BUF_LEN           2048
#define MSG_INFO_MAX_LEN            2000
#define RECV_DATA_TIMEOUT     20
#define NO_DESIRED_MSG_TYPE        0xF00C
#define RECD_STOP_CMD                    0xE00D

#define MAX_BUFFER_LEN                  4096

// Control Symbols
#define CONTROL_SYMBOL_STX              0x02
#define CONTROL_SYMBOL_ETX              0x03
#define CONTROL_SYMBOL_ACK              0x06
#define CONTROL_SYMBOL_NAK              0x15
#define CONTROL_SYMBOL_EOT              0x04

//Update Type
#define CHANNEL_OPEN                    0x01
#define CHANNEL_CLOSE                   0x02
#define CHANNEL_CHANGE_PARAM            0x03

#define IP_MAX_LEN                      64
#define PORT_MAX_LEN                    8
#define IP_NODE_MAX_LEN                 64
#define PORT_NODE_MAX_LEN               24

#define ACK                             "\x06"
#define NAK                             "\x15"
#define EOT                             "\x04"

// For CProfile class

#define DEF_CONFIG_FILE_PATH        "CastlesPay.xml"
#define DEF_COM_CONFIG_FILE_PATH    "CastlesComm.xml"
#define DEF_CLOUD_CONFIG_FILE_PATH      "CastlesCloud.xml"
#define DEF_CONFIG_XML_ROOT_NODE    "Config"
#define DEF_CONFIG_XML_COMM_NODE    "COMM_Config"
#define UI_MODE_TEXT                0x01
#define UI_MODE_GRAPHIC             0x02

#define CHECK_POINT(p)	if(NULL == (void*)p) \
                    return DEBUG_RETCODE("Invalid Pointer" ,0xF001);//ERROR_INVALID_PARAM

/////////////////////////////////////////////////////////////////////////////////


typedef enum enum_MODULE
{
    MODULE_MSG  = 0x0001,
    MODULE_COMM = 0x0002,
    MODULE_UI   = 0x0004,
    MODULE_TXN  = 0x0008,
    MODULE_CLOUD= 0x0010,
    MODULE_TELE = 0x0020,
    MODULE_RFU7 = 0x0040,
    MODULE_RFU8 = 0x0080
} MODULETYPE;


// communication type enum
typedef enum enum_COMMTYPE
{
    COMM_BT = 1,
    COMM_ETH,
    COMM_WIFI,
    COMM_RS232,
    COMM_GPRS,
    COMM_USB,
    COMM_MODEM,
    COMM_GSM,
    COMM_ERR
} COMMTYPE;



#define TCP_KEEPIDLE_SECOND                  1800
#define TCP_KEEPINTERVAL_SECOND              120
#define TCP_KEEPCOUNT                        3


#define TCP_CHANNEL_MAX_NUMBER              6
#define COM_CHANNEL_MAX_NUMBER              3
#define CHECK_GPRSSTATUS_OPEN    0
#define CHECK_GPRSSTATUS_CLOSE   1



// CMD message type structure used for the message queue.
typedef struct stCMD_MsgType
{

    stCMD_MsgType()
    {
        lMsgType = 0;
        memset(byCmdPacket, 0, sizeof (byCmdPacket));
        nDataLen = 0;
    }

    long lMsgType;
    int nDataLen;
    BYTE byCmdPacket[RECV_DATA_BUF_LEN];

} CMDMSGTYPE, *PCMDMSGTYPE;


// Status message type structure used for message queue
typedef struct stSTATE_MsgType
{
    stSTATE_MsgType()
    {
        lMsgType = 0;
        wStatus = 0;
//        memset(byStatusBuf, 0x00, sizeof(byStatusBuf));
    }
    
    long lMsgType;
    WORD wStatus;
//    BYTE byStatusBuf[RECV_DATA_BUF_LEN];
    
}STAMSGTYPE, *PSTAMSGTYPE;

//For update channel param
//ETH WIFI..
typedef struct stSocketParam
{
    BYTE byszIp[IP_MAX_LEN];
    BYTE byszPort[PORT_MAX_LEN];
}SOCKETPARAM, *PSOCKETPARAM;

typedef struct stSwitchIPParam
{
    char szPrimaryIpNodeName[IP_NODE_MAX_LEN];
    char szPrimaryPortNodeName[PORT_NODE_MAX_LEN];
    char szSecondaryIpNodeName[IP_NODE_MAX_LEN];
    char szSecondaryPortNodeName[PORT_NODE_MAX_LEN];
}SWITCHIPPARAM, *PSWITCHIPPARAM;

//For update channel param
//ETH WIFI..
typedef struct stGprsAPNParam
{
    char        szApn[128 + 1];
    char        szUserName[128 + 1];
    char        szPwd[128 + 1];
}GPRSAPNPARAM, *PGPRSAPNPARAM;

//APN and IP
typedef struct stCommParam
{
    GPRSAPNPARAM stAPN;
    SOCKETPARAM stIP;
}COMMPARAM, *PCOMMPARAM;

//COM
typedef struct stCOMParam
{
    DWORD   ulBaud;
    BYTE    byParity;
    BYTE    byDataBits;
    BYTE    byStopBits;
}COMPARAM, *PCOMPARAM;


// Channel MsgID
// Receive msg from QUEUE, and then send to SERVER
// Receive msg from SERVER, and then send to QUEUE
// When a msg is sent to SERVER, we must push the ErrorCode into the QUEUE with this MsgID. the ErrorCode is refer to ErrorCode.h
// When this message is received from the QUEUE, the module is about to update the channel parameters.
// The result of the channel parameters update
typedef struct stCHANNEL_MsgID
{
    DWORD   dwSendMsgID; 
    DWORD   dwRcvMsgID;
    DWORD   dwSendRspMsgID;
    DWORD   dwUpdateReqMsgID;
    DWORD   dwUpdateRspMsgID;
    DWORD   dwConnStatusReqMsgID;
    DWORD   dwConnStatusRspMsgID;
}CHANNEL_MSGID, *PCHANNEL_MSGID;


/**
 * THREADINFO, PTHREADINFO
 * 
 * @note:
 *      wStatus     : Thread state specified by ulThreadID.
 *      wErrCode    : Thread errcode specified by ulThreadID.
 *      ulThreadID  : A thread ID in the communication module
**/
typedef struct stSTAT_ThreadStat
{
    WORD            wStatus;
    WORD            wErrCode;
    pthread_t       ulThreadID;
} THREADSTATE, *PTHREADSTATE;


/**
 * THREADINFO, PTHREADINFO
 * 
 * @note:
 *      wMaxThtreadNum  : Max number of all COMM threads
 *      stThreadStat    : See the THREADSTATE
**/
typedef struct stINFO_ThreadInfo
{
    WORD            wMaxThtreadNum;
    THREADSTATE     stThreadStat[8];
} THREADINFO, *PTHREADINFO;


inline ULONG GetSysTime()
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}



inline ULONG GetSysTime_Sec()
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (ts.tv_sec + ts.tv_nsec / 1000000000);
}




/**
 * GPRSDATAPARAM, PGPRSDATAPARAM
 * 
 * @note:
 *      szApn       : GPRS APN
 *      szUserName  : GPRS APN username
 *      szPwd       : GPRS APN password
**/
typedef struct stGprsDataParam
{
    BYTE            bySignalQuality;
    BYTE            byNetworkType;
    BYTE            byGSMMode;
    char            szIMSI[128 + 1];
    char            szSIMID[128 + 1];
    char            szOperatorName[128 + 1];
    char            szIMEI[128 + 1];
    char            szRSRP[16];
    char            szRSRQ[16];
    char            szAPN[32];
    char            szRevision[32];
}GPRSDATAPARAM, *PGPRSDATAPARAM;


#endif /* __H_CPCOMMON__ */

