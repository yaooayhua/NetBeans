#ifndef __CTOS_KMS2_H__
#define __CTOS_KMS2_H__

#include "typedef.h"

#ifdef	__cplusplus
extern "C" {
#endif

/****************************************************************
 * KMS2 Error Code
 ****************************************************************/
#define d_KMS2_INVALID_PARA		  0x2901
#define d_KMS2_FAILED			  0x2902
#define d_KMS2_SYSTEM_ERROR		  0x2903
#define d_KMS2_NOT_OWNER		  0x2904
#define d_KMS2_KEY_NOT_EXIST		  0x2905
#define d_KMS2_KEYTYPE_INCORRECT	  0x2906
#define d_KMS2_KEY_NOT_ALLOWED		  0x2907
#define d_KMS2_KEY_VERIFY_INCORRECT	  0x2908
#define d_KMS2_NOT_SUPPORTED		  0x2909
#define d_KMS2_CERTIFICATE_INCORRECT	  0x290A
#define d_KMS2_HASH_INCORRECT		  0x290B
#define d_KMS2_CERTIFICATE_PARA_INCORRECT 0x290C
#define d_KMS2_INSUFFICIENT_BUFFER	  0x290D
#define d_KMS2_DUKPT_KEY_NOT_GENERATED	  0x290E
#define d_KMS2_GET_PIN_ABORT		  0x290F
#define d_KMS2_GET_PIN_TIMEOUT		  0x2910
#define d_KMS2_GET_PIN_NULL_PIN		  0x2911
#define d_KMS2_PKCS_FORMAT_ERROR	  0x2912
#define d_KMS2_KEY_VALUE_NOT_UNIQUE	  0x2913
#define d_KMS2_KEY_TYPE_NOT_MATCH	  0x2914
#define d_KMS2_DUKPT_KEY_EXPIRED	  0x2915
#define d_KMS2_PURPOSE_NOT_UNIQUE	  0x2916
#define d_KMS2_FUNCTION_IS_FORBIDDEN	  0x2917
#define d_KMS2_GET_PIN_EXHAUSTION	  0x2918

#define d_KMS2_CONFIRM_PIN_NOT_MATCH 0x2920

#define d_KMS2_ERR_PATH_ILLEGAL 0x29FA
#define d_KMS2_ERR_UNSUPPORTED	0x29FB
#define d_KMS2_ERR_FTOK_FAIL	0x29FC
#define d_KMS2_ERR_SHMGET_FAIL	0x29FD
#define d_KMS2_ERR_SHMAT_FAIL	0x29FE
#define d_KMS2_ERR_IPC_FAIL	0x29FF

/****************************************************************
 * Reserved Keys for System
 ****************************************************************/
#define KMS2_RESERVED_KEY_SETS_0000  0x0000
#define KMS2_RESERVED_KEY_SETS_START 0xFF00
#define KMS2_RESERVED_KEY_SETS_END   0xFFFF

/****************************************************************
 * Key Management
 ****************************************************************/
USHORT CTOS_KMS2Init(void);
USHORT CTOS_KMS2SelfTest(void);
USHORT CTOS_KMS2KeyCheckAll(void);
USHORT CTOS_KMS2KeyCheck(IN USHORT KeySet, IN USHORT KeyIndex);
USHORT CTOS_KMS2KeyDeleteAll(void);
USHORT CTOS_KMS2KeyDelete(IN USHORT KeySet, IN USHORT KeyIndex);

typedef struct {
	/**
	 * Should be 0x00 or 0x01
	 */
	IN BYTE Version;

	struct {
		IN USHORT KeySet;
		IN USHORT KeyIndex;
	} Source1;

	struct {
		IN USHORT KeySet;
		IN USHORT KeyIndex;
	} Source2;

} CTOS_KMS2KEYSWAP_PARA;

USHORT CTOS_KMS2KeySwap(CTOS_KMS2KEYSWAP_PARA *para);

#define d_KMS2_KEY_RESULT_MAX_COUNT (600)

typedef struct {
	USHORT KeySet;
	USHORT KeyIndex;
	USHORT KeyResult; /* 0x00 : key OK, 0x01 : integrity error */
} CTOS_KMS2KEYCHECKGETRESULT_PARA;

USHORT CTOS_KMS2KeyCheckGetResult(OUT USHORT *ResultCount, OUT CTOS_KMS2KEYCHECKGETRESULT_PARA *ResultData, INOUT USHORT *DataLen);

/****************************************************************
 * Key Information
 ****************************************************************/
#define KMS2_HASH_ALGORITHM_SHA1   0x00
#define KMS2_HASH_ALGORITHM_SHA256 0x01

typedef struct {
	/**
	 * Should be 0x00 or 0x01
	 */
	IN BYTE Version;

	struct {
		IN USHORT KeySet;
		IN USHORT KeyIndex;
		/**
		 * Only used for KeyType 3DES/3DES-DUKPT/AES/AES-DUKPT
		 */
		IN BYTE CVLen;
		/**
		 * Only used for KeyType RSA
		 */
		IN BYTE HashAlgorithm;
	} Input;

	struct {
		OUT BYTE KeyType;
		OUT BYTE KeyVersion;
		OUT DWORD KeyAttribute;
		OUT USHORT KeyLength;
		/**
		 * Only used for KeyType 3DES/3DES-DUKPT/AES/AES-DUKPT
		 */
		OUT BYTE *pCV;
		/**
		 * Only used for KeyType RSA
		 */
		OUT USHORT KeyExponentLength;
		/**
		 * Only used for KeyType RSA
		 * Calculated with the following input data in order:
		 * 	Modulus (n)
		 * 	Public Exponent (e)
		 * 	Private Exponent (d)
		 */
		OUT BYTE *pHash;
	} Output;

} CTOS_KMS2KEYGETINFO_PARA;

USHORT CTOS_KMS2KeyGetInfo(CTOS_KMS2KEYGETINFO_PARA *para);

USHORT CTOS_KMS2DUKPTGetKSN(IN USHORT KeySet, IN USHORT KeyIndex, OUT BYTE *pKSN, INOUT BYTE *KSNLen);

/**
 * Key Check Value Method
 */
typedef enum {
	KMS2_KCV_METHOD_ECB = 0,
	KMS2_KCV_METHOD_CMAC,
} KMS2_KCV_METHOD;

typedef struct {
	struct {
		USHORT KeySet;
		USHORT KeyIndex;
		BYTE KCVMethod;
	} Input;

	struct {
		BYTE KCVLen;
		BYTE *pKCVData;
	} Output;

} CTOS_KMS2GETKCV_PARA;

USHORT CTOS_KMS2GetKCV(INOUT CTOS_KMS2GETKCV_PARA *para);

/****************************************************************
 * Key Inject
 ****************************************************************/

typedef struct {
	/**
	 * Should be 0x00 or 0x01
	 */
	IN BYTE Version;

	struct {
		IN USHORT KeySet;
		IN USHORT KeyIndex;
	} Info;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
	} Protection;

	struct {
		IN USHORT KeyLength;
		IN BYTE *pKeyData;
	} Value;

} CTOS_KMS2KEYWRITEBYTR31_PARA;

