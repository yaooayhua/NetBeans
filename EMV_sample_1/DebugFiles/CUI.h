/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CUI.h
 * Author: Gray Hu
 */

#ifndef CUI_H
#define CUI_H

#include <ctosapi.h>
#include "ErrorCode.h"
#include "StdafxHead.h"
#include "../PublicFun.h"

//Txn UI
#define UI_TXN_BG               "./Image/Image/UI_BG_Sytle_1.jpg"
#define UI_TXN_PINPAD           "./Image/Image/UI_PINPad.jpg"
#define UI_TXN_POLLCARDRETRY    "./Image/Image/UI_PollCardFailed_Retry.jpg"
#define UI_TXN_PREAUTH_SUCCESS  "./Image/Image/UI_PreAuth_Success.jpg"
#define UI_TXN_REMOVECARD       "./Image/Image/UI_RemoveCard.jpg"
#define UI_TXN_THANKYOU         "./Image/Image/UI_ThankYou.jpg"
#define UI_TXN_FAILED           "./Image/Image/UI_Transaction_Failed.jpg"
#define UI_TXN_PROCESSING       "./Image/Image/UI_Transaction_Processing.jpg"
#define UI_TXN_PROCESSING_CT    "./Image/Image/UI_Transaction_Processing_CT.jpg"
#define UI_TXN_TRYANOTHERCARD   "./Image/Image/UI_Try_Another_Card2.jpg"
#define UI_TXN_INSERTORTRYANOTHERCARD   "./Image/Image/UI_InsertOrTryAnotherCard.jpg"
//StatusBar UI
#define UI_SB_PLZPAYNOW         "./Image/Image/PressPayNow.jpg"
#define UI_SB_READERDISABLE     "./Image/Image/ReaderDisable.jpg"
//Page Number
#define PAGENO_DEFAULT          12


class CUI
{
public:
    CUI();
    ~CUI();
    void ShowTxnUI(const CHAR *pszUIPath, BOOL bIsBackGround);
    void ShowStatusBarUI(const CHAR *szUIPath);
    void SlideShow(USHORT usPicChangeIntervals, BOOL bIsReaderEnable, USHORT usPageNum = PAGENO_DEFAULT);
    void PleaseSelectItem();
    void ShowReaderDisableText();
    void ShowEMVInitResult(BOOL bIsOK);
    void ShowMDBInitResult(BOOL bIsOK);
};

#endif /* CUI_H */

