#ifndef __cb631_comm_H__
#define __cb631_comm_H__

#ifdef __cplusplus
extern "C"
{
#endif
#define d_COMM_OK  0x0000
#define ERROR_COMM_BASE 0xFC00
#define ERROR_COMM_UNKNOWN                              (ERROR_COMM_BASE + 0x0001)
#define ERROR_COMM_PARAM_EMPTY                          (ERROR_COMM_BASE + 0x0002)
#define ERROR_COMM_PARAM_WRONG_JSON                     (ERROR_COMM_BASE + 0x0003)
#define ERROR_COMM_PARAM_INVALID_VERIFY_MODE            (ERROR_COMM_BASE + 0x0004)
#define ERROR_COMM_NO_CONNECT                           (ERROR_COMM_BASE + 0x0005)
#define ERROR_COMM_SEND_FAILED                          (ERROR_COMM_BASE + 0x0006)
#define ERROR_COMM_CLOSE_FAILED                         (ERROR_COMM_BASE + 0x0007)

#define ERROR_COMM_PARAM_NULL_POINTOR                   (ERROR_COMM_BASE + 0x0008)
#define ERROR_COMM_INITSSL_FAILED                       (ERROR_COMM_BASE + 0x0009)
#define ERROR_COMM_CREAT_SOCKET                         (ERROR_COMM_BASE + 0x000A)
#define ERROR_COMM_TIMEOUT                              (ERROR_COMM_BASE + 0x000B)



//define paramters
#define d_PARAMETER_IP                  "IP"
#define d_PARAMETER_PORT                "Port"
#define d_PARAMETER_TIMEOUT             "Timeout"
#define d_PARAMETER_VERIFIMODE          "VerificationMode"    //0:不加密(普通socket) 1:单向加密 (仅需设定 server 的 cert 证书) 2：双向加密 (需要设定 客户端证书 以及 对应客户端私钥)
#define d_PARAMETER_CACert              "CACertificationName" //1:单向加密 (仅需设定 server 的 cert 证书)
#define d_PARAMETER_Cert                "CertificationName" //2：双向加密 (需要设定 客户端证书 以及 对应客户端私钥)
#define d_PARAMETER_PRIVATEKEY          "PrivateKeyName"    //2：双向加密 (需要设定 客户端证书 以及 对应客户端私钥)
#define d_PARAMETER_PROFILE             "ProfileName"
#define d_PARAMETER_GATEWAY_MAIN_IP     "GatewayMainIP"
#define d_PARAMETER_GATEWAY_MAIN_PORT   "GatewayMainPort"
#define d_PARAMETER_GATEWAY_SUPPORT_IP  "GatewaySupportIP"
#define d_PARAMETER_GATEWAY_SUPPORT_PORT "GatewaySupportPort"

using namespace std;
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
    const char *CB631_COMM_GetVersion();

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
int CB631_COMM_SSL_Connect(IN CByteStream& cJsonDataIn);

/**
 * @Function
 *  CB631_COMM_SSL_RECEIVE:
 *     Send receive data.
 *
 * @param
 *      [nTimeout] Timeout
 *      [cReceive] CByteStream hex data 00000008C206050413011610
 *
 * @return
 *      OK/error
 */
int CB631_COMM_SSL_RECEIVE(IN int nTimeout, OUT CByteStream& cReceive);

    /**
     * @Function
     *  CB631_COMM_SSL_RECEIVE_EX:
     *     Send receive continuous list data.
     *
     * @param
     *      [nTimeout] Timeout
     *      [vectReceive] vector<CByteStream> hex data 00000008C206050413011610
     *
     * @return
     *      OK/error
     */
    int CB631_COMM_SSL_RECEIVE_EX(IN int nTimeout, OUT vector<CByteStream>& vectReceive, IN int nReadCount = 1);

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
    int CB631_COMM_SSL_SEND(IN CByteStream &cSend);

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
int CB631_COMM_SSL_Disconnect();

#ifdef __cplusplus
}
#endif

#endif