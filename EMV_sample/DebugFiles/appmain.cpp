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

//#include "libComm/libComm.h"
//#include "libComm/CommErrorCode.h"
//#include "libMiscEx/JsonUtil.h"

CUI g_cUI;
CDebugInfo g_cDebug;
//CMDBFunction g_cMDB;
USHORT g_usAmount = 0;
BYTE byKey = 0;
BOOL ClearFlag = 1;
#define TEMP_WIFI_INFO "{\n" \
                        "        \"SSID\": \"JIM 1511\",\n"     \
                        "        \"Password\": \"12345678\",\n"    \
                        "        \"AutoConn\": \"FALSE\",\n"       \
                        "        \"DHCP\": \"TRUE\", \n"           \
                        "        \"IP\": \"192.168.31.144\",\n"    \
                        "        \"Mask\":\"255.255.255.0\",\n"    \
                        "        \"Gateway\": \"192.168.31.1\",\n" \
                        "        \"DNS\": \"192.168.31.1\",\n"     \
                        "        \"Protocol\": \"WPA2\",\n"        \
                        "        \"PairwiseCipher\": \"CCMP\",\n"  \
                        "        \"GroupCipher\": \"CCMP\"\n"      \
                        "    }"

int InitWifi(const char* szSSID, const char* szPasswd, int nTimeout)
{
    DEBUG_ENTRY();
//    BYTE byPingBuff[15 + 1];
//    sprintf((char*)byPingBuff, "%s", "8.8.8.8");
//
//    if (szSSID == NULL || szPasswd == NULL || nTimeout == 0)
//    {
//        DEBUG_RETCODE("invalid params", 1);
//        return LINKSTATUS_WIFI_ERROR;
//    }
//
//    const char* szWifiConfig = TEMP_WIFI_INFO;
//    JsonUtil cJsonUtil;
//    cJsonUtil.Parse(szWifiConfig);
//    cJsonUtil.SetData("SSID", szSSID);
//    cJsonUtil.SetData("Password", szPasswd);
//    szWifiConfig = cJsonUtil.Print();
//    DEBUG_INFO(DEBUGINFO_NORMAL, "wifi config: [%s]", szWifiConfig);
//
//    BYTE byCommType = LINKTYPE_WIFI;
//    int nOpenStatus = 0;
//
//    nOpenStatus = CTCP_OpenComm(byCommType, szWifiConfig, NULL);
//    DEBUG_INFO(DEBUGINFO_NORMAL, "Open network status %d\n", nOpenStatus);
//
//    if (nOpenStatus == d_OK)
//    {
//        nOpenStatus = CTCP_WifiConnectAP(szWifiConfig, nTimeout);
//        DEBUG_INFO(DEBUGINFO_NORMAL, "connect WifiConnectAP status %d\n", nOpenStatus);
//        if (nOpenStatus != d_OK)
//        {
//            DEBUG_INFO(DEBUGINFO_NORMAL, "Connect Wifi AP failed");
//        }
//        else 
//        {
//            DEBUG_INFO(DEBUGINFO_NORMAL, "Ping process");
//            
//            nOpenStatus = CTOS_WifiPing(byPingBuff, 20);
//            DEBUG_INFO(DEBUGINFO_NORMAL, "PING [%s] %d\n", byPingBuff, nOpenStatus);
//#ifdef debugWifi
//            SetLinkType(LINKTYPE_WIFI);
//            DEBUG_INFO(DEBUGINFO_NORMAL, "Ping process");
//            if (GetPingAddr != NULL)
//            {
//                std::string strTempPing;
//                GetPingAddr(strTempPing);
//
//                if (strTempPing.length() > 0)
//                {
//                    nOpenStatus = CTOS_WifiPing((PBYTE) strTempPing.c_str(), 20);
//                    DEBUG_INFO(DEBUGINFO_NORMAL, "PING [%s] %d\n", strTempPing.c_str(), nOpenStatus);
//
//                }
//            }
//#endif            
//        }
//    }
//    return DEBUG_EXIT(nOpenStatus);
    return 0;
}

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

    bTxnInitResult = cTxn.EMVInit();
    bTxnInitResult = cTxn.EMVCLInit();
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
    
        //InitWifi
    CTOS_LCDTPrintXY(1, 9, (PBYTE)"press key to init wifi");        
    CTOS_KBDGet(&byKey);
    
    if (InitWifi("JIM 1511", "12345678", 20) != d_OK)
    {
            DEBUG_INFO(DEBUGINFO_NORMAL, "Connect Wifi AP failed");
    }
    CTOS_LCDTPrintXY(1, 13, (PBYTE)"press key to contunie");        
    CTOS_KBDGet(&byKey);
    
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
            //clear lcd
            if(ClearFlag)
            {
                CTOS_LCDGClearCanvas();
                ClearFlag = 0;
            }
            
            g_cUI.ShowTxnUI(UI_TXN_THANKYOU, TRUE);
            CTOS_KBDGet(&byKey);
            if(byKey == d_KBD_CANCEL)
            {
                return 0;
            }

            while(byKey == d_KBD_ENTER)
            {
                CTOS_KBDHit(&byKey);
                usCardType = cDetect.DetectCardProc(bIsLEDTurnOn);
//                //If something error but card is detected
//                if(usCardType != d_DETECTCARD_NOCARD)
//                {
//                    if (!cTxn.m_bTxnInitOK)
//                    {
//                        g_cUI.ShowEMVInitResult(FALSE);
//                        continue;
//                    }
//                    else if (!g_cMDB.m_bMDBInit)
//                    {
//                        g_cUI.ShowMDBInitResult(FALSE);
//                        continue;
//                    }
//                    else if (!g_cMDB.m_bIsReaderEnable)
//                    {
//                        g_cUI.ShowReaderDisableText();
//                        continue;
//                    }
//                }

                switch(usCardType)
                {
                    case d_DETECTCARD_MSR:
                    {
                        ClearFlag = 1;
                        bIsCardProcSuccess = cTxn.MSRProc();
                        break;
                    }
                    case d_DETECTCARD_EMV:
                    {
                        DEBUG_INFO(DEBUGINFO_NORMAL, "1");
                        ClearFlag = 1;
                        bIsCardProcSuccess = cTxn.EMVProc();
                        DEBUG_INFO(DEBUGINFO_NORMAL, "1");
                        break;
                    }

                    case d_DETECTCARD_EMVCL:
                    {
                        ClearFlag = 1;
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
    }


//    cDetect.LEDTurnOff();
    exit(0);
}



