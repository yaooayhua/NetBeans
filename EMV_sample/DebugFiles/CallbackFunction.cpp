
/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: CallbackFunction.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: Callback functions for EMV and EMVCL.
 */
#include "CallbackFunction.h"

CFunBase g_cFunBase;

/*
 * OnTxnDataGet:
 * Function: Provide the transaction data
 * 
 * @param
 *      OUT EMV_TXNDATA *pstTxnData: Data structure for transaction
 * 
 * @return
 *      d_EMVAPLIB_OK: Success
 *
 * @Author: Gray 2023-6-12
 */
USHORT OnTxnDataGet(OUT EMV_TXNDATA *pstTxnData)
{
    DEBUG_ENTRY();
    memset(pstTxnData, 0x00, sizeof(EMV_TXNDATA));
    DEBUG_INFO(DEBUGINFO_NORMAL, "Enter OnTxnDataGet");
    pstTxnData->Version = 1;
    pstTxnData->ulAmount = 1;

    return d_OK;
}

/*
 * OnAppList:
 * Function: Provide Application Labels for the application to show on the 
             screen to let user do the selection
 * 
 * @param
 *      [IN] byppNum: Number of the application labels.
 *      [IN] szaAppLabel: Array of the application labels.
 *      [OUT] pbyppSelectedIndex: Output selected application index, range of value is 0 to AppNum-1.
 * @return
 *      d_EMVAPLIB_OK: Success
 *      Others
 *
 * @Author: Gray 2023-6-12
 */
USHORT OnAppList(IN BYTE byppNum, IN CHAR szaAppLabel[][d_LABEL_STR_SIZE+1], OUT BYTE *pbyppSelectedIndex)
{
    DEBUG_ENTRY();
    memset(pbyppSelectedIndex, 0, sizeof(pbyppSelectedIndex));
    return d_EMVAPLIB_OK;
    
}

/*
 * OnAppSelectedConfirm:
 * Function:  Let user do the confirmation
 * 
 * @param
 *      [IN] bIsRequiredbyCard: Indicate if the confirmation action is required by card
 *      [IN] pbyLabel: Confirmed application label.
 *      [IN] byLabelLen: Length of the application label
 * @return
 *      d_EMVAPLIB_OK: Success
 *      Others
 *
 * @Author: Gray 2023-6-12
 */
USHORT OnAppSelectedConfirm(IN BOOL bIsRequiredbyCard, IN BYTE *pbyLabel, IN BYTE byLabelLen)
{
    DEBUG_ENTRY();

    // Clear the LCD display
    CTOS_LCDTClearDisplay();

    // Display the application label on the screen
    CTOS_LCDTPrintXY(1, 1, (UCHAR *)"Confirm Application:");
    CTOS_LCDTPrintXY(1, 2, pbyLabel);

    // Prompt user for confirmation
    CTOS_LCDTPrintXY(1, 4, (UCHAR *)"Press ENTER to confirm");
    CTOS_LCDTPrintXY(1, 5, (UCHAR *)"or CANCEL to reject");

    BYTE key;
    while (1)
    {
        CTOS_KBDGet(&key);
        if (key == d_KBD_ENTER)
        {
            return DEBUG_EXIT(d_EMVAPLIB_OK);
        }
        else if (key == d_KBD_CANCEL)
        {
            return DEBUG_EXIT(d_EMVAPLIB_ERR_USER_CANCEL);
        }
    }
}

/*
 * OnGetPINNotify:
 * Function:  This event function will be triggered when the card requires the user to enter the online or offline PIN
 * 
 * @param
 *      [IN] byPINType: Online or Offline PIN
 *      [IN] usRemainingCounter: Remaining PIN try counter if PIN type is offline PIN.
 *      [OUT] pbIsUseDefaultGetPINFunc: Indicate the EMV Kernel if it used internal PINPad for user input PIN
 *      [OUT] pstPara: Default GetPIN Parameter structure
 * @return
 *      None
 *
 * @Author: Gray 2023-6-12
 */
