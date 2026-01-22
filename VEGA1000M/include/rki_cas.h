#ifndef RKL_API_H
#define RKL_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include "typedef.h"

#define IN
#define OUT
#define INOUT

#define d_CONFIG_ID_APP_VERSION                     0
#define d_CONFIG_ID_CONFIG_FILE_VERSION             1
#define d_CONFIG_ID_RKL_SERVER_IP                   2
#define d_CONFIG_ID_RKL_SERVER_PORT                 3
#define d_CONFIG_ID_CERT_SIGN_SERVER_IP             4
#define d_CONFIG_ID_CERT_SIGN_SERVER_PORT           5
#define d_CONFIG_ID_RKL_STLS_ENABLE                 6
#define d_CONFIG_ID_RKL_STLS_SETPROFILE             7

#define d_CONFIG_ID_VC_DEVICE_GROUP                 100

unsigned short CTOS_RKL_ConfigurationGet(IN unsigned short ConfigID, OUT unsigned short *para_len, OUT void *para);
unsigned short CTOS_RKL_ConfigurationSet(IN unsigned short ConfigID, IN unsigned short para_len, IN void *para);

/*
 * [IN] pID : Specified Loading Key ID.
 *            if NULL, it would use default Device Group
 */
unsigned short CTOS_RKL_Start(IN unsigned char *pID);

#define d_RKL_STATUS_NUMBER_OK                                (0)
#define d_RKL_STATUS_NUMBER_COMMUNICATION                     (1)
#define d_RKL_STATUS_NUMBER_REQ_TO_VC_SIGNING_HOST    	      (2)
#define d_RKL_STATUS_NUMBER_READ_CONFIGURE_FILE               (3)
#define d_RKL_STATUS_NUMBER_COMMAND_REQUEST                   (4)
#define d_RKL_STATUS_NUMBER_REQ_TO_VC_KEY_EXCHANGE_HOST       (5)
#define d_RKL_STATUS_NUMBER_VERIFY_CERTIFICATE	              (6)
#define d_RKL_STATUS_NUMBER_REQ_TO_RELAY_HOST	              (7)
#define d_RKL_STATUS_NUMBER_PROCESSING                        (43)
typedef struct
{
    IN unsigned char Version; // should be 0x00 or 0x01
    OUT unsigned int uiCurrentStatus;
    OUT unsigned char baStatusDescription[256];
}RKIAD_STATUS_PARA;
unsigned short CTOS_RKL_StatusGet(RKIAD_STATUS_PARA *para);

void CTOS_RKL_LibVersionGet(unsigned char Version[16]);

unsigned short CTOS_RKL_TerminalPKGet(OUT unsigned char *pPKData, INOUT unsigned short *pusLen);

typedef struct
{
    OUT unsigned char keyname[64];
    OUT unsigned short keyset;
    OUT unsigned short keyindex;
    OUT unsigned char owner[64];
}KEY_LOADING_RESULT_PARA;
unsigned short CTOS_RKL_LoadingResultGet(INOUT unsigned short *pusSize, OUT KEY_LOADING_RESULT_PARA Result[]);


/*
 * [IN] Fullname : absolute path of the configure file
 */
//unsigned short CTOS_RKL_ConfigureFileSet(IN char *Fullname);

#ifdef __cplusplus
}
#endif

#endif /* RKL_API_H */
