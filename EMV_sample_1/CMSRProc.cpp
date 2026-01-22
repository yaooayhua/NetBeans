/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CMSRProc.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: MSR functions.
 */

#include "CMSRProc.h"


CMSRProc::CMSRProc()
{
    
}

CMSRProc::~CMSRProc()
{
    
}

/*
 * MSRGetPAN:
 * Function: Get the PAN from MSR card.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:The card is swiped successfully.
 * FALSE:The card is swiped unsuccessfully.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CMSRProc::MSRGetPAN()
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    CByteStream cBuff;
    CByteStream cTk1Buf;
    CByteStream cTk2Buf;
    CByteStream cTk3Buf;
    USHORT usPosition = 0;
    BOOL bRet = TRUE;

    cTk1Buf.SetSize(128);
    cTk2Buf.SetSize(128);
    cTk3Buf.SetSize(128);
    USHORT usTk1Len = cTk1Buf.GetLength();
    USHORT usTk2Len = cTk2Buf.GetLength();
    USHORT usTk3Len = cTk3Buf.GetLength();
    
    g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
    
    usRet = CTOS_MSRRead(cTk1Buf.GetBuffer(), &usTk1Len, cTk2Buf.GetBuffer(), &usTk2Len, cTk3Buf.GetBuffer(), &usTk3Len);
    if(usRet == d_OK)
    {   
        //check PAN
        usPosition = strcspn((CHAR*)(cTk2Buf.GetBuffer()), "=");
        if(usPosition <= 2)
        {
            CTOS_Beep();
            CTOS_Beep();
            g_cUI.ShowTxnUI(UI_TXN_POLLCARDRETRY, FALSE);
            CTOS_Delay(2000);
            bRet = FALSE;
        }
        cBuff.Write(cTk2Buf.GetBuffer() + 1, usPosition - 1);
        DEBUG_INFO(DEBUGINFO_NORMAL, "Swipe Card PAN:%s", cBuff.GetBuffer());
        
        //fallback
        if(usTk2Len - usPosition >= 7)
        {
            if(cTk2Buf.GetBuffer()[usPosition + 5] == '2' || cTk2Buf.GetBuffer()[usPosition + 5] == '6')
            {
                CTOS_Beep();
                CTOS_Beep();
                DEBUG_INFO(DEBUGINFO_NORMAL, "This is EMV card");
                g_cUI.ShowTxnUI(UI_TXN_INSERTORTRYANOTHERCARD, FALSE);
                CTOS_Delay(2000);
                bRet = FALSE;
            }
            else
            {
                CTOS_Beep();
            }
        }
    }
    else
    {
        CTOS_Beep();
        CTOS_Beep();
        g_cUI.ShowTxnUI(UI_TXN_POLLCARDRETRY, FALSE);
        DEBUG_INFO(DEBUGINFO_NORMAL, "CTOS_MSRRead :ret:%04X", usRet);
        CTOS_Delay(2000);
        bRet = FALSE;
    }
    return DEBUG_EXIT(bRet);
}


/*
 * MSRPerform:
 * Function: MSR card transaction process perform.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:The card is swiped successfully.
 * FALSE:The card is swiped unsuccessfully.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CMSRProc::MSRPerform()
{
    DEBUG_ENTRY();

    g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
    g_cUI.ShowTxnUI(UI_TXN_PROCESSING, FALSE);
    
    //virual authorize
    CTOS_Delay(4000);
    
    g_cUI.ShowTxnUI(UI_TXN_PREAUTH_SUCCESS, FALSE);
    
    CTOS_Delay(2000);
    return DEBUG_EXIT(TRUE);
}