void OnGetPINNotify(IN BYTE byPINType, IN USHORT usRemainingCounter, OUT BOOL* pbIsUseDefaultGetPINFunc, OUT DEFAULT_GETPIN_FUNC_PARA *pstPara)
{  
    
    memset(pbIsUseDefaultGetPINFunc, 0, sizeof(pbIsUseDefaultGetPINFunc));

    memset(pstPara, 0x00, sizeof(DEFAULT_GETPIN_FUNC_PARA));
    pstPara->usLineLeft_X = 1;
    pstPara->usLineRight_X = 15;
    pstPara->bPINDigitMaxLength = 8;
    pstPara->bPINDigitMinLength = 4;
    pstPara->usLinePosition_Y = 2;
    pstPara->ulTimeout = 0;

    if (byPINType == d_NOTIFY_OFFLINE_PIN)
    {
      pstPara->IsReverseLine = TRUE;
      pstPara->IsRightToLeft = TRUE;

      //CTOS_LCDTPrintXY(1, 2, (BYTE *)"Enter Offline PIN:");
      DEBUG_INFO(DEBUGINFO_NORMAL, "Enter Offline PIN:");
    }
    else
    {
      //pPara->IsReverseLine = TRUE;
      pstPara->ONLINEPIN_PARA.CipherKeyIndex = d_ONLINE_KEYINDEX;
      pstPara->ONLINEPIN_PARA.CipherKeySet = d_ONLINE_KEYSET;
      pstPara->ONLINEPIN_PARA.bPANLen = 16;
      memset(pstPara->ONLINEPIN_PARA.baPAN, 0x30, 16);

      //CTOS_LCDTPrintXY(1, 2, "Enter Online PIN:");
      DEBUG_INFO(DEBUGINFO_NORMAL, "Enter Online PIN:");
    }
}

/*
 * OnTxnOnline:
 * Function:  This event function will be triggered when the transaction is going online. 
              The application shall connect to the host, sending the transaction, and then 
              receiving the response data.
 * 
 * @param
 *      [IN] pstOnlinePINData: Online PIN data structure
 *      [OUT] pstOnlineResponseData: Online response data structure
 *
 * @return
 *      None
 *
 * @Author: Gray 2023-6-12
 */
void OnTxnOnline(IN ONLINE_PIN_DATA *pstOnlinePINData, OUT EMV_ONLINE_RESPONSE_DATA* pstOnlineResponseData)
{
    USHORT usLen = 0;
    CByteStream cBuff;
    
    cBuff.SetSize(128);
    if(pstOnlinePINData == NULL)
    {
        return;
    }
    
    if(pstOnlinePINData->isOnlinePINRequired)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "Need Online Pin");
    }
    else
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "isOnlinePINRequired:%X", pstOnlinePINData->isOnlinePINRequired);
        DEBUG_INFO(DEBUGINFO_NORMAL, "Do not need Online Pin");
    }
    DEBUG_INFO(DEBUGINFO_NORMAL, "PIN length:%d", pstOnlinePINData->bPINLen);
    g_cFunBase.Hex2Str(cBuff.GetBuffer(), pstOnlinePINData->pPIN, pstOnlinePINData->bPINLen);
    DEBUG_INFO(DEBUGINFO_NORMAL, "OnTxnOnline outgoing PINBlock:%s", cBuff.GetBuffer());
    
    
    memset(pstOnlineResponseData, 0x00, sizeof(EMV_ONLINE_RESPONSE_DATA));
    pstOnlineResponseData->bAction = d_ONLINE_ACTION_APPROVAL;
    
    memcpy(byAuthorizationCode, "00", 2);
    
    pstOnlineResponseData->pAuthorizationCode = byAuthorizationCode;
    pstOnlineResponseData->pIssuerAuthenticationData = byIssuerAuthenticationData;
    pstOnlineResponseData->pIssuerScript = byIssuerScript;
    
    g_cUI.ShowTxnUI(UI_TXN_BG, TRUE);
    g_cUI.ShowTxnUI(UI_TXN_PROCESSING_CT, FALSE);
    CTOS_Delay(4000);

}

/*
 * OnOfflinePINVerifyResult:
 * Function:  Get the results of Offline PIN verification from EMV kernel.
 * 
 * @param
 *      [IN] usResult: Result for entering Offline PIN
 *
 * @return
 *      None
 *
 * @Author: Gray 2023-6-12
 */
