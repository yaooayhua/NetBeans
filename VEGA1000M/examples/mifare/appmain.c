/** 
**	A Template for developing new terminal application
**/

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
/** These two files are necessary for calling CTOS API **/
#include <ctosapi.h>
#include <ctos_clapi.h>

/**
 * Macro for error handling
 */
#define CHECK_SUCCESS(status)               {if ((status) != d_OK) {return status;}}
#define CHECK_SUCCESS_FCT(status, fct)      {(status) = (fct); CHECK_SUCCESS(status);}
#define CHECK_SUCCESS_FCT_POS(status, fct)  {(status) = (fct);}
#define BREAK_ON_FAILURE(status)            {if ((status) != d_OK) {break;}}
#define CHECK_FAILURE_FCT(status, fct)      {(status) = (fct); BREAK_ON_FAILURE(status);}

/**
 * Mifare Classic Configs
 */
#define EMVCO_TYPEA_TP_MS               10

#define MIFARE_BLOCK_NUMBER             1
#define MIFARE_RESTORE_BLOCK_NUMBER     2
#define MIFARE_AUTH_KEY_A               0x60
#define MIFARE_AUTH_KEY_B               0x61

/**
 * Mifare Classic Auth Keys
 */
UCHAR MIFARE_AUTH_KEY6[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

/*******************************************************************************
** Local Functions
*******************************************************************************/
static USHORT MifareValueArrayToValue(
    BYTE *pValueArray, /**< [In] 4 bytes */
    INT *pValue /**< [Out] */
    )
{
    *pValue = (INT)pValueArray[0];
    *pValue |= ((INT)pValueArray[1]) << 8;
    *pValue |= ((INT)pValueArray[2]) << 16;
    *pValue |= ((INT)pValueArray[3]) << 24;

    return d_OK;
}

static USHORT MifareValueToValueArray(
    INT iValue, /**< [In] */
    BYTE *pValueArray /**< [Out] 4 bytes */
    )
{
    pValueArray[0] = iValue & 0xFF;
    pValueArray[1] = (iValue >> 8) & 0xFF;
    pValueArray[2] = (iValue >> 16) & 0xFF;
    pValueArray[3] = (iValue >> 24) & 0xFF;

    return d_OK;
}

static USHORT MifareCreateValueBlock(
    BYTE * pValueArray, /**< [In] 4 bytes */
    BYTE baAddrData, /**< [In] */
    BYTE * pBlock /**< [Out] 16 bytes */
    )
{
    pBlock[0]  = pValueArray[0];
    pBlock[1]  = pValueArray[1];
    pBlock[2]  = pValueArray[2];
    pBlock[3]  = pValueArray[3];
    pBlock[4]  = ~pValueArray[0];
    pBlock[5]  = ~pValueArray[1];
    pBlock[6]  = ~pValueArray[2];
    pBlock[7]  = ~pValueArray[3];
    pBlock[8]  = pValueArray[0];
    pBlock[9]  = pValueArray[1];
    pBlock[10] = pValueArray[2];
    pBlock[11] = pValueArray[3];
    pBlock[12] = baAddrData;
    pBlock[13] = ~baAddrData;
    pBlock[14] = baAddrData;
    pBlock[15] = ~baAddrData;

    return d_OK;
}

static USHORT MifareCheckValueBlockFormat(
    BYTE * pBlock /**< [In] 16 bytes */
    )
{
    if ((pBlock[0] != pBlock[8]) ||
        (pBlock[1] != pBlock[9]) ||
        (pBlock[2] != pBlock[10]) ||
        (pBlock[3] != pBlock[11]) ||
        (pBlock[4] != (pBlock[0] ^ 0xFF)) ||
        (pBlock[5] != (pBlock[1] ^ 0xFF)) ||
        (pBlock[6] != (pBlock[2] ^ 0xFF)) ||
        (pBlock[7] != (pBlock[3] ^ 0xFF)) ||
        (pBlock[12] != pBlock[14]) ||
        (pBlock[13] != pBlock[15]) ||
        (pBlock[12] != (pBlock[13]^ 0xFF)))
    {
        return d_NO;
    }
    return d_OK;
}

/*******************************************************************************
**
*******************************************************************************/
USHORT Example_MifareClassic(BYTE *baCSN, BYTE bCSNLen)
{
    USHORT usStatus;
    UCHAR baWriteBuf[16];
    UCHAR baReadBuf[16];
    BYTE baValue[4];
    INT iValue;
    INT i;

    /* Perform Authentication with Key A */
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareAUTH2Ex(MIFARE_AUTH_KEY_A, MIFARE_BLOCK_NUMBER, MIFARE_AUTH_KEY6, baCSN, bCSNLen));

    /**
     * Write and Read
     */
    /* Init written data */
    for (i = 0; i < sizeof(baWriteBuf); i++) {
        baWriteBuf[i] = i;
    }

    /* Write data to card */
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareWRITEBLOCK(MIFARE_BLOCK_NUMBER, baWriteBuf));

    /* Read data from card */
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareREADBLOCK(MIFARE_BLOCK_NUMBER, baReadBuf));

    /* Compare two data buffer contents. */
    if (memcmp(baReadBuf, baWriteBuf, sizeof(baWriteBuf)) != 0) {
        return d_NO;
    }

    /**
     * Increase and Decrease
     */
    /* Set block as "Value block" */
    CHECK_SUCCESS_FCT(usStatus, MifareValueToValueArray(0, baValue));
    CHECK_SUCCESS_FCT(usStatus, MifareCreateValueBlock(baValue, MIFARE_BLOCK_NUMBER, baWriteBuf));
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareWRITEBLOCK(MIFARE_BLOCK_NUMBER, baWriteBuf));

    /* Increase value 5 to "Value block" */
    CHECK_SUCCESS_FCT(usStatus, MifareValueToValueArray(5, baValue));
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareINCREASE(MIFARE_BLOCK_NUMBER, baValue));
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareTRANSFER(MIFARE_BLOCK_NUMBER));

    /* Decrease value 5 to "Value block" */
    CHECK_SUCCESS_FCT(usStatus, MifareValueToValueArray(5, baValue));
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareDECREASE(MIFARE_BLOCK_NUMBER, baValue));
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareTRANSFER(MIFARE_BLOCK_NUMBER));

    /* Decode "Value block" */
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareREADBLOCK(MIFARE_BLOCK_NUMBER, baReadBuf));
    CHECK_SUCCESS_FCT(usStatus, MifareCheckValueBlockFormat(baReadBuf));
    CHECK_SUCCESS_FCT(usStatus, MifareValueArrayToValue(baReadBuf, &iValue));

    /* Check result of vale is 0 */
    if (iValue != 0) {
        return d_NO;
    }

    /**
     * Restore "Value block" from another "Value block"
     */
    /* Init a value block with value 0 */
    CHECK_SUCCESS_FCT(usStatus, MifareValueToValueArray(0, baValue));
    CHECK_SUCCESS_FCT(usStatus, MifareCreateValueBlock(baValue, MIFARE_BLOCK_NUMBER, baWriteBuf));
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareWRITEBLOCK(MIFARE_BLOCK_NUMBER, baWriteBuf));

    /* Init a value block with value 5 */
    CHECK_SUCCESS_FCT(usStatus, MifareValueToValueArray(5, baValue));
    CHECK_SUCCESS_FCT(usStatus, MifareCreateValueBlock(baValue, MIFARE_RESTORE_BLOCK_NUMBER, baWriteBuf));
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareWRITEBLOCK(MIFARE_RESTORE_BLOCK_NUMBER, baWriteBuf));

    /* Restore value 0 to 5 */
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareRESTORE(MIFARE_RESTORE_BLOCK_NUMBER));
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareTRANSFER(MIFARE_BLOCK_NUMBER));

    /* Decode "Value block" */
    CHECK_SUCCESS_FCT(usStatus, CTOS_MifareREADBLOCK(MIFARE_BLOCK_NUMBER, baReadBuf));
    CHECK_SUCCESS_FCT(usStatus, MifareCheckValueBlockFormat(baReadBuf));
    CHECK_SUCCESS_FCT(usStatus, MifareValueArrayToValue(baReadBuf, &iValue));

    /* Check result of vale is 5 by Restore command */
    if (iValue != 5) {
        return d_NO;
    }

    return d_OK;
}

