#include <fcntl.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <vector>
#include "lib_cp3.0/libMisc/StdafxHead.h"
#include "lib_cp3.0/libMisc/DbgMacro.h"
#include "lib_cp3.0/libMiscEx/JsonUtil.h"
#include "lib_cp3.0/libMiscEx/TimeUtil.h"
#include "lib_cp3.0/libMisc/deftype.h"
#include "lib_cp3.0/libMisc/ByteStream.h"
#include "lib_cp3.0/libComm/libComm.h"
#include "lib_cp3.0/libComm/CommErrorCode.h"

#include "cb631_comm.h"

static char *s_pLibVersion = (char*)"LibCB631_comm_1.0.0";


#define d_SSL_VERIFY_NONE     0
#define d_SSL_VERIFY_ONEWAY   1
#define d_SSL_VERIFY_TWOWAY   2
#define d_SSL_GATEWAY         3
#define d_INVAILID_SOCKET   -1


static int s_nSocketID = d_INVAILID_SOCKET;
static int s_nVerificationMode = d_SSL_VERIFY_NONE;
static int s_nTimeout = 10; //Second
static CHAR s_szCACertificationName[128]; //Server Cert (public key) 
static CHAR s_szCertificationName[128]; //Terminal Cert (public key)  (Sent to server)
static CHAR s_szPrivateKeyName[128]; //Terminal private key ( pair of m_szCertificationName)
static SSL_CTX *s_ctx = NULL;
static SSL *s_ssl = NULL;


static WORD TLSConnect(IN const char* pHost, IN int nPort, IN USHORT usTNR);
static WORD SocketConnect(IN const char* pHost, IN int nPort, IN USHORT usTNR);
static WORD CreateSocket(IN const char* pHost, IN int nPort, IN INT& nSocketID, IN USHORT usTNR);
static void ShowCerts(SSL * ssl);
static WORD TLSClose(void);
static ULL APGetSysTime();//ms

/*
 * CB631_COMM_GetVersion
 * Function: get lib version
 *
 * @param
 * None
 *
 * @return
 * The pointer to lib version string
 */
const char *CB631_COMM_GetVersion()
{
    return s_pLibVersion;
}


/*
 * @Function
 *  CB631_COMM_SSL_Connect:
 *     Create profile and add certificate.
 *
 * @param
 *      [pJsonDataIn] json data for creating ssl connection
 *
 * @return
 *      OK/error
 */