void OnOfflinePINVerifyResult(IN USHORT usResult)
{
    
    if (usResult == d_PIN_RESULT_OK) 
    {
                //"PIN Verify OK"
        DEBUG_INFO(DEBUGINFO_NORMAL, "PIN Verify OK");
    }
     else if (usResult == d_PIN_RESULT_FAIL) 
     {
                //"!PIN Wrong!"
        DEBUG_INFO(DEBUGINFO_NORMAL, "PIN Wrong!");
    } 
    else if (usResult == d_PIN_RESULT_BLOCKED || usResult == d_PIN_RESULT_FAILBLOCKED) 
    {
                //"!PIN Blocked!"
        DEBUG_INFO(DEBUGINFO_NORMAL, "PIN Blocked!");
    }
    else
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "PIN Verify Result:%04X", usResult);
    }
    
}

/*
 * OnOnlinePINBlockGet:
 * Function:  This function will be triggered only when the card requires online PIN and 
              the argument IsInternalPINPad returned by OnGetPINNotify is set to FALSE.
 * 
 * @param
 *      [OUT] pstOnlinePINData: Online PIN Data structure
 *
 * @return
 *      d_EMVAPLIB_OK: Success
 *      d_EMVAPLIB_ERR_PIN_BY_PASS: PIN by pass
 *      d_EMVAPLIB_ERR_CRITICAL_ERROR: Critical error
 *
 * @Author: Gray 2023-6-12
 */
USHORT OnOnlinePINBlockGet(OUT ONLINE_PIN_DATA *pstOnlinePINData)
{
    CTOS_KMS2PINGET_PARA stKMS2PinGetPara;
    USHORT usRet = 0;
    CByteStream cPINBlock;
    CByteStream cBuff;
    
    cPINBlock.SetSize(16);
    cBuff.SetSize(128);
    usRet = CTOS_LCDGShowImage(0, 0, (BYTE *)"./Image/Image/UI_PINPad.jpg");
    memset(&stKMS2PinGetPara, 0x00, sizeof(CTOS_KMS2PINGET_PARA));
    stKMS2PinGetPara.Version = 0x01;
    stKMS2PinGetPara.PIN_Info.BlockType = KMS2_PINBLOCKTYPE_ANSI_X9_8_ISO_0;
    stKMS2PinGetPara.PIN_Info.PINDigitMinLength = 4;
    stKMS2PinGetPara.PIN_Info.PINDigitMaxLength = 12;
    stKMS2PinGetPara.Protection.CipherKeySet = d_ONLINE_KEYSET;
    stKMS2PinGetPara.Protection.CipherKeyIndex = d_ONLINE_KEYINDEX;
    stKMS2PinGetPara.Protection.CipherMethod = KMS2_PINCIPHERMETHOD_ECB;
    stKMS2PinGetPara.Protection.SK_Length = 0;
    stKMS2PinGetPara.AdditionalData.InLength = 16;
    stKMS2PinGetPara.AdditionalData.pInData = cBuff.GetBuffer();
    stKMS2PinGetPara.PINOutput.EncryptedBlockLength = 8;
    stKMS2PinGetPara.PINOutput.pEncryptedBlock = cPINBlock.GetBuffer();
    stKMS2PinGetPara.Control.Timeout = 0;
    stKMS2PinGetPara.Control.AsteriskPositionX = 1;
    stKMS2PinGetPara.Control.AsteriskPositionY = 4;
    stKMS2PinGetPara.Control.NULLPIN = FALSE;
    stKMS2PinGetPara.Control.piTestCancel = NULL;
    
    usRet = CTOS_KMS2PINGet(&stKMS2PinGetPara);
    DEBUG_INFO(DEBUGINFO_NORMAL, "CTOS_KMS2PINGet return value:%04X", usRet);
    if(usRet == d_KMS2_GET_PIN_ABORT)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "return critical error");
        return d_EMVAPLIB_ERR_CRITICAL_MISTAKES ;
    }
    memset(pstOnlinePINData, 0x00, sizeof(ONLINE_PIN_DATA));
    pstOnlinePINData->bPINLen = stKMS2PinGetPara.PINOutput.EncryptedBlockLength;
    
    g_cFunBase.Hex2Str(cBuff.GetBuffer(), cPINBlock.GetBuffer(), stKMS2PinGetPara.PINOutput.EncryptedBlockLength);
    DEBUG_INFO(DEBUGINFO_NORMAL, "OnOnlinePINBlockGet incoming PINBlock:%s", cBuff.GetBuffer());
    //memcpy(pin_block, "\xB5\x1E\xC3\xBE\xB7\x24\x37\x13", 8);
    pstOnlinePINData->pPIN = cPINBlock.GetBuffer();
    
    return d_OK;
    //return d_EMVAPLIB_ERR_PIN_BY_PASS;
}


