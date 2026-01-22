
/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CTxnProcess.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: Transaction functions.
 */
#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <ctosapi.h>
#include <emvaplib.h>
#include <emv_cl.h>
#include "CallbackFunction.h"
#include "CTxnProcess.h"


EMV_EVENT g_stEMVEvent ={
    0,
    NULL,
    NULL,
    NULL,
    NULL,
    OnTxnDataGet,
    OnAppList,
    OnAppSelectedConfirm,
    NULL,
    NULL,
    OnGetPINNotify,
    OnOnlinePINBlockGet,
    OnOfflinePINBlockGet,
    OnOfflinePINVerifyResult,
    NULL,
    NULL,
    OnTxnResult,
    NULL,
    NULL,
    NULL,
};

EMVCL_EVENT g_stEMVCLEvent = {
    OnCancelTransaction,
    OnShowMessage
    
};

EMVCL_INIT_DATA g_stEMVCLInitData ={
    strlen("emvcl_config.xml"),
    (BYTE *) "emvcl_config.xml",
//    {
//        NULL,
////        OnShowMessage,
//    },
    g_stEMVCLEvent,
};

CTxnProcess::CTxnProcess()
{
    m_bTxnInitOK = FALSE;
}

CTxnProcess::~CTxnProcess()
{

}

/*
 * EMVInit:
 * Function: Initialize EMV  settings for kernel.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Jim 2026-1-15
 */
BOOL CTxnProcess::EMVInit()
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    BOOL bRet = TRUE;

    //EMV Init
    usRet = EMV_Initialize(&g_stEMVEvent, (CHAR *) d_EMV_CONFIG_FILE);
    if (usRet != d_EMVAPLIB_OK)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "initial ret %04X", usRet);
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        CTOS_LCDGTextOutEx(20, 270, (BYTE *) "EMV Init Error", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
        CTOS_Delay(2000);
        bRet = FALSE;
    }

    m_bTxnInitOK = usRet;
    return DEBUG_EXIT(usRet);
}
    
    
/*
 * EMVCLInit:
 * Function: Initialize  EMVCL settings for kernel.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Jim 2026-1-15
 */
BOOL CTxnProcess::EMVCLInit()
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    BOOL bRet = TRUE;

    //EMVCL Init
        usRet = EMVCL_Initialize(&g_stEMVCLInitData);
        if (usRet != d_EMVCL_NO_ERROR)
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "initial retcl %04X", usRet);
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            CTOS_LCDGTextOutEx(20, 270, (BYTE*)"EMVCL Init Error", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
            CTOS_Delay(2000);
            bRet = FALSE;
        }
        
        //Register Event after EMVCL_Initialize()
        //Hide the LED when tap card
        usRet = EMVCL_SpecialEventRegister(d_EMVCL_EVENTID_LED_PIC_SHOW, (void *)ON_EVENT_EMVCL_LED_SHOW);
        if (usRet != d_EMVCL_NO_ERROR)
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "special event register: EMVCL LED show error: %04X", usRet);
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            CTOS_LCDGTextOutEx(20, 270, (BYTE*)"EMVCL LED Error", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
            CTOS_Delay(2000);
            bRet = FALSE;
        }

//    eliminate sound during detect EMVCL card
        usRet = EMVCL_SpecialEventRegister(d_EMVCL_EVENTID_AUDIO_INDICATION, (void *)OnEvent_EMVCL_Speaker);
        if (usRet != d_EMVCL_NO_ERROR)
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "special event register: EMVCL speaker error: %04X", usRet);
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            CTOS_LCDGTextOutEx(20, 270, (BYTE*)"EMVCL Speaker Error", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
            CTOS_Delay(2000);
            bRet = FALSE;
        }

    m_bTxnInitOK = usRet;
    return DEBUG_EXIT(usRet);
}

/*
 * EMVCLProc:
 * Function: EMVCL transaction process.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:EMVCL transaction OK.
 * FALSE:EMVCL transaction fail.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CTxnProcess::EMVCLProc()
{
    DEBUG_ENTRY();
    EMVCL_RC_DATA_EX stRCDataEx;
    CEMVCLProc cEMVCL;
    BOOL bRet = TRUE;

    memset(&stRCDataEx, 0, sizeof (EMVCL_RC_DATA_EX));

    if (!cEMVCL.EMVCLTxnInit())
    {
        bRet = FALSE;
    }

    if (!cEMVCL.EMVCLPerform(stRCDataEx))
    {
        bRet = FALSE;
    }

    if (!cEMVCL.EMVCLAnalyzeTxn(stRCDataEx))
    {
        bRet = FALSE;
    }

    return DEBUG_EXIT(bRet);
}

/*
 * EMVProc:
 * Function: EMV transaction .
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:EMV transaction process OK.
 * FALSE:EMV transaction process fail.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CTxnProcess::EMVProc()
{
    DEBUG_ENTRY();
    CEMVProc cEMV;
    BOOL bRet = TRUE;

    if (cEMV.EMVAPSelect())
    {
        if (!cEMV.EMVTxnPerform())
        {
            bRet = FALSE;
        }
    }
    else
    {
        bRet = FALSE;
    }
    return DEBUG_EXIT(bRet);
}

/*
 * MSRProcs
 * Function: MSR transaction process.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:MSR transaction OK.
 * FALSE:MSR transaction fail.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CTxnProcess::MSRProc()
{
    DEBUG_ENTRY();
    CMSRProc cMSR;
    BOOL bRet = TRUE;

    if (cMSR.MSRGetPAN())
    {
        if (!cMSR.MSRPerform())
        {
            bRet = FALSE;
        }
    }
    else
    {
        bRet = FALSE;
    }

    return DEBUG_EXIT(bRet);
}

