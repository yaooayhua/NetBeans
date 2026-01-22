/*=========================================*
*             I N C L U D E S             *
*=========================================*/
#include <string.h>
#include <stdio.h>
#include <ctosapi.h>
#include <stdlib.h>
#include <stdarg.h>

/*==========================================*
 *            D E F I N E S                 *
 *==========================================*/
#define d_BUFF_SIZE   128   //Buffer Size

/* ==========================================================================
 *
 * FUNCTION NAME: main
 *
 * DESCRIPTION:   function main is responsible for all the tasks listed in the
 *                introduction to this demo.
 *
 * RETURN:        none.
 *
 * NOTES:         none.
 *
 * ========================================================================== */
int main(int argc, char *argv[])
{
  //Declare Local Variable //
  BYTE key;
  BYTE bStatus;
  BYTE baATR[d_BUFF_SIZE], bATRLen, CardType;
  BYTE baSAPDU[d_BUFF_SIZE],baRAPDU[d_BUFF_SIZE];
  USHORT bSLen,bRLen;
  
  //sysheap_setup ( 256 * 1024 ); // initial newlib and create 256K heap

  // TODO: Add your program here //  
  CTOS_LCDTSelectFontSize(0x101E);
  CTOS_LCDTClearDisplay ();
  
  CTOS_LCDTSetReverse(TRUE);
  CTOS_LCDTPrintXY(1,1,"Smart Card");
  CTOS_LCDTSetReverse(FALSE);
  
  CTOS_LCDTPrintXY(1,2,"Plz Ins Card");
  
  do{
    CTOS_KBDHit(&key);
    if (key == d_KBD_CANCEL) return;
    //Check the ICC status //
    CTOS_SCStatus(d_SC_USER,&bStatus);
  }while(!(bStatus & d_MK_SC_PRESENT)); //Break until the ICC Card is inserted //
  
  bATRLen = sizeof(baATR);
  CTOS_LCDTPrintXY(1,3,"Reset EMV..");
  //Power on the ICC and retrun the ATR contents metting the EMV2000 specification //
  if (CTOS_SCResetEMV(d_SC_USER, d_SC_5V, baATR, &bATRLen, &CardType) == d_OK) CTOS_LCDTPrintXY(13,3,"OK");
  else CTOS_LCDTPrintXY(13,3,"Fail");
  
  CTOS_Delay(1000);
  bATRLen = sizeof(baATR);
  CTOS_LCDTPrintXY(1,4,"Reset ISO..");
  //Power on the ICC and retrun the ATR content metting the ISO-7816 specification //
  if (CTOS_SCResetISO(d_SC_USER, d_SC_5V, baATR, &bATRLen, &CardType) == d_OK) CTOS_LCDTPrintXY(13,4,"OK");
  else CTOS_LCDTPrintXY(13,4,"Fail");
  
  CTOS_LCDTPrintXY(1,5,"Send APDU..");
  
  //APDU Data
  baSAPDU[0]=0x00; //CLA
  baSAPDU[1]=0xB2; //INS
  baSAPDU[2]=0x01; //P1
  baSAPDU[3]=0x0C; //P2
  baSAPDU[4]=0x00; //Le
  bSLen = 5;
  bRLen = sizeof(baRAPDU);
  //Send out an APDU command and get the response from ICC //
  if (CTOS_SCSendAPDU(d_SC_USER, baSAPDU, bSLen, baRAPDU, &bRLen) == d_OK) CTOS_LCDTPrintXY(13,5,"OK");
  else CTOS_LCDTPrintXY(13,5,"Fail");
  
  //Turn off the power of ICC //
  if (CTOS_SCPowerOff(d_SC_USER) == d_OK)  CTOS_LCDTPrintXY(1,6,"Power off OK");
  else CTOS_LCDTPrintXY(1,6,"Power off Fail");
  
  CTOS_LCDTPrintXY(1,7,"Pls Take ICC Out");
  do{
    CTOS_SCStatus(d_SC_USER,&bStatus);
  }while(bStatus & d_MK_SC_PRESENT); //Break until the ICC Card does not exist //
    
  
  exit(0);
}
