

/* 
 * File:   CTxnProcess.h
 * Author: Gray Hu
 *
 * Created on 2023年6月16日, 下午2:14
 */

#ifndef EMVFUNCTION_H
#define EMVFUNCTION_H

#include "CallbackFunction.h"
#include "CUI.h"
#include "CMDBFunction.h"
#include "../FunBase.h"
#include "../CMSRProc.h"
#include "../CEMVProc.h"
#include "../CEMVCLProc.h"

extern USHORT g_usAmount;
//extern CMDBFunction g_cMDB;
extern CUI g_cUI;
extern CFunBase g_cFunBase;


class CTxnProcess
{
public:
    CTxnProcess();
    ~CTxnProcess();
    BOOL EMVInit();
    BOOL EMVCLInit();
    BOOL EMVCLProc();
    BOOL EMVProc();
    BOOL MSRProc();

public:
    BOOL m_bTxnInitOK;
};




#endif /* EMVFUNCTION_H */

