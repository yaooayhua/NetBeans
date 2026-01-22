/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CEMVProc.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: EMV transaction process.
 */

#include "CEMVProc.h"

CEMVProc::CEMVProc() 
{

}

CEMVProc::~CEMVProc() 
{

}

/*
 * EMVAPSelect:
 * Function: Check whether the card is inserted successfully.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:The card is inserted successfully.
 * FALSE:The card is inserted unsuccessfully.
 * 
 * @Author: Jim 2026-1-20
 */
BOOL CEMVProc::EMVAPSelect() 
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    USHORT usLen = 0;
    CByteStream cLabel;
    BYTE byLabel_len = 0;
    CByteStream cSelectedAID;
    BYTE bySelectedAIDLen = 0;
    CByteStream cValue;
    CByteStream cBuff;
    BOOL bRet = FALSE;

    cLabel.SetSize(32);
    cSelectedAID.SetSize(16);
    usRet = EMV_TxnAppSelect(cSelectedAID.GetBuffer(), &bySelectedAIDLen, cLabel.GetBuffer(), &byLabel_len);
    if (usRet == d_OK) 
    {
        cValue.SetSize(128);
        usLen = cValue.GetLength();
        EMV_DataGet(d_TAG_PAN, &usLen, cValue.GetBuffer());
        cBuff.SetSize(128);
        g_cFunBase.Hex2Str(cBuff.GetBuffer(), cValue.GetBuffer(), usLen);
        DEBUG_INFO(DEBUGINFO_NORMAL, "PAN:%s", cBuff.GetBuffer());
        g_cFunBase.Hex2Str(cBuff.GetBuffer(), cSelectedAID.GetBuffer(), bySelectedAIDLen);
        DEBUG_INFO(DEBUGINFO_NORMAL, "AID:%s", cBuff.GetBuffer());
        DEBUG_INFO(DEBUGINFO_NORMAL, "Lable:%s", cLabel.GetBuffer());
        bRet = TRUE;
    } 
    else 
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "EMV_TxnAppSelect:%04X", usRet);
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        g_cUI.ShowTxnUI(UI_TXN_TRYANOTHERCARD, FALSE);
        CTOS_Delay(2000);
    }

    return DEBUG_EXIT(bRet);
}

/*
 * EMVTxnPerform:
 * Function: EMV card transaction process perform.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:The card is inserted successfully.
 * FALSE:The card is inserted unsuccessfully.
 * 
 * @Author: Jim 2026-1-20
 */
BOOL CEMVProc::EMVTxnPerform() 
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    EMV_ONLINE_RESPONSE_DATA stOnlineResponseData;
    CByteStream cIssuerAuthenticationData;
    CByteStream cIssuerScript;
    CByteStream cAuthorizationCode;
    BOOL bRet = FALSE;

    cIssuerAuthenticationData.SetSize(128);
    cIssuerScript.SetSize(256);
    usRet = EMV_TxnPerform();
    DEBUG_INFO(DEBUGINFO_NORMAL, "TxnPerform ret = %04X", usRet);
    if (usRet == d_OK) 
    {
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        g_cUI.ShowTxnUI(UI_TXN_PREAUTH_SUCCESS, FALSE);
        CTOS_Delay(2000);
        g_cUI.ShowTxnUI(UI_TXN_REMOVECARD, FALSE);
        CTOS_Delay(2000);
        DEBUG_INFO(DEBUGINFO_NORMAL, "TxnPerform OK");
        bRet = TRUE;
    } 
    else if (usRet == d_EMVAPLIB_ERR_EVENT_ONLINE) 
    {
        
        DEBUG_INFO(DEBUGINFO_NORMAL, "Txn Online in external method");
        memset(&stOnlineResponseData, 0x00, sizeof (EMV_ONLINE_RESPONSE_DATA));

        stOnlineResponseData.bAction = d_ONLINE_ACTION_APPROVAL;
        BYTE authCode[2] = {0x00, 0x00};  // ASCII
        cAuthorizationCode.Write(authCode, 2);
//      cAuthorizationCode.Write("00", 2);
        stOnlineResponseData.pAuthorizationCode = cAuthorizationCode.GetBuffer();
        stOnlineResponseData.pIssuerAuthenticationData = cIssuerAuthenticationData.GetBuffer();
        stOnlineResponseData.IssuerAuthenticationDataLen = cIssuerAuthenticationData.GetLength();
        stOnlineResponseData.pIssuerScript = cIssuerScript.GetBuffer();
        stOnlineResponseData.IssuerScriptLen = cIssuerScript.GetLength();
        

//        DEBUG_INFO(DEBUGINFO_NORMAL, "-----EMV_ONLINE_RESPONSE_DATA START-----");
//        DEBUG_INFO(DEBUGINFO_NORMAL, "bAction: %d", stOnlineResponseData.bAction);
//        DEBUG_INFO(DEBUGINFO_NORMAL, "pAuthorizationCode: %s", stOnlineResponseData.pAuthorizationCode);
//        DEBUG_INFO(DEBUGINFO_NORMAL, "pIssuerAuthenticationData: %s", stOnlineResponseData.pIssuerAuthenticationData);
//        DEBUG_INFO(DEBUGINFO_NORMAL, "IssuerAuthenticationDataLen: %u", stOnlineResponseData.IssuerAuthenticationDataLen);
//        DEBUG_INFO(DEBUGINFO_NORMAL, "pIssuerScript: %s", stOnlineResponseData.pIssuerScript);
//        DEBUG_INFO(DEBUGINFO_NORMAL, "IssuerScriptLen: %u", stOnlineResponseData.IssuerScriptLen);
//        DEBUG_INFO(DEBUGINFO_NORMAL, "-----EMV_ONLINE_RESPONSE_DATA END-------");
        
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        g_cUI.ShowTxnUI(UI_TXN_PROCESSING_CT, FALSE);
        CTOS_Delay(4000);
        DEBUG_INFO(DEBUGINFO_NORMAL, "Before Completion: %s", stOnlineResponseData.pAuthorizationCode);
        usRet = EMV_TxnCompletion(&stOnlineResponseData);
        DEBUG_INFO(DEBUGINFO_NORMAL, "After Completion: %s", stOnlineResponseData.pAuthorizationCode);
        if (usRet == d_EMVAPLIB_OK) 
        {
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            g_cUI.ShowTxnUI(UI_TXN_PREAUTH_SUCCESS, FALSE);
            CTOS_Delay(2000);
            g_cUI.ShowTxnUI(UI_TXN_REMOVECARD, FALSE);
            CTOS_Delay(2000);
            DEBUG_INFO(DEBUGINFO_NORMAL, "TxnPerform OK");
            bRet = TRUE;
        } 
        else 
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "EMV_TxnCompletion: %04X", usRet);
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            g_cUI.ShowTxnUI(UI_TXN_FAILED, FALSE);
            CTOS_Delay(2000);
            g_cUI.ShowTxnUI(UI_TXN_REMOVECARD, FALSE);
            CTOS_Delay(2000);
        }
    } 
    else 
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "TxnPerform Fail ret=%04X", usRet);
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        g_cUI.ShowTxnUI(UI_TXN_FAILED, FALSE);
        CTOS_Delay(2000);
        g_cUI.ShowTxnUI(UI_TXN_REMOVECARD, FALSE);
        CTOS_Delay(2000);
    }
    return DEBUG_EXIT(bRet);
}