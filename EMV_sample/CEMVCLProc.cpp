/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CEMVCLProc.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: EMVCL transaction process.
 */

#include "CEMVCLProc.h"

CEMVCLProc::CEMVCLProc()
{
    
}

CEMVCLProc::~CEMVCLProc()
{
    
}


/*
 * EMVCLTxnInit:
 * Function: Initialize transaction for EMVCL.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:Initialize successfully.
 * FALSE:Initialize unsuccessfully.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CEMVCLProc::EMVCLTxnInit()
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    BOOL bRet = TRUE;
    //preAuth
    usRet = EMVCL_InitTransactionEx(2, (BYTE *)"\x9F\x02\x06\x00\x00\x00\x00\x09\x00\x9C\x01\x00", 12);
    if (usRet != d_EMVCL_NO_ERROR)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, " EMVCL Txn initial: %04X", usRet);
        bRet = FALSE;
    }
    return DEBUG_EXIT(bRet);
}

/*
 * EMVCLTxnOnline:
 * Function: Call this function if the result of transaction is online.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CEMVCLProc::EMVCLTxnOnline()
{
    DEBUG_ENTRY();
    //virual authorize
    CTOS_Delay(4000);
    //CTOS_LCDGClearCanvas();
    g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
    g_cUI.ShowTxnUI(UI_TXN_PREAUTH_SUCCESS, FALSE);
    CTOS_Delay(2000);
    return DEBUG_EXIT(TRUE);
}

/*
 * EMVCLPerform:
 * Function: Check whether the card is tapped successfully.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:The card is tapped successfully.
 * FALSE:The card is tapped unsuccessfully.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CEMVCLProc::EMVCLPerform(EMVCL_RC_DATA_EX &stRCDataEx)
{
    DEBUG_ENTRY();
    INT nRet = 0;
    CByteStream cBuff;
    USHORT usPosition = 0;
    BOOL bRet = FALSE;
    
    cBuff.SetSize(1024);
    nRet = EMVCL_PerformTransactionEx(&stRCDataEx);
    if (nRet == d_EMVCL_TX_CANCEL) 
    {
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        CTOS_LCDGTextOutEx(30, 270, (BYTE *)"Txn Cancel", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
        CTOS_Delay(2000);
        return DEBUG_EXIT(bRet);
    }
    else if (nRet == d_EMVCL_RC_DATA)
    {
        //Check PAN
        usPosition = strcspn((CHAR *)stRCDataEx.baTrack2Data, "=");
        if(usPosition > 2)
        {
            CTOS_Sound(2700, 20);
            memcpy(cBuff.GetBuffer(), stRCDataEx.baTrack2Data + 1, usPosition - 1);
            DEBUG_INFO(DEBUGINFO_NORMAL, "Tap Card PAN:%s", cBuff.GetBuffer());
            bRet = TRUE;
        }   
    }
    else
    {
        CTOS_Sound(750, 20);
        usleep(200 * 1000);
        CTOS_Sound(750, 20);
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        g_cUI.ShowTxnUI(UI_TXN_POLLCARDRETRY, FALSE);
        CTOS_Delay(2000);
    }

    return DEBUG_EXIT(bRet);
}

/*
 * EMVCLAnalyzeTxn:
 * Function: Analyze the transaction result of EMVCL process.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:Transaction OK.
 * FALSE:Transaction fail.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CEMVCLProc::EMVCLAnalyzeTxn(EMVCL_RC_DATA_EX &stRCDataEx)
{
    DEBUG_ENTRY();
    EMVCL_RC_DATA_ANALYZE stRCDataAnalyze;
    BOOL bRet = FALSE;
    
    memset(&stRCDataAnalyze, 0, sizeof(EMVCL_RC_DATA_ANALYZE));
    EMVCL_AnalyzeTransactionEx(&stRCDataEx, &stRCDataAnalyze);
    
    if(stRCDataAnalyze.usTransResult == d_EMVCL_OUTCOME_ONL)
    {
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        g_cUI.ShowTxnUI(UI_TXN_PROCESSING, FALSE);
        bRet = EMVCLTxnOnline();
    }
    return DEBUG_EXIT(bRet);
}