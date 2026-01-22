

/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CMDBFunction.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: MDB functions.
 */
#include "CMDBFunction.h"




CMDBFunction::CMDBFunction()
{
    m_stMDBConfig.bLevel = d_MDB_CONFIG_LEVEL_1;
    m_stMDBConfig.usCountryCode = 0x1978;
    m_stMDBConfig.bScaleFactor = 1;
    m_stMDBConfig.bDecimalPlaces = 2;
    m_stMDBConfig.uiManufacturerCode = 0x434153; //CAS 
    m_stMDBConfig.usSoftVer = 0x0001;
    m_stMDBConfig.bRSPTime = 20;
    m_stMDBConfig.bMiscellaneous = d_MDB_CONFIG_MISC_RESTORE_FUNDS | d_MDB_CONFIG_MISC_MULTIVEND | d_MDB_CONFIG_MISC_SUPPORT_CASH_SALE;
    m_bIsReaderEnable = FALSE;
    m_bMDBInit = FALSE;
}

CMDBFunction::~CMDBFunction()
{
    
}


/*
* MDBSetConfig:
* Function: Set Config of MDB by tag.
* Call this function before  MDBInit if needed
* 
* @param
*       BYTE byMDBConfigTag: d_MDBCONFIG_LEVEL
*                            d_MDBCONFIG_COUNTRYCODE
*                            d_MDBCONFIG_SCAREFACTOR
*                            d_MDBCONFIG_DECIMALPLACES
*                            d_MDBCONFIG_MANUFACTURERCODE
*                            d_MDBCONFIG_SOFTVER
*                            d_MDBCONFIG_RSPTIME
*                            d_MDBCONFIG_MISCELLANEOUS
 *      BYTE *pbyValue: Point to value of tag
 *      BYTE byLen: Length of value
 * 
 * @return
 * d_MDBSETCONFIG_ERR: Set config error
 * d_OK: Set config successfully
 * 
 * @Author: Gray 2023-6-12
 */
USHORT CMDBFunction::MDBSetConfig(BYTE byMDBConfigTag, BYTE *pbyValue, BYTE byLen)
{
    switch(byMDBConfigTag)
    {
        case d_MDBCONFIG_LEVEL:
        {
            if(pbyValue == NULL || byLen != sizeof(BYTE))
            {
                return d_MDBSETCONFIG_ERR;
            }
            else
            {
                memcpy(&m_stMDBConfig.bLevel, pbyValue, byLen);
            }
            break;
        }
        case d_MDBCONFIG_COUNTRYCODE:
        {
            if(pbyValue == NULL || byLen != sizeof(USHORT))
            {
                return d_MDBSETCONFIG_ERR;
            }
            else
            {
                memcpy(&m_stMDBConfig.usCountryCode, pbyValue, byLen);
            }
            break;
        }
        case d_MDBCONFIG_SCAREFACTOR:
        {
            if(pbyValue == NULL || byLen != sizeof(BYTE))
            {
                return d_MDBSETCONFIG_ERR;
            }
            else
            {
                memcpy(&m_stMDBConfig.bScaleFactor, pbyValue, byLen);
            }
            break;
        }
        case d_MDBCONFIG_DECIMALPLACES:
        {
            if(pbyValue == NULL || byLen != sizeof(BYTE))
            {
                return d_MDBSETCONFIG_ERR;
            }
            else
            {
                memcpy(&m_stMDBConfig.bDecimalPlaces, pbyValue, byLen);
            }
            break;
        }
        case d_MDBCONFIG_MANUFACTURERCODE:
        {
            if(pbyValue == NULL || byLen != sizeof(UINT))
            {
                return d_MDBSETCONFIG_ERR;
            }
            else
            {
                memcpy(&m_stMDBConfig.uiManufacturerCode, pbyValue, byLen);
            }
            break;
        }
        case d_MDBCONFIG_SOFTVER:
        {
            if(pbyValue == NULL || byLen != sizeof(USHORT))
            {
                return d_MDBSETCONFIG_ERR;
            }
            else
            {
                memcpy(&m_stMDBConfig.usSoftVer, pbyValue, byLen);
            }
            break;
        }
        case d_MDBCONFIG_RSPTIME:
        {
            if(pbyValue == NULL || byLen != sizeof(BYTE))
            {
                return d_MDBSETCONFIG_ERR;
            }
            else
            {
                memcpy(&m_stMDBConfig.bRSPTime, pbyValue, byLen);
            }
            break;
        }
        case d_MDBCONFIG_MISCELLANEOUS:
        {
            if(pbyValue == NULL || byLen != sizeof(BYTE))
            {
                return d_MDBSETCONFIG_ERR;
            }
            else
            {
                memcpy(&m_stMDBConfig.bMiscellaneous, pbyValue, byLen);
            }
            break;
        }
        default:
            return d_MDBSETCONFIG_ERR;
            break;
    }
    
    return d_OK;
}