/*
 * OnOfflinePINBlockGet:
 * Function:  This function is required only if the external pin is used and the terminal is 
              required to support offline PIN.
 * 
 * @param
 *      None
 *
 * @return
 *      d_EMVAPLIB_OK: Success
 *      d_EMVAPLIB_ERR_PIN_BY_PASS: PIN by pass
 *      d_EMVAPLIB_ERR_CRITICAL_ERROR: Critical error
 *      d_EMVAPLIB_ERR_ENTER_KMS_OFFLINEPIN
 *
 * @Author: Gray 2023-6-12
 */
USHORT OnOfflinePINBlockGet(void)
{
    
    CTOS_KMS2PINGET_PARA stKMS2PinGetPara;
    CTOS_KMS2DATAENCRYPT_PARA_VERSION_2 stDataEncPara;
    USHORT usRet = 0;
    CByteStream cPINBlock;
    USHORT usPINBlockLen = 0;
    CByteStream cBuff;
  
    cPINBlock.SetSize(16);
    cBuff.SetSize(128);
    memset(&stKMS2PinGetPara, 0x00, sizeof(CTOS_KMS2PINGET_PARA));
    stKMS2PinGetPara.Version = 0x01;
    stKMS2PinGetPara.PIN_Info.BlockType = KMS2_PINBLOCKTYPE_ANSI_X9_8_ISO_0;
    stKMS2PinGetPara.PIN_Info.PINDigitMinLength = 4;
    stKMS2PinGetPara.PIN_Info.PINDigitMaxLength = 12;
    stKMS2PinGetPara.Protection.CipherKeySet = d_ONLINE_KEYSET;
    stKMS2PinGetPara.Protection.CipherKeyIndex = d_ONLINE_KEYINDEX;
    stKMS2PinGetPara.Protection.CipherMethod = KMS2_PINCIPHERMETHOD_ECB;
    stKMS2PinGetPara.Protection.SK_Length = 0;
    stKMS2PinGetPara.AdditionalData.InLength = 16;
    stKMS2PinGetPara.AdditionalData.pInData = cBuff.GetBuffer();
    stKMS2PinGetPara.PINOutput.EncryptedBlockLength = 8;
    stKMS2PinGetPara.PINOutput.pEncryptedBlock = cPINBlock.GetBuffer();
    stKMS2PinGetPara.Control.Timeout = 0;
    stKMS2PinGetPara.Control.AsteriskPositionX = 1;
    stKMS2PinGetPara.Control.AsteriskPositionY = 2;
    stKMS2PinGetPara.Control.NULLPIN = FALSE;
    stKMS2PinGetPara.Control.piTestCancel = NULL;
    stKMS2PinGetPara.DUKPT_PARA.IsUseCurrentKey = TRUE;
    
    
    CTOS_LCDTClearDisplay();
    usRet = CTOS_KMS2PINGet(&stKMS2PinGetPara);
    DEBUG_INFO(DEBUGINFO_NORMAL, "CTOS_KMS2PINGet return value:%04X", usRet);
    if(usRet == d_KMS2_GET_PIN_ABORT)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "return critical error");
        return d_EMVAPLIB_ERR_CRITICAL_MISTAKES ;
    }
     
    memset(&stDataEncPara, 0, sizeof(CTOS_KMS2DATAENCRYPT_PARA_VERSION_2));
    stDataEncPara.Version = 0x02;
    stDataEncPara.Protection.CipherKeyIndex = d_OFFLINE_KEYINDEX;
    stDataEncPara.Protection.CipherKeySet = d_ONLINE_KEYSET;
    stDataEncPara.Protection.CipherMethod = KMS2_DATAENCRYPTCIPHERMETHOD_EXTPIN_ECB;
    stDataEncPara.Protection.SK_Length = 0;
   
    usPINBlockLen = stKMS2PinGetPara.PINOutput.EncryptedBlockLength;
    stDataEncPara.Input.pData = cPINBlock.GetBuffer();
    stDataEncPara.Input.Length = usPINBlockLen;
    
    
    g_cFunBase.Hex2Str(cBuff.GetBuffer(), cPINBlock.GetBuffer(), cPINBlock.GetLength());
    DEBUG_INFO(DEBUGINFO_NORMAL, "PINBlock:%s", cBuff.GetBuffer());
    
    usRet = CTOS_KMS2DataEncrypt((CTOS_KMS2DATAENCRYPT_PARA *)&stDataEncPara);
    if (usRet != d_OK)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "CTOS_KMS2DataEncrypt Fail:%04X", usRet);
    }
    //while(1);
    return d_OK;
}