int CB631_COMM_SSL_Connect(IN CByteStream& cJsonDataIn)
{

    DEBUG_ENTRY();

    //close old connection
    CB631_COMM_SSL_Disconnect();

    int nRet = d_COMM_OK;
    if (cJsonDataIn.IsEmpty())
    {
        return DEBUG_RETCODE("Parameter is Empty", ERROR_COMM_PARAM_EMPTY);
    }

    CByteStream cJsonData;
    cJsonData.Write(cJsonDataIn.GetBuffer(), cJsonDataIn.GetLength());
    JsonUtil myJsonUtil;
    if (!myJsonUtil.Parse(cJsonData.PushZero()))
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "Input parameters:[%s]", cJsonData.GetBuffer());
        return DEBUG_RETCODE("Parse Parameter failed", ERROR_COMM_PARAM_WRONG_JSON);
    }

    string strIP;
    int nPort;
    string strGatewayMainIP;
    int nGatewayMainPort = 0;
    string strGatewaySupportIP;
    int nGatewaySupportPort = 0;
    int nTimeout = 0;
    int nVerificationMode = 0;
    if (!myJsonUtil.GetData((char*)d_PARAMETER_IP, strIP))
    {
        return DEBUG_RETCODE("Parse Parameter failed[No IP]", ERROR_COMM_PARAM_WRONG_JSON);
    }
    DEBUG_INFO(DEBUGINFO_NORMAL, "IP:[%s]",strIP.c_str());
    if (!myJsonUtil.GetData((char*)d_PARAMETER_PORT, nPort))
    {
        return DEBUG_RETCODE("Parse Parameter failed[No Port]", ERROR_COMM_PARAM_WRONG_JSON);
    }
    DEBUG_INFO(DEBUGINFO_NORMAL, "Port:[%d]",nPort);  
    if (!myJsonUtil.GetData((char*)d_PARAMETER_TIMEOUT, nTimeout))
    {
        return DEBUG_RETCODE("Parse Parameter failed[No Timeout]", ERROR_COMM_PARAM_WRONG_JSON);
    }
    DEBUG_INFO(DEBUGINFO_NORMAL, "Timeout:[%d]s",nTimeout);  
    if (!myJsonUtil.GetData((char*)d_PARAMETER_VERIFIMODE, nVerificationMode))
    {
        return DEBUG_RETCODE("Parse Parameter failed[No VerificationMode]", ERROR_COMM_PARAM_WRONG_JSON);
    }
    DEBUG_INFO(DEBUGINFO_NORMAL, "VerificationMode:[%d]",nVerificationMode);  
    s_nVerificationMode = nVerificationMode;
    s_nTimeout = nTimeout;

    if (d_SSL_GATEWAY == s_nVerificationMode)
    {
        if (!myJsonUtil.GetData((char*)d_PARAMETER_GATEWAY_MAIN_IP, strGatewayMainIP))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No Gateway Main IP]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        DEBUG_INFO(DEBUGINFO_NORMAL, "Gateway Main IP:[%s]",strGatewayMainIP.c_str());
        string strTemp;
        if (!myJsonUtil.GetData((char*)d_PARAMETER_GATEWAY_MAIN_PORT, strTemp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No Gateway Main Port]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        else 
        {
            nGatewayMainPort = atoi(strTemp.c_str());
        }
        DEBUG_INFO(DEBUGINFO_NORMAL, "Gateway Main Port:[%d]",nGatewayMainPort);

        if (!myJsonUtil.GetData((char*)d_PARAMETER_GATEWAY_SUPPORT_IP, strGatewaySupportIP))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No Gateway Support IP]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        DEBUG_INFO(DEBUGINFO_NORMAL, "Gateway Support IP:[%s]",strGatewaySupportIP.c_str());
        strTemp.clear();
        if (!myJsonUtil.GetData((char*)d_PARAMETER_GATEWAY_SUPPORT_PORT, strTemp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No Gateway Support Port]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        else 
        {
            nGatewaySupportPort = atoi(strTemp.c_str());
        }
        DEBUG_INFO(DEBUGINFO_NORMAL, "Gateway Support Port:[%d]",nGatewaySupportPort);  
    }

    if (d_SSL_VERIFY_NONE == s_nVerificationMode)
    {
        nRet = SocketConnect(strIP.c_str(), nPort, nTimeout);
    }
    else if (d_SSL_VERIFY_ONEWAY == s_nVerificationMode)
    {
        string strTmp;
        if (!myJsonUtil.GetData((char*)d_PARAMETER_CACert, strTmp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No CACertificationName]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        if (0 == strTmp.length())
        {
            return DEBUG_RETCODE("Parse Parameter failed[CACertificationName is NULL]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        snprintf(s_szCACertificationName, sizeof (s_szCACertificationName), "%s", (CHAR*)strTmp.c_str());
        nRet = TLSConnect(strIP.c_str(), nPort, nTimeout);

    }
    else if (d_SSL_VERIFY_TWOWAY == s_nVerificationMode)
    {
        string strTmp;
        if (!myJsonUtil.GetData((char*)d_PARAMETER_CACert, strTmp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No CACertificationName]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        if (0 == strTmp.length())
        {
            return DEBUG_RETCODE("Parse Parameter failed[CACertificationName is NULL]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        snprintf(s_szCACertificationName, sizeof (s_szCACertificationName), "%s", (CHAR*)strTmp.c_str());

        strTmp.clear();
        if (!myJsonUtil.GetData((char*)d_PARAMETER_Cert, strTmp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No CertificationName]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        if (0 == strTmp.length())
        {
            return DEBUG_RETCODE("Parse Parameter failed[CertificationName is NULL]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        snprintf(s_szCertificationName, sizeof (s_szCertificationName), "%s", (CHAR*)strTmp.c_str());

        strTmp.clear();
        if (!myJsonUtil.GetData((char*)d_PARAMETER_PRIVATEKEY, strTmp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No CertificationName]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        if (0 == strTmp.length())
        {
            return DEBUG_RETCODE("Parse Parameter failed[CertificationName is NULL]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        snprintf(s_szPrivateKeyName, sizeof (s_szPrivateKeyName), "%s", (CHAR*)strTmp.c_str());

        nRet = TLSConnect(strIP.c_str(), nPort, nTimeout);

    }
    else if (d_SSL_GATEWAY == s_nVerificationMode)
    {
        string strTmp;
        if (!myJsonUtil.GetData((char*)d_PARAMETER_CACert, strTmp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No CACertificationName]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        if (0 == strTmp.length())
        {
            return DEBUG_RETCODE("Parse Parameter failed[CACertificationName is NULL]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        snprintf(s_szCACertificationName, sizeof (s_szCACertificationName), "%s", (CHAR*)strTmp.c_str());

        strTmp.clear();
        if (!myJsonUtil.GetData((char*)d_PARAMETER_Cert, strTmp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No Mutual CertificationName]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        if (0 == strTmp.length())
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "Parse Parameter failed[Mutual CertificationName] is NULL");
        }
        else 
        {
            snprintf(s_szCertificationName, sizeof (s_szCertificationName), "%s", (CHAR*)strTmp.c_str());
        }

        strTmp.clear();
        if (!myJsonUtil.GetData((char*)d_PARAMETER_PRIVATEKEY, strTmp))
        {
            return DEBUG_RETCODE("Parse Parameter failed[No Private Key]", ERROR_COMM_PARAM_WRONG_JSON);
        }
        if (0 == strTmp.length())
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "Parse Parameter failed[Private Key] is NULL");
        }
        else 
        {
            snprintf(s_szPrivateKeyName, sizeof (s_szPrivateKeyName), "%s", (CHAR*)strTmp.c_str());
        }

        nRet = TLSConnect(strGatewayMainIP.c_str(), nGatewayMainPort, nTimeout);
        if (OK != nRet)
        {
            if (strGatewaySupportIP.length() && nGatewaySupportPort != 0)
            {
                nRet = TLSConnect(strGatewaySupportIP.c_str(), nGatewaySupportPort, nTimeout);
            }
        }

    }
    else
    {
        return DEBUG_RETCODE("Parse Parameter failed[Invalid VerificationMode]", ERROR_COMM_PARAM_INVALID_VERIFY_MODE);
    }

    return DEBUG_EXIT(nRet);

    
}


/**
 * @Function
 *  CB631_COMM_SSL_RECEIVE:
 *     Send receive data.
 *
 * @param
 *      [nTimeout] Timeout ---milliseconds
 *      [cReceive] CByteStream hex data 00000008C206050413011610
 *
 * @return
 *      OK/error
 */
int CB631_COMM_SSL_RECEIVE(IN int nTimeout, OUT CByteStream& cReceive)
{
        
    int nRet = ERROR_COMM_NO_CONNECT;
    static BYTE szReadBuf[8192] = {0};
    int nMaxReadLen = sizeof(szReadBuf);
    cReceive.Empty();

    nTimeout *= 1000;
    switch (s_nVerificationMode)
    {
        case d_SSL_VERIFY_ONEWAY:
        case d_SSL_VERIFY_TWOWAY:
        case d_SSL_GATEWAY:
        {
            if (!s_ssl)
            {

                return DEBUG_RETCODE("ERROR:No Connect", ERROR_COMM_NO_CONNECT);
            }
            unsigned long long ullStartTime = APGetSysTime();
            while (1)
            {
                if (APGetSysTime()- ullStartTime > (nTimeout))
                {
                    nRet = ERROR_COMM_TIMEOUT;
                    break;
                }
                int nOnceReadLen = SSL_read(s_ssl, szReadBuf, nMaxReadLen);
                if (nOnceReadLen <= 0 && FALSE == cReceive.IsEmpty())
                {
                    int ssl_err = SSL_get_error(s_ssl, nOnceReadLen);
                    switch (ssl_err) 
                    {
                        case SSL_ERROR_ZERO_RETURN:
                            DEBUG_INFO(DEBUGINFO_NORMAL, "opposite side closed the connection");
                            break;
                        case SSL_ERROR_WANT_READ:
                            DEBUG_INFO(DEBUGINFO_NORMAL, "need to call SSL_read again (non-blocking mode)");
                            break;
                        case SSL_ERROR_SYSCALL:
                            DEBUG_INFO(DEBUGINFO_NORMAL, "socket error: %s", strerror(errno));
                            break;
                        case SSL_ERROR_SSL:
                            ERR_print_errors_fp(stderr);
                            break;
                        default:
                            DEBUG_INFO(DEBUGINFO_NORMAL, "unknown SSL error: %d", ssl_err);
                    }
                    break;
                }

                if (nOnceReadLen > 0)
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "SocketID[%d] get len: [%d]", s_nSocketID, nOnceReadLen);
                    DEBUG_BYTEBUF(DEBUGINFO_NORMAL, szReadBuf, nOnceReadLen, "received data:");
                    ullStartTime = APGetSysTime();
                    cReceive.Write(szReadBuf,nOnceReadLen);
                    break;
                }
            }
            break;
        }
        case d_SSL_VERIFY_NONE:
        {
            if (d_INVAILID_SOCKET == s_nSocketID)
            {
                return DEBUG_RETCODE("ERROR:No Connect", ERROR_COMM_NO_CONNECT);
            }
            unsigned long long ullStartTime = APGetSysTime();
            while (1)
            {
                if (APGetSysTime() - ullStartTime > (nTimeout))
                {
                    nRet = ERROR_COMM_TIMEOUT;
                    break;
                }
                nMaxReadLen = sizeof(szReadBuf);
                nRet = CTCP_SocketRecvData(s_nSocketID, szReadBuf, &nMaxReadLen, 50);
                if (nMaxReadLen > 0)
                {
                    DEBUG_BYTEBUF(DEBUGINFO_NORMAL, szReadBuf, nMaxReadLen, "CTCP Socket receive Data:");
                    cReceive.Write(szReadBuf, nMaxReadLen);
                }
            }
        }
        default:
        {
            break;
        }
            
    }
    if (!cReceive.IsEmpty())
    {
        nRet = d_COMM_OK;
    }
    
    return nRet;
}


/**
 * @Function
 *  CB631_COMM_SSL_RECEIVE:
 *     Send receive data.
 *
 * @param
 *      [nTimeout] Timeout ---milliseconds
 *      [cReceive] CByteStream hex data 00000008C206050413011610
 *
 * @return
 *      OK/error
 */
int CB631_COMM_SSL_RECEIVE_EX(IN int nTimeout, OUT vector<CByteStream>& vectReceive, IN int nReadCount)
{
    DEBUG_ENTRY();

    DEBUG_INFO(DEBUGINFO_NORMAL, "nReadCount %d", nReadCount);
        
    int nRet = ERROR_COMM_NO_CONNECT;
    static BYTE szReadBuf[4096] = {0};
    int nMaxReadLen = sizeof(szReadBuf);
    CByteStream cReceive;
    cReceive.Empty();
    vectReceive.clear();

    nTimeout *= 1000;
    switch (s_nVerificationMode)
    {
        case d_SSL_VERIFY_ONEWAY:
        case d_SSL_VERIFY_TWOWAY:
        case d_SSL_GATEWAY:
        {
            if (!s_ssl)
            {

                return DEBUG_RETCODE("ERROR:No Connect", ERROR_COMM_NO_CONNECT);
            }
            unsigned long long ullStartTime = APGetSysTime();
            while (nReadCount)
            {
                memset(szReadBuf, 0x00, sizeof(szReadBuf));
                if (APGetSysTime()- ullStartTime > (nTimeout))
                {
                    nRet = ERROR_COMM_TIMEOUT;
                    break;
                }
                int nOnceReadLen = SSL_read(s_ssl, szReadBuf, nMaxReadLen);
                // if (nOnceReadLen <= 0 &&FALSE == cReceive.IsEmpty())
                // {
                //     break;
                // }

                if (nOnceReadLen > 0)
                {
                    DEBUG_INFO(DEBUGINFO_NORMAL, "SocketID[%d] get len: [%d]", s_nSocketID, nOnceReadLen);
                    DEBUG_BYTEBUF(DEBUGINFO_NORMAL, szReadBuf, nOnceReadLen, "received data:");
                    cReceive.Write(szReadBuf,nOnceReadLen);
                    vectReceive.push_back(cReceive);
                    cReceive.Empty();
                    nReadCount --;
                    ullStartTime = APGetSysTime();
                    nTimeout = 3000;
                }
            }
            break;
        }
        case d_SSL_VERIFY_NONE:
        {
            if (d_INVAILID_SOCKET == s_nSocketID)
            {
                return DEBUG_RETCODE("ERROR:No Connect", ERROR_COMM_NO_CONNECT);
            }
            unsigned long long ullStartTime = APGetSysTime();
            while (nReadCount)
            {
                memset(szReadBuf, 0x00, sizeof(szReadBuf));
                if (APGetSysTime() - ullStartTime > (nTimeout))
                {
                    nRet = ERROR_COMM_TIMEOUT;
                    break;
                }
                nMaxReadLen = sizeof(szReadBuf);
                nRet = CTCP_SocketRecvData(s_nSocketID, szReadBuf, &nMaxReadLen, 50);
                if (nMaxReadLen > 0)
                {
                    DEBUG_BYTEBUF(DEBUGINFO_NORMAL, szReadBuf, nMaxReadLen, "CTCP Socket receive Data:");
                    cReceive.Write(szReadBuf, nMaxReadLen);
                    vectReceive.push_back(cReceive);
                    cReceive.Empty();
                    nReadCount --;
                    ullStartTime = APGetSysTime();
                    nTimeout = 3000;
                }
                // else 
                // {
                //     if (!cReceive.IsEmpty()) 
                //     {
                //         DEBUG_INFO(DEBUGINFO_NORMAL, "stop receiving");
                //         break;
                //     }
                // }
            }
        }
        default:
        {
            break;
        }
            
    }
    if (vectReceive.size() > 0)
    {
        nRet = d_COMM_OK;
    }
    
    return DEBUG_EXIT(nRet);
}


/**
 * @Function
 *  CB631_COMM_SSL_SEND:
 *     Send data.
 *
 * @param
 *      [cSend] CByteStream hex data 00000008C206050413011610
 * 
 * @return
 *      OK/error
 */
int CB631_COMM_SSL_SEND(IN CByteStream& cSend)
{
    int nTimeout = s_nTimeout * 1000;

    switch (s_nVerificationMode)
    {
        case d_SSL_VERIFY_ONEWAY:
        case d_SSL_VERIFY_TWOWAY:
        case d_SSL_GATEWAY:
        {

            if(s_ssl)
            {
                unsigned long long ullStartTime = APGetSysTime();
                while (1)
                {
                    if (APGetSysTime()- ullStartTime > (nTimeout))
                    {
                        return ERROR_COMM_TIMEOUT;
                    }
                    int nRet = SSL_write(s_ssl, (BYTE*)cSend.GetBuffer(), cSend.GetLength());
                    if (nRet > 0)
                    {
                        break;
                    }
                    else
                    {
                        //Send failed,check connect status
                        struct tcp_info stTcpInfo = {0};
                        int nLen = sizeof (stTcpInfo);

                        getsockopt(s_nSocketID, IPPROTO_TCP, TCP_INFO, &stTcpInfo, (socklen_t*) & nLen);
                        if ((stTcpInfo.tcpi_state != TCP_ESTABLISHED))
                        {
                            DEBUG_INFO(DEBUGINFO_ERROR, "errno:%d, errmsg:%s, stTcpInfo.tcpi_state:%d", errno, strerror(errno), stTcpInfo.tcpi_state);
                            break;
                        }

                        int nReason = SSL_get_error(s_ssl, nRet);
                        DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_get_error [%d]", nReason);
                        DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_write failed [%s]", ERR_error_string(ERR_get_error(), NULL));
                        usleep(500); //500ms
                    }
                }
            }
            else
            {
                return DEBUG_RETCODE("ERROR: SSL_write Fail,No Connect", ERROR_COMM_NO_CONNECT);
            }
            break;
        }
        case d_SSL_VERIFY_NONE:
        {
            if(d_INVAILID_SOCKET == s_nSocketID)
            {
                return DEBUG_RETCODE("ERROR: CTCP_SocketSendData Fail", ERROR_COMM_NO_CONNECT);
            }

            int nRet = CTCP_SocketSendData(s_nSocketID, cSend.GetBuffer(), cSend.GetLength(), nTimeout);
            if(d_COMM_OK != nRet)
            {
                return ERROR_COMM_SEND_FAILED;
            }
            break;
        }
        default:
        {
            return ERROR_COMM_SEND_FAILED;
        }

    }
    return d_COMM_OK;
}


/**
 * @Function
 *  CB631_COMM_SSL_Disconnect:
 *     Disconnect SSL.
 *
 * @param
 * None
 * 
 * @return
 *      OK/error
 */
int CB631_COMM_SSL_Disconnect()
{
    DEBUG_ENTRY();
    int nRet = d_COMM_OK;
    if (d_SSL_VERIFY_ONEWAY == s_nVerificationMode ||
        d_SSL_VERIFY_TWOWAY == s_nVerificationMode ||
        d_SSL_GATEWAY == s_nVerificationMode)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "close TLS");
        nRet = TLSClose();
    }
    else if (d_SSL_VERIFY_NONE == s_nVerificationMode)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "close local socket");
        if (d_INVAILID_SOCKET != s_nSocketID)
        {
            CTCP_SocketDisconnectHost(s_nSocketID);
            if (OK != CTCP_SocketClose(s_nSocketID))
            {
                DEBUG_INFO(DEBUGINFO_ERROR, "Close socket (%d) Failed with 0x%04X", s_nSocketID, nRet);
                nRet = ERROR_COMM_CLOSE_FAILED;
            }
        }
        s_nSocketID = d_INVAILID_SOCKET;
    }
    else
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "do nothing");
    }
    
    return DEBUG_EXIT(nRet);
}



WORD SocketConnect(IN const char* pHost, IN int nPort, IN USHORT usTNR)
{
    DEBUG_ENTRY();
    if (!pHost)
    {
        return DEBUG_EXIT(ERROR_COMM_PARAM_NULL_POINTOR);
    }

    unsigned long long ullStart = APGetSysTime();
    while (1)
    {
        int nRet = CTCP_SocketConnectHost(pHost, nPort, &s_nSocketID);
        if (nRet == OK && d_INVAILID_SOCKET != s_nSocketID)
        {
            CTCP_SocketSetTCPKeepAlive(s_nSocketID, 1, 1, 3, 3);
            return DEBUG_EXIT(d_COMM_OK);
        }

        if (APGetSysTime() - ullStart > usTNR*1000)
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "connect to [%s:%d] timeout", pHost, nPort);
            return DEBUG_EXIT(ERROR_COMM_TIMEOUT);
        }
    }
    return DEBUG_EXIT(d_COMM_OK);
}


static WORD TLSConnect(IN const char* pHost, IN int nPort, IN USHORT usTNR)
{
    DEBUG_ENTRY();
    if (!pHost)
    {
        return DEBUG_EXIT(ERROR_COMM_PARAM_NULL_POINTOR);
    }
    WORD wRet = 0;
    CHAR baStr[128] = {0};
    /* m_ssl 库初始化，参看 m_ssl-server.c 代码 */
    SSL_library_init();
    OpenSSL_add_all_algorithms();
    SSL_load_error_strings();
    //s_ctx = SSL_CTX_new(SSLv23_client_method());
	s_ctx = SSL_CTX_new(TLS_client_method());
    if (s_ctx == NULL)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_get_error failed,%s", ERR_error_string(ERR_get_error(), NULL));
        return DEBUG_EXIT(ERROR_COMM_INITSSL_FAILED);
    }

    snprintf((char*)baStr, sizeof (baStr), "%s", s_szCACertificationName);

    // 双向验证
    // SSL_VERIFY_PEER---要求对证书进行认证，没有证书也会放行
    // SSL_VERIFY_FAIL_IF_NO_PEER_CERT---要求客户端需要提供证书，但验证发现单独使用没有证书也会放行
    if (s_nVerificationMode == d_SSL_GATEWAY && !strlen(s_szCertificationName) && !strlen(s_szPrivateKeyName))
    {
		DEBUG_INFO(DEBUGINFO_NORMAL, "s_nVerificationMode %d, CertificationName %d, PrivateKeyName %d", s_nVerificationMode, strlen(s_szCertificationName), strlen(s_szPrivateKeyName));
        DEBUG_INFO(DEBUGINFO_NORMAL, "d_SSL_VERIFY_NONE");
        SSL_CTX_set_verify(s_ctx, d_SSL_VERIFY_NONE, NULL);
    }
    else 
    {
        SSL_CTX_set_verify(s_ctx, SSL_VERIFY_PEER | SSL_VERIFY_FAIL_IF_NO_PEER_CERT, NULL);
        // 设置信任根证书
        int nRet = SSL_CTX_load_verify_locations(s_ctx, baStr, NULL);
        if (nRet <= 0)
        {
            DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_CTX_load_verify_locations(%s) failed,ret = %d", baStr, nRet);
            DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_get_error failed,%s", ERR_error_string(ERR_get_error(), NULL));

            SSL_CTX_free(s_ctx);
            s_ctx = NULL;
            return DEBUG_EXIT(ERROR_COMM_INITSSL_FAILED);
        }
    }

    if (s_nVerificationMode == d_SSL_VERIFY_TWOWAY || 
        (s_nVerificationMode == d_SSL_GATEWAY && strlen(s_szCertificationName) && strlen(s_szPrivateKeyName)))
    {
        /* 载入用户的数字证书， 此证书用来发送给客户端。 证书里包含有公钥 */
        memset(baStr, 0, sizeof (baStr));
        snprintf((char*)baStr, sizeof (baStr), "%s", s_szCertificationName);
        int nRet = SSL_CTX_use_certificate_file(s_ctx, baStr, SSL_FILETYPE_PEM);
        if (nRet <= 0)
        {

            DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_CTX_use_certificate_file(%s) failed,ret = %d", baStr, nRet);
            DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_get_error failed,%s", ERR_error_string(ERR_get_error(), NULL));

            SSL_CTX_free(s_ctx);
            s_ctx = NULL;
            return DEBUG_EXIT(ERROR_COMM_INITSSL_FAILED);
        }
        /* 载入用户私钥 */
        memset(baStr, 0, sizeof (baStr));
        snprintf((char*)baStr, sizeof (baStr), "%s", s_szPrivateKeyName);
        nRet = SSL_CTX_use_PrivateKey_file(s_ctx, baStr, SSL_FILETYPE_PEM);
        if (nRet <= 0)
        {

            DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_CTX_use_PrivateKey_file failed(%s) failed,ret = %d", baStr, nRet);
            DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_get_error failed,%s", ERR_error_string(ERR_get_error(), NULL));

            SSL_CTX_free(s_ctx);
            s_ctx = NULL;
            return DEBUG_EXIT(ERROR_COMM_INITSSL_FAILED);
        }
        /* 检查用户私钥是否正确 */
        if (!SSL_CTX_check_private_key(s_ctx))
        {

            DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_CTX_check_private_key failed");
            DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_get_error failed,%s", ERR_error_string(ERR_get_error(), NULL));

            SSL_CTX_free(s_ctx);
            s_ctx = NULL;
            return DEBUG_EXIT(ERROR_COMM_INITSSL_FAILED);
        }
    }

    wRet = CreateSocket(pHost, nPort, s_nSocketID, usTNR);
    if (d_COMM_OK != wRet)
    {
        SSL_CTX_free(s_ctx);
        s_ctx = NULL;
        return DEBUG_RETCODE("ERROR: Create socket error", wRet);
    }

    /* 基于 s_ctx 产生一个新的 m_ssl */
    s_ssl = SSL_new(s_ctx);
    SSL_set_fd(s_ssl, s_nSocketID);
    /* 建立 m_ssl 连接 */
    if (SSL_connect(s_ssl) == -1)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "SSL_connect failed [%s]", ERR_error_string(ERR_get_error(), NULL));
        SSL_CTX_free(s_ctx);
        s_ctx = NULL;
        if (s_ssl != NULL)
        {
            SSL_shutdown(s_ssl);
            SSL_free(s_ssl);
            s_ssl = NULL;
        }
        if (d_INVAILID_SOCKET != s_nSocketID)
        {
            close(s_nSocketID);
            s_nSocketID = d_INVAILID_SOCKET;
        }

        return DEBUG_EXIT(ERROR_COMM_INITSSL_FAILED);
    }
    else
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "TLS Handshake OK, SocketID[%d]", s_nSocketID);
        DEBUG_INFO(DEBUGINFO_NORMAL, "Connected with [%s] encryption", SSL_get_cipher(s_ssl));
        ShowCerts(s_ssl);
    }

    return DEBUG_EXIT(d_COMM_OK);
}


