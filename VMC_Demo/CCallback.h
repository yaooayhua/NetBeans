/*
 * File:   CCallback.h
 * Author: Tinker
 *
 * Created on 2019/7/29, 2:18
 */

#ifndef CCALLBACK_H
#define CCALLBACK_H

#define DEFAULT_KEY_ID "019999010001";

     void OnEMVConfigActive(INOUT BYTE *pbyActiveIndex);
     void OnDisplayShow(IN char *pszStrMsg);
     WORD OnTxnDataGet(OUT EMV_TXNDATA *pTxnData);
     void OnErrorMsg(IN char *pszStrMsg);
     WORD OnAppList(IN BYTE byAppNum, IN char szAppLabel[][17], OUT BYTE *pbyAppSelectedIndex);
     WORD OnAppSelectedConfirm(IN BOOL bIsRequiredbyCard, IN BYTE *pbyLabel, IN BYTE byLabelLen);
 
     BOOL OnTerminalDataGet(IN WORD wTag, INOUT WORD *pwLen, OUT BYTE *pbyValue);
     BOOL OnCAPKGet(IN BYTE *pbyRID, IN BYTE byKeyIndex, OUT BYTE *pbyModulus,
                    OUT WORD *pwModulusLen, OUT BYTE *pbyExponent, OUT WORD *pwExponentLen);
     BOOL OnCAPKRevocationCheck(IN BYTE *pbyRID, IN BYTE byCAPKIdx, IN BYTE *pbySerialNumuber);
     void OnGetPINNotify(IN BYTE byPINType, IN WORD wRemainingCounter,
                         OUT BOOL *pbIsInternalPINPad, OUT DEFAULT_GETPIN_FUNC_PARA *pGetPINFuncPara);
     WORD OnOnlinePINBlockGet(OUT ONLINE_PIN_DATA *pOnlinePINData);
     WORD OnOfflinePINBlockGet(void);
     void OnOfflinePINVerifyResult(IN WORD wResult);
     void OnTotalAmountGet(IN BYTE *pbPAN, IN BYTE byPANLen, OUT ULONG *pulAmount);
     void OnExceptionFileCheck(IN BYTE *pbyPAN, IN BYTE byPANLen, OUT BOOL *pbIsException);
     void OnTxnOnline(IN ONLINE_PIN_DATA *pOnlinePINData, OUT EMV_ONLINE_RESPONSE_DATA *pOnlineResponseData);
     void OnTxnIssuerScriptResult(IN BYTE *pbyScriptResult, IN WORD wScriptResultLen);
     void OnTxnResult(IN BYTE byResult, IN BOOL bIsSignatureRequired);
     int TestCancel(void);
     void GetPinDigital(BYTE NoDigits);
     void GetPinCancel(void);
     void GetPinBackspace(BYTE NoDigits);

#endif /* CCALLBACK_H */
