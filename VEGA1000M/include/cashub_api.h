#ifndef __CASHUB_API_H__
#define __CASHUB_API_H__

#ifdef	__cplusplus
extern "C" {
#endif

//This header file is for user AP.

#define d_CASHUB_INFO_TYPE_DOWNLOADED_AP				0x00
#define d_CASHUB_INFO_TYPE_DOWNLOADED_FW				0x01
#define d_CASHUB_INFO_FILE_TYPE_UNINSTALL_AP			0x02

#define d_OK 								0x0000
#define d_SUCCESS							0x0000

//Error code
#define d_ERR_CASHUB_LIB_DATA_TOO_LARGE				0x4300
#define d_ERR_CASHUB_LIB_NULL_POINTER				0x4301
#define d_ERR_CASHUB_LIB_FTOK_FAIL					0x4302
#define d_ERR_CASHUB_LIB_SHMGET_FAIL				0x4303
#define d_ERR_CASHUB_LIB_SHMAT_FAIL					0x4304
#define d_ERR_CASHUB_LIB_IPC_FAIL					0x4305
#define d_ERR_CASHUB_LIB_PATH_ILLEGAL				0x4306
#define d_ERR_CASHUB_LIB_UNSUPPORTED				0x4307
#define d_ERR_CASHUB_LIB_GET_JSON_OBJECT_FAIL		0x4308
#define d_ERR_CASHUB_LIB_WRONG_JSON_TYPE			0x4309
#define d_ERR_CASHUB_LIB_CREATE_JSON_FAIL			0x430A
#define d_ERR_CASHUB_LIB_UNEXPECTED_JSON_CONTENT	0x430B
#define d_ERR_CASHUB_LIB_DETACH_FROM_JSON_OBJECT_FAIL	0x430C
#define d_ERR_CASHUB_LIB_PARSE_JSON_FAIL			0x430D
#define d_ERR_CASHUB_LIB_GET_ARRAY_ITEM_FAIL		0x430E
#define d_ERR_CASHUB_LIB_GET_FILE_SIZE_ZERO			0x430F
#define d_ERR_CASHUB_LIB_TAG_NOT_FIND				0x4310
#define d_ERR_CASHUB_LIB_WRONG_PROCESS_TYPE			0x4311
#define d_ERR_CASHUB_LIB_ALLOC_FAIL					0x4312
#define d_ERR_CASHUB_LIB_BUF_SIZE_NOT_ENOUGH		0x4313
#define d_ERR_CASHUB_LIB_PRM_INFO_NOT_FOUND			0x4314
#define d_ERR_CASHUB_LIB_CASHUB_IS_DISABLED			0x4315
#define d_ERR_CASHUB_LIB_DUPLICATE_JSON_FAIL		0x4316
#define d_ERR_CASHUB_LIB_UNEXPECTED_PARAMETER		0x4317
#define d_ERR_CASHUB_LIB_WRONG_INSTALL_MODE			0x4318


#define d_ERR_CASHUB_DAEMON_UNEXPECTED_LENGTH           0x5300
#define d_ERR_CASHUB_DAEMON_CBWRITE                     0x5301
#define d_ERR_CASHUB_DAEMON_ALLOC	                    0x5302
#define d_ERR_CASHUB_DAEMON_TAG_NOT_FOUND				0x5303
#define d_ERR_CASHUB_DAEMON_GET_JSON_OBJECT_FAIL		0x5304
#define d_ERR_CASHUB_DAEMON_WRONG_JSON_TYPE				0x5305
#define d_ERR_CASHUB_DAEMON_CREATE_JSON_FAIL			0x5306
#define d_ERR_CASHUB_DAEMON_UNEXPECTED_JSON_CONTENT		0x5307
#define d_ERR_CASHUB_DAEMON_DETACH_FROM_JSON_OBJECT_FAIL	0x5308
#define d_ERR_CASHUB_DAEMON_PARSE_JSON_FAIL				0x5309
#define d_ERR_CASHUB_DAEMON_GET_ARRAY_ITEM_FAIL			0x530A
#define d_ERR_CASHUB_DAEMON_GET_FILE_SIZE_ZERO			0x530B
#define	d_ERR_CASHUB_DAEMON_FILE_ID_NOT_EXIST			0x530C
#define d_ERR_CASHUB_DAEMON_BUF_SIZE_NOT_ENOUGH			0x530D
#define d_ERR_CASHUB_DAEMON_NOT_ALLOWED_PATH			0x530E
#define d_ERR_CASHUB_DAEMON_OPEN_NETWORK_FAIL			0x530F
#define d_ERR_CASHUB_DAEMON_PARSE_JSON_FILE_FAIL		0x5310
#define d_ERR_CASHUB_DAEMON_NO_BILLING_DATA				0x5311
#define d_ERR_CASHUB_DAEMON_UNEXPECTED_PARAMETER		0x5312
#define d_ERR_CASHUB_DAEMON_EXCEED_LIMIT				0x5313

//External Kitting Tag
#define d_CASHUB_KITTING_URL                                    0x01
#define d_CASHUB_KITTING_PORT                                   0x02
#define d_CASHUB_KITTING_ACTIVATION_CODE                        0x03
#define d_CASHUB_KITTING_BINDING                                0x04
#define d_CASHUB_KITTING_METHOD 	                            0x05
#define d_CASHUB_KITTING_TRANSFER 	                            0x06
#define d_CASHUB_KITTING_SELF_DEFINED_ID 	            		0x07

//Kitting Method Value
#define d_KITTING_METHOD_NORMAL                                     0x00
#define d_KITTING_METHOD_CSV                                        0x01

//External Config Tag
#define d_CASHUB_CONFIG_ENABLE                          0x04
#define d_CASHUB_CONFIG_BOOT_CONNECT                    0x05
#define d_CASHUB_CONFIG_RKL_FUNCTION					0x07
#define d_CASHUB_CONFIG_INSTALLATION_MODE				0x0A
#define d_CASHUB_CONFIG_TRADEYE_HOST                    0x10 
#define d_CASHUB_CONFIG_TRADEYE_PORT                    0x11
#define d_CASHUB_CONFIG_HTTPS                           0x17 
#define d_CASHUB_CONFIG_TRADEYE_HTTPS                   0x18 
#define d_CASHUB_CONFIG_TABLES                          0x1A
#define d_CASHUB_CONFIG_REPORT_HOST                     0x1D 
#define d_CASHUB_CONFIG_REPORT_PORT                     0x1E 
#define d_CASHUB_CONFIG_REPORT_HTTPS                    0x1F
#define d_CASHUB_CONFIG_NTP_ENABLE                      0x22

//Vending Service
#define d_CASHUB_VS_STATUS_RECEIVED		0x01
#define d_CASHUB_VS_STATUS_SUCCESS		0x02
#define d_CASHUB_VS_STATUS_FAIL			0x03
#define d_CASHUB_VS_STATUS_NO_TASK		0xCC
#define d_CASHUB_VS_PAYLOAD_FORMAT_DEX	"dex"

//CTMSD Status
#define d_CASHUB_STATE_UNFINISHED					0x7400
#define d_CASHUB_STATE_FINISHED						0x7401
#define d_CASHUB_STATE_BUSY							0x7402
#define d_CASHUB_STATE_READY_TO_UPDATE				0x7403

//Log Type
#define d_LOG_EX_TYPE_INSTALLATION_HISTORY              0x00
#define d_LOG_EX_TYPE_RKI_LOG                           0x01

//JSON Key
#define d_CASHUB_JSON_KEY_STATE			"State"
#define d_CASHUB_JSON_KEY_TASK			"Task"
#define d_CASHUB_JSON_KEY_CASHUB_STATUS "CashubStatus"
#define d_CASHUB_JSON_KEY_STEP			"Step"
#define d_CASHUB_JSON_KEY_PROGRESS_RATE	"ProgressRate"
#define d_CASHUB_JSON_KEY_TYPE          "Type"
#define d_CASHUB_JSON_KEY_VERSION       "Version"
#define d_CASHUB_JSON_KEY_PACKAGE_NAME  "PackageName"

//Define step
#define d_CASHUB_PROCESS_IDLE                         0xFF
#define d_CASHUB_PROCESS_SETUP                        0x00
#define d_CASHUB_PROCESS_HEARTBEAT                    0x01
#define d_CASHUB_PROCESS_AUTHENTICATE                 0x02
#define d_CASHUB_PROCESS_TASK                         0x03
#define d_CASHUB_PROCESS_DOWNLOAD_FW                  0x04
#define d_CASHUB_PROCESS_DOWNLOAD_AP                  0x05
#define d_CASHUB_PROCESS_UPLOAD                       0x06
#define d_CASHUB_PROCESS_DIAGNOSTIC                   0x07
#define d_CASHUB_PROCESS_MONITOR                      0x08
#define d_CASHUB_PROCESS_DOWNLOAD_SETTING             0x09
#define d_CASHUB_PROCESS_INSTALL_REPORT               0x0A
#define d_CASHUB_PROCESS_TAMPER                       0x0B
#define d_CASHUB_PROCESS_KITTING                      0x0C
#define d_CASHUB_PROCESS_INSTALL                      0x0D
#define d_CASHUB_PROCESS_APPLY_SETTING                0x0E
#define d_CASHUB_PROCESS_SETTING_REPORT               0x0F
#define d_CASHUB_PROCESS_PREPARE_UNINSTALL            0x10
#define d_CASHUB_PROCESS_UNINSTALL                    0x11
#define d_CASHUB_PROCESS_UNINSTALL_REPORT             0x12
#define d_CASHUB_PROCESS_MESSAGE                      0x13
#define d_CASHUB_PROCESS_MESSAGE_REPORT               0x14
#define d_CASHUB_PROCESS_DOWNLOAD_PRM                 0x15
#define d_CASHUB_PROCESS_BILLING                      0x16
#define d_CASHUB_PROCESS_CKIT                         0x17
#define d_CASHUB_PROCESS_APP_LOG_AUTO_UPLOAD          0x18

//Proxy Structure
typedef struct {

	BYTE bProxyEnable;                       //1 : Enable, 0 : Disable
	BYTE baProxyHost[256];
	USHORT usProxyPort;
	
}__attribute__((packed)) CASHUB_ProxyInfo;

USHORT CTOS_CASHUBInit(void);
USHORT CTOS_CASHUBSetConfig(IN BYTE tag, IN void *pstConfig, IN USHORT usConfigLen);
USHORT CTOS_CASHUBGetConfig(IN BYTE tag, OUT void *pstConfig, INOUT USHORT *pusConfigLen);
USHORT CTOS_CASHUBReadLog(OUT BYTE **pbaLogBuf);
USHORT CTOS_CASHUBGetPollingStatus(OUT USHORT *pusCASHUBState, OUT BYTE **pbaCASHUBTask);
USHORT CTOS_CASHUBGetPollingStatusEx(OUT BYTE **pbaCASHUBStatus);
USHORT CTOS_CASHUBGetFileInfo(IN BYTE bInfoType, IN BYTE bFileIndex, OUT BYTE **pbaFileInfo);
USHORT CTOS_CASHUBConnect(void);
USHORT CTOS_CASHUBGetVersion(OUT BYTE *pbaCASHUBVer, INOUT USHORT *pusCASHUBVerLen ,OUT BYTE *pbaLibCASHUBVer, INOUT USHORT *pusLibCASHUBVerLen);
USHORT CTOS_CASHUBReset(void);
USHORT CTOS_CASHUBSetKittingInfo(IN BYTE tag, IN void *pKittingItem, IN USHORT usKittingItemLen);
USHORT CTOS_CASHUBGetKittingInfo(IN BYTE tag, OUT void *pKittingItem, INOUT USHORT *pusKittingItemLen);
USHORT CTOS_CASHUBKitting(void);
USHORT CTOS_CASHUBGetKittingStatus(OUT BYTE *pbRunning, OUT USHORT *pusStatus);
USHORT CTOS_CASHUBGetMessage(OUT BYTE *pbaNew, OUT BYTE *pbPriority, OUT BYTE **pbaTitle, OUT BYTE **pbaMessage);
USHORT CTOS_CASHUBGetMessageV2(OUT BYTE **pbaMessage);
USHORT CTOS_CASHUBGetPRMInfo(OUT BYTE **pbaPRMInfo);
USHORT CTOS_CASHUBSetProxyInfo(IN CASHUB_ProxyInfo stProxyInfo);
USHORT CTOS_CASHUBGetProxyInfo(OUT CASHUB_ProxyInfo *pstProxyInfo);
USHORT CTOS_CASHUBReadLogExCount(IN BYTE bLogType, OUT USHORT *pusCount);
USHORT CTOS_CASHUBReadLogEx(IN BYTE bLogType, IN USHORT usIndex, OUT BYTE **pbaLogBuf);
USHORT CTOS_CASHUBUpdate(void);
USHORT CTOS_CASHUBGetUpdateStatus(OUT USHORT *pusCASHUBState);
USHORT CTOS_CASHUBUploadFile(IN BYTE *pbaFilePath);
USHORT CTOS_CASHUBGetUploadFileStatus(OUT USHORT *pusCASHUBState, OUT USHORT *pusCASHUBReturn);
USHORT CTOS_CASHUBBinding(void);
USHORT CTOS_CASHUBLogin(void);
USHORT CTOS_CASHUBGetSelectionSettings(OUT BYTE **pbaPayload);
USHORT CTOS_CASHUBReplySelectionSettings(IN ULONG ulTaskId, IN BYTE bStatus, IN BYTE *pbaErrMsg, IN BYTE *pbaPayloadFormat, IN BYTE *pbaPayload);
USHORT CTOS_CASHUBReportSelectionSettings(IN BYTE *pbaPayloadFormat, IN BYTE *pbaPayload);

#ifdef	__cplusplus
}
#endif

#endif