WORD CreateSocket(IN const char* pHost, IN int nPort, IN INT& nSocketID, IN USHORT usTNR)
{
    //DEBUG_ENTRY();

    int nWait = 1;
    struct sockaddr_in server;
    struct timeval timeout;


    bzero(&server, sizeof (server));
    server.sin_family = AF_INET;
    server.sin_port = htons(nPort);
    server.sin_addr.s_addr = inet_addr(pHost);

    nSocketID = socket(AF_INET, SOCK_STREAM, 0);
    if (d_INVAILID_SOCKET == nSocketID)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "error info: [%s]", strerror(errno));
        return DEBUG_RETCODE("Create socket Fail", ERROR_COMM_CREAT_SOCKET);
    }

    timeout.tv_sec = 3;
    timeout.tv_usec = 0;

    // Set noblock io
    int nFlag = fcntl(nSocketID, F_GETFL, 0);
    if (-1 == nFlag)
    {
        DEBUG_INFO(DEBUGINFO_ERROR, "SocketID: %03d get status failed", nSocketID);
    }

    int nRet = fcntl(nSocketID, F_SETFL, nFlag | O_NONBLOCK);
    if (-1 == nRet)
    {
        DEBUG_INFO(DEBUGINFO_ERROR, "SocketID: %03d set to Noblock failed", nSocketID);
    }

    setsockopt(nSocketID, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof (timeout));
    setsockopt(nSocketID, SOL_SOCKET, SO_REUSEADDR, &nWait, sizeof (nWait));

    if (connect(nSocketID, (struct sockaddr*)&server, sizeof (server)) < 0 && errno == EINPROGRESS)
    {
        fd_set rfd_set;
        struct timeval tv;
        tv.tv_sec = usTNR;
        tv.tv_usec = 0;

        FD_ZERO(&rfd_set);
        FD_SET(nSocketID, &rfd_set);
        int ret = -1;
        do
        {
            ret = select(nSocketID + 1, NULL, &rfd_set, NULL, &tv);
            DEBUG_INFO(DEBUGINFO_ERROR, "ret = %d,errno %d", ret,errno);
        } while (ret < 0 && errno == EINTR);

        if (ret == 1)
        {
            int err = -1;
            socklen_t socklen = sizeof (err);
            getsockopt(nSocketID, SOL_SOCKET, SO_ERROR, &err, &socklen);
            if (err == 0)
            {
                int nRet = fcntl(nSocketID, F_SETFL, nFlag &(~O_NONBLOCK));
                if (-1 == nRet)
                {
                    DEBUG_INFO(DEBUGINFO_ERROR, "SocketID[%d] set to block failed", nSocketID);
                }
                return DEBUG_EXIT(d_COMM_OK);
            }
            else
            {
                DEBUG_INFO(DEBUGINFO_ERROR, "Connect to host failed,errno [%d],errMsg[%s]", errno, strerror(errno));
            }
        }
        else
        {
            DEBUG_INFO(DEBUGINFO_ERROR, "Connect to host failed,errno [%d],errMsg[%s]", errno, strerror(errno));
        }
    }
    else
    {
        int nRet = fcntl(nSocketID, F_SETFL, nFlag & (~O_NONBLOCK));
        if (-1 == nRet)
        {
            DEBUG_INFO(DEBUGINFO_ERROR, "SocketID[%d] set to block failed", nSocketID);
        }
        return DEBUG_EXIT(d_COMM_OK);
    }

    close(nSocketID);
    nSocketID = d_INVAILID_SOCKET;
    return DEBUG_RETCODE("Socket Connect to Server Fail", ERROR_COMM_CREAT_SOCKET);

}




