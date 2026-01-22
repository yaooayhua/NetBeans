/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CEMVCLProc.h
 * Author: Gray Hu
 */

#ifndef CEMVCLPROC_H
#define CEMVCLPROC_H

#include "DebugFiles/CUI.h"
#include <emvaplib.h>
#include <emv_cl.h>
#include "FunBase.h"

#define TXN_TYPE    "\x9C\x01\x00"


extern CFunBase g_cFunBase;
extern CUI g_cUI;
extern USHORT g_usAmount;

class CEMVCLProc
{
public:
    CEMVCLProc();
    ~CEMVCLProc();
    BOOL EMVCLTxnInit();
    BOOL EMVCLTxnOnline();
    BOOL EMVCLPerform(EMVCL_RC_DATA_EX &stRCDataEx);
    BOOL EMVCLAnalyzeTxn(EMVCL_RC_DATA_EX &stRCDataEx);
};



#endif /* CEMVCLPROC_H */

