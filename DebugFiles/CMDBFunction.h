

/* 
 * File:   MDBFunction.h
 * Author: Gray Hu
 *
 * Created on 2023年6月16日, 上午11:46
 */

#ifndef MDBFUNCTION_H
#define MDBFUNCTION_H

#include <ctosapi.h>
#include "../PublicFun.h"

#include "ErrorCode.h"
#include "StdafxHead.h"
#include "CUI.h"
#include "../FunBase.h"


//MDB Config
#define d_MDBCONFIG_LEVEL               0x01
#define d_MDBCONFIG_COUNTRYCODE         0x02
#define d_MDBCONFIG_SCAREFACTOR         0x03
#define d_MDBCONFIG_DECIMALPLACES       0x04
#define d_MDBCONFIG_MANUFACTURERCODE    0x05
#define d_MDBCONFIG_SOFTVER             0x06
#define d_MDBCONFIG_RSPTIME             0x07
#define d_MDBCONFIG_MISCELLANEOUS       0x08
//MDB Config Set Err
#define d_MDBSETCONFIG_ERR              0x0001
#define VENDREQUEST_TIMEOUT             20000
#define MDBENABLE_TIMEOUT                 100
#define MDBVEND_RESULT_TIMEOUT           3000

#define VMCSTATUS_READER_ENABLE          0x0000
#define VMCSTATUS_READER_DISABLE         0x0001
#define VMCSTATUS_READER_UNKNOW          0x0002

#define SELECT_TIME_OUT                  0x0001
#define VMC_VEND_FAIL                    0x0002








extern USHORT g_usAmount;
extern CUI g_cUI;
extern CFunBase g_cFunBase;


class CMDBFunction
{
public:
    CMDBFunction();
    ~CMDBFunction();
    USHORT MDBSetConfig(BYTE byMDBConfigTag, BYTE *pbyValue, BYTE byLen);
    USHORT MDBInit();
    USHORT MDBProcess();
    BOOL IsReaderDisable();
    BOOL IsReadEnable();
    void MDBResponseSend(BYTE byRspCmd, void* pValue = NULL);
    void CheckMDBResponse();
    USHORT MDBTestCMD();
    
public:
    //CTOS_MDBConfig m_stMDBConfig;
    BOOL m_bIsReaderEnable;
    BOOL m_bMDBInit;
    
private:
    void MDBVendDenied();
    BOOL MDBVendApprove();
    BOOL WaitForVendRequest();
    BOOL IsVMCCancel();
};

#endif /* MDBFUNCTION_H */