/*
 * MDBInit:
 * Function: Open MDB and Set configuration of MDB.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */

USHORT CMDBFunction::MDBInit()
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    
    usRet = CTOS_MDBOpen();
    if(usRet == d_OK)
    {
        usRet = CTOS_MDBConfigSet(m_stMDBConfig);
        if (usRet != d_OK)
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "MDB ConfigSet Failed ret = %04X", usRet);
        }
    }
    else
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "MDB Open Failed ret = %04X", usRet);
    }
    
    return DEBUG_EXIT(usRet);
}

/*
 * MDBResponseSend:
 * Function: Cashless device send vend command to VMC through MDB.
 * 
 * @param
 *      BYTE byRspCmd: CMD tag
 *      void* pValue: value need to send to VMC
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
void CMDBFunction::MDBResponseSend(BYTE byRspCmd, void* pValue)
{
    USHORT usRet = 0;

    usRet = CTOS_MDBResponseSend(byRspCmd, m_stMDBConfig.bLevel, pValue);
    if(usRet != d_OK)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "MDB Response Send Err: %04X", usRet);
    }
}

/*
 * MDBVendDenied:
 * Function: Cashless device send vend denied command to VMC through MDB.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
void CMDBFunction::MDBVendDenied()
{
    MDBResponseSend(d_MDB_VMC_RSP_DENIED);
}

/*
 * MDBVendApprove:
 * Function: Cashless device send vend approve command to VMC through MDB.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CMDBFunction::MDBVendApprove()
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    BYTE byCmdTag = 0;
    USHORT usLen = 0;
    BOOL bRet = TRUE;
    CByteStream cMDBCmd;
    USHORT usAmount = 0;
    CByteStream cBuff;
    CByteStream cTemp;
    ULL ullStartTime = APGetSysTime();
    
    usAmount = g_usAmount;
    //MDBResponseSend(d_MDB_VMC_RSP_APPEOVED, &usAmount);
    
    CTOS_Delay(2000);
    g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);

    cBuff.SetSize(128);
    cTemp.SetSize(128);
    sprintf((CHAR *)(cBuff.GetBuffer()), "%04d", usAmount);
    if(cBuff.GetBuffer()[0] == '0')
    {
        sprintf((CHAR *)(cTemp.GetBuffer()), "Sale $%c.%c%c", cBuff.GetBuffer()[1],
                cBuff.GetBuffer()[2], cBuff.GetBuffer()[3]);
    }
    else
    {
        sprintf((CHAR *)(cTemp.GetBuffer()), "Sale $%c%c.%c%c", cBuff.GetBuffer()[0],
                cBuff.GetBuffer()[1], cBuff.GetBuffer()[2], cBuff.GetBuffer()[3]);
    }
    CTOS_LCDGTextOutEx(70, 270, cTemp.GetBuffer(), d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
    CTOS_Delay(2000);
    
    cMDBCmd.SetSize(128);
    while(1)
    {
        if(APGetSysTime() > /*ullStartTime +  MDBVEND_RESULT_TIMEOUT*/30000)
        {
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            CTOS_LCDGTextOutEx(50, 270, (BYTE *)"Vend Time Out", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
            bRet = FALSE;
            break;
        }
        usLen = cMDBCmd.GetLength();
        usRet = CTOS_MDBCommandGet(&byCmdTag, cMDBCmd.GetBuffer(), &usLen);
        if(usRet == d_OK && byCmdTag == d_MDB_VMC_CMD_VEND_SUCCESS)
        {
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            CTOS_LCDGTextOutEx(50, 270, (BYTE *)"Vend Success", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
            CTOS_Delay(2000);
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            g_cUI.ShowTxnUI(UI_TXN_THANKYOU, FALSE);
            CTOS_Delay(2000);
            break;
        }
        
        if(usRet == d_OK && byCmdTag == d_MDB_VMC_CMD_VEND_FAILURE)
        {
            g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
            CTOS_LCDGTextOutEx(50, 270, (BYTE *)"Vend Fail", d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
            bRet = FALSE;
            break;
        }
    }
    
    return DEBUG_EXIT(bRet);
}

/*
 * WaitForVendRequest:
 * Function: Cashless device wait for vend request command from VMC through MDB.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:VMC send vend request command
 * FALSE:VMC do not send vend request command within the specified time
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CMDBFunction::WaitForVendRequest()
{
    DEBUG_ENTRY();
    USHORT usRet = 0;
    BYTE byCmdTag = 0;
    USHORT usLen = 0;
    CByteStream cMDBCmd;
    CByteStream cBuff;
    USHORT usAmount = 0;
    BOOL bRet = FALSE;
    ULL ullStartTime = APGetSysTime();
    usAmount = g_usAmount;
    cMDBCmd.SetSize(128);
    while(1)
    {
//        if(APGetSysTime() > ullStartTime + VENDREQUEST_TIMEOUT)
//        {
//            //ulStartTime = APGetSysTime();
//            break;
//        }
//        
//        usLen = cMDBCmd.GetLength();
//        usRet = CTOS_MDBCommandGet(&byCmdTag, cMDBCmd.GetBuffer(), &usLen);
//        if (usRet == d_OK && byCmdTag == d_MDB_VMC_CMD_VEND_REQUEST)
        {
//            DEBUG_INFO(DEBUGINFO_NORMAL, "receive VEND_REQUEST CMD");
            while(1)
            {
                byCmdTag = 0;
                cMDBCmd.Empty();
                cMDBCmd.SetSize(128);
                usLen = cMDBCmd.GetLength();
                usRet = CTOS_MDBCommandGet(&byCmdTag, cMDBCmd.GetBuffer(), &usLen);
                if (usRet == d_OK)
                {
                    switch(byCmdTag)
                    {
                        case d_MDB_VMC_CMD_SETUP_RESET:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive reset CMD");
                            break;
                        }
                        case d_MDB_VMC_CMD_VEND_FAILURE:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend failure CMD");
                            break;
                        }
                        case d_MDB_VMC_CMD_VEND_REQUEST:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend request CMD");
                            //MDBResponseSend(d_MDB_VMC_RSP_APPEOVED, &usAmount);
                            break;
                        }
                        case d_MDB_VMC_CMD_VMC_CONFIG_AND_SETUP:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive config and setup CMD");
                            break;
                        }
                        case d_MDB_VMC_CMD_SETUP_DISABLE:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive setup disable CMD");
                            break;
                        }
                        case d_MDB_VMC_CMD_SETUP_ENABLE:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive setup enable CMD");
                            break;
                        }
                        case d_MDB_VMC_CMD_VEND_SUCCESS:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend success CMD");
                            break;
                        }
                        case d_MDB_VMC_CMD_VEND_SESSION_COMPLETE:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend session complete CMD");
                            break;
                        }
                        case d_MDB_VMC_CMD_VEND_CANCEL:
                        {
                            DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend cancel CMD");
                            break;
                        }
                    }
                }
            }
            cBuff.SetSize(128);
            g_cFunBase.Hex2Str(cBuff.GetBuffer(), cMDBCmd.GetBuffer(), cMDBCmd.GetLength());
            DEBUG_INFO(DEBUGINFO_NORMAL, "VEND_REQUEST CMD:%s", cBuff.GetBuffer());
            usAmount = (cMDBCmd.GetBuffer()[0] << 8) + cMDBCmd.GetBuffer()[1];
            g_usAmount = usAmount;
            DEBUG_INFO(DEBUGINFO_NORMAL, "Amount:%04X", usAmount);
            bRet = TRUE;
        }
    }
    return DEBUG_EXIT(bRet);
}

/*
 * IsVMCCancel:
 * Function: VMC send reader disable command to cashless device through MDB.
 * Only used in kiosk.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:VMC send reader disable command
 * FALSE:VMC do not send reader disable command
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CMDBFunction::IsVMCCancel()
{
    USHORT usRet = 0;
    BYTE byCMD = 0;
    USHORT usLen = 0;
    BYTE byCmd[128] = {0};
    
    usLen = sizeof (byCmd);
    usRet = CTOS_MDBCommandGet(&byCMD, byCmd, &usLen);
    if (usRet == d_OK && byCMD == d_MDB_VMC_CMD_SETUP_DISABLE)
    {
        return TRUE;
    }
    return FALSE;
}



/*
 * IsReaderDisable:
 * Function: Cashless device wait for reader command from VMC through MDB.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CMDBFunction::IsReaderDisable()
{
//    DEBUG_ENTRY();
    USHORT usRet = 0;
    BYTE byCmdTag = 0;
    USHORT usLen = 0;
    BOOL bRet = FALSE;
    CByteStream cMDBCmd;
    
    cMDBCmd.SetSize(128);
    usLen = cMDBCmd.GetLength();
    usRet = CTOS_MDBCommandGet(&byCmdTag, cMDBCmd.GetBuffer(), &usLen);
    if (usRet == d_OK && byCmdTag != d_MDB_VMC_CMD_IDLE)
    {
        //VMC send Reader Disable
        if (byCmdTag == d_MDB_VMC_CMD_SETUP_DISABLE)
        {
            bRet = TRUE;
        }
    }
//    return DEBUG_EXIT(bRet);
    return bRet;
}

/*
 * IsReadEnable:
 * Function: Whether VMC send Reader Enable command to device.
 *
 * @param
 * None
 *
 * @return
 * None
 *
 * @Author: Gray 2023-6-12
 */
BOOL CMDBFunction::IsReadEnable()
{
    //DEBUG_ENTRY();
    USHORT usRet = 0;
    BYTE byCmdTag = 0;
    USHORT usLen = 0;
    CByteStream cMDBCmd;
    BOOL bRet = FALSE;
    ULL ullStartTime = APGetSysTime();

    cMDBCmd.SetSize(128);
    usLen = cMDBCmd.GetLength();
    //usRet = CTOS_MDBCommandGet(&byCmdTag, cMDBCmd.GetBuffer(), &usLen);
    if (usRet == d_OK && usLen != 0)
    {
//        if (byCmdTag == d_MDB_VMC_CMD_VMC_CONFIG_AND_SETUP)
        {
            usLen = cMDBCmd.GetLength();
            while (1) 
            {
                if (APGetSysTime() > ullStartTime + /*MDBENABLE_TIMEOUT*/1000)
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "Wait Reader Enable time out");
                    break;
                }
                usRet = CTOS_MDBCommandGet(&byCmdTag, cMDBCmd.GetBuffer(), &usLen);
                if (usRet == d_OK && byCmdTag != d_MDB_VMC_CMD_IDLE)
                {
                    //VMC send Reader Disable
                    if (byCmdTag == d_MDB_VMC_CMD_SETUP_ENABLE)
                    {
                        bRet = TRUE;
                        break;
                    }
                }
            }
        }
    }