/*
 * OnTxnResult:
 * Function:  Report the application the transaction result.
 * 
 * @param
 *      [IN] byResult: Transaction Result.
 *      [IN] bIsSignatureRequired: Signature required flag.
 *
 * @return
 *      None
 *
 * @Author: Gray 2023-6-12
 */
void OnTxnResult(IN BYTE byResult, IN BOOL bIsSignatureRequired)
{
    DEBUG_INFO(DEBUGINFO_NORMAL, "OnTxnResult:%02X", byResult);
    switch(byResult)
    {
      case d_TXN_RESULT_APPROVAL:
        DEBUG_INFO(DEBUGINFO_NORMAL, "OnTxnResult:APPROVE");
        //MDBVendApprove();
        break;
      case d_TXN_RESULT_DECLINE:
        DEBUG_INFO(DEBUGINFO_NORMAL, "OnTxnResult:DECLINE");
        //MDBVendDenied();
        break;
    }
}

/*
 * OnTotalAmountGet:
 * Function:  Get the total transaction amount of the PAN in the same batch for the checking of Floor Limits.
 * 
 * @param
 *      [IN] pbyPAN: Application Primary Account Number.
 *      [IN] byPANLen: Length of the Application Primary Account Number.
 *      [OUT] pulAmount: Total transaction amount.
 *
 * @return
 *      None
 *
 * @Author: Gray 2023-6-12
 */
void OnTotalAmountGet(IN BYTE *pbyPAN, IN BYTE byPANLen, OUT ULONG *pulAmount)
{

}

/*
 * OnCancelTransaction:
 * Function:  Implement a function for cancel transaction.
 * 
 * @param
 *      None
 *
 * @return
 *      TRUE:Transaction canceled
 *      FALSE:Transaction not cancel
 *
 * @Author: Gray 2023-6-12
 */
BOOL OnCancelTransaction(void)
{
    DEBUG_INFO(DEBUGINFO_NORMAL, "Transaction Cancel");
    return FALSE;
}

/*
 * OnShowMessage:
 * Function:  Implement a function to show messages during transaction.
 * 
 * @param
 *      IN BYTE byKernel: Indicates which kernel to request this message to display
 *      IN EMVCL_USER_INTERFACE_REQ_DATA *pstUserInterfaceRequestData:the information from kernel to inform customer about the progress of transaction.
 * 
 * @return
 *      None
 *
 * @Author: Gray 2023-6-12
 */
void OnShowMessage(BYTE byKernel, EMVCL_USER_INTERFACE_REQ_DATA *pstUserInterfaceRequestData)
{
    
}

/*
 * ON_EVENT_EMVCL_LED_SHOW:
 * Function:  Turn on/off the LED of EMVCL
 * 
 * @param
 *      IN BYTE byLedIndex: Indicates which LED to set
 *      IN BYTE byOnOff:Indicates the status of LED
 * 
 * @return
 *      None
 *
 * @Author: Gray 2023-6-12
 */
ULONG ON_EVENT_EMVCL_LED_SHOW(BYTE byLedIndex, BYTE byOnOff)
{
    //DEBUG_INFO(DEBUGINFO_NORMAL, "EMVCL LED Show");
    return TRUE;    
}

/*
 * OnEvent_EMVCL_Speaker:
 * Function:  Turn on/off the speaker of EMVCL
 * 
 * @param
 *      IN BYTE byLedIndex: Indicates which LED to set
 *      IN BYTE byOnOff:Indicates the status of LED
 * 
 * @return
 *      None
 *
 * @Author: Gray 2023-6-12
 */
ULONG OnEvent_EMVCL_Speaker(unsigned short usTone)
{
    return 0;
}