void ShowCerts(SSL* ssl)
{
    X509 *cert;
    char *line;
    cert = SSL_get_peer_certificate(ssl);
    // SSL_get_verify_result()是重点，SSL_CTX_set_verify()只是配置启不启用并没有执行认证，调用该函数才会真证进行证书认证
    // 如果验证不通过，那么程序抛出异常中止连接
    if (SSL_get_verify_result(ssl) == X509_V_OK)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "verify certs pass");
    }

    if (cert != NULL)
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "digital certificate information:");
        line = X509_NAME_oneline(X509_get_subject_name(cert), 0, 0);
        DEBUG_INFO(DEBUGINFO_NORMAL, "certificate: [%s]", line);
        free(line);
        line = X509_NAME_oneline(X509_get_issuer_name(cert), 0, 0);
        DEBUG_INFO(DEBUGINFO_NORMAL, "Issuer: [%s]", line);
        free(line);
        X509_free(cert);
    }
    else
    {
        DEBUG_INFO(DEBUGINFO_NORMAL, "No certificate information!");
    }
    return;
}


WORD TLSClose(void)
{
    DEBUG_ENTRY();

    if (s_nSocketID != d_INVAILID_SOCKET)
    {
        close(s_nSocketID);
        s_nSocketID = d_INVAILID_SOCKET;
    }
    if (s_ssl != NULL)
    {
        SSL_shutdown(s_ssl);
        SSL_free(s_ssl);
        s_ssl = NULL;
    }
    if (s_ctx != NULL)
    {
        SSL_CTX_free(s_ctx);
        s_ctx = NULL;
    }

    return DEBUG_EXIT(d_COMM_OK);
}
/**
 * APGetSysTime
 * Function: 
 *      Get the system time since entry AP.
 * 
 * @param
 *      None
 * 
 * @return 
 *      The value ot time, unit ms.
 * 
 **/
ULL APGetSysTime()//ms
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ((ULL)ts.tv_sec * 1000 + (ULL)ts.tv_nsec / 1000000);
}