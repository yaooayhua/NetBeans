
/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CUI.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: UI display functions.
 */
#include "CUI.h"


CUI::CUI()
{
    
}

CUI::~CUI()
{
    
}

/*
 * ShowTxnUI:
 * Function: Show Transaction UI
 * 
 * @param
 *      CHAR *pszUIPath: The path of UI
 *      BOOL bIsBackGround: Whether is the background or not
 * 
 * @return
 * None
 *
 * @Author: Gray 2023-6-12
 */
void CUI::ShowTxnUI(const CHAR *pszUIPath, BOOL bIsBackGround)
{
    USHORT usRet = 0;
    
//    if(pszUIPath == NULL)
//    {
//        DEBUG_INFO(DEBUGINFO_NORMAL, "UI Path NULL");
//        return;
//    }
//    if(bIsBackGround)
//    {
//        usRet = CTOS_LCDGShowImage(0, 0, (BYTE *)pszUIPath);
//    }
//    else
//    {
//        usRet = CTOS_LCDGShowImage(0, 180, (BYTE *)pszUIPath);
//    }
//    
//    if(usRet != d_OK)
//    {
//        DEBUG_INFO(DEBUGINFO_NORMAL, "Show Image Err: %04X", usRet);
//    }
    
}

/*
 * ShowStatusBarUI:
 * Function: Show StatusBar UI
 * 
 * @param
 *      CHAR *pszUIPath: The path of UI
 * 
 * @return
 * None
 *
 * @Author: Gray 2023-6-12
 */
void CUI::ShowStatusBarUI(const CHAR *pszUIPath)
{
    USHORT usRet = 0;
    
    if(pszUIPath == NULL)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "UI Path NULL");
        return;
    }
    usRet = CTOS_LCDGShowImage(0, 360, (BYTE *)pszUIPath);
    if(usRet != d_OK)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "Show Image Err: %04X", usRet);
    }
}

/*
 * SlideShow:
 * Function: Display slide show when waiting for detecting card.
 * 
 * @param
 *      USHORT usPicChangeIntervals: The intervals of changing the page
 *      BOOL bIsReaderEnable: Whether to show Reader Disable
 *      USHORT usPageNum: The page number to change
 * 
 * @return
 * None
 *
 * @Author: Gray 2023-6-12
 */
void CUI::SlideShow(USHORT usPicChangeIntervals, BOOL bIsReaderEnable, USHORT usPageNum)
{
    USHORT usRet = 0;
    CByteStream cBuff;
    static USHORT usPicNum = 0;
    static ULL ullStartTime = APGetSysTime();
    
    cBuff.SetSize(128);
    if(APGetSysTime() > ullStartTime + usPicChangeIntervals)
    {
        if(usPicNum >= PAGENO_DEFAULT || usPicNum >= usPageNum)
        {
            usPicNum = 0;
        }
        sprintf((CHAR *)(cBuff.GetBuffer()), "./Image/Image/ad_%d.jpg", usPicNum++);
        usRet = CTOS_LCDGShowImage(0, 0, cBuff.GetBuffer());
        if(bIsReaderEnable)
        {
            ShowStatusBarUI(UI_SB_PLZPAYNOW);
        }
        else
        {
            ShowStatusBarUI(UI_SB_READERDISABLE);
        }
        ullStartTime = APGetSysTime();
    }
}


/*
 * PleaseSelectItem:
 * Function: Show UI when prompted to select item
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
void CUI::PleaseSelectItem()
{
    ShowTxnUI(UI_TXN_BG, TRUE);
    CTOS_LCDGTextOutEx(20, 270, (BYTE *)"Please Select Item", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
}

/*
 * ShowReaderDisableText:
 * Function: show Reader Disable text on the screen
 * 
 * @param
 *      CHAR *pszTex: Text content
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
void CUI::ShowReaderDisableText(void)
{
    ShowTxnUI(UI_TXN_BG, TRUE);
    CTOS_LCDGTextOutEx(30, 270, (BYTE *)"Reader Disable", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
    CTOS_Delay(2000);
}

/*
 * ShowEMVInitResult:
 * Function: show EMV Init result
 *
 * @param
 *      BOOL bIsOK: the result of EMV init
 *
 * @return
 * None
 *
 * @Author: Gray 2023-6-12
 */
void CUI::ShowEMVInitResult(BOOL bIsOK)
{
//    ShowTxnUI(UI_TXN_BG, TRUE);
    if (bIsOK)
    {
        CTOS_LCDGTextOutEx(40, 270, (BYTE *)"EMV Init OK", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
    }
    else
    {
        CTOS_LCDGTextOutEx(40, 270, (BYTE *)"EMV Init Fail", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
    }
    CTOS_Delay(2000);
}

/*
 * ShowMDBInitResult:
 * Function: show EMV Init result
 *
 * @param
 *      BOOL bIsOK: the result of EMV init
 *
 * @return
 * None
 *
 * @Author: Gray 2023-6-12
 */
void CUI::ShowMDBInitResult(BOOL bIsOK)
{
    ShowTxnUI(UI_TXN_BG, TRUE);
    if (bIsOK)
    {
        CTOS_LCDGTextOutEx(40, 270, (BYTE*)"MDB Init OK", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
    }
    else
    {
        CTOS_LCDGTextOutEx(40, 270, (BYTE*)"MDB Init Fail", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
    }
    CTOS_Delay(2000);
}