USHORT CTOS_KMS2KeyWriteByTR31(CTOS_KMS2KEYWRITEBYTR31_PARA *para);

/****************************************************************
 * PIN Cipher
 ****************************************************************/
/**
 * PIN Block Type
 */
#define KMS2_PINBLOCKTYPE_ANSI_X9_8_ISO_0 0x00
#define KMS2_PINBLOCKTYPE_ANSI_X9_8_ISO_1 0x01
#define KMS2_PINBLOCKTYPE_ANSI_X9_8_ISO_2 0x02
#define KMS2_PINBLOCKTYPE_ANSI_X9_8_ISO_3 0x03
#define KMS2_PINBLOCKTYPE_ANSI_X9_8_ISO_4 0x04
/**
 * PIN Cipher Method
 */
#define KMS2_PINCIPHERMETHOD_ECB 0x00

#define KMS2_PINCIPHERMETHOD_EMV_OFFLINE_PIN 0x02
/**
 * PIN Clear Method
 */
#define KMS2_PIN_CLEAR_METHOD_ONE_PIN 0x00
#define KMS2_PIN_CLEAR_METHOD_ALL_PIN 0x01

typedef struct {
	/**
	 * Should be 0x00 or 0x01
	 */
	IN BYTE Version;

	struct {
		IN BYTE BlockType;
		IN BYTE PINDigitMaxLength;
		IN BYTE PINDigitMinLength;
	} PIN_Info;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;
		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		IN BYTE InLength;
		IN BYTE *pInData;
	} AdditionalData;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		INOUT USHORT EncryptedBlockLength;
		OUT BYTE *pEncryptedBlock;
		OUT BYTE PINDigitActualLength;
	} PINOutput;

	struct {
		IN DWORD Timeout;
		IN BYTE AsteriskPositionX;
		IN BYTE AsteriskPositionY;
		IN BYTE NULLPIN;
		IN int (*piTestCancel)(void);
	} Control;

} CTOS_KMS2PINGET_PARA;

