/************************************************************************
* FILE NAME:    WifiTest----private
* MODULE NAME:  Wifi
* PROGRAMMER:
* DESCRIPTION: Test Wifi Functions
* REVISION:     01.00
************************************************************************/

/*==========================================================================*
*                                 I N C L U D E S                           *
*==========================================================================*/
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
/** These two files are necessary for calling CTOS API **/
#include <ctosapi.h>
/** Uncomment this line if you want to show debug information in the simulator
#include <debugprint.h>
**/
/*==========================================================================*
*                                 D E F I N E S                             *
*==========================================================================*/
#define d_BUFF_SIZE 128 // Buff Size
#define d_JIM1511_password 12345678    //wifi password

typedef struct          //wifi info
{
BYTE Address[32];
BYTE ESSID[36];
BYTE Mode[64];
BYTE Freq[64];
BYTE Quality[16];
BYTE SignalLv[16];
BYTE NoiseLv[16];
BYTE EncryptionKey[8];
//-----------------------------
BYTE Type_1[8];
BYTE GroupCipher_1[8];
BYTE PairwiseCiphers_1[8];
BYTE Authentication_1[8];
//-----------------------------
BYTE Type_2[8];
BYTE GroupCipher_2[8];
BYTE PairwiseCiphers_2[8];
BYTE Authentication_2[8];
}CTOS_stWifiInfo;

/*========================================*
* GLOBAL VARIABLES *
*========================================*/
BOOL wifi_status_flag;
USHORT ret; //return Value
/*==========================================================================*
*                 F U N C T I O N   D E C L A R A T I O N S                 *
*==========================================================================*/
void show_screen(int tag);

/*==============================================================*
* FUNCTION NAME: main
* DESCRIPTION: Main demonstration function for Wifi
* RETURN: none
* NOTES: none
*==============================================================*/
int main(int argc,char *argv[])
{
	BYTE key;
        
	// TODO: Add your program here //
        ret = CTOS_WifiClose(void);
        if(ret != d_ok)
        {
            wifi_status_flag = 0;
            CTOS_LCDTPrintXY(1, 8, "Wifi init ok");
        }
	show_screen(0);
            
        CTOS_KBDGet(&key);
	
	exit(0);
}

/*==============================================================*
* FUNCTION NAME: show_screen
* DESCRIPTION: show different screens
* RETURN: void
* NOTES: 
*==============================================================*/
void show_screen(int tag)
{
    //      clear LCD Display     //
    CTOS_LCDTClearDisplay();
    
    switch(tag)
    {
        case 0:
            CTOS_LCDTSetReverse(TRUE);      //The reverse enable//
            CTOS_LCDTPrintXY(1, 1, "Wifi Test");    //Display a string in the 1 line//
            CTOS_LCDTSetReverse(FALSE);     //The Reverse diaable//
            CTOS_LCDTPrintXY(1, 2, "1.WiFi Swift");      //Display a string in the 2 line//
            CTOS_LCDTPrintXY(1, 3, "2.WiFi Scan");
            CTOS_LCDTPrintXY(1, 4, "3.WiFi Ping Test");
            CTOS_LCDTPrintXY(1, 5, "4.Exit");
            break;
        case 1:
            CTOS_LCDTSetReverse(TRUE);      //The reverse enable//
            CTOS_LCDTPrintXY(1, 1, "Wifi Swift");    //Display a string in the 1 line//
            CTOS_LCDTSetReverse(FALSE);     //The Reverse diaable//
            if(wifi_status_flag)
            {
                CTOS_LCDTSetReverse(TRUE); 
                CTOS_LCDTPrintXY(1, 2, "open");
                CTOS_LCDTSetReverse(FALSE); 
                CTOS_LCDTPrintXY(1, 2, "close");
            }
            else
            {
                CTOS_LCDTPrintXY(1, 2, "open");
                CTOS_LCDTSetReverse(TRUE); 
                CTOS_LCDTPrintXY(1, 2, "close");
                CTOS_LCDTSetReverse(FALSE); 
            }
            
            
            
    }
}


