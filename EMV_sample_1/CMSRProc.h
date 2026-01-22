

/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CMSRProc.h
 * Author: Gray Hu
 */

#ifndef CMSRPROC_H
#define CMSRPROC_H

#include "typedef.h"
#include "DebugFiles/CUI.h"

#define d_BUFF_SIZE     128


extern CUI g_cUI;


class CMSRProc
{
public:
    CMSRProc();
    ~CMSRProc();
    BOOL MSRGetPAN();
    BOOL MSRPerform();
};

#endif /* CMSRPROC_H */