/** 
** The main entry of the terminal application 
**/
int main(int argc,char *argv[])
{
    USHORT usStatus;
    BYTE bKey;
    UCHAR baATQA[2];
    UCHAR bSAK;
    UCHAR baUid[10];
    UCHAR bUidLen;

    CTOS_LCDTClearDisplay();
    CTOS_LCDTPrintXY(1, 1, "Polling card...");

    /* Reset RF */
    CTOS_CLPowerOff();
    CTOS_Delay(EMVCO_TYPEA_TP_MS);
    CTOS_CLPowerOn();
    CTOS_Delay(EMVCO_TYPEA_TP_MS);

    /* Polling card */
    while (1) {
        usStatus = CTOS_CLTypeAActiveFromIdle(0, baATQA, &bSAK, baUid, &bUidLen);
        if (usStatus == d_OK) {
            break;
        }

        usStatus = CTOS_KBDHit(&bKey);
        if (usStatus == d_OK && bKey == d_KBD_CANCEL) {
            CTOS_LCDTPrintXY(1, 2, "User cancel");
            return 0;
        }
    }

    /* Perform Mifare Classic commands */
    usStatus = Example_MifareClassic(baUid, bUidLen);
    if (usStatus == d_OK) {
        CTOS_LCDTPrintXY(1, 2, "Success");
    } else {
        CTOS_LCDTPrintXY(1, 2, "Fail");
    }

    return 0;
}
