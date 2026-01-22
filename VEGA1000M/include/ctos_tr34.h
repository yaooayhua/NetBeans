#ifndef TR34_H
#define TR34_H

#ifdef __cplusplus
extern "C" {
#endif
#include "typedef.h"

#define TR34_CREDENTIALTYPE_ROOT_CA_KDH					0x01
#define TR34_CREDENTIALTYPE_ROOT_CA_KRD					0x02
#define TR34_CREDENTIALTYPE_SUB_CA_KDH					0x04
#define TR34_CREDENTIALTYPE_SUB_CA_KRD					0x08
#define TR34_CREDENTIALTYPE_KDH 						0x10
#define TR34_CREDENTIALTYPE_KRD 						0x20

typedef struct
{
	IN BYTE Version;
	struct
	{
		IN USHORT ProfileSet;
		IN BYTE KeyType;
		IN BYTE KeyVersion;
	}Info;

	struct
	{
		IN USHORT	 Bits;
		IN USHORT 	ExponentLen;
		IN BYTE 	*pExponent;
	}Input;

	struct
	{
		OUT USHORT	 ModulusLen;
		OUT BYTE 	*pModulus;
	}Output;

}CTOS_TR34_PROFILEKEY_GEN_PARA;

typedef struct
{
	IN BYTE Version; // Should be 0x00 or 0x01

	struct
	{
		IN USHORT ProfileSet;
	}Input;

	struct
	{
		OUT BYTE KeyType;
		OUT BYTE KeyVersion;
		OUT DWORD KeyAttribute;
		OUT USHORT KeyLength;
		OUT BYTE baCV[32];
		OUT USHORT KeyExponentLength;
	}Output;

}CTOS_TR34_PROFILEKEY_GETINFO_PARA;

typedef struct
{
	IN BYTE Version;
	struct
	{
		IN USHORT ProfileSet;
	}Info;

	struct
	{
		OUT USHORT 	CSRDataLen;
		OUT BYTE 	*pCSRData;
	}Output;

}CTOS_TR34_PROFILEKEY_GETCSR_PARA;

USHORT CTOS_TR34_Init(void);
USHORT CTOS_TR34_GetLibVersion(OUT BYTE* pVersion, OUT USHORT *pVersionLen);
USHORT CTOS_TR34_Profile_Create(IN USHORT usProfileSet);
USHORT CTOS_TR34_Profile_Delete(IN USHORT usProfileSet);
USHORT CTOS_TR34_Profile_DeleteAll(void);

 USHORT CTOS_TR34_Profile_List(OUT USHORT *usCount, OUT BYTE *ProfileList);
USHORT CTOS_TR34_ProfileKey_Binding(IN USHORT usProfileSet, IN USHORT usKMSKeySet, IN USHORT usKMSKeyIndex);
USHORT CTOS_TR34_ProfileKey_Generate(IN BOOL boOverride, IN CTOS_TR34_PROFILEKEY_GEN_PARA *pProfileKeyGenPara);
USHORT CTOS_TR34_ProfileKey_Delete(IN USHORT usProfileSet);
USHORT CTOS_TR34_ProfileKey_GetInfo(IN CTOS_TR34_PROFILEKEY_GETINFO_PARA *pProfileKeyGetInfoPara);
USHORT CTOS_TR34_ProfileKey_GetCSR(IN CTOS_TR34_PROFILEKEY_GETCSR_PARA *pProfileKeyGetCSRPara);

typedef struct
{
	IN BYTE Version;
	struct
	{
		IN USHORT ProfileSet;
		IN USHORT CredentialIndex;
		IN BYTE CredentialType;
	}Info;

	struct
	{
		IN USHORT PEMDataLen;
		IN BYTE* pPEMData;
	}Input;

}CTOS_TR34_CREDENTIAL_STORE_PARA;

typedef struct
{
	IN BYTE Version;
	struct
	{
		IN USHORT ProfileSet;
		IN USHORT CredentialIndex;
	}Info;

	struct
	{
		OUT USHORT 	CredentialDataLen;
		OUT BYTE 	*pCredentialData;
	}Output;

}CTOS_TR34_CREDENTIAL_GET_PARA;

typedef struct
{
	IN BYTE Version;
	struct
	{
		IN USHORT ProfileSet;
		IN USHORT CredentialIndex;
	}Info;

	struct
	{
		IN USHORT FingerPrintMethod;
	}Input;

	struct
	{
		OUT BYTE CredentialType;
		OUT USHORT FingerPrintLen;
		OUT BYTE *pFingerPrint;
	}Output;

}CTOS_TR34_CREDENTIAL_GETINFO_PARA;

#define TR34_FINGERPRINTMETHOD_SHA256 0

typedef struct
{
	IN BYTE Version;
	struct
	{
		IN USHORT ProfileSet;
		IN BYTE CredentialType;
	}Info;

	struct
	{
		IN USHORT PEMDataLen;
		IN BYTE* pPEMData;
	}Input;

}CTOS_TR34_CREDENTIAL_VERIFYFILE_PARA;

typedef struct
{
	IN BYTE Version;
	struct
	{
		IN USHORT ProfileSet;
		IN USHORT CredentialIndex;
	}Info;

}CTOS_TR34_CREDENTIAL_VERIFYCREDENTIALINDEX_PARA;

#define TR34_CREDENTIALTYPE_ROOT_CA_KDH					0x01
#define TR34_CREDENTIALTYPE_ROOT_CA_KRD					0x02
#define TR34_CREDENTIALTYPE_SUB_CA_KDH					0x04
#define TR34_CREDENTIALTYPE_SUB_CA_KRD					0x08
#define TR34_CREDENTIALTYPE_KDH 						0x10
#define TR34_CREDENTIALTYPE_KRD 						0x20

USHORT CTOS_TR34_Credential_Store(IN CTOS_TR34_CREDENTIAL_STORE_PARA *pCredentialStorePara);
USHORT CTOS_TR34_Credential_Get(IN CTOS_TR34_CREDENTIAL_GET_PARA *pCredentialGetPara);
USHORT CTOS_TR34_Credential_GetInfo(IN CTOS_TR34_CREDENTIAL_GETINFO_PARA *pCredentialGetInfoPara);
USHORT CTOS_TR34_Credential_VerifyFile(IN CTOS_TR34_CREDENTIAL_VERIFYFILE_PARA *pCredentialVerifyFilePara);
USHORT CTOS_TR34_Credential_VerifyCredentialIndex(IN CTOS_TR34_CREDENTIAL_VERIFYCREDENTIALINDEX_PARA *pCredentialVerifyCredentialIndexPara);
USHORT CTOS_TR34_Credential_Delete(IN USHORT ProfileSet, IN USHORT CredentialIndex);
USHORT CTOS_TR34_Credential_DeleteAll(IN USHORT ProfileSet);

USHORT CTOS_TR34_Credential_List(IN USHORT ProfileSet, OUT USHORT *usCount, OUT BYTE *CredentialList);


typedef struct
{
	IN BYTE Version;
	struct
	{
		IN USHORT RNGLen;
		IN BYTE* pRNG;
	}Input;

	struct
	{
		OUT USHORT 	TokenLen;
		OUT BYTE 	*pToken;
	}Output;

}CTOS_TR34_TOKEN_GEN_RTKRD_PARA;

USHORT CTOS_TR34_TokenGenerate_RTKRD(IN CTOS_TR34_TOKEN_GEN_RTKRD_PARA *pToeknGenRTKRDPara);

typedef struct
{
    BYTE Version;
	struct
	{
		IN USHORT ProfileSet;
		IN USHORT KMSKeySet;
		IN USHORT KMSKeyIndex;
	}Info;

	struct
	{
		IN USHORT RNGLen;
		IN BYTE* pRNG;
		IN USHORT TokenLen;
		IN BYTE* pToken;
	}Input;

	struct
	{
		OUT BYTE KeyVersion;
		OUT BYTE KeyType;
		OUT DWORD KeyAttribute;
		OUT USHORT KeyLength;
		OUT BYTE baCV[3];
	}Output;
}CTOS_TR34_REMOTEKEYINJECTION_KTKDH_PARA;

USHORT CTOS_TR34_RemoteKeyInjection_KTKDH(IN CTOS_TR34_REMOTEKEYINJECTION_KTKDH_PARA *pRemoteKeyInjectionKTKDHPara);

#ifdef __cplusplus
}
#endif

#endif /* TR34_H */
