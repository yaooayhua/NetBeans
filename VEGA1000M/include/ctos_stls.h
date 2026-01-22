#ifndef __CTOS_STLS_H__
#define __CTOS_STLS_H__

#define d_STLS_SUCCESS                      0x0000

#define d_STLS_INVALID_PARA                 0x2F01
#define d_STLS_FAILURE                      0x2F02
#define d_STLS_NULL_POINTER                 0x2F03
#define d_STLS_NO_MEM                       0x2F04
#define d_STLS_REACHES_LIMIT                0x2F05

#define d_STLS_READ_TIMEOUT                 0x2F10
#define d_STLS_WRITE_TIMEOUT                0x2F11

#define d_STLS_BAD_FILETYPE                 0x2F20
#define d_STLS_BAD_FILE                     0x2F21
#define d_STLS_MEMORY_E                     0x2F22
#define d_STLS_ASN_INPUT_E                  0x2F23
#define d_STLS_BAD_PATH_ERROR               0x2F24
#define d_STLS_NO_PASSWORD                  0x2F25
#define d_STLS_CREATE_FAIL                  0x2F26
#define d_STLS_READ_FAIL                    0x2F27
#define d_STLS_WRITE_FAIL                   0x2F28
#define d_STLS_SESSION_IS_CLOSE             0x2F29
#define d_STLS_CYASSL_LOADING_FAIL          0x2F30
#define d_STLS_GET_CYASSL_FAIL              0x2F31

#define d_STLS_CTX_NOT_OWNER                0x2F32
#define d_STLS_CTX_NOT_READY                0x2F33
#define d_STLS_CTX_INVALID                  0x2F34

#define d_STLS_SES_NOT_OWNER                0x2F35
#define d_STLS_SES_NOT_READY                0x2F36
#define d_STLS_SES_INVALID                  0x2F37

#define d_STLS_PROFILE_NOT_OWNER            0x2FC0
#define d_STLS_PROFILE_SYSTEM_ERROR         0x2FC1
#define d_STLS_PROFILE_NOT_EXIST            0x2FC2

#define d_STLS_PROFILE_ID_INVALID           0x2FC3

#define d_STLS_PROFILE_CA_CRT_NOT_FOUND     0x2FC4
#define d_STLS_PROFILE_DEV_CRT_NOT_FOUND    0x2FC5
#define d_STLS_PROFILE_LOAD_PRIV_KEY_FAIL   0x2FC6

#define d_STLS_CREATE_SOCKET_FAIL           0x2FC7

#define d_STLS_ERR_PATH_ILLEGAL             0x2FEA
#define d_STLS_ERR_UNSUPPORTED              0x2FEB
#define d_STLS_ERR_FTOK_FAIL                0x2FEC
#define d_STLS_ERR_SHMGET_FAIL              0x2FED
#define d_STLS_ERR_SHMAT_FAIL               0x2FEE
#define d_STLS_ERR_IPC_FAIL                 0x2FEF

#define d_STLS_UNDEFINED_ERROR              0x2FFF

//=============================================================

USHORT CTOS_STLS_Init(void);
USHORT CTOS_STLS_Cleanup(void);

//=============================================================

#define d_STLS_METHOD_CLIENT_TLS_V1         3
#define d_STLS_METHOD_CLIENT_TLS_V1_1       4
#define d_STLS_METHOD_CLIENT_TLS_V1_2       5

USHORT CTOS_STLS_CTX_New(IN INT Method, OUT USHORT* pCTX_ID);
USHORT CTOS_STLS_CTX_Free(IN USHORT CTX_ID);
USHORT CTOS_STLS_SES_New(IN USHORT CTX_ID, OUT USHORT* pSES_ID);
USHORT CTOS_STLS_SES_Free(IN USHORT SES_ID);

//=============================================================

#define d_STLS_VERSION_TLSV1                1
#define d_STLS_VERSION_TLSV1_1              2
#define d_STLS_VERSION_TLSV1_2              3

USHORT CTOS_STLS_SES_SetProtocolVersion(IN USHORT SES_ID, IN USHORT ProtocolVersion);

//=============================================================

USHORT CTOS_STLS_SES_EnableDomainNameCheck(IN USHORT SES_ID, IN BYTE* pDomainName, IN USHORT DNLen);

//=============================================================