typedef struct {
	/**
	 * Should be 0x02
	 */
	IN BYTE Version;

	struct {
		IN BYTE BlockType;
		IN BYTE PINDigitMaxLength;
		IN BYTE PINDigitMinLength;
	} PIN_Info;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;
		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		IN BYTE InLength;
		IN BYTE *pInData;
	} AdditionalData;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		INOUT USHORT EncryptedBlockLength;
		OUT BYTE *pEncryptedBlock;
		OUT BYTE PINDigitActualLength;
	} PINOutput;

	struct {
		IN DWORD Timeout;
		IN BYTE NULLPIN;
	} Control;

	struct {
		void (*OnGetPINDigit)(BYTE NoDigits);
		void (*OnGetPINCancel)(void);
		void (*OnGetPINBackspace)(BYTE NoDigits);
	} EventFunction;

} CTOS_KMS2PINGET_PARA_VERSION_2;

typedef struct {
	/**
	 * Should be 0x03
	 */
	IN BYTE Version;

	struct {
		IN BYTE BlockType;
		IN BYTE PINDigitMaxLength;
		IN BYTE PINDigitMinLength;
	} PIN_Info;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;
		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		IN BYTE InLength;
		IN BYTE *pInData;
	} AdditionalData;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		INOUT USHORT EncryptedBlockLength;
		OUT BYTE *pEncryptedBlock;
		OUT BYTE PINDigitActualLength;
	} PINOutput;

	struct {
		IN DWORD Timeout;
		IN BYTE NULLPIN;
		IN int (*piTestCancel)(void);
	} Control;

	struct {
		void (*OnGetPINDigit)(BYTE NoDigits);
		void (*OnGetPINCancel)(void);
		void (*OnGetPINBackspace)(BYTE NoDigits);
	} EventFunction;

} CTOS_KMS2PINGET_PARA_VERSION_3;

typedef struct {
	/**
	 * Should be 0x04
	 */
	IN BYTE Version;

	struct {
		IN BYTE BlockType;
		IN BYTE PINDigitMaxLength;
		IN BYTE PINDigitMinLength;
	} PIN_Info;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;
		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		IN BYTE InLength;
		IN BYTE *pInData;
	} AdditionalData;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		INOUT USHORT EncryptedBlockLength;
		OUT BYTE *pEncryptedBlock;
		OUT BYTE PINDigitActualLength;
	} PINOutput;

	struct {
		IN DWORD Timeout;
		IN BYTE NULLPIN;
		IN int (*piTestCancel)(void);
	} Control;

	struct {
		void (*OnGetPINDigit)(BYTE NoDigits);
		void (*OnGetPINCancel)(void);
		void (*OnGetPINBackspace)(BYTE NoDigits);
		void (*OnGetPINOtherKeys)(BYTE bFunctionKey);
	} EventFunction;

} CTOS_KMS2PINGET_PARA_VERSION_4;

