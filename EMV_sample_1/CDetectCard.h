/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CDetectCard.h
 * Author: Gray Hu
 */

#ifndef DETECTCARDFUNCTION_H
#define DETECTCARDFUNCTION_H

#include <ctosapi.h>
#include "CTxnProcess.h"
#include <ctos_clapi.h>
#include "../PublicFun.h"

#define d_DETECTCARD_NOCARD 0x0000
#define d_DETECTCARD_MSR    0x0001
#define d_DETECTCARD_EMV    0x0002
#define d_DETECTCARD_EMVCL    0x0003
#define d_DETECTCARD_READERDISABLE  0x0004
#define d_DETECTCARD_VMCCANCEL      0x0006
#define WAIT_TIME_OUT   20
#define d_BUFF_SIZE 128

#define d_LED_MSR					0x80
#define d_LED_ICC					0x81

class CDetectCard
{
public:
    CDetectCard();
    ~CDetectCard();
    void LEDTurnOn();
    void LEDTurnOff();
    BOOL SwipeCard();
    void LEDFlashingTimerSet(USHORT usLEDFlashIntervals, BOOL &bIsLEDOn);
    BOOL DetectEMVCard();
    USHORT DetectCardProc(BOOL &bIsLEDTurnOn);
private:
    
};




#endif /* DETECTCARDFUNCTION_H */