#define TLS_ECDHE_ECDSA_WITH_AES_256_GCM_SHA384             "ECDHE-ECDSA-AES256-GCM-SHA384"
#define TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256             "ECDHE-ECDSA-AES128-GCM-SHA256"
#define TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384               "ECDHE-RSA-AES256-GCM-SHA384"
#define TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256               "ECDHE-RSA-AES128-GCM-SHA256"
#define TLS_RSA_WITH_AES_256_GCM_SHA384                     "AES256-GCM-SHA384"
#define TLS_RSA_WITH_AES_128_GCM_SHA256                     "AES128-GCM-SHA256"
#define TLS_ECDH_ECDSA_WITH_AES_256_GCM_SHA384              "ECDH-ECDSA-AES256-GCM-SHA384"
#define TLS_ECDH_ECDSA_WITH_AES_128_GCM_SHA256              "ECDH-ECDSA-AES128-GCM-SHA256"
#define TLS_ECDH_RSA_WITH_AES_256_GCM_SHA384                "ECDH-RSA-AES256-GCM-SHA384"
#define TLS_ECDH_RSA_WITH_AES_128_GCM_SHA256                "ECDH-RSA-AES128-GCM-SHA256"
#define TLS_ECDHE_ECDSA_WITH_CHACHA20_POLY1305_SHA256       "ECDHE-ECDSA-CHACHA20-POLY1305"
#define TLS_ECDHE_RSA_WITH_CHACHA20_POLY1305_SHA256         "ECDHE-RSA-CHACHA20-POLY1305"
#define TLS_DHE_RSA_WITH_CHACHA20_POLY1305_SHA256           "DHE-RSA-CHACHA20-POLY1305"
#define TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256               "ECDHE-RSA-AES128-SHA256"
#define TLS_ECDHE_ECDSA_WITH_AES_128_CBC_SHA256             "ECDHE-ECDSA-AES128-SHA256"
#define TLS_ECDH_RSA_WITH_AES_128_CBC_SHA256                "ECDH-RSA-AES128-SHA256"
#define TLS_ECDH_ECDSA_WITH_AES_128_CBC_SHA256              "ECDH-ECDSA-AES128-SHA256"
#define TLS_ECDHE_RSA_WITH_AES_256_CBC_SHA384               "ECDHE-RSA-AES256-SHA384"
#define TLS_ECDHE_ECDSA_WITH_AES_256_CBC_SHA384             "ECDHE-ECDSA-AES256-SHA384"
#define TLS_ECDH_RSA_WITH_AES_256_CBC_SHA384                "ECDH-RSA-AES256-SHA384"
#define TLS_ECDH_ECDSA_WITH_AES_256_CBC_SHA384              "ECDH-ECDSA-AES256-SHA384"
#define TLS_ECDHE_ECDSA_WITH_AES_256_CBC_SHA                "ECDHE-ECDSA-AES256-SHA"
#define TLS_ECDH_ECDSA_WITH_AES_256_CBC_SHA                 "ECDH-ECDSA-AES256-SHA"
#define TLS_ECDHE_ECDSA_WITH_AES_128_CBC_SHA                "ECDHE-ECDSA-AES128-SHA"
#define TLS_ECDH_ECDSA_WITH_AES_128_CBC_SHA                 "ECDH-ECDSA-AES128-SHA"
#define TLS_ECDHE_RSA_WITH_AES_256_CBC_SHA                  "ECDHE-RSA-AES256-SHA"
#define TLS_ECDH_RSA_WITH_AES_256_CBC_SHA                   "ECDH-RSA-AES256-SHA"
#define TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA                  "ECDHE-RSA-AES128-SHA"
#define TLS_ECDH_RSA_WITH_AES_128_CBC_SHA                   "ECDH-RSA-AES128-SHA"
#define TLS_ECDHE_ECDSA_WITH_AES_128_CCM                    "ECDHE-ECDSA-AES128-CCM"
#define TLS_ECDHE_ECDSA_WITH_AES_128_CCM_8                  "ECDHE-ECDSA-AES128-CCM-8"
#define TLS_ECDHE_ECDSA_WITH_AES_256_CCM_8                  "ECDHE-ECDSA-AES256-CCM-8"
#define TLS_RSA_WITH_AES_128_CCM_8                          "AES128-CCM-8"
#define TLS_RSA_WITH_AES_256_CCM_8                          "AES256-CCM-8"
#define TLS_RSA_WITH_AES_256_CBC_SHA256                     "AES256-SHA256"
#define TLS_RSA_WITH_AES_128_CBC_SHA256                     "AES128-SHA256"
#define TLS_RSA_WITH_AES_256_CBC_SHA                        "AES256-SHA"
#define TLS_RSA_WITH_AES_128_CBC_SHA                        "AES128-SHA"

