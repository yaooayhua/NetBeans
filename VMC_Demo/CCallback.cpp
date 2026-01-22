/*
 * File:   CCallback.cpp
 * Author: Brady
 *
 * Created on 2020/7/29, 2:18
 */
#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <ctosapi.h>
#include <emvaplib.h>
#include <emv_cl.h>
using namespace std;

#include "DebugFiles/ErrorCode.h"
#include "DebugFiles/StdafxHead.h"
//#include "../wub_lib.h"
#include "DebugFiles/CUI.h"
#include "DebugFiles/Common.h"
#include "FunBase.h"
#include "CCallback.h"

void OnEMVConfigActive(BYTE *pbyActiveIndex)
{
}

WORD OnAppList(BYTE byAppNum, char szAppLabel[][17], BYTE *pbyAppSelectedIndex)
{
    DEBUG_ENTRY();
    *pbyAppSelectedIndex = 0;
    return DEBUG_EXIT(OK);
}

WORD OnAppSelectedConfirm(BYTE byIsRequiredbyCard, BYTE *pbyLabel, BYTE byLabelLen)
{
    DEBUG_ENTRY();
    return DEBUG_EXIT(0);
}

void OnDisplayShow(char *pszStrMsg)
{
    DEBUG_INFO(DEBUGINFO_NORMAL, "Display show string message is %s", pszStrMsg);
}

WORD OnTxnDataGet(EMV_TXNDATA *pTxnData)
{
    DEBUG_ENTRY();

    pTxnData->Version = 1;
    pTxnData->ulAmount = 1;

    return DEBUG_EXIT(OK);
}

void OnErrorMsg(char *pszStrMsg)
{
    DEBUG_INFO(DEBUGINFO_NORMAL, "Error Msg is %s", pszStrMsg);
}

BOOL OnTerminalDataGet(WORD wTag, WORD *pwLen, BYTE *pbyValue)
{
    //    DEBUG_ENTRY();
    //    DEBUG_EXIT();
    return false;
}

BOOL OnCAPKGet(BYTE *pbyRID, BYTE byKeyIndex, BYTE *pbyModulus, WORD *pwModulusLen,
        BYTE *pbyExponent, WORD *pwExponentLen)
{
    DEBUG_ENTRY();
    return DEBUG_EXIT(false);
}

BOOL OnCAPKRevocationCheck(BYTE *pbyRID, BYTE byCAPKIdx, BYTE *pbySerialNumuber)
{
    DEBUG_ENTRY();
    return DEBUG_EXIT(false);
}

/**
 * OnGetPINNotify
 * Function:
 *      EMV get PIN notify callback.
 *
 * @param
 *       [bPINType] Pinpad type.
 *       [bRemainingCounter] Try remaining counter.
 *       [pIsInternalPINPad] is internal pinpad
 *       [pGetPINFuncPara] pointer Pin parameter struct
 *
 * @return
 *        OK/EMV error
 */
void OnGetPINNotify(IN BYTE bPINType, IN USHORT bRemainingCounter, OUT BOOL *pIsInternalPINPad, OUT DEFAULT_GETPIN_FUNC_PARA *pGetPINFuncPara)
{
    DEBUG_ENTRY();


    DEBUG_EXIT(OK);
}

WORD OnOnlinePINBlockGet(ONLINE_PIN_DATA *pOnlinePINData)
{
    DEBUG_ENTRY();



    return DEBUG_EXIT(d_EMVAPLIB_OK);
}

WORD OnOfflinePINBlockGet(void)
{

    return DEBUG_EXIT(d_EMVAPLIB_ERR_ENTER_KMS_OFFLINEPIN);
}

void OnOfflinePINVerifyResult(WORD wResult)
{
    DEBUG_ENTRY();



    DEBUG_EXIT(OK);
}

void OnTotalAmountGet(BYTE *pbyPAN, BYTE byPANLen, ULONG *pulAmount)
{
}

void OnExceptionFileCheck(BYTE *pbyPAN, BYTE byPANLen, BYTE *pbyIsException)
{
    DEBUG_ENTRY();


    DEBUG_EXIT(OK);
}

void OnTxnOnline(ONLINE_PIN_DATA *pOnlinePINData, EMV_ONLINE_RESPONSE_DATA *pOnlineResponseData)
{
    DEBUG_INFO(DEBUGINFO_NORMAL, "entry OnTxnOnline");
    DEBUG_INFO(DEBUGINFO_NORMAL, "exit OnTxnOnline");
}

void OnTxnIssuerScriptResult(BYTE *pbyScriptResult, WORD wScriptResultLen)
{
    DEBUG_INFO(DEBUGINFO_NORMAL, "entry OnTxnIssuerScriptResult");
    DEBUG_INFO(DEBUGINFO_NORMAL, "exit OnTxnIssuerScriptResult");
}

void OnTxnResult(BYTE byResult, BYTE byIsSignatureRequired)
{
    DEBUG_ENTRY();

    DEBUG_INFO(DEBUGINFO_NORMAL, "Result is %d, IsSignatureRequired %d", byResult, byIsSignatureRequired);
    switch (byResult)
    {
        case d_TXN_RESULT_APPROVAL:
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "Approval");
            break;
        }

        case d_TXN_RESULT_DECLINE:
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "Decline");

            break;
        }
        case d_TXN_RESULT_GO_ONLINE:
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "GoOnline");

            break;
        }
        case d_TXN_RESULT_FORCED_APPROVAL:
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "Force Approval");
            break;
        }
        default:
            break;
    }


    DEBUG_EXIT(OK);
}

int TestCancel(void)
{
}

void GetPinDigital(BYTE byNoDigits)
{

}

void GetPinCancel(void)
{
    // printf("PIN cancel .... \n");
}

void GetPinBackspace(BYTE byNoDigits)
{

}