typedef struct {
	/**
	 * Should be 0x05
	 */
	IN BYTE Version;

	struct {
		IN BYTE BlockType;
		IN BYTE PINDigitMaxLength;
		IN BYTE PINDigitMinLength;
	} PIN_Info;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;
		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		IN BYTE InLength;
		IN BYTE *pInData;
	} AdditionalData;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		INOUT USHORT EncryptedBlockLength;
		OUT BYTE *pEncryptedBlock;
		OUT BYTE PINDigitActualLength;
	} PINOutput;

	struct {
		IN DWORD Timeout;
		IN BYTE NULLPIN;
		IN int (*piTestCancel)(void);
		IN DWORD FirstKeyEntryTimeout;
	} Control;

	struct {
		void (*OnGetPINDigit)(BYTE NoDigits);
		void (*OnGetPINCancel)(void);
		void (*OnGetPINBackspace)(BYTE NoDigits);
		void (*OnGetPINOtherKeys)(BYTE bFunctionKey);
	} EventFunction;

} CTOS_KMS2PINGET_PARA_VERSION_5;

void CTOS_KMS2SetPinClearMethod(BYTE method);
USHORT CTOS_KMS2PINGet(CTOS_KMS2PINGET_PARA *para);

/****************************************************************
 * Data Cipher
 ****************************************************************/
#define KMS2_DATAENCRYPTCIPHERMETHOD_ECB 0x00
#define KMS2_DATAENCRYPTCIPHERMETHOD_CBC 0x01
#define KMS2_DATAENCRYPTCIPHERMETHOD_CFB 0x02

typedef struct {
	/**
	 * Should be 0x00 or 0x01
	 */
	IN BYTE Version;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;
		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		IN USHORT Length;
		IN BYTE *pData;
		IN USHORT ICVLength;
		IN BYTE *pICV;
	} Input;

	struct {
		OUT USHORT Length;
		OUT BYTE *pData;
	} Output;

} CTOS_KMS2DATAENCRYPT_PARA;

typedef struct {
	/**
	 * Should be 0x02
	 */
	IN BYTE Version;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;
		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		IN USHORT Length;
		IN BYTE *pData;
		IN USHORT ICVLength;
		IN BYTE *pICV;
	} Input;

	struct {
		OUT USHORT Length;
		OUT BYTE *pData;
		OUT BYTE KSNLen;
		OUT BYTE *pKSN;
	} Output;

} CTOS_KMS2DATAENCRYPT_PARA_VERSION_2;

USHORT CTOS_KMS2DataEncrypt(CTOS_KMS2DATAENCRYPT_PARA *para);
USHORT CTOS_KMS2DataDecrypt(CTOS_KMS2DATAENCRYPT_PARA *para);

/****************************************************************
 * MAC Generate
 ****************************************************************/
#define KMS2_MACMETHOD_CBC   0x00
#define KMS2_MACMETHOD_X9_19 0x01
/**
 * Retail MAC is done in three or more calls:
 * 	START -> UPDATE ... UPDATE -> FINAL
 */
#define KMS2_MACMETHOD_X9_19_START  0x02
#define KMS2_MACMETHOD_X9_19_UPDATE 0x03
#define KMS2_MACMETHOD_X9_19_FINAL  0x04

typedef struct {
	/**
	 * Should be 0x00 or 0x01
	 */
	IN BYTE Version;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;
		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		BYTE Length;
		BYTE *pData;
	} ICV;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		IN USHORT Length;
		IN BYTE *pData;
	} Input;

	struct {
		OUT USHORT Length;
		OUT BYTE *pData;
	} Output;

} CTOS_KMS2MAC_PARA;

typedef struct {
	/**
	 * Should be 0x02
	 */
	IN BYTE Version;

	struct {
		IN USHORT CipherKeySet;
		IN USHORT CipherKeyIndex;
		IN BYTE CipherMethod;

		IN BYTE SK_Length;
		IN BYTE *pSK;
	} Protection;

	struct {
		BYTE Length;
		BYTE *pData;
	} ICV;

	struct {
		IN BOOL IsUseCurrentKey;
	} DUKPT_PARA;

	struct {
		IN USHORT Length;
		IN BYTE *pData;
	} Input;

	struct {
		OUT USHORT Length;
		OUT BYTE *pData;
		OUT BYTE KSNLen;
		OUT BYTE *pKSN;
	} Output;

} CTOS_KMS2MAC_PARA_VERSION_2;

