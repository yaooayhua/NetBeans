

/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CDetectCard.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: Detect card functions.
 */
#include "CDetectCard.h"




CDetectCard::CDetectCard()
{
    
}

CDetectCard::~CDetectCard()
{
    
}


/*
 * LEDTurnOn:
 * Function: Turn on the LED of MSR and ICC.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
void CDetectCard::LEDTurnOn()
{
    CTOS_LEDSet(d_LED_MSR, TRUE);
    CTOS_LEDSet(d_LED_ICC, TRUE);
}

/*
 * LEDTurnOff:
 * Function: Turn off the LED of MSR and ICC.
 * 
 * @param
 * None
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
void CDetectCard::LEDTurnOff()
{
//    CTOS_LEDSet(d_LED_MSR, FALSE);
//    CTOS_LEDSet(d_LED_ICC, FALSE);
}


/*
 * LEDFlashingTimerSet:
 * Function: Set the intervals of LED flashing.
 * 
 * @param
 * IN usLEDFlashIntervals:the intervals needed to set
 * 
 * @return
 * None
 * 
 * @Author: Gray 2023-6-12
 */
void CDetectCard::LEDFlashingTimerSet(USHORT usLEDFlashIntervals, BOOL &bIsLEDOn)
{
    static ULL ullStartTime = APGetSysTime();

    if(APGetSysTime() > ullStartTime + usLEDFlashIntervals)
    {
        if(!bIsLEDOn)
        {
            LEDTurnOn();
            bIsLEDOn = TRUE;
        } 
        else
        {
            LEDTurnOff();
            bIsLEDOn = FALSE;
        }
        ullStartTime = APGetSysTime();
    }
}

/*
 * DetectEMVCard:
 * Function: Detect whether card is inserted.
 * 
 * @param
 * None
 * 
 * @return
 * TRUE:The card is inserted.
 * FALSE:No card is inserted.
 * 
 * @Author: Gray 2023-6-12
 */
BOOL CDetectCard::DetectEMVCard()
{
    BYTE byStatus = 0;
    USHORT usRet = 0;

    usRet = CTOS_SCStatus(d_SC_USER, &byStatus);
    if ((usRet == d_OK) && (byStatus & d_MK_SC_PRESENT)) 
    {
        return TRUE;
    }

    return FALSE;
}



/*
 * DetectCardProc:
 * Function: Detect whether any card is inserted, swiped or tapped successfully.
 * 
 * @param
 * None
 * 
 * @return
 * d_DETECTCARD_MSR:The card is swiped successfully.
 * d_DETECTCARD_EMV:The card is inserted successfully.
 * d_DETECTCARD_EMVCL:The card is tapped successfully.
 * 
 * @Author: Gray 2023-6-12
 */
USHORT CDetectCard::DetectCardProc(BOOL &bIsLEDTurnOn)
{ 
    DEBUG_ENTRY();
    USHORT usRet = 0;
    DWORD dwWakeupEvent = 0;
    USHORT usCardType = d_DETECTCARD_NOCARD;
    CByteStream cTk1Buf;
    CByteStream cTk2Buf;
    CByteStream cTk3Buf;

    cTk1Buf.SetSize(d_BUFF_SIZE);
    cTk2Buf.SetSize(d_BUFF_SIZE);
    cTk3Buf.SetSize(d_BUFF_SIZE);
    USHORT usTk1Len = cTk1Buf.GetLength();
    USHORT usTk2Len = cTk2Buf.GetLength();
    USHORT usTk3Len = cTk3Buf.GetLength();
    //Clear the data in MSRReader
    CTOS_MSRRead(cTk1Buf.GetBuffer(), &usTk1Len, cTk2Buf.GetBuffer(), &usTk2Len, cTk3Buf.GetBuffer(), &usTk3Len);
    //Set intervals of slide show, pictures change every second
//    g_cUI.SlideShow(1000, g_cMDB.m_bIsReaderEnable);
    //Set LED flashing intervals
    //LEDFlashingTimerSet(300, bIsLEDTurnOn);
    //Detect MSR
//    usRet = CTOS_SystemWait(WAIT_TIME_OUT, d_EVENT_MSR, &dwWakeupEvent);
//    if(usRet == d_OK)
//    {
//        LEDTurnOff();
//        usCardType = d_DETECTCARD_MSR;
//    }
    if(0);
    //Detect EMV
    else if(DetectEMVCard())
    {
        LEDTurnOff();
        usCardType = d_DETECTCARD_EMV;
    }

    // Detect EMVCL
    else if (EMVCL_DetectCard() == d_EMVCL_NO_ERROR)
    {
        LEDTurnOff();
        usCardType = d_DETECTCARD_EMVCL;
    }

    return DEBUG_EXIT(usCardType);
    return usCardType;
}