//    return DEBUG_EXIT(bRet);
    return bRet;

}
/*
 * MDBProcess:
 * Function: Cashless device send Begin Session CMD to VMC and wait for Vend Request command from VMC through MDB.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
USHORT CMDBFunction::MDBProcess()
{
    DEBUG_ENTRY();
    USHORT usFund = 1000;
    USHORT usRet = d_OK;
    
    MDBResponseSend(d_MDB_VMC_RSP_BEGIN_SESSION, &usFund);
    g_cUI.PleaseSelectItem();

    //if timeout
    if(!WaitForVendRequest())
    {
        MDBResponseSend(d_MDB_VMC_RSP_SESSION_CANCEL_REQUEST);  
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        CTOS_LCDGTextOutEx(30,270,(BYTE *)"Select Time Out!",d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);
        CTOS_Delay(2000);
        usRet = SELECT_TIME_OUT;
    }
    else
    {
        g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
        CTOS_LCDGTextOutEx(70,270,(BYTE *)"Vending...",d_FONT_16x30, d_FALSE, d_TEXT_TRANSPARENT_BG);

        if(!MDBVendApprove())
        {
            usRet = VMC_VEND_FAIL;
        }
    }
    
    return DEBUG_EXIT(usRet);
}


void CMDBFunction::CheckMDBResponse()
{
    USHORT usRet = 0;
    BYTE byCmdTag = 0;
    USHORT usLen = 0;
    CByteStream cMDBCmd;
    CByteStream cBuff;
//    while(1)
    {
        byCmdTag = 0;
        cMDBCmd.Empty();
        cMDBCmd.SetSize(128);
        usLen = cMDBCmd.GetLength();
        usRet = CTOS_MDBCommandGet(&byCmdTag, cMDBCmd.GetBuffer(), &usLen);
        if (usRet == d_OK)
        {
            switch(byCmdTag)
            {
                case d_MDB_VMC_CMD_SETUP_RESET:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive reset CMD");
                    break;
                }
                case d_MDB_VMC_CMD_VEND_FAILURE:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend failure CMD");
                    break;
                }
                case d_MDB_VMC_CMD_VEND_REQUEST:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend request CMD");
                    g_usAmount = (cMDBCmd.GetBuffer()[0] << 8) + cMDBCmd.GetBuffer()[1];
                    DEBUG_INFO(DEBUGINFO_NORMAL, "Amount:%04X", g_usAmount);
                    //MDBResponseSend(d_MDB_VMC_RSP_APPEOVED, &usAmount);
                    break;
                }
                case d_MDB_VMC_CMD_VMC_CONFIG_AND_SETUP:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive config and setup CMD");
                    break;
                }
                case d_MDB_VMC_CMD_SETUP_DISABLE:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive setup disable CMD");
                    break;
                }
                case d_MDB_VMC_CMD_SETUP_ENABLE:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive setup enable CMD");
                    break;
                }
                case d_MDB_VMC_CMD_VEND_SUCCESS:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend success CMD");
                    break;
                }
                case d_MDB_VMC_CMD_VEND_SESSION_COMPLETE:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend session complete CMD");
                    break;
                }
                case d_MDB_VMC_CMD_VEND_CANCEL:
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "receive vend cancel CMD");
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
}


USHORT CMDBFunction::MDBTestCMD()
{
    DEBUG_ENTRY();
    USHORT usFund = 1000;
    USHORT usRet = d_OK;
    BYTE byKey = 0;
    
    while (1)
    {
        CTOS_KBDHit(&byKey);
        if (byKey == d_KBD_1)
        {
            //begin session
            MDBResponseSend(d_MDB_VMC_RSP_BEGIN_SESSION, &usFund);
        }
        else if (byKey == d_KBD_2)
        {
            //vend approve
            MDBResponseSend(d_MDB_VMC_RSP_APPEOVED, &g_usAmount);
        }
        else if (byKey == d_KBD_3)
        {
            //session cancel
            MDBResponseSend(d_MDB_VMC_RSP_SESSION_CANCEL_REQUEST);
        }
        else if (byKey == d_KBD_4)
        {
            //vend deny
            MDBResponseSend(d_MDB_VMC_RSP_DENIED);
        }
        else if (byKey == d_KBD_5)
        {
            //cancel
            MDBResponseSend(d_MDB_VMC_RSP_CANCELLED);
        }
        else if (byKey == d_KBD_6)
        {
            MDBResponseSend(d_MDB_VMC_RSP_SESSION_CANCEL_REQUEST);
        }
        CheckMDBResponse();
    }
}