USHORT CTOS_KMS2MAC(CTOS_KMS2MAC_PARA *para);

/****************************************************************
 * User Data
 ****************************************************************/
#define KMS2_USER_DATA_PAGE_SIZE     (1024)
#define KMS2_USER_DATA_PRIVATE_COUNT (16)
#define KMS2_USER_DATA_COMMON_COUNT  (64)

#define KMS2_PRIVATE_USER_DATA_MAX_SIZE (KMS2_USER_DATA_PRIVATE_COUNT * KMS2_USER_DATA_PAGE_SIZE)
#define KMS2_COMMON_USER_DATA_MAX_SIZE	(KMS2_USER_DATA_COMMON_COUNT * KMS2_USER_DATA_PAGE_SIZE)

USHORT CTOS_KMS2UserDataWrite(IN BOOL IsCommon, IN ULONG Offset, IN BYTE *pData, IN USHORT usLen);
USHORT CTOS_KMS2UserDataRead(IN BOOL IsCommon, IN ULONG Offset, OUT BYTE *pData, IN USHORT usLen);
USHORT CTOS_KMS2UserDataDelete(IN BOOL IsCommon);

/****************************************************************
 * AES DUKPT
 ****************************************************************/
/* Derived KeyUsage */
#define KMS2_DERIVEDKEYUSAGE_PINENCRYPTION		       0x01
#define KMS2_DERIVEDKEYUSAGE_MESSAGEAUTHENTICATIONGENERATION   0x02
#define KMS2_DERIVEDKEYUSAGE_MESSAGEAUTHENTICATIONVERIFICATION 0x03
#define KMS2_DERIVEDKEYUSAGE_MESSAGEAUTHENTICATIONBOTHWAYS     0x04
#define KMS2_DERIVEDKEYUSAGE_DATAENCRYPTIONENCRYPT	       0x05
#define KMS2_DERIVEDKEYUSAGE_DATAENCRYPTIONDECRYPT	       0x06
#define KMS2_DERIVEDKEYUSAGE_DATAENCRYPTIONBOTHWAYS	       0x07

/* Derived KeyType */
#define KMS2_DERIVEDKEYTYPE_2TDEA  0x00
#define KMS2_DERIVEDKEYTYPE_3TDEA  0x01
#define KMS2_DERIVEDKEYTYPE_AES128 0x02
#define KMS2_DERIVEDKEYTYPE_AES192 0x03
#define KMS2_DERIVEDKEYTYPE_AES256 0x04

typedef struct {
	IN BYTE Version; /* Should be 0x00 or 0x01 */

	struct {
		IN USHORT usKeySet;
		IN USHORT usKeyIndex;
	} Protection;

	struct {
		IN BYTE bCipherMethod;
		IN USHORT usICVLength;
		IN BYTE *pICV;
		IN USHORT usLength;
		IN BYTE *pData;
	} Input;

	struct {
		OUT USHORT usLength;
		OUT BYTE *pData;
		OUT USHORT usKSNLen;
		OUT BYTE *pKSN;
	} Output;

	struct {
		IN BOOL isUseCurrentKey;
		IN BYTE bDerivedKeyUsage;
		IN BYTE bDerivedKeyType;
	} Additional;

} CTOS_KMS2AESDUKPTDATAENCRYPT_PARA, CTOS_KMS2AESDUKPTDATADECRYPT_PARA, CTOS_KMS2AESDUKPTMAC_PARA;

typedef struct {
	IN BYTE Version; /* Should be 0x00 or 0x01 */

	struct {
		IN USHORT usKeySet;
		IN USHORT usKeyIndex;
	} Protection;

	struct {
		IN BYTE BlockType;
		IN BYTE PINDigitMaxLength;
		IN BYTE PINDigitMinLength;
	} PIN_Info;

	struct {
		IN USHORT usLength;
		IN BYTE *pData;
	} Input;

	struct {
		OUT USHORT usLength;
		OUT BYTE *pData;
		OUT USHORT usPINDigitLength;
		OUT USHORT usKSNLen;
		OUT BYTE *pKSN;
	} Output;

	struct {
		IN BOOL isUseCurrentKey;
		IN BYTE bDerivedKeyUsage;
		IN BYTE bDerivedKeyType;
	} Additional;

	struct {
		IN DWORD Timeout;
		IN BYTE AsteriskPositionX;
		IN BYTE AsteriskPositionY;
		IN BYTE NULLPIN;
		IN int (*piTestCancel)(void);
	} Control;

} CTOS_KMS2AESDUKPTPINGET_PARA;