USHORT CTOS_STLS_SES_SetCipherList(IN USHORT SES_ID, IN BYTE* pListString, IN USHORT ListLen);

USHORT CTOS_STLS_CTX_SetCipherList(IN USHORT CTX_ID, IN BYTE* pListString, IN USHORT ListLen);

//=============================================================

USHORT CTOS_STLS_SES_SetTimeout(IN USHORT SES_ID, IN USHORT Timeout);

USHORT CTOS_STLS_CTX_SetTimeout(IN USHORT CTX_ID, IN USHORT Timeout);

//=============================================================

#define d_STLS_VERIFY_NONE                  0
#define d_STLS_VERIFY_PEER                  1

USHORT CTOS_STLS_SES_SetVerificationMode(IN USHORT SES_ID, IN USHORT VerificationMode);

USHORT CTOS_STLS_CTX_SetVerificationMode(IN USHORT CTX_ID, IN USHORT VerificationMode);

//=============================================================

typedef struct
{
    BYTE Version; /* should be 0x00, 0x01 */

    BOOL Blocking; /* blocking I/O */

    struct
    {
        USHORT IPLen;
        BYTE *IP;
        INT Port;
    }Host;

}CTOS_STLS_SETSOCKET;

USHORT CTOS_STLS_SES_SetSocket(IN USHORT SES_ID, CTOS_STLS_SETSOCKET* pSetSocket);
USHORT CTOS_STLS_SES_SetSocketOpt(IN USHORT SES_ID, int level, int optname, void *optval, unsigned int optlen);

//=============================================================

USHORT CTOS_STLS_SES_Connect(IN USHORT SES_ID);

USHORT CTOS_STLS_SES_Disconnect(IN USHORT SES_ID);

USHORT CTOS_STLS_SES_Pending(IN USHORT SES_ID, OUT INT* pLength);

USHORT CTOS_STLS_SES_Read(IN USHORT SES_ID, OUT BYTE* pData, INOUT INT* pLength);

USHORT CTOS_STLS_SES_Write(IN USHORT SES_ID, IN BYTE* pData, INOUT INT* pLength);

USHORT CTOS_STLS_SES_GetErrorMessage(IN USHORT SES_ID, OUT BYTE* pErrMsg);

//=============================================================

#define d_STLS_TYPE_PEM                  0

USHORT CTOS_STLS_Profile_Create(IN USHORT profileID, IN INT exponent, IN INT bits);
USHORT CTOS_STLS_Profile_GetCSR(IN USHORT profileID, OUT BYTE* pCSR, INOUT USHORT* CSRLen, IN USHORT Type);
USHORT CTOS_STLS_Profile_Delete(IN USHORT profileID);
USHORT CTOS_STLS_Profile_List(OUT USHORT* counter, OUT USHORT* pProfileID);
USHORT CTOS_STLS_Profile_SetCA(IN USHORT profileID, IN BYTE* pCA, IN USHORT CALen, IN USHORT Type);
USHORT CTOS_STLS_Profile_GetCA(IN USHORT profileID, IN BYTE* pCA, INOUT USHORT* CALen, IN USHORT Type);
USHORT CTOS_STLS_Profile_SetCRT(IN USHORT profileID, IN BYTE* pCRT, IN USHORT CRTLen, IN USHORT Type);
USHORT CTOS_STLS_Profile_GetCRT(IN USHORT profileID, IN BYTE* pCRT, INOUT USHORT* CRTLen, IN USHORT Type);

USHORT CTOS_STLS_CTX_LoadFromProfile(IN USHORT CTX_ID, IN USHORT profileID);

USHORT CTOS_STLS_Profile_SetCSRInfo(IN USHORT profileID, IN BYTE* pCSRInfo, IN USHORT CSRInfoLen);

#endif /* __CTOS_STLS_H__ */
