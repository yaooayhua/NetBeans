/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: main.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: Application main entry.
 */

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#include <ctosapi.h>
using namespace std;

#include "CMDBFunction.h"
#include "CDetectCard.h"

CUI g_cUI;
CDebugInfo g_cDebug;
//CMDBFunction g_cMDB;
USHORT g_usAmount = 0;
BYTE byKey = 0;
int main()
{
    USHORT usCardType = 0;
    USHORT usRet = 0;
    CTxnProcess cTxn;
    CDetectCard cDetect;
    BOOL bIsLEDTurnOn = FALSE;
    BOOL bIsCardProcSuccess = FALSE;
    BOOL bTxnInitResult = FALSE;
    
    DEBUG_ENABLE(1, 0, DEBUGINFO_NORMAL, NULL);
    DEBUG_ENTRY();
    
    CTOS_KMS2Init();
    
    EMV_SetDebug(TRUE,d_EMVCL_DEBUG_PORT_USB);

    bTxnInitResult = cTxn.EMVAndEMVCLInit();
//    if (!bTxnInitResult)
//    {
//        g_cUI.ShowEMVInitResult(FALSE);
//    }
//    else
//    {
//        g_cUI.ShowEMVInitResult(TRUE);
//    }
    
//    usRet = g_cMDB.MDBInit();
//    if (usRet != d_OK)
//    {
//        g_cUI.ShowMDBInitResult(FALSE);
//        g_cMDB.m_bMDBInit = FALSE;
//    }
//    else
//    {
//        g_cUI.ShowMDBInitResult(TRUE);
//        g_cMDB.m_bMDBInit = TRUE;
//    }
//   
//    g_cMDB.MDBTestCMD();
    
    if (1)
    {
        while(1)
        {         
//        //let go of the following comment if need real VMC environment
//            if (g_cMDB.m_bMDBInit)
//            {
//                if(!g_cMDB.m_bIsReaderEnable)
//                {
//                    if(g_cMDB.IsReadEnable())
//                    {   
//                        g_cMDB.m_bIsReaderEnable = TRUE;
//                    }
//                    continue;
//                }
//            }
            CTOS_KBDHit(&byKey);
            if(byKey == d_KBD_CANCEL)
            {
                return 1;
            }      
            usCardType = cDetect.DetectCardProc(bIsLEDTurnOn);
            //If something error but card is detected
            if(usCardType != d_DETECTCARD_NOCARD)
            {
//                if (!cTxn.m_bTxnInitOK)
//                {
//                    g_cUI.ShowEMVInitResult(FALSE);
//                    continue;
//                }
//                else if (!g_cMDB.m_bMDBInit)
//                {
//                    g_cUI.ShowMDBInitResult(FALSE);
//                    continue;
//                }
//                else if (!g_cMDB.m_bIsReaderEnable)
//                {
//                    g_cUI.ShowReaderDisableText();
//                    continue;
//                }
            }

            switch(usCardType)
            {
                case d_DETECTCARD_MSR:
                {
                    bIsCardProcSuccess = cTxn.MSRProc();
                    break;
                }
                case d_DETECTCARD_EMV:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "1");
                    bIsCardProcSuccess = cTxn.EMVProc();
                    DEBUG_INFO(DEBUGINFO_NORMAL, "1");
                    break;
                }

                case d_DETECTCARD_EMVCL:
                {
                    bIsCardProcSuccess = cTxn.EMVCLProc();
                    break;
                }
                case d_DETECTCARD_NOCARD:
                    continue;
                default:
                    break;
            }

            //Card process error
            if(!bIsCardProcSuccess)
            {
                continue;
            }

            //Check if MDB Reader Disable
//            if(g_cMDB.IsReaderDisable())
//            {
//                g_cUI.ShowReaderDisableText();
//                g_cMDB.m_bIsReaderEnable = FALSE;
//            }

//            if (g_cMDB.m_bMDBInit && g_cMDB.m_bIsReaderEnable)
//            {
////                g_cMDB.MDBProcess();
//            }   
        }
    }


    cDetect.LEDTurnOff();
    exit(0);
}