typedef struct {
	IN BYTE Version; /* Should be 0x00 or 0x01 */

	struct {
		IN USHORT usKeySet;
		IN USHORT usKeyIndex;
	} Protection;

	struct {
		IN BYTE BlockType;
		IN BYTE PINDigitMaxLength;
		IN BYTE PINDigitMinLength;
	} PIN_Info;

	struct {
		IN USHORT usLength;
		IN BYTE *pData;
	} Input;

	struct {
		OUT USHORT usLength;
		OUT BYTE *pData;
		OUT USHORT usPINDigitLength;
		OUT USHORT usKSNLen;
		OUT BYTE *pKSN;
	} Output;

	struct {
		IN BOOL isUseCurrentKey;
		IN BYTE bDerivedKeyUsage;
		IN BYTE bDerivedKeyType;
	} Additional;

	struct {
		IN DWORD Timeout;
		IN BYTE NULLPIN;
		IN int (*piTestCancel)(void);
		IN DWORD FirstKeyEntryTimeout;
	} Control;

	struct {
		void (*OnGetPINDigit)(BYTE NoDigits);
		void (*OnGetPINCancel)(void);
		void (*OnGetPINBackspace)(BYTE NoDigits);
		void (*OnGetPINOtherKeys)(BYTE bFunctionKey);
	} EventFunction;

} CTOS_KMS2AESDUKPTPINGET_PARA_VERSION_2;

typedef struct {
	IN BYTE Version; /* Should be 0x00 or 0x01 */

	struct {
		IN USHORT usKeySet;
		IN USHORT usKeyIndex;
	} Protection;

	struct {
		IN BYTE BlockType;
		IN BYTE PINDigitMaxLength;
		IN BYTE PINDigitMinLength;
	} PIN_Info;

	struct {
		IN USHORT usLength;
		IN BYTE *pData;
	} Input;

	struct {
		OUT USHORT usLength;
		OUT BYTE *pData;
		OUT USHORT usPINDigitLength;
		OUT USHORT usKSNLen;
		OUT BYTE *pKSN;
	} Output;

	struct {
		IN BOOL isUseCurrentKey;
		IN BYTE bDerivedKeyUsage;
		IN BYTE bDerivedKeyType;
	} Additional;

	struct {
		IN DWORD Timeout;
		IN BYTE NULLPIN;
		IN int (*piTestCancel)(void);
		IN DWORD FirstKeyEntryTimeout;
		IN BOOL ConfirmPIN;
	} Control;

	struct {
		void (*OnGetPINDigit)(BYTE NoDigits);
		void (*OnGetPINCancel)(void);
		void (*OnGetPINBackspace)(BYTE NoDigits);
		void (*OnGetPINOtherKeys)(BYTE bFunctionKey);
		void (*OnConfirmPIN)(void);
	} EventFunction;

} CTOS_KMS2AESDUKPTPINGET_PARA_VERSION_3;

USHORT CTOS_KMS2AESDUKPTDataEncrypt(CTOS_KMS2AESDUKPTDATAENCRYPT_PARA *pCipherData);
USHORT CTOS_KMS2AESDUKPTDataDecrypt(CTOS_KMS2AESDUKPTDATADECRYPT_PARA *pCipherData);
USHORT CTOS_KMS2AESDUKPTMAC(CTOS_KMS2AESDUKPTMAC_PARA *pMacPara);
USHORT CTOS_KMS2AESDUKPTPINGet(CTOS_KMS2AESDUKPTPINGET_PARA *pPinGetPara);

#ifdef	__cplusplus
}
#endif

#endif /* __CTOS_KMS2_H__ */