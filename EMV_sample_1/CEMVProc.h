
/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CEmvProc.h
 * Author: Gray Hu
 */


#ifndef CEMVPROC_H
#define CEMVPROC_H

#include "DebugFiles/CUI.h"
#include <emvaplib.h>
#include <emv_cl.h>
#include "FunBase.h"
#include "DebugFiles/CMDBFunction.h"


extern CFunBase g_cFunBase;
extern CUI g_cUI;
//extern CMDBFunction g_cMDB;

class CEMVProc
{
public:
    CEMVProc();
    ~CEMVProc();
    BOOL EMVAPSelect();
    BOOL EMVTxnPerform();
};

#endif /* CEMVPROC_H */

