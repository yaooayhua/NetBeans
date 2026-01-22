/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CallbackFunction.h
 * Author: Gray Hu
 */

#ifndef CALLBACKFUNCTION_H
#define CALLBACKFUNCTION_H


#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <ctosapi.h>
#include <emvaplib.h>
#include <emv_cl.h>
using namespace std;

#include "ErrorCode.h"
#include "StdafxHead.h"
//#include "../wub_lib.h"
#include "CUI.h"
#include "FunBase.h"


#define d_EMV_CONFIG_FILE       "emv_config.xml"
#define d_BUFF_SIZE         128
#define d_ONLINE_KEYSET     0xC001
#define d_ONLINE_KEYINDEX   0x001A
#define d_OFFLINE_KEYINDEX   0x001B
#define TXN_TYPE    "\x9C\x01\x00"

#define KMS2_DATAENCRYPTCIPHERMETHOD_EXTPIN_ECB					0x02  // used for external PINPAD

extern CUI g_cUI;
static BYTE byIssuerAuthenticationData[128];
static BYTE byIssuerScript[256]; 
static BYTE byAuthorizationCode[4];


// get transaction data
USHORT GetTransactionData(OUT EMV_TXNDATA *pstTxnData);
//callback functions for EMV

USHORT OnTxnDataGet(OUT EMV_TXNDATA *pstTxnData);

USHORT OnAppList(IN BYTE byppNum, IN char AppLabel[][d_LABEL_STR_SIZE+1], OUT BYTE *pbyppSelectedIndex);

USHORT OnAppSelectedConfirm(IN BOOL bIsRequiredbyCard, IN BYTE *pbyLabel, IN BYTE byLabelLen);

void OnGetPINNotify(IN BYTE byPINType, IN USHORT usRemainingCounter, OUT BOOL* pbIsUseDefaultGetPINFunc, OUT DEFAULT_GETPIN_FUNC_PARA *pstPara);

void OnTxnOnline(IN ONLINE_PIN_DATA *pstOnlinePINData, OUT EMV_ONLINE_RESPONSE_DATA* pstOnlineResponseData);

void OnOfflinePINVerifyResult(IN USHORT usResult);

USHORT OnOnlinePINBlockGet(OUT ONLINE_PIN_DATA *pstOnlinePINData);

USHORT OnOfflinePINBlockGet(void);
        
void OnTxnResult(IN BYTE byResult, IN BOOL bIsSignatureRequired);

void OnTotalAmountGet(IN BYTE *pbyPAN, IN BYTE byPANLen, OUT ULONG *pulAmount);

//callback functions for EMVCL
BOOL OnCancelTransaction(void);

void OnShowMessage(BYTE byKernel, EMVCL_USER_INTERFACE_REQ_DATA *pstUserInterfaceRequestData);

ULONG ON_EVENT_EMVCL_LED_SHOW(BYTE byLedIndex, BYTE byOnOff);

ULONG OnEvent_EMVCL_Speaker(unsigned short usTone);

#endif /* CALLBACKFUNCTION_H */

