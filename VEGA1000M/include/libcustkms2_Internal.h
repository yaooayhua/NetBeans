#ifndef SLIBCAKMS_H
#define SLIBCAKMS_H

#ifdef __cplusplus
extern "C" {
#endif

    CHAR *CTOS_LibCustKMS2Version(void);

#define KMS2_KEYPROTECTIONMODE_PLAINTEXT (0x00)
#define KMS2_KEYPROTECTIONMODE_KPK_ECB (0x01)
#define KMS2_KEYPROTECTIONMODE_KPK_CBC (0x02)

#define KMS2_KEYVERIFICATIONMETHOD_DEFAULT (0x00)

    typedef struct {
        IN BYTE Version; /* Should be 0x00 or 0x01 */

        struct {
            IN USHORT KeySet;
            IN USHORT KeyIndex;
            IN BYTE KeyType;
            IN BYTE KeyVersion;
            IN DWORD KeyAttribute;
        } Info;

        struct {
            IN BYTE Mode;
            IN USHORT CipherKeySet;
            IN USHORT CipherKeyIndex;

            struct {
                IN USHORT Length;
                IN BYTE *pData;
            } AdditionalData;
        } Protection;

        struct {
            IN USHORT KeyLength;
            IN BYTE *pKeyData;
        } Value;

        struct {
            IN BYTE Method;
            IN USHORT KeyCheckValueLength;
            IN BYTE *pKeyCheckValue;
        } Verification;

        struct {
            IN USHORT Length;
            IN BYTE *pValue;
        } Exponent;

        struct {
            IN BYTE KSNLength;
            IN BYTE *pKSN;
        } DUKPT_DATA;

    } CTOS_KMS2KEYWRITE_PARA;

    USHORT CTOS_KMS2KeyWrite(CTOS_KMS2KEYWRITE_PARA *para);

    USHORT CTOS_KMS2IntermediateKeyErase(void);
    USHORT CTOS_KMS2IntermediateKeyFlush(USHORT KeySet, USHORT KeyIndex);

#define KMS2_INTERMEDIATE_KEY_MAX_NUMBER                            16

/* Index for Intermediate Key */
#define KMS2_INTERMEDIATE_KEY_SET                                   0xFF00

#define KMS2_INTERMEDIATE_KEY_0_INDEX                               0x00
#define KMS2_INTERMEDIATE_KEY_1_INDEX                               0x01
#define KMS2_INTERMEDIATE_KEY_2_INDEX                               0x02
#define KMS2_INTERMEDIATE_KEY_3_INDEX                               0x03
#define KMS2_INTERMEDIATE_KEY_4_INDEX                               0x04
#define KMS2_INTERMEDIATE_KEY_5_INDEX                               0x05
#define KMS2_INTERMEDIATE_KEY_6_INDEX                               0x06
#define KMS2_INTERMEDIATE_KEY_7_INDEX                               0x07
#define KMS2_INTERMEDIATE_KEY_8_INDEX                               0x08
#define KMS2_INTERMEDIATE_KEY_9_INDEX                               0x09
#define KMS2_INTERMEDIATE_KEY_10_INDEX                              0x0A
#define KMS2_INTERMEDIATE_KEY_11_INDEX                              0x0B
#define KMS2_INTERMEDIATE_KEY_12_INDEX                              0x0C
#define KMS2_INTERMEDIATE_KEY_13_INDEX                              0x0D
#define KMS2_INTERMEDIATE_KEY_14_INDEX                              0x0E
#define KMS2_INTERMEDIATE_KEY_15_INDEX                              0x0F

/* Operation for Intermediate Key */
#define KMS2_INTERMEDIATE_KEYGEN_OP_XOR                             0
#define KMS2_INTERMEDIATE_KEYGEN_OP_DES_ENCRYPT                     1
#define KMS2_INTERMEDIATE_KEYGEN_OP_DES_DECRYPT                     2
#define KMS2_INTERMEDIATE_KEYGEN_OP_TAKE_LEFT                       3
#define KMS2_INTERMEDIATE_KEYGEN_OP_TAKE_RIGHT                      4
#define KMS2_INTERMEDIATE_KEYGEN_OP_COMBINE                         5
#define KMS2_INTERMEDIATE_KEYGEN_OP_AES_ENCRYPT                     6
#define KMS2_INTERMEDIATE_KEYGEN_OP_AES_DECRYPT                     7
#define KMS2_INTERMEDIATE_KEYGEN_OP_GEN_RANDOM_KEY                  8
#define KMS2_INTERMEDIATE_KEYGEN_OP_DES_ENCRYPT_REVERSED_KEY_ORDER  9
#define KMS2_INTERMEDIATE_KEYGEN_OP_DES_DECRYPT_REVERSED_KEY_ORDER  10
#define KMS2_INTERMEDIATE_KEYGEN_OP_DES_ENCRYPT_CBC                 11
#define KMS2_INTERMEDIATE_KEYGEN_OP_DES_DECRYPT_CBC                 12

#define KMS2_INTERMEDIATE_KEYGEN_MAX_OP_DATA_LENGTH                 32

#define KMS2_KEYATTRIBUTE_INTERMEDIATE                              0x00020000

    typedef struct {
        IN BYTE Version; /* Should be 0x00 or 0x01 */

        struct {
            IN USHORT KeySet;
            IN USHORT KeyIndex;
        } Src1KeyID;

        struct {
            IN USHORT KeySet;
            IN USHORT KeyIndex;
        } Src2KeyID;

        struct {
            IN USHORT ID;
            IN USHORT Length;
            IN BYTE *pData;
        } Operation;

        struct {
            IN USHORT KeySet;
            IN USHORT KeyIndex;
            IN BYTE KeyType;
            IN DWORD KeyAttribute;
        } DestIntermediateKeyInfo;

    } CTOS_KMS2INTERMEDIATEKEYGENERATE_PARA;

    USHORT CTOS_KMS2IntermediateKeyGenerate(CTOS_KMS2INTERMEDIATEKEYGENERATE_PARA *para);

    typedef struct {
        IN BYTE Version; /* Should be 0x00 or 0x01 */

        struct {
            IN USHORT KeySet;
            IN USHORT KeyIndex;
        }IntermediateKeyID;

        struct {
            IN USHORT KeySet;
            IN USHORT KeyIndex;
            IN BYTE KeyType;
            IN BYTE KeyVersion;
            IN DWORD KeyAttribute;
        } DestKeyInfo;

    } CTOS_KMS2INTERMEDIATEKEYWRITE_PARA;

    USHORT CTOS_KMS2IntermediateKeyWrite(CTOS_KMS2INTERMEDIATEKEYWRITE_PARA *para);

#ifdef __cplusplus
}
#endif

#endif /* SLIBCAKMS_H */

