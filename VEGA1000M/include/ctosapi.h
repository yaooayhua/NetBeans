/********************************************************************
Copyright (c) Castles Technology Co., Ltd. 2003-2005

Module Name:
    ctosapi.h

Abstract:

Created:
    2005/11/25

Author:
    Peril Chen

Revision History:

*********************************************************************/
#ifndef __CTOS_API_H__
#define __CTOS_API_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include "typedef.h"
#include "ctoserr.h"

#define IN
#define OUT
#define INOUT

#define d_TRUE                      1
#define d_FALSE                     0

#define d_ON                        1
#define d_OFF                       0

//=============================================================================================================================
//
// System Functions
//
//=============================================================================================================================
#define ID_BOOTSULD                 0
#define ID_CRYPTO_HAL               1
#define ID_LINUX_KERNEL             3
#define ID_SECURITY_KO              4
#define ID_SYSUPD_KO                5
#define ID_KMS                      6  //NEW ID ID_KMS
#define ID_CADRV_KO                 7
#define ID_CAUSB_KO                 8
#define ID_LIBCAUART_SO             9
#define ID_LIBCAUSBH_SO             10
#define ID_LIBCAMODEM_SO            11
#define ID_LIBCAETHERNET_SO         12
#define ID_LIBCAFONT_SO             13
#define ID_LIBCALCD_SO              14
#define ID_LIBCAPRT_SO              15
#define ID_LIBCARTC_SO              16
#define ID_LIBCAULDPM_SO            17
#define ID_LIBCAPMODEM_SO           18
#define ID_LIBCAGSM_SO              19
#define ID_LIBCAEMVL2_SO            20
#define ID_LIBCAKMS_SO              21
#define ID_LIBCAFS_SO               22
#define ID_LIBCABARCODE_SO          23
#define ID_CRADLE_MP                24 //for Cradle-Base Main-program
#define ID_LIBTLS_SO                25
#define ID_LIBCLVW_SO               26
#define ID_LIBCTOSAPI_SO            27
#define ID_SAM_KO                   28 //NEW ID ID_SAM_KO
#define ID_CLVWM_MP                 29
#define ID_ROOTFS                   30
#define ID_BIOS                     31
#define ID_CIF_KO                   32
#define ID_CLDRV_KO                 33
#define ID_TMS                      34
#define ID_ULDPM                    35
#define ID_SC_KO                    36
#define ID_EMV_SO                   37
#define ID_EMVCL_SO                 38
#define ID_MAXIMUM                  38 // Maximum ID number of object files

//Certification
#define ID_CERT_PEDST               80

//Contactless librarys
#define ID_EXTLIBCACLMDL_SO         100 //contactless middleware kernel
#define ID_EXTLIBCACLENTRY_SO       101 //contactless entrypoint kernel
#define ID_EXTLIBCAMPP_SO           102 //contactless mastercard paypass kernel
#define ID_EXTLIBCAVPW_SO           103 //contactless visa paywave kernel
#define ID_EXTLIBCAAEP_SO           104 //contactless amex expresspay
#define ID_EXTLIBCAJCT_SO           105 //contactless jcb contactless terminal
#define ID_EXTLIBCAVAP_SO           106 //contactless visa asia pacific
#define ID_EXTLIBCACQP_SO           107 //contactless cup qPBOC / quickpass
#define ID_EXTLIBCAIFH_SO           108 //contactless interac flash
#define ID_EXTLIBCADDP_SO           109 //contactless discover D-PASS
#define ID_EXTLIBCAMMS_SO           118 //contactless pure kernel / MEPS MCCS

//Contact EMV-Level-2 librarys
#define ID_EXTLIBCAEMVL2_SO         110 //contact EMV-L2 kernel
#define ID_EXTLIBCAEMVL2AP_SO       111 //contact EMV AP library based on EMV-L2 kernel

//PCIPAD
#define ID_EXTLIBCAPCIPAD_SO        112 //command set to control pcipad

//REDIRECT
#define ID_EXTLIBCAREDIECT_SO       113 //redirect fun/api to externel device

//Touch
#define ID_EXTLIBCATOUCH_SO         115 //Touch

//BT interface
#define ID_EXTLIBCABLUETOOTH_SO     120 //Bluetooth interface

//SW2 EXTLIB expand to 140 ~ 159

//Plugins
#define ID_PLUGIN_QT           160
#define ID_PLUGIN_BT           161
#define ID_PLUGIN_SIGNATURE    162
#define ID_PLUGIN_HARFBUZZ     163
#define ID_PLUGIN_GDB          164
#define ID_PLUGIN_SOUND_PLAYER 165

// Hw Settings
#define d_MK_HW_MODEM       0x0001
#define d_MK_HW_ETHERNET    0x0002
#define d_MK_HW_GPRS        0x0004
#define d_MK_HW_CONTACTLESS 0x0008
#define d_MK_HW_ZIGBEE      0x0010
#define d_MK_HW_WIFI        0x0020
#define d_MK_HW_BT          0x0040
#define d_MK_HW_KBD_4       0x0080
#define d_MK_HW_KBD_16      0x0100
#define d_MK_HW_KBD_20      0x0200
#define d_MK_HW_BARCODE     0x0400
#define d_MK_HW_TOUCH       0x0800

//Device Mode
/*
Cross-reference with /castles/include/evtFeature.h in lynx source.

================================================================================
The rules of Device Model
================================================================================
CASTLES
	0000 0000 (00) N/A
	          (01) VEGA9000
	           ...
	          (16) QE1000*
	           ...
	          (24) 7PAY*
	          (25) SATURN1000L2N
	          (26) SATURN1000L2
	          (27) SATURN1000P2
	           ...
	0100 0111 (71)

--------------------------------------------------------------------------------
b[7:6]  01 JDM

-----------------------
  b[5:3]  001 ELO
	01 001 000 (72) M100P
	            ...
	01 001 111 (79)

-----------------------
  b[5:3]   010 Toast
	01 010 000 (80) TG3
	            ...
	01 010 111 (87)

-----------------------
   b[5:3]  011 USI
	01 011 000 (88) eMoBo
	            ...
	01 011 111 (95)

-----------------------
   b[5:3]  100 Reserved
	01 100 000 (96)
	            ...
	           (100) TR220
	           (101) PPC930
	           (102) CRT1000
	01 100 111 (103) MPIN10

-----------------------
   b[5:3]  101 Reserved
	01 101 000 (104) TR300
	           (105) MP20
	           (106) MP21
	           (107) 220TRL
	           (108) PPC940
	            ...
	01 101 111 (111)
-----------------------
   b[5:3]  110 JDM Reserved
	01 110 000 (112)
	            ...
	01 110 111 (119)

-----------------------
   b[5:3]  111 JDM Reserved
	01 111 000 (120)
	            ...
	01 111 111 (127)
-----------------------
   ...
	            ...

--------------------------------------------------------------------------------
b[7:6]  10 Reserved

--------------------------------------------------------------------------------
b[7:6]  11 CA9005/MH1905
	1100 0000 (192) d_MODEL_VEGA1000M
	           ...

=======================
 */
//Linux series 1~ 11, 51 ~ 255
#define d_MODEL_VEGA9000		1
#define d_MODEL_VEGA7000		2
#define d_MODEL_VEGA5000		3
#define d_MODEL_VEGA5000S		4
#define d_MODEL_VEGA3000		5
#define d_MODEL_VEGA3000P		6
#define d_MODEL_QPAD			7
#define d_MODEL_MP200			8
#define d_MODEL_V3UL			9
#define d_MODEL_UPT1000			10
#define d_MODEL_UPT2000			11
#define d_MODEL_SATURN1000		12
#define d_MODEL_SATURN7000		13
#define d_MODEL_SATURN1000F2		14
#define d_MODEL_SATURN1000MINI		15
#define d_MODEL_QE1000              	16
#define d_MODEL_SATURN1000AMS1		17
#define d_MODEL_SATURN1000F2MOB		18 //S1F2_PLUS
#define d_MODEL_SATURN1000U2 		19
#define d_MODEL_SATURN1000E2 		20
#define d_MODEL_SATURN2000L		21
#define d_MODEL_SATURN1000P 		22
#define d_MODEL_SATURN1000E2N 		23
#define d_MODEL_ELO_7PAY		24
#define d_MODEL_SATURN1000L2N 		25
#define d_MODEL_SATURN1000L2 		26
#define d_MODEL_SATURN1000P2 		27
#define d_MODEL_SATURN1000F4PRO		28
#define d_MODEL_SATURN1000E2UPT		29

//CA9002: 32 ~ 50
#define d_MODEL_SATURN1000F3		32 //MH CA9002
#define d_MODEL_SATURN1000E2PINPAD  33
#define d_MODEL_SATURN1000MINI2	    34
#define d_MODEL_SATURN1000P2_MH1903 35
#define d_MODEL_SATURN1000P2G	    36

#define d_MODEL_V3UL2			51
#define d_MODEL_QP3000UL		52

#define d_MODEL_TR220			100
#define d_MODEL_PPC930			101
#define d_MODEL_CRT1000			102
#define d_MODEL_MPIN10			103
#define d_MODEL_TR300			104
#define d_MODEL_MP20			105
#define d_MODEL_MP21			106
#define d_MODEL_220TRL			107
#define d_MODEL_PPC940			108
//#define d_MODEL_400TR 		108

// JDM/ELO
#define d_MODEL_ELO_M100P		72

// JDM/Toast
#define d_MODEL_TOAST_TG3		80

// JDM/USI
#define d_MODEL_USI_EMOBO		88

// CA9005/MH1905: 192 ~ 255
#define d_MODEL_VEGA1000M		192
#define d_MODEL_VEGA1000C		193
#define d_MODEL_VEGA1000P		194
#define d_MODEL_PPC940S			195
#define d_MODEL_PPC930V6		196
#define d_MODEL_PPC940SE		197

void CTOS_SystemReset(void);
void CTOS_PowerOff(void);
USHORT CTOS_PowerAwakening(SHORT sSecond, SHORT sMinute, SHORT sHour, SHORT sDay, SHORT sMonth, SHORT sYear);
USHORT CTOS_HWSettingGet(BOOL* fPortable,BOOL* fPCI,USHORT* mkHWSupport);
USHORT CTOS_DeviceModelGet(BYTE *bModel);
USHORT CTOS_GetSystemInfo(BYTE bID, BYTE baBuf[17]);
USHORT CTOS_GetKeyHash(BYTE bKeyIndex, BYTE* baHash);

//System Wait Event
#define d_EVENT_KBD                     0x00000001
#define d_EVENT_SC                      0x00000002
#define d_EVENT_MSR                     0x00000004
#define d_EVENT_MODEM                   0x00000008
#define d_EVENT_ETHERNET                0x00000010
#define d_EVENT_COM1                    0x00000020
#define d_EVENT_COM2                    0x00000040
#define d_EVENT_TOUCH                   0x00000080
#define d_EVENT_USER                    0x00000100
#define d_EVENT_TOUCH_PRESS             0x00000200
#define d_EVENT_TOUCH_LIFTED            0x00000400
#define d_TIME_INFINITE                 0xFFFFFFFF


// PED Life Cycle
#define d_PED_LIFE_CYCLE_NOT_INITIALIZE   1
#define d_PED_LIFE_CYCLE_INITIALIZED      2
#define d_PED_LIFE_CYCLE_PERSONALIZED     3


//=============================================================================================================================
//
// LED & Back Light Functions
//
//=============================================================================================================================

//LED  parameter
#define d_LED1                      0   // => RED
#define d_LED2                      1   // => GREEN
#define d_LED3                      2   // => ORANGE
#define d_LED4                      3   // => BLUE
#define d_LED5                      4   // => GREEN2

#define d_LED_RED                   0
#define d_LED_GREEN                 1
#define d_LED_ORANG                 2
#define d_LED_BLUE                  3
#define d_LED_GREEN2                4

// Back Light parameter
#define d_BKLIT_LCD                 0
#define d_BKLIT_KBD                 1
#define d_BKLIT_LCD_DEVICE_0        d_BKLIT_LCD
#define d_BKLIT_LCD_DEVICE_1        2

USHORT CTOS_LEDSet(BYTE bLED, BYTE bOnOff);
USHORT CTOS_BackLightSet(BYTE bDevice, BYTE bOnOff);
USHORT CTOS_BackLightSetBrightness(BYTE bDevice,BYTE bValue);
USHORT CTOS_BackLightGetBrightness(BYTE bDevice, BYTE *bValue);
//=============================================================================================================================
//
// Clock and Time Functions
//
//=============================================================================================================================

// Real Time Clock define for RTC functions
typedef struct
{
    BYTE    bSecond;
    BYTE    bMinute;
    BYTE    bHour;
    BYTE    bDay;
    BYTE    bMonth;
    BYTE    bYear;
    BYTE    bDoW;
} CTOS_RTC;

#define d_RTC_TZ_GMT    0   ///Greenwich Mean Time
#define d_RTC_TZ_ECT    1   ///European Central Time
#define d_RTC_TZ_EET    2   ///Eastern European Time
#define d_RTC_TZ_ART    3   ///(Arabic)Egypt Standard Time
#define d_RTC_TZ_EAT    4   ///Eastern African Time

#define d_RTC_TZ_MET    5   ///Middle East Time
#define d_RTC_TZ_NET    6   ///Near East Time
#define d_RTC_TZ_PLT    7   ///Pakistan Lahore Time
#define d_RTC_TZ_IST    8   ///India Standard Time
#define d_RTC_TZ_BST    9   ///Bangladesh Standard Time

#define d_RTC_TZ_VST    10  ///Vietnam Standard Time
#define d_RTC_TZ_CTT    11  ///China Taiwan Time
#define d_RTC_TZ_JST    12  ///Japan Standard Time
#define d_RTC_TZ_ACT    13  ///Australia Central Time
#define d_RTC_TZ_AET    14  ///Australia Eastern Time

#define d_RTC_TZ_SST    15  ///Solomon Standard Time
#define d_RTC_TZ_NST    16  ///New Zealand Standard Time
#define d_RTC_TZ_MIT    17  ///Midway Islands Time
#define d_RTC_TZ_HST    18  ///Hawaii Standard Time
#define d_RTC_TZ_AST    19  ///Alaska Standard Time

#define d_RTC_TZ_PST    20  ///Pacific Standard Time
#define d_RTC_TZ_PNT    21  ///Phoenix Standard Time
#define d_RTC_TZ_MST    22  ///Mountain Standard Time
#define d_RTC_TZ_CST    23  ///Central Standard Time
#define d_RTC_TZ_EST    24  ///Eastern Standard Time

#define d_RTC_TZ_IET    25  ///Indiana Eastern Standard Time
#define d_RTC_TZ_PRT    26  ///Puerto Rico and US Virgin Islands Time
#define d_RTC_TZ_CNT    27  ///Canada Newfoundland Time
#define d_RTC_TZ_AGT    28  ///Argentina Standard Time
#define d_RTC_TZ_BET    29  ///Brazil Eastern Time

#define d_RTC_TZ_CAT    30  ///Central African Time
#define d_RTC_TZ_TOTAL_COUNT    31   ///Total Time Zone count
//Time parameter
#define TIMER_ID_1      0
#define TIMER_ID_2      1
#define TIMER_ID_3      2
#define TIMER_ID_4      3

USHORT CTOS_RTCGet(CTOS_RTC *pstRTC);
USHORT CTOS_RTCSet(CTOS_RTC *pstRTC);
void CTOS_Delay(ULONG ulMSec); // in 1 ms
ULONG CTOS_TickGet(void); // in 10 ms
USHORT CTOS_TimeOutSet(BYTE bTID, ULONG ulMSec); // in 10 ms
USHORT CTOS_TimeOutCheck(BYTE bTID);
USHORT CTOS_RTCSetTimeZone(BYTE bTimeZone);

//=============================================================================================================================
//
// Buzzer Functions
//
//=============================================================================================================================

// Key Frequence
#define C_KEY                       264
#define D_KEY                       297
#define E_KEY                       330
#define F_KEY                       352
#define G_KEY                       396
#define A_KEY                       440
#define B_KEY                       495
#define C2_KEY                      528


USHORT CTOS_Beep(void);
USHORT CTOS_Sound(USHORT usFreq, USHORT usDuration); // in 10 ms

//=============================================================================================================================
//
// Encryption/Decryption Functions
//
//=============================================================================================================================

#define d_ENCRYPTION                0
#define d_DECRYPTION                1

#define CRYPTO_RNG_BUFFER_MAX_SIZE 1024

USHORT CTOS_RNG(BYTE *baResult);
USHORT CTOS_RNGEX(UINT uiSize, BYTE *baResult);

#include "ctos_kms2.h"
#include "kmsext.h"

//=============================================================================================================================
//
// Remote Key Injection Functions
//
//=============================================================================================================================

#define d_CAPKI_DEFAULT                 0x00
#define d_TKI_DEFAULT                   0x00

#define d_CAPKI_MAX_NUMBER              0x40
#define d_TKI_MAX_NUMBER                0x40

//=============================================================================================================================
//
// File System Functions
//
//=============================================================================================================================

// Storage Type
#define d_STORAGE_FLASH                 0
#define d_STORAGE_SRAM                  1

// Attribute
#define d_FA_PRIVATE                    0
#define d_FA_READ                       1       //  Read by other APs
#define d_FA_WRITE                      2       //  Written by other APs
#define d_FA_PUBLIC                     0xFF

#define d_SEEK_FROM_BEGINNING           0
#define d_SEEK_FROM_CURRENT             1
#define d_SEEK_FROM_EOF                 2

//For the whole useless blocks in the file system.
#define d_FORMAT_TYPE_0                 0

//For the last ## blocks, the flash FAT size assigned by this AP, in the file system.
#define d_FORMAT_TYPE_1                 1

typedef struct
{
    BYTE Filename[15];
    ULONG Filesize;
    BYTE FileAttrib;
    ULONG UID;
} CTOS_FILE_ATTRIB;

typedef struct
{
    BYTE  Filename[15];
    ULONG Filesize;
    BYTE  FileStorageType;
    BYTE  RFU[4];
} CTOS_FILE_INFO;

USHORT CTOS_FileOpen(BYTE* caFileName, BYTE bStorageType, ULONG* pulFileHandle);
USHORT CTOS_FileClose(ULONG ulFileHandle);
USHORT CTOS_FileDelete(BYTE* caFileName);
USHORT CTOS_FileGetSize(BYTE* caFileName, ULONG* pulFileSize);
USHORT CTOS_FileRead(ULONG ulFileHandle, BYTE* baBuffer, ULONG* pulActualLength);
USHORT CTOS_FileWrite(ULONG ulFileHandle, BYTE* baBuffer, ULONG ulBufferLength);
USHORT CTOS_FileReopen(BYTE* caFileName, BYTE bStorageType, ULONG* pulFileHandle);
USHORT CTOS_FileCut (BYTE* caFileName, ULONG ulFileLen);
USHORT CTOS_FileSetAttrib(const char *fileName, BYTE attrib);
USHORT CTOS_FileSeek(ULONG ulFileHandle , ULONG ulOffset , BYTE bOrigin);

USHORT CTOS_SystemMemoryStatus(ULONG* ulUsedDiskSize ,ULONG* ulTotalDiskSize ,ULONG* ulUsedRamSize ,ULONG* ulTotalRamSize);
//=============================================================================================================================
//
// RS232 Functions
//
//=============================================================================================================================

#define d_COM1                      0
#define d_COM2                      1
#define d_COM3                      2
#define d_COM4                      3

USHORT CTOS_RS232Open(BYTE bPort, ULONG ulBaudRate, BYTE bParity, BYTE bDataBits, BYTE bStopBits);
USHORT CTOS_RS232TxReady(BYTE bPort);
USHORT CTOS_RS232TxData(BYTE bPort, BYTE* baBuf, USHORT usLen);
USHORT CTOS_RS232RxReady(BYTE bPort, USHORT* pusLen);
USHORT CTOS_RS232RxData(BYTE bPort, BYTE* baBuf, USHORT* pusLen);
USHORT CTOS_RS232FlushRxBuffer(BYTE bPort);
USHORT CTOS_RS232FlushTxBuffer(BYTE bPort);
USHORT CTOS_RS232Close(BYTE bPort);

//=============================================================================================================================
//
// SPI Functions
//
//=============================================================================================================================
#define d_SPI_PORT_0            0

// SPI operation mode
#define d_MK_SPI_CPHA           0x01    // clock phase
#define d_MK_SPI_CPOL           0x02    // clock polarity
#define d_MK_SPI_MODE           (d_MK_SPI_CPOL | d_MK_SPI_CPHA)
#define d_SPI_MODE_CPOL0_CPHA0  0       //  __T--|__ (default)
#define d_SPI_MODE_CPOL0_CPHA1  1       //  __|--T__
#define d_SPI_MODE_CPOL1_CPHA0  2       //  --T__|--
#define d_SPI_MODE_CPOL1_CPHA1  3       //  --|__T--

// SPI bits per word
#define d_SPI_BITS_7            7
#define d_SPI_BITS_8            8   // default
#define d_SPI_BITS_9            9

// Clock rate
#define d_SPI_SPEED_400K        400000  // 400 KHz
#define d_SPI_SPEED_2M          2000000 //   2 MHz

// SPI functions


//=============================================================================================================================
//
// Fiscal board GPIO Functions
//
//=============================================================================================================================
// GPIO level
#define d_GP_LOW          0
#define d_GP_HIGH         1

// GPO port
enum GP_OUTPUT {
    d_GPO_CS_EJ         = 0,
    d_GPO_CS_FRAM       = 1,
    d_GPO_CS_FM         = 2,
    d_GPO_DRAWER        = 3,
    d_GPO_MASTER        = 4,
    d_GPO_CHAGER        = 5
};

enum GP_INPUT {
    d_GPI_FM            = 0,
    d_GPI_EJ            = 1
};

//=============================================================================================================================
//
// Modem Functions
//
//=============================================================================================================================

// Para Mode
#define d_M_MODE_AYNC_NORMAL                    1
#define d_M_MODE_AYNC_FAST                      2
#define d_M_MODE_SDLC_NORMAL                    3
#define d_M_MODE_SDLC_FAST                      4
#define d_M_MODE_SDLC_FAST_EX                   5

// HANDSHAKE
#define d_M_HANDSHAKE_V90_AUTO_FB               0
#define d_M_HANDSHAKE_V90_ONLY                  1
#define d_M_HANDSHAKE_V34_AUTO_FB               2
#define d_M_HANDSHAKE_V34_ONLY                  3
#define d_M_HANDSHAKE_V32BIS_AUTO_FB            4
#define d_M_HANDSHAKE_V32BIS_ONLY               5
#define d_M_HANDSHAKE_V22BIS_ONLY               6
#define d_M_HANDSHAKE_V22_ONLY                  7
#define d_M_HANDSHAKE_BELL_212                  8
#define d_M_HANDSHAKE_BELL_103                  9
#define d_M_HANDSHAKE_V21_ONLY                  10
#define d_M_HANDSHAKE_V23                       11

// Country Code
#define d_M_COUNTRY_TAIWAN                      0
#define d_M_COUNTRY_CHINA                       1
#define d_M_COUNTRY_USA                         2
#define d_M_COUNTRY_GERMANY                     3
#define d_M_COUNTRY_SPAIN                       3
#define d_M_COUNTRY_FRANCE                      4
#define d_M_COUNTRY_MALAYSIA                    5
#define d_M_COUNTRY_ENGLISH                     6
#define d_M_COUNTRY_THAILAND                    7
#define d_M_COUNTRY_SINGAPORE                   8
#define d_M_COUNTRY_JAPEN                       9
#define d_M_COUNTRY_TURKEY                      10
#define d_M_COUNTRY_RUSSIA                      11
#define d_M_COUNTRY_HONGKONG                    12
#define d_M_COUNTRY_INDONESIA                   13
#define d_M_COUNTRY_AUSTRALIA                   14
#define d_M_COUNTRY_BRAZIL                      15
#define d_M_COUNTRY_CANADA                      16
#define d_M_COUNTRY_SOUTH_AFRICA                17
#define d_M_COUNTRY_SOUTH_KOREA                 18
#define d_M_COUNTRY_QATAR                       19

// PreDialCheck
#define d_M_PRECHECK_NO_DETECT                  0
#define d_M_PRECHECK_DIAL_TONE_DETECT_ONLY      1
#define d_M_PRECHECK_BUSY_DETECT_ONLY           2
#define d_M_PRECHECK_DETECT_BOTH                3
#define d_M_PRECHECK_DETECT_ALL                 4

// CONFIG
#define d_M_CONFIG_DIALING_DURATION             1
#define d_M_CONFIG_MIN_ONHOOK_DURATION          2
#define d_M_CONFIG_PREDIAL_DELAY_TIME           3
#define d_M_CONFIG_DIAL_TONE_DETECT_DURATION    4
#define d_M_CONFIG_DIAL_TONE_MIN_ON_TIME        5
#define d_M_CONFIG_DTMF_ON_TIME                 6
#define d_M_CONFIG_DTMF_OFF_TIME                7
#define d_M_CONFIG_BUSY_TONE_MIN_TOTAL_TIME     8
#define d_M_CONFIG_BUSY_TONE_DELTA_TIME         9
#define d_M_CONFIG_BUSY_TONE_MIN_ON_TIME        10
#define d_M_CONFIG_RINGBACK_TONE_MIN_TOTAL_TIME 11
#define d_M_CONFIG_RINGBACK_TONE_DELTA_TIME     12
#define d_M_CONFIG_RINGBACK_TONE_MIN_ON_TIME    13
#define d_M_CONFIG_ANSWER_TONE_WAIT_DURATION    14
#define d_M_CONFIG_BLIND_DIAL_DELAY_TIME        15
#define d_M_CONFIG_CARRIER_PRESENT_TIME         16
#define d_M_CONFIG_TX_POWER_LEVEL               17
#define d_M_CONFIG_RX_POWER_LEVEL               18

#define d_M_POWER_LEVEL_0                       0
#define d_M_POWER_LEVEL_1                       1
#define d_M_POWER_LEVEL_2                       2
#define d_M_POWER_LEVEL_3                       3   //default
#define d_M_POWER_LEVEL_4                       4
#define d_M_POWER_LEVEL_5                       5

// Status
#define d_M_STATUS_MODEM_OPEN                   0x00000001
#define d_M_STATUS_MODEM_ONLINE                 0x00000002
#define d_M_STATUS_SDLC_MODE                    0x00000004
#define d_M_STATUS_SDLC_ONLINE                  0x00000008
#define d_M_STATUS_DIALING                      0x00000010
#define d_M_STATUS_NO_DIAL_TONE                 0x00000020  // Dail up error
#define d_M_STATUS_LINE_BUSY                    0x00000040  // Dail up error
#define d_M_STATUS_RING_BACK                    0x00000080  // Dail up error
#define d_M_STATUS_TX_BUSY                      0x00000100
#define d_M_STATUS_REMOTE_NOT_ANSWER            0x00000200  // Dail up error
#define d_M_STATUS_NO_CARRIER                   0x00000400  // Dail up error
#define d_M_STATUS_ALL_DATA_SENT                0x00000800
#define d_M_STATUS_RX_DATA_VALID                0x00001000
#define d_M_STATUS_LISTENING                    0x00002000
#define d_M_STATUS_RX_FRAME_ERROR               0x00004000  // Got enough frame error Rx buffer
#define d_M_STATUS_OTHER_ERROR                  0x00008000  //Dail up error
#define d_M_STATUS_DATA_SENT_ERROR              0x00010000  //Over USHORT range
#define d_M_STATUS_DATA_RECEIVE_ERROR           0x00020000  //Over USHORT range
#define d_M_STATUS_TIMEOUT                      0x00040000  //Over USHORT range

//Socket Device
#define d_TCP_DEVICE_ETHERNET           0
#define d_TCP_DEVICE_GPRS               1
#define d_TCP_DEVICE_MODEM              2
#define d_TCP_DEVICE_WIFI               3

//Device Support
#define d_TCP_DEVICE_CA0                0x00000001
#define d_TCP_DEVICE_PPP0               0x00000002
#define d_TCP_DEVICE_ETH0               0x00000004
#define d_TCP_DEVICE_WLAN0              0x00000008

//=============================================================================================================================
//
// Modem API Functions
//
//=============================================================================================================================
USHORT CTOS_ModemOpen(BYTE bMode, BYTE bHandShake, BYTE bCountryCode);
USHORT CTOS_ModemClose(void);
USHORT CTOS_ModemDialup(BYTE *baNumber, USHORT usLen);
USHORT CTOS_ModemTxReady(void);
USHORT CTOS_ModemTxData(BYTE *baData, USHORT usLen);
USHORT CTOS_ModemRxReady(USHORT* pusLen);
USHORT CTOS_ModemRxData(BYTE* baData, USHORT* pusLen);
USHORT CTOS_ModemATCommand(BYTE* baCmd, USHORT usCmdLen, BYTE* pbResponse, USHORT* pusRespLen);
USHORT CTOS_ModemStatus(DWORD* pdwStatus);
USHORT CTOS_ModemHookOff(void);
USHORT CTOS_ModemHookOn(void);
USHORT CTOS_ModemSetDialPrecheck(BYTE bMode);
USHORT CTOS_ModemSetConfig(BYTE bTag, USHORT usValue);
USHORT CTOS_ModemReadConfig(BYTE bTag, USHORT* pusValue);
USHORT CTOS_ModemFlushRxData(void);
USHORT CTOS_ModemListen (BYTE bNumOfRing);
USHORT CTOS_ModemSetCommParam(ULONG ulBaudRate, BYTE bParity, BYTE bDataBits, BYTE bStopBits);
USHORT CTOS_ModemOpenEx(BYTE bMode, BYTE bHandShake, BYTE bCountryCode);
USHORT CTOS_ModemCloseEx(void);

//=============================================================================================================================
//
// Modem TCP API Functions
//
//=============================================================================================================================
#define TCP_MODEM_STATE_ONLINE          0x00000002
#define TCP_MODEM_STATE_DIALING         0x00000010
#define TCP_MODEM_STATE_CONNECTING      0x00000020
#define TCP_MODEM_STATE_SENDING         0x00000040
#define TCP_MODEM_STATE_RECEIVING       0x00000080
#define TCP_MODEM_STATE_DISCONNECTING   0x00000100
#define TCP_MODEM_STATE_ONHOOKING       0x00000200

//=============================================================================================================================
//
// GPRS API Functions
//
//=============================================================================================================================
void CTOS_TCP_GPRSInit(void);
USHORT CTOS_TCP_GPRSOpen(BYTE *baIP, STR *strAPN, STR *baID, STR *baPWD);
USHORT CTOS_TCP_GPRSOpenEx(BYTE *baIP, STR *strAPN, STR *baID, STR *baPWD);
USHORT CTOS_TCP_GPRSClose(void);
USHORT CTOS_TCP_GPRSClose_A(void);
USHORT CTOS_TCP_GPRSGetIP(BYTE *baIP);
USHORT CTOS_TCP_GPRSConnectEx(BYTE *pbSocket, BYTE *baIP, USHORT usPort);
USHORT CTOS_TCP_GPRSDisconnect(BYTE bSocket);
USHORT CTOS_TCP_GPRSTx(BYTE bSocket, BYTE *baBuffer, USHORT usLen);
USHORT CTOS_TCP_GPRSRx(BYTE bSocket, BYTE *baBuffer, USHORT *usLen);
USHORT CTOS_TCP_GPRSStatus(DWORD *pdwState);
USHORT CTOS_TCP_GPRSSocketStatus(BYTE bSocket, DWORD *pdwState);
USHORT CTOS_TCP_GPRSDetectNetworkstatus(BYTE *pbStatus);
USHORT CTOS_TCP_GPRSSwitchAPN(BYTE *baIP, STR *strAPN, STR *baID, STR *baPWD);
USHORT CTOS_TCP_GPRSSwitchAPN_A(BYTE *baIP, STR *strAPN, STR *baID, STR *baPWD);
USHORT CTOS_TCP_GPRSCancelTask(void *RFU);
USHORT CTOS_TCP_GPRSSetDNSServer(BYTE *baIP);
USHORT CTOS_TCP_GPRSGetDNSServer(BYTE *baIP);
USHORT CTOS_TCP_GPRSStatusEx(DWORD *pdwState);
USHORT CTOS_TCP_GPRSSocketStatusEx(BYTE bSocket, DWORD *pdwState);
USHORT CTOS_TCP_SetHostname(BYTE *baStrURL, BYTE *baStrIP);
USHORT CTOS_TCP_GetHostname(BYTE *baStrURL, BYTE *baStrIP);
USHORT CTOS_TCP_DelHostname(BYTE *baStrURL);
USHORT CTOS_TCP_GPRSPing(STR *strIPURL, BYTE bTimeout);

#define TCP_GPRS_STATE_ESTABLISHED      0x00000002
#define TCP_GPRS_STATE_CONNECTED        0x00000004
#define TCP_GPRS_STATE_ESTABLISHING     0x00000010
#define TCP_GPRS_STATE_CONNECTING       0x00000020
#define TCP_GPRS_STATE_SENDING          0x00000040
#define TCP_GPRS_STATE_RECEIVING        0x00000080
#define TCP_GPRS_STATE_DISCONNECTING    0x00000100
#define TCP_GPRS_STATE_ONHOOKING        0x00000200
#define TCP_GPRS_STATE_CSDMODE          0x10000000

//=============================================================================================================================
//
// Modem/GPRS Setting Functions
//
//=============================================================================================================================
USHORT CTOS_TCP_BindToDevice(INT iSocket,BYTE bDevice);
USHORT CTOS_TCP_SelectDefaultDevice(BYTE bDevice);
USHORT CTOS_TCP_SetConnectTO(ULONG ulTime);
USHORT CTOS_TCP_GetConnectTO(ULONG *ulTime);
USHORT CTOS_TCP_SetRxAckTO(ULONG ulTime);	//NA
USHORT CTOS_TCP_GetRxAckTO(ULONG *ulTime); //NA
USHORT CTOS_TCP_SetRxTO(ULONG ulTime);
USHORT CTOS_TCP_GetRxTO(ULONG *ulTime);
USHORT CTOS_TCP_SetRetryCounter(USHORT usTime);
USHORT CTOS_TCP_GetRetryCounter(USHORT *usTime);
USHORT CTOS_TCP_SetMaxSegSize(ULONG ulMss);
USHORT CTOS_TCP_GetMaxSegSize(ULONG *ulMss);
USHORT CTOS_TCP_PingEnable(void);
USHORT CTOS_TCP_PingDisable(void);

//=============================================================================================================================
//
// Wifi Functions
//
//=============================================================================================================================

typedef struct
{
 BYTE Address[32];          //MAC addr
 BYTE ESSID[36];            //SSID : Service Set Identifier
 BYTE Mode[64];             //Operation mode : Managed/Ad-hoc/...
 BYTE Freq[64];             //Channel : 2.442 GHz (Channel 7)
 BYTE Quality[16];          //Quality : 3/5 (the strength)
 BYTE SignalLv[16];
 BYTE NoiseLv[16];
 BYTE EncryptionKey[8];     //Encryption : on/off
 //-----------------------------
 BYTE Type_1[8];            //Type : WPA/WPA2/WEP
 BYTE GroupCipher_1[8];     //Cipher : TKIP/CCMP
 BYTE PairwiseCiphers_1[8]; //Cipher : TKIP/CCMP
 BYTE Authentication_1[8];  //Authentication : PSK/...
 //-----------------------------
 BYTE Type_2[8];
 BYTE GroupCipher_2[8];
 BYTE PairwiseCiphers_2[8];
 BYTE Authentication_2[8];
}CTOS_stWifiInfo;


typedef struct{
    BYTE baCertificate_Ca[128];
    BYTE baCertificate_Client[128];
    BYTE baIdentity_Client[128];
    BYTE baPrivateKey_Client[128];
}CTOS_stWifiCertificateInfo;

USHORT CTOS_WifiOpen(void);
USHORT CTOS_WifiClose(void);
USHORT CTOS_Wifi_MAC_Set(char *MAC_str, int blen);

USHORT CTOS_WifiScan(void);
USHORT CTOS_WifiInfoGet(BYTE* bNumInfo, CTOS_stWifiInfo** stInfo);
USHORT CTOS_WifiConnectAP(CTOS_stWifiInfo* stInfo, BYTE *baPassword, USHORT usPasswordLen);
USHORT CTOS_WifiDisconnectAP(void);
USHORT CTOS_WifiStatus(DWORD* pdwState);

USHORT CTOS_WifiConfigGet(BYTE bTag, BYTE* baValue, BYTE *pbLen);
USHORT CTOS_WifiConfigSet(BYTE bTag, BYTE* baValue, BYTE bLen);
USHORT CTOS_WifiPing(STR *strIPURL, BYTE bTimeout);
USHORT CTOS_WifiConnectAPEx(BYTE *baSSid, USHORT usSSIDLen, BYTE bProtocal, BYTE bPairwise, BYTE bGroup, BYTE *baPassword, USHORT usPasswordLen);
USHORT CTOS_WifiURL2IP(BYTE*baDestURL, BYTE bURLLen, BYTE*baRspIP, BYTE*pbRspIPLen);
USHORT CTOS_WifiQualityGet(BYTE *pbQuality);
USHORT CTOS_WifiConnectedAPInfoGet(BYTE bTag, BYTE* baValue, BYTE *pbLen);

// pdwState of CTOS_WifiStatus
#define d_WIFI_STATE_AP_CONNECTED       0x00000002
#define d_WIFI_STATE_SCANNING           0x00000008
#define d_WIFI_STATE_AP_CONNECTING      0x00000010
#define d_WIFI_STATE_CONNECTING         0x00000020
#define d_WIFI_STATE_SENDING            0x00000040
#define d_WIFI_STATE_RECEIVING          0x00000080
#define d_WIFI_STATE_DISCONNECTING      0x00000100
#define d_WIFI_STATE_AP_DISCONNECTING   0x00000200

//the configuration tag
#define d_WIFI_CONFIG_DHCP              1
#define d_WIFI_CONFIG_AUTOCON_AP        2
#define d_WIFI_CONFIG_IP                3
#define d_WIFI_CONFIG_MASK              4
#define d_WIFI_CONFIG_GATEWAY           5
#define d_WIFI_CONFIG_DNSIP             6
#define d_WIFI_CONFIG_MAC               7
#define d_WIFI_CONFIG_TIMEOUT_CONNAP    8
//#define d_WIFI_CONFIG_MODE            9//pps940s no cradle
#define d_WIFI_CONFIG_MODULE_MAP        10

//Protocol
#define d_WIFI_PROTOCOL_WEP             0x01 //WEP not support
#define d_WIFI_PROTOCOL_WPA             0x02
#define d_WIFI_PROTOCOL_WPA2            0x03
#define d_WIFI_PROTOCOL_WPAWPA2         0x04

//Pairwise
#define d_WIFI_PAIRWISE_TKIP            0x01
#define d_WIFI_PAIRWISE_CCMP            0x02
#define d_WIFI_PAIRWISE_TKIPCCMP        0x03

//Group
#define d_WIFI_GROUP_TKIP               0x01
#define d_WIFI_GROUP_CCMP               0x02
#define d_WIFI_GROUP_TKIPCCMP           0x03

//the connected ap info get tag
#define d_WIFIAP_SSID                   1
#define d_WIFIAP_Quality                2
#define d_WIFIAP_SignalLv               3
#define d_WIFIAP_NoiseLv                4
#define d_WIFIAP_MAC                    5

//=============================================================================================================================
//
// Bluetooth Functions
//
//=============================================================================================================================

typedef struct DeviceInfo{
    BYTE *pbDeviceName;
    BYTE *pbDeviceMac;
}stDeviceInfo;

typedef struct ServiceInfo{
    BYTE *pbSeviceName;
    BYTE *pbSeviceUid;
    BYTE bSeviceChannel;
}stServiceInfo;

typedef struct
{
	USHORT		(*CallbackForConfirm)(stDeviceInfo *pstDeviceInfo, BYTE *baValue);
	void			(*CallbackForResult)(stDeviceInfo *pstDeviceInfo, USHORT usResult);
} stBluetoothNumCompCallback;

typedef struct BLEGATTServiceCharacteristic{
	BYTE baUUID[16];
	USHORT usProperties;
	USHORT usPermission;
}stBLEGATTServiceCharacteristic;

typedef struct BLEGATTService{
	BYTE baUUID[16];
}stBLEGATTService;

// for CTOS_BluetoothSelectAccessMode
#define d_BLUETOOTH_CTOS_ACCESS_MODE         0x00
#define d_BLUETOOTH_DIRECT_ACCESS_MODE       0x01

// for Bluetooth SecureMode/IncureMode
#define d_BLUETOOTH_INSECURE_MODE            0x30
#define d_BLUETOOTH_SECURE_MODE_PINCODE      0x31
#define d_BLUETOOTH_SECURE_MODE_PASSKEYENTRY 0x32
#define d_BLUETOOTH_SECURE_MODE_NUMCOMP      0x33

// for Bluetooth Discoverable/Undiscoverable
#define d_BLUETOOTH_DISCOVERABLE            0x30
#define d_BLUETOOTH_UNDISCOVERABLE          0x31

#define d_BLUETOOTH_CONFIG_AUTOCON          1
#define d_BLUETOOTH_CONFIG_DEVICE_NAME      2
#define d_BLUETOOTH_CONFIG_PASSKEY          3
#define d_BLUETOOTH_CONFIG_SECURE           4
#define d_BLUETOOTH_CONFIG_MAC              5
#define d_BLUETOOTH_CONFIG_AUTOCON_INTERVAL 6
#define d_BLUETOOTH_CONFIG_DISCOVERABLE     7
#define d_BLUETOOTH_CONFIG_ACCESSORY_NAME   8
#define d_BLUETOOTH_CONFIG_FACTORY_ID       9
#define d_BLUETOOTH_CONFIG_PROTOCOL_NAME    10
#define d_BLUETOOTH_CONFIG_BUNDLE_ID        11
#define d_BLUETOOTH_CONFIG_MANUFACTURERNAME 12
#define d_BLUETOOTH_CONFIG_MODE             13

// pdwState of CTOS_BluetoothStatus
#define d_BLUETOOTH_STATE_CONNECTED         0x00000002
#define d_BLUETOOTH_STATE_LISTENING         0x00000004
#define d_BLUETOOTH_STATE_SCANNING          0x00000008
#define d_BLUETOOTH_STATE_CONNECTING        0x00000010

#define d_BLUETOOTH_STATE_SENDING           0x00000040
#define d_BLUETOOTH_STATE_RECEIVING         0x00000080
#define d_BLUETOOTH_STATE_DISCONNECTING     0x00000100
// for BLE configs Set/Get
//#define d_BLE_CONFIG_FW_VERSION			    0
#define d_BLE_CONFIG_DEVICE_NAME			1
//#define d_BLE_CONFIG_PASSKEY				2
//#define d_BLE_CONFIG_SECURE				    3
#define d_BLE_CONFIG_MAC					4

// for BLE GATT Database permission Defintions
#define d_BLE_GATT_CHAR_PERM_NONE					(0x00)
#define d_BLE_GATT_CHAR_PERM_VARIABLE_LENGTH		(0x1 << 0)
#define d_BLE_GATT_CHAR_PERM_READABLE				(0x1 << 1)
#define d_BLE_GATT_CHAR_PERM_WRITE_CMD			    (0x1 << 2)
#define d_BLE_GATT_CHAR_PERM_WRITE_REQ			    (0x1 << 3)
#define d_BLE_GATT_CHAR_PERM_AUTH_READABLE		    (0x1 << 4)
#define d_BLE_GATT_CHAR_PERM_RELIABLE_WRITE		    (0x1 << 5)
#define d_BLE_GATT_CHAR_PERM_AUTH_WRITABLE		    (0x1 << 6)
#define d_BLE_GATT_CHAR_PERM_WRITABLE			    (d_BLE_GATT_CHAR_PERM_WRITE_CMD | d_BLE_GATT_CHAR_PERM_WRITE_REQ| d_BLE_GATT_CHAR_PERM_AUTH_WRITABLE)
#define d_BLE_GATT_CHAR_PERM_MASK					(0x7f)   		/* All the permission bits. */
#define d_BLE_GATT_CHAR_PERM_SERVICE_UUID_128		(0x1 << 7)

// for BLE GATT Database Properties Defintions
#define d_BLE_GATT_CHAR_PROP_BROADCAST			    (0x1 << 0)
#define d_BLE_GATT_CHAR_PROP_READ					(0x1 << 1)
#define d_BLE_GATT_CHAR_PROP_WRITE_NO_RESPONSE  	(0x1 << 2)
#define d_BLE_GATT_CHAR_PROP_WRITE				    (0x1 << 3)
#define d_BLE_GATT_CHAR_PROP_NOTIFY				    (0x1 << 4)
#define d_BLE_GATT_CHAR_PROP_INDICATE			    (0x1 << 5)
#define d_BLE_GATT_CHAR_PROP_AUTHD_WRITES			(0x1 << 6)
#define d_BLE_GATT_CHAR_PROP_EXTENDED			    (0x1 << 7)


#define d_BLUETOOTH_STATE_BUSY              (d_BLUETOOTH_STATE_LISTENING | d_BLUETOOTH_STATE_SCANNING | d_BLUETOOTH_STATE_CONNECTING | \
                                            d_BLUETOOTH_STATE_SENDING | d_BLUETOOTH_STATE_RECEIVING | d_BLUETOOTH_STATE_DISCONNECTING)

// pdwState of CTOS_BluetoothBLEStatus
#define d_BLUETOOTH_BLE_STATE_CONNECTED		0x00000002
#define d_BLUETOOTH_BLE_STATE_LISTENING		0x00000004
#define d_BLUETOOTH_BLE_STATE_CONNECTING	0x00000010
#define d_BLUETOOTH_BLE_STATE_SENDING		0x00000040
#define d_BLUETOOTH_BLE_STATE_RECEIVING		0x00000080
#define d_BLUETOOTH_BLE_STATE_DISCONNECTING	0x00000100

#define d_BLUETOOTH_MFICP_NOT_SUPPORTED			0
#define d_BLUETOOTH_MFICP_SUPPORTED 			1

USHORT CTOS_BluetoothEnable(void);
USHORT CTOS_BluetoothDisable(void);
USHORT CTOS_BluetoothBeaconEnable(BYTE baUUID[16], BYTE baMajor[2], BYTE baMinor[2], USHORT usInterval);
USHORT CTOS_BluetoothBeaconDisable(void);
USHORT CTOS_BluetoothNumCompRegisterCallback (stBluetoothNumCompCallback callback);
USHORT CTOS_BluetoothNumCompReleaseCallback (void)    ;
USHORT CTOS_BluetoothConfigSet(BYTE bTag, BYTE* baValue, USHORT usLen);
USHORT CTOS_BluetoothConfigGet(BYTE bTag, BYTE* baValue, USHORT *pusLen);
USHORT CTOS_BluetoothDeviceScan(void);
USHORT CTOS_BluetoothDeviceInfoGet(BYTE *bpitem, stDeviceInfo **sppDeviceInfo);
USHORT CTOS_BluetoothServiceScan(stDeviceInfo *psDeviceInfo);
USHORT CTOS_BluetoothServiceInfoGet(BYTE *pbNum, stServiceInfo **sppServiceInfo);
USHORT CTOS_BluetoothConnect(stDeviceInfo *psDeviceInfo,stServiceInfo *psServiceInfo);
USHORT CTOS_BluetoothTxReady(void);
USHORT CTOS_BluetoothTxData(BYTE* baData, USHORT usLen);
USHORT CTOS_BluetoothRxReady(USHORT* pusLen);
USHORT CTOS_BluetoothRxData(BYTE* baData, USHORT* pusLen);
USHORT CTOS_BluetoothDisconnect(void);
USHORT CTOS_BluetoothStatus(DWORD* pdwState);
USHORT CTOS_BluetoothListen(BYTE* baServiceName, BYTE* baUUID);
USHORT CTOS_BluetoothUnlisten(void);
USHORT CTOS_BluetoothOpen(void);
USHORT CTOS_BluetoothClose(void);
USHORT CTOS_BluetoothHCITxData(BYTE* baData, USHORT usLen);
USHORT CTOS_BluetoothHCITxReady(void);
USHORT CTOS_BluetoothHCIRxData(BYTE* baData, USHORT *usLen);
USHORT CTOS_BluetoothHCIRxReady(USHORT* usLen);
USHORT CTOS_BluetoothSelectAccessMode(BYTE bMode);
USHORT CTOS_BluetoothCommPortGet(BYTE* baPortName, BYTE* bPortNameLen);
USHORT CTOS_BluetoothServiceScanEx(stDeviceInfo *psDeviceInfo, USHORT usServiceType);
USHORT CTOS_CradleBluetoothConfigSet(BYTE bTag, BYTE* baValue, USHORT usLen);
USHORT CTOS_CradleBluetoothConfigGet(BYTE bTag, BYTE* baValue, USHORT *pusLen);
USHORT CTOS_CradleSelectAccessMode(BYTE bMode);
USHORT CTOS_BluetoothPairedListGet(BYTE *pbNum, stDeviceInfo **sppDeviceInfo);
USHORT CTOS_BluetoothUnpair(BYTE bIndex);
USHORT CTOS_BluetoothLastConnectedDeviceInfoGet(stDeviceInfo *spDeviceInfo);
USHORT CTOS_BluetoothGetAccessMode(BYTE* pbMode);
USHORT CTOS_BluetoothPasskeyEntryVerify(BYTE* baValue, USHORT usLen);

USHORT CTOS_BluetoothBLEOpen(void);
USHORT CTOS_BluetoothBLEClose(void);
USHORT CTOS_BluetoothBLEConfigGet(BYTE bTag, char *baValue, USHORT *pusLen);
USHORT CTOS_BluetoothBLEConfigSet(BYTE bTag, char *baValue, USHORT usLen);
USHORT CTOS_BluetoothBLEStatus(DWORD *pdwState);
USHORT CTOS_BluetoothBLEDisconnect(void);
USHORT CTOS_BluetoothBLERegServiceUUID(BYTE bQuantity, stBLEGATTService *spBLEGATTService);
USHORT CTOS_BluetoothBLERegServiceCharUUID(BYTE bQuantity, stBLEGATTService sBLEGATTService, stBLEGATTServiceCharacteristic *spBLEGATTServiceCharacteristic);
USHORT CTOS_BluetoothBLESetUUIDAccess(stBLEGATTService sBLEGATTService, stBLEGATTServiceCharacteristic sBLEGATTServiceCharacteristic);
USHORT CTOS_BluetoothBLETxReady(void);
USHORT CTOS_BluetoothBLETxData(BYTE *baData, USHORT usLen);
USHORT CTOS_BluetoothBLERxReady(USHORT *pusLen);
USHORT CTOS_BluetoothBLERxData(BYTE *baData, USHORT *pusLen);
USHORT CTOS_BluetoothCheckMFiCPSupport(BYTE *pbSupport);

USHORT CTOS_BluetoothBLEAdvertisingEnable(BYTE *baData, USHORT usLen, USHORT usInterval);
USHORT CTOS_BluetoothBLEAdvertisingDisable(void);

//=============================================================================================================================
//
// Ethernet Functions
//
//=============================================================================================================================

// ConfigSet/Get
#define d_ETHERNET_CONFIG_IP                    1
#define d_ETHERNET_CONFIG_MASK                  2
#define d_ETHERNET_CONFIG_GATEWAY               3
#define d_ETHERNET_CONFIG_HOSTIP                4
#define d_ETHERNET_CONFIG_HOSTPORT              8
#define d_ETHERNET_CONFIG_VERSION               10
#define d_ETHERNET_CONFIG_MAC                   11
#define d_ETHERNET_CONFIG_DHCP                  12
#define d_ETHERNET_CONFIG_AUTOCON               14
#define d_ETHERNET_CONFIG_UPDATE_EXIT           15
#define d_ETHERNET_CONFIG_DNSIP                 16
#define d_ETHERNET_CONFIG_HOSTURL               17
#define d_ETHERNET_CONFIG_CONNTIMEOUT           18
#define d_ETHERNET_CONFIG_HOSTNAME				19

// Status
#define d_STATUS_ETHERNET_CONNECTED             0x00000001
#define d_STATUS_ETHERNET_PHYSICAL_ONLINE       0x00000010
#define d_STATUS_ETHERNET_RX_READY              0x00000020
#define d_STATUS_ETHERNET_TX_BUSY               0x00000040
#define d_STATUS_ETHERNET_COMMAND_MODE          0x00000080

#define ETHERNET_MS_CONNECTED_SOCKET0           0x00000100
#define ETHERNET_MS_CONNECTED_SOCKET1           0x00000200
#define ETHERNET_MS_CONNECTED_SOCKET2           0x00000400

// Multi-socket
#define d_ETHERNET_NUM_SOCKET           3
#define d_ETHERNET_MAX_SOCKET           2
#define d_ETHERNET_SOCKET_0             0
#define d_ETHERNET_SOCKET_1             1
#define d_ETHERNET_SOCKET_2             2

USHORT CTOS_EthernetOpen(void);
USHORT CTOS_EthernetOpenEx(void);
USHORT CTOS_EthernetClose(void);
USHORT CTOS_EthernetConfigSet(BYTE bTag, BYTE* baValue, BYTE bLen);
USHORT CTOS_EthernetConfigGet(BYTE bTag, BYTE* baValue, BYTE* pbLen);
USHORT CTOS_EthernetStatus(DWORD* pdwStatus);

//=============================================================================================================================
//
// USB Functions
//
//=============================================================================================================================
#define d_MK_USB_STATUS_CDCMODE     0x00000001
#define d_MK_USB_STATUS_HOSTMODE    0x00000002

#define d_USB_DEVICE_MODE               0
#define d_USB_HOST_MODE                 1
#define d_USB_HOST_NOPOWER_MODE         2

USHORT CTOS_USBSelectMode(BYTE bMode);
USHORT CTOS_USBSetCDCMode(void);
USHORT CTOS_USBSetVidPid(DWORD dwVidPid);
USHORT CTOS_USBGetVidPid(DWORD* dwVidPid);
USHORT CTOS_USBGetStatus(DWORD* pdwUSBStatus);

USHORT CTOS_USBOpen(void);
USHORT CTOS_USBClose(void);
USHORT CTOS_USBTxReady(void);
USHORT CTOS_USBTxData(BYTE* baSBuf, USHORT usSLen);
USHORT CTOS_USBRxReady(USHORT* pusRLen);
USHORT CTOS_USBRxData(BYTE* baRBuf, USHORT* pusRLen);
USHORT CTOS_USBTxFlush(void);
USHORT CTOS_USBRxFlush(void);

USHORT CTOS_USBHostOpen(IN USHORT usVendorID, IN USHORT usProductID);
USHORT CTOS_USBHostClose(void);
USHORT CTOS_USBHostTxData(IN BYTE* baSBuf, IN ULONG ulTxLen, IN ULONG ulMSec);
USHORT CTOS_USBHostRxData(OUT BYTE* baRBuf, IN OUT ULONG* ulRxLen, IN ULONG ulMSec);

USHORT CTOS_SetUSBMode(BYTE baUSBMode);
//=============================================================================================================================
//
// GSM Functions
//
//=============================================================================================================================

#define d_GSM_GPRS_STATE_NOT_REG        0
#define d_GSM_GPRS_STATE_REG            1
#define d_GSM_GPRS_STATE_TRYING         2
#define d_GSM_GPRS_STATE_DENY           3
#define d_GSM_GPRS_STATE_UNKNOW         4
#define d_GSM_GPRS_STATE_ROAM           5

#define d_GSM_PWR_WORK                  0
#define d_GSM_PWR_STANDBY               1
#define d_GSM_PWR_SLEEP                 2

#define d_GPRS_SIM1                     0
#define d_GPRS_SIM2                     1
#define d_GPRS_SIM3                     2

#define d_TCP_GPRS_CSD_DATARATE_AUTO    0x00

#define d_GPRS_NETWORK_STATE_ONLINE     1
#define d_GPRS_NETWORK_STATE_OFFLINE    0

#define d_GPRS_PDP_CONTEXT_AUTH_NOAUTH          0
#define d_GPRS_PDP_CONTEXT_AUTH_PAP             1
#define d_GPRS_PDP_CONTEXT_AUTH_CHAP            2
#define d_GPRS_PDP_CONTEXT_AUTH_CHAP_OR_PAP     3

#define d_PPP_PDP_IPV4      0
#define d_PPP_PDP_IPV6      1
#define d_PPP_PDP_IPV4V6    2

#define d_GSM_900_1800                  0
#define d_GSM_900_1900                  1
#define d_GSM_850_1800                  2
#define d_GSM_850_1900                  3

#define d_GSM_PIN_PUK_1                 0
#define d_GSM_PIN_PUK_2                 1

#define d_GSM_AUTH_SC                   0
#define d_GSM_AUTH_PS                   1
#define d_GSM_AUTH_FD                   2

//Phonebook
#define d_GSM_PB_FD                     0
#define d_GSM_PB_SM                     1
#define d_GSM_PB_ON                     2
#define d_GSM_PB_ME                     3
#define d_GSM_PB_LD                     4
#define d_GSM_PB_MC                     5
#define d_GSM_PB_RC                     6
#define d_GSM_PB_UNKNOW                 0xFF

//Addr Type
#define d_GSM_ADDR_NUMBER               145
#define d_GSM_ADDR_CHAR                 209
#define d_GSM_ADDR_OTHER                129

#define d_GSM_SMS_REC_UNREAD            0
#define d_GSM_SMS_REC_READ              1
#define d_GSM_SMS_STO_UNSEND            2
#define d_GSM_SMS_STO_SEND              3
#define d_GSM_SMS_ALL                   4

//Unicode Type
#define d_GSM_SMS_UTF8                  0
#define d_GSM_SMS_UCS2                  1

// Packet Service Network Type
#define d_GSM_NETWORK_GPRS              0
#define d_GSM_NETWORK_EGPRS             1
#define d_GSM_NETWORK_WCDMA             2
#define d_GSM_NETWORK_HSDPA             3
#define d_GSM_NETWORK_UNKNOWN           4
#define d_GSM_NETWORK_HSUPA             5
#define d_GSM_NETWORK_LTE               6

// Manufacturer Information
#define d_GSM_MANUFACTURER_TELIT        0x01    // Telit
#define d_GSM_MANUFACTURER_SIMCOM       0x02    // SIMCOM

// Model Information
// Telit
#define d_GSM_MODEL_GC864_QUAD          0x01    // 2G GSM/GPRS
#define d_GSM_MODEL_GC864_QUAD_V2       0x02    // 2G GSM/GPRS
#define d_GSM_MODEL_CC864_SR            0x03    // 3G CDMA
#define d_GSM_MODEL_CC864_DUAL          0x04    // 3G CDMA
#define d_GSM_MODEL_UC864_E             0x05    // 3G UMTS
#define d_GSM_MODEL_UC864_E_DUAL        0x06    // 3G UMTS
#define d_GSM_MODEL_UC864_G             0x07    // 3G UMTS

// SIMCOM
#define d_GSM_MODEL_SIM900              0x21    // 2G GSM/GPRS

// Country Code
#define d_GSM_COUNTRY_TAIWAN            0
#define d_GSM_COUNTRY_SPAN              20

// GPIO control
#define d_GSM_IO_POWER      0
#define d_GSM_IO_RESET      1
#define d_GSM_IO_SIM        2
#define d_GSM_IO_VGSM       3
#define d_GSM_IO_DTR        4
#define d_GSM_IO_USBEN      5

// Module operate mode
#define d_GSM_MODULE_CMD_MODE         0x00
#define d_GSM_MODULE_DATA_MODE        0x01

// ConfigSet/Get
#define d_MOBILE_CONFIG_PDP_AUTHTYPE        1
#define d_MOBILE_CONFIG_PDP_APN             2
#define d_MOBILE_CONFIG_PDP_ID              3
#define d_MOBILE_CONFIG_PDP_PWD             4
#define d_MOBILE_CONFIG_PDP_STATUS          8

typedef struct
{
    BYTE bIndex;
    BYTE baName[20];
    BYTE bNameLen;
    BYTE baNumber[30];
    BYTE bNumberLen;
    BYTE bAddrType;
} stPhoneBook;

typedef struct
{
    BYTE bIndex;
    BYTE bType;
    BYTE baPhoneNumber[20];
    BYTE bPhoneNumberLen;
    BYTE baTimeStamp[20];
    BYTE bTimeStampLen;
    BYTE baMessage[300];
    USHORT usMessageLen;
} stSMS;

typedef struct
{
    BYTE bVp;
    BYTE bDcs;
    BYTE baDa[20];
    BYTE bDaLen;
    BYTE baMessage[300];
    USHORT usMessageLen;
} stSMS_Submit;

typedef struct
{
    BYTE bVp;
    BYTE bDcs;
    BYTE baDa[128];
    BYTE bDaLen;
    BYTE baMessage[1340];
    USHORT usMessageLen;
} stSMS_Unicode_Submit;

// General
USHORT CTOS_GSMOpen(ULONG ulBaud, BYTE bInit);
USHORT CTOS_GSMClose(void);
void CTOS_GSMReset(void);
USHORT CTOS_GSMPowerOn(void);
USHORT CTOS_GSMPowerOff(void);
USHORT CTOS_GSMSendATCmd(BYTE *baCmd, ULONG ulLen, ULONG ulTimeout);
USHORT CTOS_GSMSendData(BYTE *baData, USHORT usLen);
USHORT CTOS_GSMRecvData(BYTE *baData, USHORT *pusLen);
USHORT CTOS_GSMGetModuleOpMode(BYTE *pbOpMode);
USHORT CTOS_GSMSwitchToCmdMode(void);
USHORT CTOS_GSMSwitchToCmdMode_A(void);
USHORT CTOS_GSMSwitchToDataMode(void);
USHORT CTOS_GSMInfo(BYTE *pbManufacturer, BYTE *pbModel, BYTE *baRevision);
USHORT CTOS_GSMGetIMEI(BYTE *pbInfo);
USHORT CTOS_GSMGetNetworkType(BYTE *pbType);
USHORT CTOS_GSMSignalQuality(BYTE *bpStrength);
USHORT CTOS_GSMPowerMode(BYTE bMode);
USHORT CTOS_GSMIOControl(BYTE bGPIO, BOOL boHigh);
USHORT CTOS_GSMQueryOperatorName(BYTE *baName, BYTE *pbLen);

// SIM Control
USHORT CTOS_GSMSelectSIM(BYTE bID);
USHORT CTOS_GSMGetCurrentSIM(BYTE* bID);
USHORT CTOS_SIMCheckReady(void);
USHORT CTOS_SIMGetIMSI(BYTE *pbInfo);
USHORT CTOS_SIMGetCCID(BYTE *pbInfo);

// Call Control
USHORT CTOS_GSMDial(BYTE *baNumber, BYTE bLen);
USHORT CTOS_GSMHangup(void);

// Network
USHORT CTOS_GPRSGetRegState(BYTE *baState);
USHORT CTOS_NetworkAttach(STR *strAPN, STR *strID, STR *strPWD);
USHORT CTOS_GPRSAttach(BYTE *baAPN, BYTE bAPNLen);
USHORT CTOS_GPRSDetach(void);
USHORT CTOS_GPRSPPPConnect(void);
USHORT CTOS_GPRSEventReport(BOOL bOnOff);

// Mobile Equipment Control
USHORT CTOS_PINGetAuthStatus(void);
USHORT CTOS_PINVerify(BYTE bPinType, BYTE *baPin, BYTE bPinLen);
USHORT CTOS_PINCheckLock(BYTE locktype);
USHORT CTOS_PINLock(BYTE locktype, BYTE *pin, BYTE pinlen);
USHORT CTOS_PINUnLock(BYTE locktype, BYTE *pin, BYTE pinlen);
USHORT CTOS_PINUpdate(BYTE pintype, BYTE *oldpin, BYTE oldpinlen, BYTE *newpin, BYTE newpinlen);
USHORT CTOS_GSMPUKVerify(BYTE bPinType,BYTE *baPuk, BYTE bPukLen,BYTE *baNewPin, BYTE bNewPinLen);

// Phone Book

//SMS


//=============================================================================================================================
//
// Mobile Functions
//
//=============================================================================================================================
#define d_MOBILE_NETWORK_GPRS           0x0001
#define d_MOBILE_NETWORK_UMTS           0x0002
#define d_MOBILE_NETWORK_CDMA           0x0004
#define d_MOBILE_NETWORK_LTE            0x0008
#define d_MOBILE_NETWORK_AUTO           0x8000

USHORT CTOS_MobileSetNetworkType(USHORT usType);
USHORT CTOS_MobileGetNetworkTypeCurrent(USHORT* pusType);
USHORT CTOS_MobileGetNetworkTypeSupport(USHORT* pusType);

//=============================================================================================================================
//
// TMS Functions
//
//=============================================================================================================================
#define d_TMS_CONFIG_SET                    0x00
#define d_TMS_CONFIG_GET                    0x01

// The option of configuration
#define d_TMS_CONFIG_CONNECTION             0x00
#define d_TMS_CONFIG_IP                     0x01
#define d_TMS_CONFIG_PORT                   0x02
#define d_TMS_CONFIG_LOCALIP                0x08
#define d_TMS_CONFIG_TIME                   0x0B
#define d_TMS_CONFIG_SHOWMSG                0x0C
#define d_TMS_CONFIG_AUTOCONNECT            0x0D
#define d_TMS_CONFIG_TIMEOUT                0x0F
#define d_TMS_CONFIG_APN                    0x11
#define d_TMS_CONFIG_ISP_ID                 0x12
#define d_TMS_CONFIG_ISP_PW                 0x13
#define d_TMS_CONFIG_M_TCP_MODE             0x14
#define d_TMS_CONFIG_M_TCP_HANDSHAKE        0x15
#define d_TMS_CONFIG_M_TCP_COUNTRYCODE      0x16
#define d_TMS_CONFIG_M_TCP_PHONE            0x17
#define d_TMS_CONFIG_M_TCP_TIMEOUT          0x18

// The type of connection
#define d_CONNECTION_ETHERNET               0x02
#define d_CONNECTION_GPRS                   0x04
#define d_CONNECTION_MODEMTCP               0x08

//=============================================================================================================================
//
// Font Functions
//
//=============================================================================================================================
// Font language
// ASCII < 0x80 is world-wide same
// ASCII >=0x80 is language dependent
#define d_TTF_C0_CONTROLS                                         0x0000
#define d_TTF_BASIC_LATIN                                         0x0020
#define d_TTF_C1_CONTROLS                                         0x0080
#define d_TTF_LATIN_1_SUPPLEMENT                                  0x00A0
#define d_TTF_LATIN_EXTENDED_A                                    0x0100
#define d_TTF_LATIN_EXTENDED_B                                    0x0180
#define d_TTF_IPA_EXTENSIONS                                      0x0250
#define d_TTF_SPACING_MODIFIERS                                   0x02B0
#define d_TTF_COMBINING_DIACRITICS_MARKS                          0x0300
#define d_TTF_GREEK_AND_COPTIC                                    0x0370
#define d_TTF_CYRILLIC                                            0x0400
#define d_TTF_CYRILLIC_SUPPLEMENT                                 0x0500
#define d_TTF_ARMENIAN                                            0x0530
#define d_TTF_HEBREW                                              0x0590
#define d_TTF_ARABIC                                              0x0600
#define d_TTF_SYRIAC                                              0x0700
#define d_TTF_ARABIC_SUPPLEMENT                                   0x0750
#define d_TTF_THAANA                                              0x0780
#define d_TTF_N_KO                                                0x07C0
#define d_TTF_SAMARITAN                                           0x0800
#define d_TTF_MANDAIC                                             0x0840
#define d_TTF_DEVANAGARI                                          0x0900
#define d_TTF_BENGALI                                             0x0980
#define d_TTF_GURMUKHI                                            0x0A00
#define d_TTF_GUJARATI                                            0x0A80
#define d_TTF_ORIYA                                               0x0B00
#define d_TTF_TAMIL                                               0x0B80
#define d_TTF_TELUGU                                              0x0C00
#define d_TTF_KANNADA                                             0x0C80
#define d_TTF_MALAYALAM                                           0x0D00
#define d_TTF_SINHALA                                             0x0D80
#define d_TTF_THAI                                                0x0E00
#define d_TTF_LAO                                                 0x0E80
#define d_TTF_TIBETAN                                             0x0F00
#define d_TTF_MYANMAR                                             0x1000
#define d_TTF_GEORGIAN                                            0x10A0
#define d_TTF_HANGUL_JAMO                                         0x1100
#define d_TTF_ETHIOPIC                                            0x1200
#define d_TTF_ETHIOPIC_SUPPLEMENT                                 0x1380
#define d_TTF_CHEROKEE                                            0x13A0
#define d_TTF_UNIFIED_CANADIAN_ABORIGINAL_SYLLABICS               0x1400
#define d_TTF_OGHAM                                               0x1680
#define d_TTF_RUNIC                                               0x16A0
#define d_TTF_TAGALOG                                             0x1700
#define d_TTF_HANUNOO                                             0x1720
#define d_TTF_BUHID                                               0x1740
#define d_TTF_TAGBANWA                                            0x1760
#define d_TTF_KHMER                                               0x1780
#define d_TTF_MONGOLIAN                                           0x1800
#define d_TTF_UNIFIED_CANADIAN_ABORIGINAL_SYLLABICS_EXTENDED      0x18B0
#define d_TTF_LIMBU                                               0x1900
#define d_TTF_TAI_LE                                              0x1950
#define d_TTF_NEW_TAI_LUE                                         0x1980
#define d_TTF_KHMER_SYMBOLS                                       0x19E0
#define d_TTF_BUGINESE                                            0x1A00
#define d_TTF_TAI_THAM                                            0x1A20
#define d_TTF_BALINESE                                            0x1B00
#define d_TTF_SUNDANESE                                           0x1B80
#define d_TTF_BATAK                                               0x1BC0
#define d_TTF_LEPCHA                                              0x1C00
#define d_TTF_OL_CHIKI                                            0x1C50
#define d_TTF_SUDANESE_SUPPLEMENT                                 0x1CC0
#define d_TTF_VEDIC_EXTENSIONS                                    0x1CD0
#define d_TTF_PHONETIC_EXTENSIONS                                 0x1D00
#define d_TTF_PHONETIC_EXTENSIONS_SUPPLEMENT                      0x1D80
#define d_TTF_COMBINING_DIACRITICS_MARKS_SUPPLEMENT               0x1DC0
#define d_TTF_LATIN_EXTENDED_ADDITIONAL                           0x1E00
#define d_TTF_GREEK_EXTENDED                                      0x1F00
#define d_TTF_GENERAL_PUNCTUATION                                 0x2000
#define d_TTF_SUPERSCRIPTS_AND_SUBSCRIPTS                         0x2070
#define d_TTF_CURRENCY_SYMBOLS                                    0x20A0
#define d_TTF_COMBINING_DIACRITICS_MARKS_FOR_SYMBOLS              0x20D0
#define d_TTF_LETTERLIKE_SYMBOLS                                  0x2100
#define d_TTF_NUMBER_FORM                                         0x2150
#define d_TTF_ARROWS                                              0x2190
#define d_TTF_MATHEMATICAL_OPERATOR                               0x2200
#define d_TTF_MISCELLANEOUS_TECHNICAL                             0x2300
#define d_TTF_CONTROL_PICTURES                                    0x2400
#define d_TTF_OPTICAL_CHARACTER_RECOGNITION                       0x2440
#define d_TTF_ENCLOSED_ALPHANUMERICS                              0x2460
#define d_TTF_BOX_DRAWING                                         0x2500
#define d_TTF_BLOCK_ELEMENT                                       0x2580
#define d_TTF_GEOMETRIC_SHAPES                                    0x25A0
#define d_TTF_MISCELLANEOUS_SYMBOLS                               0x2600
#define d_TTF_DINGBATS                                            0x2700
#define d_TTF_MISCELLANEOUS_MATHEMATICAL_SYMBOLS_A                0x27C0
#define d_TTF_SUPPLEMENTAL_ARROWS_A                               0x27F0
#define d_TTF_BRAILLE_PATTERNS                                    0x2800
#define d_TTF_SUPPLEMENTAL_ARROWS_B                               0x2900
#define d_TTF_MISCELLANEOUS_MATHEMATICAL_SYMBOLS_B                0x2980
#define d_TTF_SUPPLEMENTAL_MATHEMATICAL_OPERATOR                  0x2A00
#define d_TTF_MISCELLANEOUS_SYMBOLS_AND_ARROWS                    0x2B00
#define d_TTF_GLAGOLITIC                                          0x2C00
#define d_TTF_LATIN_EXTENDED_C                                    0x2C60
#define d_TTF_COPTIC                                              0x2C80
#define d_TTF_GEORGIAN_SUPPLEMENT                                 0x2D00
#define d_TTF_TIFINAGH                                            0x2D30
#define d_TTF_ETHIOPIC_EXTENDED                                   0x2D80
#define d_TTF_SUPPLEMENTAL_PUNCTUATION                            0x2E00
#define d_TTF_CJK_RADICALS_SUPPLEMENT                             0x2E80
#define d_TTF_KANGXI_RADICALS                                     0x2F00
#define d_TTF_IDEOGRAPHIC_DESCRIPTION_CHARACTERS                  0x2FF0
#define d_TTF_CJK_SYMBOLS_AND_PUNCTUATION                         0x3000
#define d_TTF_HIRAGANA                                            0x3040
#define d_TTF_KATAKANA                                            0x30A0
#define d_TTF_BOPOMOFO                                            0x3100
#define d_TTF_HANGUL_COMPATIBILITY_JAMO                           0x3130
#define d_TTF_KANBUN                                              0x3190
#define d_TTF_BOPOMOFO_EXTENDED                                   0x31A0
#define d_TTF_CJK_STROKES                                         0x31C0
#define d_TTF_KATAKANA_PHONETIC_EXTENSIONS                        0x31F0
#define d_TTF_ENCLOSED_CJK_LETTERS_AND_MONTHS                     0x3200
#define d_TTF_CJK_COMPATIBILITY                                   0x3300
#define d_TTF_CJK_UNIFIED_IDEOGRAPHS_EXTENSION_A                  0x3400
#define d_TTF_YIJING_HEXAGRAMS_SYMBOLS                            0x4DC0
#define d_TTF_CJK_UNIFIED_IDEOGRAPHS                              0x4E00
#define d_TTF_YI_SYLLABLES                                        0xA000
#define d_TTF_YI_RADICALS                                         0xA490
#define d_TTF_LISU                                                0xA4D0
#define d_TTF_VAI                                                 0xA500
#define d_TTF_CYRILLIC_EXTENDED_B                                 0xA640
#define d_TTF_BAMUM                                               0xA6A0
#define d_TTF_MODIFIER_TONE_LETTERS                               0xA700
#define d_TTF_LATIN_EXTENDED_D                                    0xA720
#define d_TTF_SYLOTI_NAGRI                                        0xA800
#define d_TTF_IND_NO                                              0xA830
#define d_TTF_PHAGS_PA                                            0xA840
#define d_TTF_SAURASHTRA                                          0xA880
#define d_TTF_DEVA_EXT                                            0xA8E0
#define d_TTF_KAYAH_LI                                            0xA900
#define d_TTF_REJANG                                              0xA930
#define d_TTF_JAVANESE                                            0xA980
#define d_TTF_CHAM                                                0xAA00
#define d_TTF_MYANMAR_EXTA                                        0xAA60
#define d_TTF_TAI_VIET                                            0xAA80
#define d_TTF_MEETEI_EXT                                          0xAAE0
#define d_TTF_ETHIOPIC_EXT_A                                      0xAB00
#define d_TTF_MEETEI_MAYEK                                        0xABC0
#define d_TTF_HANGUL_SYLLABLES                                    0xAC00
#define d_TTF_HANGUL_JAMO_EXTENDED_B                              0xD7B0
#define d_TTF_HIGH_HALF_ZONE_OF_UTF_16                            0xD800
#define d_TTF_LOW_HALF_ZONE_OF_UTF_16                             0xDC00
#define d_TTF_PRIVATE_USE_ZONE                                    0xE000
#define d_TTF_CJK_COMPATIBILITY_IDEOGRAPHS                        0xF900
#define d_TTF_ALPHABETIC_PRESENTATION_FORMS                       0xFB00
#define d_TTF_ARABIC_PRESENTATION_FORMS_A                         0xFB50
#define d_TTF_VARIATION_SELECTOR                                  0xFE00
#define d_TTF_VERTICAL_FORMS                                      0xFE10
#define d_TTF_COMBINING_HALF_MARKS                                0xFE20
#define d_TTF_CJK_COMPATIBILITY_FORMS                             0xFE30
#define d_TTF_SMALL_FORM_VARIANTS                                 0xFE50
#define d_TTF_ARABIC_PRESENTATION_FORMS_B                         0xFE70
#define d_TTF_HALFWIDTH_AND_FULLWIDTH_FORMS                       0xFF00
#define d_TTF_SPECIALS                                            0xFFF0

#define d_FONT_EMPTY                                              0       //No font
#define d_FONT_CHINESE_TAIWAN                                     1028    //Chinese(Taiwan)
#define d_FONT_CZECH                                              1029    //Czech
#define d_FONT_JAPANESE                                           1041    //Japanese
#define d_FONT_KOREAN                                             1042    //Korean
#define d_FONT_PORTUGUESE_BRAZIL                                  1046    //Portuguese(Brazil)
#define d_FONT_RUSSIAN                                            1049    //Russian
#define d_FONT_THAI                                               1054    //Thai
#define d_FONT_TURKISH                                            1055    //Turkish
#define d_FONT_FARSI                                              1065    //Farsi
#define d_FONT_VIETNAMESE                                         1066    //Vietnamese
#define d_FONT_CHINESE_PRC                                        2052    //Chinese(PRC)
#define d_FONT_CHINESE_PRC1                                       2054    //Simple(Song)
#define d_FONT_PORTUGUESE_PORTUGAL                                2070    //Portuguese(Portugal)
#define d_FONT_SPANISH                                            3082    //Spanish(Spain)
#define d_FONT_ARABIC_QATAR                                       16385   //Arabic(Qatar)
#define d_FONT_CHINESE_TAIWAN_PLUS                                64507   //Chinese(Taiwan) with Symbol
#define d_FONT_DEFAULTASCII                                       36864
// Font size
#define d_FONT_8x8                                                0x0808
#define d_FONT_8x16                                               0x0810
#define d_FONT_16x16                                              0x1010
#define d_FONT_12x24                                              0x0C18
#define d_FONT_24x24                                              0x1818
#define d_FONT_9x9                                                0x0909
#define d_FONT_9x18                                               0x0912
#define d_FONT_16x30                                              0x101E
#define d_FONT_20x40                                              0x1428

// for printer font type set
#define d_FONT_NO_SET_TYPE                                        0
#define d_FONT_TYPE1                                              1
#define d_FONT_TYPE2                                              2
#define d_FONT_TYPE3                                              3
//----for type of CTOS_PrinterCode128VerticalBarcode
#define d_TYPE_ALIGNLEFT                                              0
#define d_TYPE_ALIGNCENTER                                            1
#define d_TYPE_ALIGNRIGHT                                             2

#define	d_TYPE_BARCODE_XPOS			0
#define	d_TYPE_BARCODE_ALIGNLEFT	1
#define d_TYPE_BARCODE_ALIGNCENTER 	2
#define	d_TYPE_BARCODE_ALIGNRIGHT	3

#define	d_SHOW_NO_CHAR			0
#define	d_SHOW_CHAR_SPACE		1
#define	d_SHOW_CHAR_NO_SPACE	2
//----for type of CTOS_PrinterCode128VerticalBarcodeEx
#define	d_TYPE_CONTENT_XPOS			0
#define	d_TYPE_CONTENT_ALIGNLEFT	1
#define d_TYPE_CONTENT_ALIGNCENTER 	2
#define	d_TYPE_CONTENT_ALIGNRIGHT	3


// for font usage
#define d_FONT_LCD_USE                                            0x00
#define d_FONT_PRINTER_USE                                        0x01
#define d_FONT_FNT_MODE                                           0
#define d_FONT_TTF_MODE                                           1
#define d_FONT_DEFAULT_TTF                                        "ca_default.ttf"

//----------------------------------------------------------------------
// FONT Definition
//----------------------------------------------------------------------
// font device definition
#define d_FONT_DEVICE_LCD_0                                                 0x00
#define d_FONT_DEVICE_LCD_1                                                 0x01
#define d_FONT_DEVICE_PRINTER                                               0x80

// font style definition
#define d_FONT_STYLE_NORMAL                                                 0x0000
#define d_FONT_STYLE_REVERSE                                                0x0001
#define d_FONT_STYLE_UNDERLINE                                              0x0002
#define d_FONT_STYLE_BOLD                                                   0x0004
#define d_FONT_STYLE_ITALIC                                                 0x0010

// FNT Lauguage definition
#define d_FNT_LANGUAGE_ALPHABET                                             0x0000
#define d_FNT_LANGUAGE_CHINESE_TRADITIONAL                                  0x0001  //Chinese(Traiditional)
#define d_FNT_LANGUAGE_CHINESE_SIMPLIFIED                                   0x0002    //Chinese(Simplified)
#define d_FNT_LANGUAGE_JAPANESE                                             0x0003    //Japanese
#define d_FNT_LANGUAGE_THAI                                                 0x0004    //Thai
#define d_FNT_LANGUAGE_VIETNAMESE                                           0x0005    //Vietnamese
#define d_FNT_LANGUAGE_KOREAN                                               0x0006    //Korean
#define d_FNT_LANGUAGE_RUSSIAN                                              0x0007  //Russian
#define d_FNT_LANGUAGE_PORTUGUESE_PORTUGAL                                  d_FNT_LANGUAGE_ALPHABET
#define d_FNT_LANGUAGE_SPANISH                                              d_FNT_LANGUAGE_ALPHABET
#define d_FNT_LANGUAGE_TURKISH                                              d_FNT_LANGUAGE_ALPHABET
#define d_FNT_LANGUAGE_FARSI                                                d_FNT_LANGUAGE_ALPHABET

#define d_FNT_LANGUAGE_PORTUGUESE_BRAZIL                                    d_FNT_LANGUAGE_ALPHABET
#define d_FNT_LANGUAGE_CZECH                                                d_FNT_LANGUAGE_ALPHABET
#define d_FNT_LANGUAGE_ARABIC_QATAR                                         d_FNT_LANGUAGE_ALPHABET

// FNT FontID definition
#define d_FNT_FONTID_EMPTY                                                  0       //No font
#define d_FNT_FONTID_CHINESE_TAIWAN                                         1028    //Chinese(Taiwan)
#define d_FNT_FONTID_CZECH                                                  1029    //Czech
#define d_FNT_FONTID_JAPANESE                                               1041    //Japanese
#define d_FNT_FONTID_KOREAN                                                 1042    //Korean
#define d_FNT_FONTID_PORTUGUESE_BRAZIL                                      1046    //Portuguese(Brazil)
#define d_FNT_FONTID_RUSSIAN                                                1049    //Russian
#define d_FNT_FONTID_THAI                                                   1054    //Thai
#define d_FNT_FONTID_TURKISH                                                1055    //Turkish
#define d_FNT_FONTID_FARSI                                                  1065    //Farsi
#define d_FNT_FONTID_VIETNAMESE                                             1066    //Vietnamese
#define d_FNT_FONTID_CHINESE_PRC                                            2052    //Chinese(PRC)
#define d_FNT_FONTID_CHINESE_PRC1                                           2054    //Simple(Song)
#define d_FNT_FONTID_PORTUGUESE_PORTUGAL                                    2070    //Portuguese(Portugal)
#define d_FNT_FONTID_SPANISH                                                3082    //Spanish(Spain)
#define d_FNT_FONTID_ARABIC_QATAR                                           16385   //Arabic(Qatar)
#define d_FNT_FONTID_CHINESE_TAIWAN_PLUS                                    64507   //Chinese(Taiwan) with Symbol
#define d_FNT_FONTID_DEFAULTASCII                                           36864

typedef struct
{
 BYTE *pbName;
}CTOS_stTTFInfo;
//----------------------------------------------------------------------
// Font functions
//----------------------------------------------------------------------
// FONT mode (TTF/FNT) selection
USHORT CTOS_FontSelectMode(BYTE bDevice,BYTE bMode);
// FNT mode
USHORT CTOS_FontFNTNum(USHORT* pusIndex);
USHORT CTOS_FontFNTInfo(USHORT usIndex,USHORT* pusFontID,USHORT* pusFontSize/*,USHORT* pusFontStyle*/);
USHORT CTOS_FontFNTSelectLanguage(BYTE bDevice,USHORT usLanguage);
USHORT CTOS_FontFNTSelectFont(BYTE bDevice,USHORT usFontID);
USHORT CTOS_FontFNTSelectASCIIFont(BYTE bDevice,USHORT usFontID);
USHORT CTOS_FontFNTSelectStyle(BYTE bDevice,USHORT usStyle);
USHORT CTOS_FontFNTSelectSize(BYTE bDevice,USHORT usFontSize);

// TTF mode
USHORT CTOS_FontTTFCheckSupport(ULONG ulEncoding, BOOL *fSupported );
USHORT CTOS_FontTTFSelectFontFile(BYTE bDevice,BYTE *baFontFileName, BYTE bIndex);
USHORT CTOS_FontTTFSelectStyle(BYTE bDevice,USHORT usStyle);
USHORT CTOS_FontTTFSelectSize(BYTE bDevice,USHORT usFontSize);
USHORT CTOS_FontTTFSwitchDisplayMode(BYTE bDevice, USHORT usMode);
USHORT CTOS_FontTTFInfo(BYTE* bpNumInfo, CTOS_stTTFInfo** stInfo );
USHORT CTOS_FontTTFRemove(BYTE* bpName);
//----------------------------------------------------------------------
// LCD Definition
//----------------------------------------------------------------------
#define d_LCD_DEVICE_0                                                  d_FONT_DEVICE_LCD_0
#define d_LCD_DEVICE_1                                                  d_FONT_DEVICE_LCD_1

//----------------------------------------------------------------------
// LCD control functions
//----------------------------------------------------------------------
// General

// Graphic Mode

// Text Mode

// future function

//=============================================================================================================================
//
// LCD Functions
//
//=============================================================================================================================

// Graphic mode canvas x/y size
#define d_LCD_CANVAS_X_SIZE                                       128
#define d_LCD_CANVAS_Y_SIZE                                       (64*4)
// Graphic/text mode window x/y size
#define d_LCD_WINDOW_X_SIZE                                       128
#define d_LCD_WINDOW_Y_SIZE                                       64
// value for bMode
#define d_LCD_GRAPHIC_MODE                                        0
#define d_LCD_TEXT_MODE                                           1
#define d_LCD_GRAPHIC_HIGH_RES_MODE                               3
#define d_LCD_TEXT_HIGH_RES_MODE                                  4

// value for English Size
#define d_LCD_FONT_8x8                                            d_FONT_8x8
#define d_LCD_FONT_8x16                                           d_FONT_8x16
#define d_LCD_FONT_12x24                                          d_FONT_12x24

// value for bFill
#define d_LCD_FILL_0                                              0
#define d_LCD_FILL_1                                              1
#define d_LCD_FILL_XOR                                            2

// for font shift
#define d_LCD_SHIFTLEFT                                           0
#define d_LCD_SHIFTRIGHT                                          1
#define d_LCD_SHIFTUP                                             0
#define d_LCD_SHIFTDOWN                                           1
#define d_LCD_WHITE                                               0xFFFFFF
#define d_LCD_BLACK                                               0x000000
#define d_LCD_BLUE                                                0xFF0000
#define d_LCD_GREEN                                               0x00FF00
#define d_LCD_RED                                                 0x0000FF

// for show pic mode
#define d_LCD_SHOWPIC_MONO                                        0
#define d_LCD_SHOWPIC_RGB                                         1

#define d_LCD_ALIGNLEFT                                           0
#define d_LCD_ALIGNCENTER                                         1
#define d_LCD_ALIGNRIGHT                                          2
// for usMode CTOS_LCDTTFSwitchDisplayMode()
#define d_TTF_MODE_DEFAULT                                        0x0000
#define d_TTF_MODE_VIETNAM                                        0xA001
#define d_TTF_MODE_BURMA                                          0xA002
#define d_TTF_MODE_KHMER                                          0xA003
#define d_TTF_MODE_SPAIN                                          0xA004

//for LCD attribute
#define d_RESOLUTION_480x320          ((480 << 16) | 320)
#define d_RESOLUTION_320x480          ((320 << 16) | 480)
#define d_RESOLUTION_320x240          ((320 << 16) | 240)
#define d_RESOLUTION_128x64           ((128 << 16) | 64)
#define d_RESOLUTION_128x32           ((128 << 16) | 32)
#define d_COLOR_MONO                                              1
#define d_COLOR_262K                                              2
#define d_COLOR_16M                                               3
#define d_TOUCH_NONE                                              0
#define d_TOUCH_RESISTOR                                          1
#define d_TOUCH_CAPACITOR_1P                                      2
//for LCDGPicInfoGet
#define d_PIC_WIDTH                                               1
#define d_PIC_HEIGHT                                              2
//for TextoutEx
#define d_TEXT_NORMAL                                             0
#define d_TEXT_TRANSPARENT_BG                                     1
// RotateImage
#define d_0_DEGREE                                                0
#define d_90_DEGREE                                               1
#define d_180_DEGREE                                              2
#define d_270_DEGREE                                              3

// For CTOS_LCDGMenu().
enum TAttribute {
    _taNormal  = 0x00,
    _taReverse = 0x01,
    //_taClrOne  = 0x02,
    _taRight   = 0x04,
    _taCenter  = 0x08,
    _taErrCode = 0x10,
    _taDelay   = 0x20
};
// For CTOS_LCDTMenu().
enum TAttribute_T {
    _taTNormal  = 0x00,
    _taTReverse = 0x01,
    //_taTClrOne  = 0x02,
    _taTRight   = 0x04,
    _taTCenter  = 0x08,
    _taTErrCode = 0x10,
    _taTDelay   = 0x20
};

// For CTOS_UIKeypad().
#define d_UI_KEYPAD_ENGLISH {" 0", "qzQZ1", "abcABC2", "defDEF3", "ghiGHI4", "jklJKL5", "mnoMNO6", "prsPRS7", "tuvTUV8", "wxyWXY9", ":;/\\|?,.<>", ".!@#$%^&*()"}
#define d_UI_KEYPAD_NUM_RAD {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "", "."}
#define d_UI_KEYPAD_NUM {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "", ""}

// General
USHORT CTOS_LCDSelectMode(BYTE bMode);
USHORT CTOS_LCDSelectModeEx(BYTE bMode, BOOL fClear);
USHORT CTOS_LCDReflesh(void);
USHORT CTOS_LCDForeGndColor(ULONG ulColor);
USHORT CTOS_LCDBackGndColor(ULONG ulColor);
USHORT CTOS_LCDFontSelectMode(BYTE bMode);
USHORT CTOS_LCDTTFSelect(BYTE *baFilename, BYTE bIndex);
USHORT CTOS_LCDTTFCheckLanguageSupport(ULONG ulLanguage, BOOL *fSupported );
USHORT CTOS_LCDTTFSwitchDisplayMode(USHORT usMode);
USHORT CTOS_LCDAttributeGet(ULONG *pulResolution, BYTE *pbColor, BYTE *pbTouch);

// Graphic Mode
USHORT CTOS_LCDGClearCanvas(void);
USHORT CTOS_LCDGPixel(USHORT usX,USHORT usY, BOOL boPat);
USHORT CTOS_LCDGTextOut(USHORT usX, USHORT usY, UCHAR* pusBuf, USHORT usFontSize, BOOL boReverse);
USHORT CTOS_LCDGTextOutEx(USHORT usX, USHORT usY, UCHAR* pusBuf, USHORT usFontSize, BOOL boReverse, BYTE bType);
USHORT CTOS_LCDGTextOutAligned( USHORT usY, UCHAR* pusBuf, USHORT usFontSize, BOOL boReverse, BYTE bMode);
USHORT CTOS_LCDGTextOutAlignedEx(USHORT usY, UCHAR* pusBuf, USHORT usFontSize, BOOL boReverse, BYTE bMode, BYTE bType);
USHORT CTOS_LCDGSetBox(USHORT usX, USHORT usY, USHORT usXSize, USHORT usYSize, BYTE bFill);
USHORT CTOS_LCDGShowPic(USHORT usX, USHORT usY, BYTE* baPat, ULONG ulPatLen, USHORT usXSize);
USHORT CTOS_LCDGClearWindow(void);
USHORT CTOS_LCDGMoveWindow(USHORT usOffset);
USHORT CTOS_LCDGGetWindowOffset(void);
USHORT CTOS_LCDGShowPicEx(UCHAR bMode,USHORT usX, USHORT usY, BYTE* baPat, ULONG ulPatLen, USHORT usXSize);
USHORT CTOS_LCDGShowBMPPic(USHORT usX, USHORT usY, BYTE *baFilename);
USHORT CTOS_LCDGPicInfoGet(BYTE *baFilename, BYTE bTag, ULONG *pulData);
USHORT CTOS_LCDGPic2CPF(BYTE *pbFilename, ULONG ulBufSize, BYTE *bCPFBuf);
USHORT CTOS_LCDGShowCPF(USHORT usX, USHORT usY, ULONG ulWidth, ULONG ulHeight, BYTE *Buf);
USHORT CTOS_LCDGShowImage(USHORT usX, USHORT usY, BYTE *baFilename);
USHORT CTOS_LCDGShowRotateImage(USHORT usX, USHORT usY, BYTE *baFilename, BYTE bRotation);
USHORT CTOS_LCDGScreenShot(USHORT usX, USHORT usY, USHORT usXSize, USHORT usYSize, BYTE * baFile);
// Text Mode
USHORT CTOS_LCDTClearDisplay(void);
USHORT CTOS_LCDTGotoXY(USHORT usX,USHORT usY);
USHORT CTOS_LCDTWhereX(void);
USHORT CTOS_LCDTWhereY(void);
USHORT CTOS_LCDTPrint(UCHAR* sBuf);
USHORT CTOS_LCDTPrintXY(USHORT usX, USHORT usY, UCHAR* pbBuf);
USHORT CTOS_LCDTPutch(UCHAR ch);
USHORT CTOS_LCDTPutchXY (USHORT usX, USHORT usY, UCHAR bChar);
USHORT CTOS_LCDTClear2EOL(void);
USHORT CTOS_LCDTSetReverse(BOOL boReverse);
USHORT CTOS_LCDTSelectFontSize(USHORT usFontSize);
USHORT CTOS_LCDTPrintAligned(USHORT usY, UCHAR* pbBuf, BYTE bMode);
USHORT CTOS_LCDTGetStringWidth(BYTE *pbBuf, USHORT *pusStrWidth);

// User Mode
USHORT CTOS_UIKeypad(USHORT usX, USHORT usY, STR *pcaKeyboardLayout[], UCHAR ucCursorBlinkInterval, UCHAR ucDelayToNextChar, BOOL boEnableCursorMove, BOOL boOneRadixPointOnly, UCHAR ucDigitAfterRadixPoint, BYTE bPasswordMask, STR caData[], UCHAR ucDataLen);

USHORT CTOS_SetBMPPalette(BOOL boIsEnable);
USHORT CTOS_GetBMPPalette(BOOL *fEnable);
//=============================================================================================================================
//
// Keyboard Functions
//
//=============================================================================================================================

#define d_KBD_INVALID                      0xFF

#define d_KBD_1                            '1'
#define d_KBD_2                            '2'
#define d_KBD_3                            '3'
#define d_KBD_4                            '4'
#define d_KBD_5                            '5'
#define d_KBD_6                            '6'
#define d_KBD_7                            '7'
#define d_KBD_8                            '8'
#define d_KBD_9                            '9'
#define d_KBD_0                            '0'

#define d_KBD_K1                           'X'
#define d_KBD_K2                           'Y'
#define d_KBD_K3                           'I'
#define d_KBD_K4                           'J'
#define d_KBD_UP                           'U'
#define d_KBD_DOWN                         'D'

#define d_KBD_CANCEL                       'C'
#define d_KBD_CLEAR                        'R'
#define d_KBD_ENTER                        'A'
#define d_KBD_DOT                          'Q'
#define d_KBD_00                           'P'

#define d_KBD_X                            'Q'
#define d_KBD_COMMA                        'P'

#define d_KBD_CREDITCARD                   'D'
#define d_KBD_SUBTOTAL                     'S'
#define d_KBD_POWER                        'W'
#define d_KBD_PERCENTAGE                   'E'
#define d_KBD_PLU                          'U'

#define d_KBD_F1                           'X'
#define d_KBD_F2                           'Y'
#define d_KBD_F3                           'I'
#define d_KBD_F4                           'J'
#define d_KBD_F5                           'K'
#define d_KBD_F6                           'L'
#define d_KBD_F7                           'M'
#define d_KBD_F8                           'N'

USHORT CTOS_KBDGet(BYTE* pbKey);
USHORT CTOS_KBDHit(BYTE* pbKey);
USHORT CTOS_KBDBufCheck(BOOL *fKeyPressed);
USHORT CTOS_KBDBufGet(UCHAR *bKey);
USHORT CTOS_KBDBufPut(UCHAR bKey);
USHORT CTOS_KBDBufFlush(void);
USHORT CTOS_KBDSetSound(BYTE bOnOff);
USHORT CTOS_KBDSetFrequence(USHORT usFreq, USHORT usDuration);
USHORT CTOS_KBDInKey(BOOL* fKeyIn);
USHORT CTOS_KBDInKeyCheck(BYTE *pbKey);
USHORT CTOS_KBDSetResetEnable(BOOL boIsEnable);
USHORT CTOS_KBDScan(BYTE *pbKey);

//=============================================================================================================================
//
// Printer Functions
//
//=============================================================================================================================
#define PAPER_X_SIZE            384
#define d_PRINTER_ALIGNLEFT     0
#define d_PRINTER_ALIGNCENTER   1
#define d_PRINTER_ALIGNRIGHT    2

typedef struct
{
    USHORT FontSize;
    USHORT X_Zoom;
    USHORT Y_Zoom;
    USHORT X_Space;
    USHORT Y_Space;
} CTOS_FONT_ATTRIB;

USHORT CTOS_PrinterPutString(UCHAR* baBuf);
USHORT CTOS_PrinterPutStringAligned (UCHAR* pbBuf, BYTE bMode);
USHORT CTOS_PrinterLogo(BYTE* baLogo, USHORT usXstart, USHORT usXsize, USHORT usY8Size);
USHORT CTOS_PrinterFline(USHORT usLines);
USHORT CTOS_PrinterStatus(void);
USHORT CTOS_PrinterBMPPic(USHORT usX, BYTE *baFilename);
USHORT CTOS_PrinterImage(USHORT usX, BYTE *baFileName);

// TTF
USHORT CTOS_PrinterFontSelectMode(BYTE bMode);
USHORT CTOS_PrinterTTFSwitchDisplayMode(USHORT usMode);

USHORT CTOS_PrinterBufferPutString(BYTE* pbPtr, USHORT usXPos, USHORT usYPos, BYTE *baStr, CTOS_FONT_ATTRIB* ATTRIB);
USHORT CTOS_PrinterBufferPutStringAligned(BYTE* pbPtr,  USHORT usYPos, BYTE *baStr, CTOS_FONT_ATTRIB* ATTRIB, BYTE bMode);
USHORT CTOS_PrinterBufferOutput(BYTE* pbPtr, USHORT usY8Len);
USHORT CTOS_PrinterSetWorkTime(USHORT usWorkTime, USHORT usCoolTime);
USHORT CTOS_PrinterSetHeatLevel(UCHAR bHeatLevel);
USHORT CTOS_PrinterGetHeatLevel(UCHAR *bHeatLevel);

USHORT CTOS_PrinterCodaBarBarcode(IN USHORT x, IN USHORT y, IN BYTE *baCodeContent, IN BYTE bContentLen, IN BYTE bXExtend, IN BYTE bY8Extend, IN BOOL bShowChar);
USHORT CTOS_PrinterCode39Barcode(IN USHORT x, IN USHORT y, IN BYTE *baCodeContent, IN BYTE bContentLen, IN BYTE bXExtend, IN BYTE bY8Extend, IN BOOL bShowChar);
USHORT CTOS_PrinterEAN13Barcode(IN USHORT x, IN USHORT y, IN BYTE *baCodeContent, IN BYTE bXExtend, IN BYTE bY8Extend, IN BOOL bShowChar);
USHORT CTOS_PrinterCode128Barcode(IN USHORT x, IN USHORT y, IN BYTE *baCodeContent, IN BYTE bContentLen, IN BYTE bXExtend, IN BYTE bY8Extend, IN BOOL bShowChar);
USHORT CTOS_PrinterInterleaved2of5Barcode(USHORT x, USHORT y, BYTE *baCodeContent, BYTE bContentLen, BYTE bXExtend, BYTE bY8Extend, BOOL bShowChar);
USHORT CTOS_PrinterCode128VerticalBarcode(IN USHORT usX, IN BYTE *baCodeContent, IN BYTE bContentLen, IN BYTE bXExtend, IN BYTE bYExtend, IN BOOL bShowChar, IN BYTE bType);
USHORT CTOS_PrinterCode128VerticalBarcodeEx(IN USHORT usX_content, IN USHORT usX_barcode, IN BYTE *baCodeContent, IN BYTE bContentLen, IN BYTE bXExtend, IN BYTE bYExtend, IN BYTE bShowChar, IN BYTE bType_content,IN BYTE bType_barcode);
//=============================================================================================================================
//
// Printer Buffer Functions
//
//=============================================================================================================================
#define PB_CANVAS_X_SIZE            384
#define PB_CANVAS_Y_SIZE            80
#define MAX_PB_CANVAS_NUM           2

#define d_ORIGINAL                  0x01
#define d_DOUBLE                    0x02
#define d_ONE_AND_HALF              0x13        //Enlarge 1.5

void CTOS_PrinterBufferEnable(void);
USHORT CTOS_PrinterBufferInit(BYTE* pPtr, USHORT usHeight);
USHORT CTOS_PrinterBufferSelectActiveAddress (BYTE *pPtr);
USHORT CTOS_PrinterBufferFill(USHORT usXStart, USHORT usYStart, USHORT usXEnd, USHORT usYEnd, BOOL fPat);
USHORT CTOS_PrinterBufferHLine(USHORT usXStart, USHORT usYStart, USHORT usXEnd, BOOL fPat);
USHORT CTOS_PrinterBufferVLine(USHORT usXStart, USHORT usYStart, USHORT usYEnd, BOOL fPat);
USHORT CTOS_PrinterBufferLogo(USHORT usXPos, USHORT usYPos, USHORT usWidth, USHORT usHeight, BYTE *baPat);
USHORT CTOS_PrinterBufferPixel(USHORT usXPos, USHORT usYPos,BOOL fPat);
USHORT CTOS_PrinterBufferEAN13Barcode(IN USHORT x, IN USHORT y, IN BYTE *baCodeContent, IN BYTE bXExtend, IN BYTE bY8Extend, IN BOOL bShowChar);
USHORT CTOS_PrinterBufferCodaBarBarcode(IN USHORT x, IN USHORT y, IN BYTE *baCodeContent, IN BYTE bContentLen, IN BYTE bXExtend, IN BYTE bY8Extend, IN BOOL bShowChar);
USHORT CTOS_PrinterBufferCode39Barcode(IN USHORT x, IN USHORT y, IN BYTE *baCodeContent, IN BYTE bContentLen, IN BYTE bXExtend, IN BYTE bY8Extend, IN BOOL bShowChar);
USHORT CTOS_PrinterBufferCode128Barcode(IN USHORT x, IN USHORT y, IN BYTE *baCodeContent, IN BYTE bContentLen, IN BYTE bXExtend, IN BYTE bY8Extend, IN BOOL bShowChar);
USHORT CTOS_PrinterBufferInterleaved2of5Barcode(USHORT x, USHORT y, BYTE *baCodeContent, BYTE bContentLen, BYTE bXExtend, BYTE bY8Extend, BOOL bShowChar);
USHORT CTOS_PrinterBufferBMPPic(BYTE* pbPtr, USHORT usXPos, USHORT usYPos, BYTE *baFilename);
USHORT CTOS_PrinterBufferImage(BYTE *pbPtr, USHORT usXPos, USHORT usYPos, BYTE *baFileName);
//=============================================================================================================================
//
// Smart Card  & Memory Card Functions
//
//=============================================================================================================================

// value for bID
#define d_SC_USER                           0
#define d_SC_SAM1                           1
#define d_SC_SAM2                           2
#define d_SC_SAM3                           3
#define d_SC_SAM4                           4
#define d_SC_MAX_SOCKET                     4

// value for bVolt
#define d_SC_5V                             1
#define d_SC_3V                             2
#define d_SC_1_8V                           3

// mask for bStatus
#define d_MK_SC_PRESENT                     1
#define d_MK_SC_ACTIVE                      2

// value for CardType of CTOS_ATR
#define d_SC_TYPE_T0                        0
#define d_SC_TYPE_T1                        1
#define d_SC_TYPE_MEM                       2
#define d_SC_TYPE_I2C                       3
#define d_SC_TYPE_RFU                       4

struct SCUserCardAPI
{
    USHORT (*CTOS_SCStatus)(BYTE bID, BYTE* baStatus);
    USHORT (*CTOS_SCPowerOff)(BYTE bID);
    USHORT (*CTOS_SCResetEMV)(BYTE bID, BYTE bVolt, BYTE* baATR, BYTE* baATRLen, BYTE* baCardType);
    USHORT (*CTOS_SCResetISO)(BYTE bID, BYTE bVolt, BYTE* baATR, BYTE* baATRLen, BYTE* baCardType);
    USHORT (*CTOS_SCCommonReset)(BYTE bID, BYTE bTA1, BOOL fColdReset, BOOL fEMV, BOOL fPTS, BOOL fIFSD, BYTE bVolt, BYTE* baATR, BYTE* bATRLen, BYTE* bCardType);
    USHORT (*CTOS_SCSendAPDU)(BYTE bID, BYTE* baSBuf, USHORT usSLen, BYTE* baRBuf, USHORT* pusRLen);

};

USHORT CTOS_SCStatus(BYTE bID, BYTE* baStatus);
USHORT CTOS_SCPowerOff(BYTE bID);
USHORT CTOS_SCResetEMV(BYTE bID, BYTE bVolt, BYTE* baATR, BYTE* baATRLen, BYTE* baCardType);
USHORT CTOS_SCResetISO(BYTE bID, BYTE bVolt, BYTE* baATR, BYTE* baATRLen, BYTE* baCardType);
USHORT CTOS_SCSendAPDU(BYTE bID, BYTE* baSBuf, USHORT usSLen, BYTE* baRBuf, USHORT* pusRLen);

//Memory Card Functions

//=============================================================================================================================
//
// MSR Functions
//
//=============================================================================================================================

// output value for bTkxErr
#define d_MSR_SUCCESS                       0x00
#define d_MSR_STX_NOT_FOUND                 0x81
#define d_MSR_NO_DATA                       0x82
#define d_MSR_BUF_OVERFLOW                  0x83
#define d_MSR_ETX_NOT_FOUND                 0x84
#define d_MSR_LRC_NOT_FOUND                 0x85
#define d_MSR_LRC_ERR                       0x86
#define d_MSR_UNKNOWN_CHAR                  0x87
#define d_MSR_NONE_SWIPE                    0x88

// mask for return value of CTOS_MSRRead()
#define d_MK_MSR_TK1                        0x0001
#define d_MK_MSR_TK2                        0x0002
#define d_MK_MSR_TK3                        0x0004
#define d_MK_MSR_TK1_ERR                    0x0010
#define d_MK_MSR_TK2_ERR                    0x0020
#define d_MK_MSR_TK3_ERR                    0x0040

#define d_MSR_TYPE1                         1

USHORT CTOS_MSRRead(BYTE* baTk1Buf, USHORT* pusTk1Len, BYTE* baTk2Buf, USHORT* pusTk2Len, BYTE* baTk3Buf, USHORT* pusTk3Len);
USHORT CTOS_MSRGetLastErr(BYTE* baTk1Err, BYTE* baTk2Err, BYTE* baTk3Err);

//=============================================================================================================================
//
// Power Saving Functions
//
//=============================================================================================================================
// value for bMode
#define d_PWR_STANDBY_MODE          0x00
#define d_PWR_SLEEP_MODE            0x01
#define d_PWR_REBOOT                0x02
#define d_PWR_POWER_OFF             0x03

#define d_PWR_CONFIG_STANDBY_MOBILE  0x01

// value for usWakeSrc
#define d_MK_WAKE_KBD               0x01
#define d_MK_WAKE_SC                0x02
#define d_MK_WAKE_MSR               0x04
#define d_MK_WAKE_RTC               0x08
#define d_MK_WAKE_GPRS              0x20
#define d_MK_WAKE_USB0              0x40
#define d_MK_WAKE_TP                0x80

// for bPwrType
#define d_PWRMNG_ENTER_STANDBY      1
#define d_PWRMNG_ENTER_SLEEP        2

// for bPwrEnable
#define d_PWRMNG_DISABLE            0
#define d_PWRMNG_ENABLE             1

#define d_PWR_ACTION_QUERY          0x0
#define d_PWR_ACTION_SET            0x1

#define d_PWR_STATUS_STANDBY        0x0
#define d_PWR_STATUS_SLEEP          0x1
#define d_PWR_STATUS_WORKING        0x2
#define d_PWR_STATUS_CANCEL         0x3

// definition for power state
#define d_PWRMNG_STATE_UNKNOWN          0
#define d_PWRMNG_STATE_ENTERING_STANDBY 1
#define d_PWRMNG_STATE_STANDBY          2
#define d_PWRMNG_STATE_ENTERING_SLEEP   3
#define d_PWRMNG_STATE_SLEEP            4
#define d_PWRMNG_STATE_WORKING          5

#define PWR_QUERY_STANDBY_SIGNAL        100
#define PWR_QUERY_SLEEP_SIGNAL          101
#define PWR_SET_STANDBY_SIGNAL          102
#define PWR_SET_SLEEP_SIGNAL            103
#define PWR_SET_WORKING_SIGNAL          104
#define PWR_QUERY_CANCEL_SIGNAL         105
#define PWR_SET_CANCEL_SIGNAL           106

// Power Source
#define d_PWRSRC_DCJACK                 0
#define d_PWRSRC_CRADLE                 1
#define d_PWRSRC_BATTERY                2
#define d_PWRSRC_USB                    3

// definition for battery status
#define d_MK_BATTERY_EXIST          0x00000001
#define d_MK_BATTERY_CHARGE         0x00000002
#define d_MK_BATTERY_FULL           0x00000004

// Target to be gotten ADC
#define d_ADC_BACKUP_BATTERY            1

USHORT CTOS_PowerMode(BYTE bMode);
USHORT CTOS_PowerModeEX(BYTE bMode, USHORT *usWakeSrc);
USHORT CTOS_PowerSource(UCHAR *bSrc);

USHORT CTOS_BatteryGetCapacity(BYTE* bPercentage);
USHORT CTOS_BatterySetChargeThreshold(UCHAR bPercentage);
USHORT CTOS_BatteryGetChargeThreshold(UCHAR* bPercentage);
USHORT CTOS_CoinBatteryGetADC(USHORT *usADC);
USHORT CTOS_BatteryStatus(DWORD* pdwStatus);

// for stCallback of CTOS_PowerAutoModeRegisterCallback()
typedef BOOL (*eventEnterPowerMode)(void* pData, BYTE bMode);
typedef BOOL (*eventExitPowerMode)(void* pData,BYTE bMode,USHORT *usWakeSrc);

typedef struct
{
 eventEnterPowerMode OnEnterPowerMode;
 void *pEnterPowerModeData;

 eventExitPowerMode OnExitPowerMode;
 void *pExitPowerModeData;

} CTOS_stPowerModeCallback;

// Auto PoWer Management

//=============================================================================================================================
//---- Power Wakeup souce setting.
//=============================================================================================================================

#define d_PWR_WAKEUP_SRC_ALL            0x00
#define d_PWR_WAKEUP_SRC_KBD_ALL        0x01
#define d_PWR_WAKEUP_SRC_SC             0x02
#define d_PWR_WAKEUP_SRC_MSR            0x03
#define d_PWR_WAKEUP_SRC_BLUETOOTH      0x04

// All keys can be set to wakupe the device individually
// below are the definition for the common key among all devices
#define d_PWR_WAKUEP_SRC_KBD_1          d_KBD_1
#define d_PWR_WAKUEP_SRC_KBD_2          d_KBD_2
#define d_PWR_WAKUEP_SRC_KBD_3          d_KBD_3
#define d_PWR_WAKUEP_SRC_KBD_4          d_KBD_4
#define d_PWR_WAKUEP_SRC_KBD_5          d_KBD_5
#define d_PWR_WAKUEP_SRC_KBD_6          d_KBD_6
#define d_PWR_WAKUEP_SRC_KBD_7          d_KBD_7
#define d_PWR_WAKUEP_SRC_KBD_8          d_KBD_8
#define d_PWR_WAKUEP_SRC_KBD_9          d_KBD_9
#define d_PWR_WAKUEP_SRC_KBD_0          d_KBD_0


USHORT CTOS_PowerWakeupSrcGet(UCHAR bMode,UCHAR* baWakeupSrc,UCHAR* bWakeupSrcNum);
USHORT CTOS_PowerWakeupSrcSet(UCHAR bMode,UCHAR* baWakeupSrc,UCHAR  bWakeupSrcNum);

//=============================================================================================================================
//
// ULDPM Functions
//
//=============================================================================================================================

#define d_MAX_AP_TABLE              25

#define d_AP_FLAG_DEF_SEL           0x40

#define PROGRAM_UPDATE_WHOLE        0x00
//#define PROGRAM_UPDATE_START      0x01
//#define PROGRAM_UPDATE_CONTINUE   0x02
//#define PROGRAM_UPDATE_FINAL      0x03
//#define PROGRAM_FORCE_REBOOT      0x04

//Should be padding to 128 bytes
typedef struct
{
    BYTE bFlag;
    BYTE bCAPType;
    BYTE baGeneratedDateTime[13];
    BYTE baName[33];
    BYTE baVersion[2];
    BYTE baCompany[21];
    BYTE baExeName[33];
    BYTE RFU[25];
} CTOS_stCAPInfo;

// definition for the return code of CTOS_UpdateGetResult()
#define d_PM_MMCI_NOT_FOUND             0x0001
#define d_PM_MCI_NOT_FOUND              0x0002
#define d_PM_COPY_FILE_ERROR            0x0003
#define d_CAP_OPEN_FILE_FAILED          0x0004
#define d_CAP_FILE_FORMAT_ERROR         0x0005
#define d_CAP_EKEY_INCORRECT            0x0006
#define d_CAP_ESIGN_INCORRECT           0x0007
#define d_CAP_HEADER2_INCORRECT         0x0008
#define d_CAP_NOT_SIGNED                0x0009
#define d_CAP_CA_KEY_REQUIRED           0x000A
#define d_CAP_SIGN_KEY_INCORRECT        0x000B
#define d_CAP_CAP_HASH_INCORRECT        0x000C
#define d_CAP_DECOMPRESS_ERROR          0x000D
#define d_CAP_WRONG_KEY                 0x000E
#define d_CAP_BINARY_FILENAME_TOOLONG   0x000F
#define d_CAP_UPDATE_FINISHED           0x0064
#define d_CAP_RESET_REQUIRED            0x0065
#define d_CAP_REBOOT_REQUIRED           0x0066
#define d_CAP_CONTINUE_DOWNLOAD         0x0067

/////////// System ///////////
typedef void (*eventProgressChange)(UINT uiTotalProgress, UINT uiCAPProgress, BYTE *baCurMCI, BYTE *baCurCAP);

USHORT CTOS_GetFactorySN(BYTE *baFactorySN);
void CTOS_UpdateFromMMCI(BYTE *baMMCI, BYTE bShowUI);
USHORT CTOS_UpdateFromCAPs(BYTE *pCAPData, DWORD dwDataLen, BYTE Indicator);
USHORT CTOS_UpdateGetResult(void);
USHORT CTOS_SystemWait(DWORD dwTimeout, DWORD dwWaitEvent, DWORD *pdwWakeupEvent);
void CTOS_SystemWakeupByUser(void);
USHORT CTOS_FactoryReset(BOOL IsNeedConfirm);
USHORT CTOS_GetHwVersion(char stHwVer[20]);
USHORT CTOS_UpdateFromMMCIEx(BYTE *baFilename, eventProgressChange onProgressChange);

/////////// PM ///////////
#define d_POWERKEY_FUN_REBOOT       0
#define d_POWERKEY_FUN_POWEROFF     1
#define d_POWERKEY_FUN_DISABLE      2
#define d_POWERKEY_FUN_SIGNAL       3
typedef void (*CTOS_PowerkeyCallback)(void);
USHORT CTOS_PowerKeyRegisterCallback(CTOS_PowerkeyCallback callback);

// AP Stack
USHORT CTOS_APFind(BYTE *baAPName, USHORT *usAPIndex);
USHORT CTOS_APGet(USHORT usAPIndex, CTOS_stCAPInfo *stInfo);
USHORT CTOS_APSet(USHORT usAPIndex, BYTE bFlag);
USHORT CTOS_APDel(USHORT usAPIndex);
USHORT CTOS_APFork(BYTE* baAPName);
USHORT CTOS_APForkEx(BYTE* baAPName, BOOL bClear);
USHORT CTOS_APRelease(void);
void CTOS_PM_Reset(void);
USHORT CTOS_SetFunKeyPassword(BYTE *baPasswordString, BOOL IsEnable);
USHORT CTOS_SetPMEnterPassword(BYTE *baPasswordString, BOOL IsEnable);
USHORT CTOS_SealULD(BYTE *baPasswordString, BOOL IsEnable);
USHORT CTOS_SetULDPassword(BYTE *baPasswordString);
USHORT CTOS_SetPPCMode(BOOL bEnable);
USHORT CTOS_PowerKeyFunSet(BYTE bFun);
USHORT CTOS_PowerKeyFunGet(BYTE *pbFun);
USHORT CTOS_GetDirHash(BYTE *baDirectory, BYTE *baHash);
USHORT CTOS_GetSerialNumber(BYTE baSN[16]);

// AP Stack
USHORT CTOS_APJump(BYTE* baAPName);
USHORT CTOS_APCall(BYTE* baAPName);

/////////// ULD ///////////
USHORT CTOS_EnterDownloadMode(void);

//=============================================================================================================================
//
// CTMS Functions
//
//=============================================================================================================================

/** CTMS STATUS***/
#define d_CTMS_UPDATE_UNFINISHED    0x0000
#define d_CTMS_UPDATE_FINISHED      0x0001
#define d_CTMS_UPDATE_ERR           0x0002

#define d_CTMS_GPRS_CONFIG          0x01
#define d_CTMS_ETHERNET_CONFIG      0x02
#define d_CTMS_MODEM_CONFIG         0x03
#define d_CTMS_RECOUNT              0x04
#define d_CTMS_LOCALIP              0x05
#define d_CTMS_SERIALNUM            0x06
#define d_CTMS_WIFI_CONFIG          0x07
#define d_CTMS_COMPATIBLE           0x08
#define d_CTMS_NAC_CONFIG           0x09
#define d_CTMS_TRANSFERSIZE         0x0A
#define d_CTMS_DOWNLOAD_CONFIG      0x0B
#define d_CTMS_USB_CONFIG           0x0C
#define d_CTMS_EXTEND_COMM_CONFIG   0x0D

#define d_CTMS_UPLOAD_ADD           0x01
#define d_CTMS_UPLOAD_DELETE        0x02
#define d_CTMS_UPLOAD_DELETEALL     0x03

/** CTMS Trigger MODE **/
#define d_CTMS_NORMAL_MODE          0x01
#define d_CTMS_DEFAULT_GPRS         0x02
#define d_CTMS_DEFAULT_MODEM        0x03
#define d_CTMS_DEFAULT_ETHERNET     0x04
#define d_CTMS_DEFAULT_WIFI         0x05
#define d_CTMS_DEFAULT_USB          0x06
#define d_CTMS_DEFAULT_USB_EX       0x07
#define d_CTMS_EXTEND_COMM          0x08

/** NAC Trigger MODE **/
// d_CTMS_NAC_DEFAULT_NORMAL 0x21 already delete.
#define d_CTMS_NAC_DEFAULT_GPRS         0x22
#define d_CTMS_NAC_DEFAULT_MODEM        0x23
#define d_CTMS_NAC_DEFAULT_ETHERNET     0x24
#define d_CTMS_NAC_DEFAULT_WIFI         0x25

/** CTMS Trigger MODE by HTTPS(Non Vifity Server) **/
#define d_CTMS_TLS_NVS_NORMAL_MODE      0x11
#define d_CTMS_TLS_NVS_DEFAULT_GPRS     0x12
#define d_CTMS_TLS_NVS_DEFAULT_ETHERNET 0x14
#define d_CTMS_TLS_NVS_DEFAULT_WIFI     0x15
/* Not Support Modem with TLS */
//#define d_CTMS_TLS_NVS_DEFAULT_MODEM  0x13

/** CTMS Trigger MODE by HTTPS(Vifity Server) **/
#define d_CTMS_TLS_NORMAL_MODE          0x31
#define d_CTMS_TLS_DEFAULT_GPRS         0x32
#define d_CTMS_TLS_DEFAULT_ETHERNET     0x34
#define d_CTMS_TLS_DEFAULT_WIFI         0x35
/* Not Support Modem with TLS */
//#define d_CTMS_TLS_DEFAULT_MODEM      0x33

/** CTMS Trigger MODE for Daemon Update PRM **/
#define d_CTMS_DAEMON_UPDATE_PRM_GPRS           0x42
#define d_CTMS_DAEMON_UPDATE_PRM_ETHERNET       0x44
#define d_CTMS_DAEMON_UPDATE_PRM_WIFI           0x45
#define d_CTMS_DAEMON_UPDATE_PRM_EXTEND_COMM    0x48

#define d_CTMS_INFO_LAST_UPDATE_TIME    0x01
#define d_CTMS_INFO_LAST_UPDATE_COUNT   0x02
#define d_CTMS_INFO_LAST_UPDATE_ITEM    0x03
#define d_CTMS_INFO_LAST_DOWNLOAD_COUNT 0x04
#define d_CTMS_INFO_LAST_DOWNLOAD_ITME  0x05
/** CTMS Upload Info **/
#define d_CTMS_INFO_LAST_UPLOAD_COUNT   0x06
#define d_CTMS_INFO_LAST_UPLOAD_ITEM    0x07

/** CTMS Compatible Mode **/
#define d_CTMS_COMPATIBLE_V1_4      0x00
#define d_CTMS_COMPATIBLE_V2_0      0x01

/** Modem Type **/
#define d_CTMS_TCP_MODEM            0x00
#define d_CTMS_MODEM                0x01

/** NAC Length Mode **/
#define d_NAC_HEX_MODE              0
#define d_NAC_BCD_MODE              1

/** CTMS Upload State **/
#define d_CTMS_UL_WAIT              0x00
#define d_CTMS_UL_PROCESSING        0x01
#define d_CTMS_UL_COMPLETE          0x02
#define d_CTMS_UL_FAIL              0x03

/** Download Configuration **/
#define d_CTMS_DLCONFIG_NORMAL      0
#define d_CTMS_DLCONFIG_PRMONLY     510

/** CTMS UPDATE INFO **/
typedef struct{
    BYTE bNumber;
    BYTE baName[32];
    BYTE baVersion[8];
    BYTE baTypeName[32];
    USHORT usUpdateResult; // refer to CTOS_UpdateFromMMCIEx return code.
}__attribute__((packed)) CTMS_ItemInfo;

/** CTMS UPDATE TYPE **/
typedef struct{
    BYTE bType; //Bit1:FW, Bit2:AP, Bit3:Share Lib, Bit4:APP Lib, Bit5:Share File, Bit6:APP File, Bit7:PRM File, Bit8:NULL
    BYTE bNums; //Number of update
    CTOS_RTC stRTC; //Last got update information time
    BYTE RFU[10];
}__attribute__((packed)) CTMS_UpdateInfo;

/** CTMS Upload Count and Info **/
typedef struct{
    BYTE bTotalCount;
    BYTE bUploadCount;
}__attribute__((packed)) CTMS_UploadCount;

typedef struct{
    BYTE bState;
    BYTE baFilePath[64];
    CTOS_RTC stUploadTime;
    BYTE RFU[4];
}__attribute__((packed)) CTMS_UploadInfo;

typedef struct {
    BYTE bSIMSlot; // The SIM slot ID
    BYTE RFU[3];
    STR strAPN[32]; // APN name

    STR strID[32]; // The ID string used for the CHAP authentication
    STR strPW[32]; // The password string used for the CHAP authentication

    STR strRemoteIP[40]; // Remote IP address
    USHORT usRemotePort; // Remote port number
    BYTE RFU1[2];
    STR strLocalIP[40]; // Local IP address

    ULONG ulSIMReadyTimeout; // The timeout value, in millisecond, for checking if SIM is ready
    ULONG ulGPRSRegTimeout; // The timeout value, in millisecond, for checking if GPRS is registered

    USHORT usPPPRetryCounter; // The times of retry in PPP layer
    BYTE RFU2[2];
    ULONG ulPPPTimeout; // The timeout value in millisecond in PPP layer

    USHORT usTCPRetryCounter; // The times of retry in TCP layer
    BYTE RFU3[2];
    ULONG ulTCPConnectTimeout; // The timeout value, in millisecond, for connection in TCP layer
    ULONG ulTCPTxTimeout; // The timeout value, in millisecond, for transmitting in TCP layer
    ULONG ulTCPRxTimeout; // The timeout value, in millisecond, for receiving in TCP layer

    //BYTE* pbRxStack;                  // The pointer to Received stack
} __attribute__((packed)) CTMS_GPRSInfo;

typedef struct {
    BYTE bMode; // The mode of Modem connection
    BYTE bHandShake; // The handshakes of modem connection
    BYTE bCountryCode; // Country Code
    BYTE RFU[1];
    BYTE strRemotePhoneNum[32]; // The dial number
    BYTE strID[32]; // The ID string used for the CHAP authentication
    BYTE strPW[32]; // The password string used for the CHAP authentication

    BYTE strRemoteIP[40]; // Remote IP address
    USHORT usRemotePort; // Remote port number
    BYTE RFU1[2];

    STR strLocalIP[40]; // Local IP address

    ULONG ulDialTimeout; // The timeout value in millisecond for dialing up

    USHORT usPPPRetryCounter; // The times of retry in PPP layer
    BYTE RFU2[2];

    ULONG ulPPPTimeout; // The timeout value in millisecond in PPP layer

    USHORT usTCPRetryCounter; // The times of retry in TCP layer
    BYTE RFU3[2];
    ULONG ulTCPConnectTimeout; // The timeout value, in millisecond, for connection in TCP layer
    ULONG ulTCPTxTimeout; // The timeout value, in millisecond, for transmitting in TCP layer
    ULONG ulTCPRxTimeout; // The timeout value, in millisecond, for receiving in TCP layer
    // Add for NAC(Modem)
    BYTE bType; //d_CTMS_TCP_MODEM, d_CTMS_MODEM
    ULONG ulBaudRate;
    BYTE bParity;
    BYTE bDataBits;
    BYTE bStopBits;
    USHORT usDialDuration;      // Dialing maximum total duration in second. Range: 0~255
    USHORT usDTMFOnTime;        // DTMF on time in ms.
    USHORT usDTMFOffTime;       // DTMF off time in ms.
    BYTE bTxPowerLevel;         // Tx Power Level (Refer to Modem Functions)
    BYTE bRxPowerLevel;         // Rx Power Level (Refer to Modem Functions)

}__attribute__((packed)) CTMS_ModemInfo;

typedef struct {
    //BOOL  boSave;                     // Save all setting to module or end of information retrieve on Ethernet module

    STR strRemoteIP[40]; // Remote IP address
    USHORT usRemotePort; // Remote port number
    //BYTE RFU[2];
    BYTE bDHCP;
    BYTE RFU;
    STR strLocalIP[40]; // Local IP address

    STR strMask[40]; // Network mask
    STR strGateway[40]; // Gateway address

}__attribute__((packed)) CTMS_EthernetInfo;

typedef struct
{
    BYTE IsAutoConnect; //if this parameter set to 1 then wifi opne will auto connect to AP
    BYTE IsHidden;
    BYTE baPassword[64];
    BYTE baSSid[36];
    BYTE bProtocal; //Refer Wifi Setting
    BYTE bGroup;    //Refer Wifi Setting
    BYTE bPairwise; //Refer Wifi Setting
    STR strRemoteIP[40]; // Remote IP address
    USHORT usRemotePort; // Remote port number
    BYTE bDHCP;
    STR strLocalIP[40]; // Local IP address
    STR strMask[40]; // Network mask
    STR strGateway[40]; // Gateway address
    BYTE bSCAN_Mode;
    BYTE RFU[1];

} __attribute__((packed)) CTMS_WIFIInfo;

typedef struct
{
    USHORT GPRS_Size;
    USHORT Modem_Size;
    USHORT Ethernet_Size;
    USHORT USB_Size;
    USHORT ExtComm_Size;

} __attribute__((packed)) CTMS_TransferSize;

typedef struct
{
    BYTE bProtocol;
    USHORT usBlockSize;
    BYTE baSourceAddr[2];
    BYTE baDestAddr[2];
    BYTE bLenType;
    BYTE bAddLenFlag;

} __attribute__((packed)) CTMS_NacInfo;

typedef struct
{
    STR strRemoteIP[16]; // Remote host IP address used by Transparent.
    USHORT usRemotePort; // Remote host port number used by Transparent.
    BYTE RFU[2];

} __attribute__((packed)) CTMS_USBInfo;

typedef struct
{
    STR strRemoteIP[40]; // Remote IP address
    USHORT usRemotePort; // Remote port number
    BYTE RFU[2];

} __attribute__((packed)) CTMS_ExtendCommInfo;

// definition for backward compatible
#define d_M_CONFIG_DAILING_DURATION             1
#define d_STATUS_ETHERNET_PHYICAL_ONLINE        0x00000010
#define d_LCD_CAVANS_X_SIZE                     128
#define d_LCD_CAVANS_Y_SIZE                     (64*4)
#define d_LCD_WINDOW_320x240_X_SIZE             320
#define d_LCD_WINDOW_320x240_Y_SIZE             240
#define d_LCD_GRAPHIC_320x240_MODE              3
#define d_LCD_TEXT_320x240_MODE                 4
#define d_LCD_CANVAS_320x240_X_SIZE             320
#define d_LCD_CANVAS_320x240_Y_SIZE             (240*4)
#define ID_KMODEM_KO                            6       //OLD
#define ID_CASC_KO                              28      //OLD
#define d_BLUETOOTH_SECURE_MODE                 0x31
#define d_MODEL_MARS1000                        10
#define d_MODEL_MARS2000                        11

#define d_BATTERY_EXIST                         d_MK_BATTERY_EXIST
#define d_BATTERY_CHARGE                        d_MK_BATTERY_CHARGE
#define MK_HW_MODEM                             0x0001
#define MK_HW_ETHERNET                          0x0002
#define MK_HW_GPRS                              0x0004
#define MK_HW_CONTACTLESS                       0x0008
#define MK_HW_ZIGBEE                            0x0010
#define MK_HW_WIFI                              0x0020
#define MK_HW_BT                                0x0040
#define d_STATUS_BASEUSB_MODECDC                0x00000001
//----------------------------------------------------------------------
USHORT CTOS_FontTTFSwichDisplayMode(BYTE bDevice, USHORT usMode);

//----------------------------------------------------------------------
// WiFi Definition
//----------------------------------------------------------------------
//wifi Protocol
#define d_WIFI_PROTOCAL_WEP                     0x01
#define d_WIFI_PROTOCAL_WPA                     0x02
#define d_WIFI_PROTOCAL_WPA2                    0x03

//=============================================================================================================================
//
// NTP Functions
//
//=============================================================================================================================
//Time Zone
USHORT CTOS_NTPSetParameter(BOOL fEnable, STR *strIPURL, USHORT usFreq);
USHORT CTOS_NTPForceUpdate(void);
//=============================================================================================================================
//
// Hash Functions
//
//=============================================================================================================================
//Hash



//=============================================================================================================================
//
// Sound Player Functions
//
//=============================================================================================================================

//channel
#define	d_SOUNDPLAYER_CHANNEL_DAC	0x0000
#define	d_SOUNDPLAYER_CHANNEL_USB	0x0001

USHORT CTOS_SoundPlayerSetVolume(BYTE bVolume);
USHORT CTOS_SoundPlayerGetVolume(BYTE *pbVolume);
USHORT CTOS_SoundPlayerPlay(STR *strFileName);
USHORT CTOS_SoundPlayerTerminate(void);
USHORT CTOS_SoundPlayerGetProgress(ULONG *pulPercentage);
USHORT CTOS_SoundPlayerSetChannel(BYTE bChannel);
USHORT CTOS_SoundPlayerGetChannel(BYTE *pbChannel);

//=============================================================================================================================
//
// Barcode Scanner Functions
//
//=============================================================================================================================

//config tag
#define d_BARCODE_CONFIG_READTIMEOUT		1
#define d_BARCODE_CONFIG_SYMBOLOGIES		2
#define d_BARCODE_CONFIG_INVERSE_BARCODE	3
#define d_BARCODE_CONFIG_AZTEC_BARCODE		4

//config symbologies parameter
#define d_BARCODE_ALL_SYMBOLOGIES	1
#define d_BARCODE_1D_SYMBOLOGIES	2
#define d_BARCODE_2D_SYMBOLOGIES	3

#define d_BARCODE_SYMBOLOGIES_ENABLE	1
#define d_BARCODE_SYMBOLOGIES_DISABLE	0

#define d_BARCODE_INVERSE_ENABLE	1
#define d_BARCODE_INVERSE_DISABLE	0
//The barcode open parameter
//Please use the parameter "d_BARCODE_BUILDIN" for CTOS_BarcodeOpen if a barcode build-in a POS.
#define	d_BARCODE_BUILDIN		0xFF

USHORT CTOS_BarcodeRead(BYTE *baData, USHORT *usDataLen);
USHORT CTOS_BarcodeReadCancel(void);
USHORT CTOS_BarcodeConfigSet(BYTE bTag, BYTE* baValue, BYTE bLen);
USHORT CTOS_BarcodeConfigGet(BYTE bTag, BYTE* baValue, BYTE* pbLen);
USHORT CTOS_BarcodeOpen(BYTE bPort);
USHORT CTOS_BarcodeClose(void);

int CTOS_systemSettingSet(char *item, char *value);
int CTOS_systemSettingGet(char *item, char *value);

USHORT CTOS_SelfTest(BYTE *baPVR);

//=============================================================================================================================
//
// Auto reboot functions
//
//=============================================================================================================================
USHORT CTOS_AutoRebootTimerSet(BYTE bHour, BYTE bMinute);
USHORT CTOS_AutoRebootTimerGet(BOOL *bAutoReboot, BYTE *bHour, BYTE *bMinute);

//=============================================================================================================================
//
// Signature Functions
//
//=============================================================================================================================

#define d_TOUCH_SIGNATURE_CONFIG_COLOR_RED 1
#define d_TOUCH_SIGNATURE_CONFIG_COLOR_GREEN 2
#define d_TOUCH_SIGNATURE_CONFIG_COLOR_BLUE 3
#define d_TOUCH_SIGNATURE_CONFIG_FONT_WIDTH 4
#define d_TOUCH_SIGNATURE_CONFIG_COLOR_RED_BACKGROUND 5
#define d_TOUCH_SIGNATURE_CONFIG_COLOR_GREEN_BACKGROUND 6
#define d_TOUCH_SIGNATURE_CONFIG_COLOR_BLUE_BACKGROUND 7

#define d_SCP_STATUS_NO_DATA 0x00000001
#define d_SCP_STATUS_IDLE 0x00000002
#define d_SCP_STATUS_SIGNING 0x00000003

USHORT CTOS_TouchSignatureStart(UINT ulXStart, UINT ulYStart, UINT ulWidth, UINT ulHeight, STR *strBMPFile, ULONG ulTimeout);
USHORT CTOS_TouchSignatureTerminate(void);
USHORT CTOS_TouchSignatureConfigSet(BYTE bTag, STR *strValue, BYTE bLen);
USHORT CTOS_GetSignatureStatus(ULONG *pulStatus, ULONG *pulDuration);

//=============================================================================================================================
//
// QR code functions
//
//=============================================================================================================================

// Info Header Version
#define QR_INFO_VERSION                     0

// Level Value
#define QR_LEVEL_L                          1
#define QR_LEVEL_M                          2
#define QR_LEVEL_Q                          3
#define QR_LEVEL_H                          4

// Version Value
#define QR_VERSION21X21                     1
#define QR_VERSION25X25                     2
#define QR_VERSION29X29                     3
#define QR_VERSION33X33                     4
#define QR_VERSION37X37                     5
#define QR_VERSION41X41                     6
#define QR_VERSION45X45                     7
#define QR_VERSION49X49                     8
#define QR_VERSION53X53                     9
#define QR_VERSION57X57                     10
#define QR_VERSION61X61                     11
#define QR_VERSION65X65                     12
#define QR_VERSION69X69                     13
#define QR_VERSION73X73                     14
#define QR_VERSION77X77                     15
#define QR_VERSION81X81                     16
#define QR_VERSION85X85                     17
#define QR_VERSION89X89                     18
#define QR_VERSION93X93                     19
#define QR_VERSION97X97                     20
#define QR_VERSION101X101                   21
#define QR_VERSION105X105                   22
#define QR_VERSION109X109                   23
#define QR_VERSION113X113                   24
#define QR_VERSION117X117                   25
#define QR_VERSION121X121                   26
#define QR_VERSION125X125                   27
#define QR_VERSION129X129                   28
#define QR_VERSION133X133                   29
#define QR_VERSION137X137                   30
#define QR_VERSION141X141                   31
#define QR_VERSION145X145                   32
#define QR_VERSION149X149                   33
#define QR_VERSION153X153                   34
#define QR_VERSION157X157                   35
#define QR_VERSION161X161                   36
#define QR_VERSION165X165                   37
#define QR_VERSION169X169                   38
#define QR_VERSION173X173                   39
#define QR_VERSION177X177                   40

typedef struct
{
    DWORD InfoVersion;
    DWORD Version;
    DWORD Level;
    DWORD Size;
}CTOS_QRCODE_INFO;

USHORT CTOS_QRCodeDisplay(CTOS_QRCODE_INFO *pInfo, const char *pMessageText, USHORT X, USHORT Y);
USHORT CTOS_QRCodePrinter(CTOS_QRCODE_INFO *pInfo, const char *pMessageText, USHORT usXstart);
USHORT CTOS_QRCodePrinterBuffer(CTOS_QRCODE_INFO *pInfo, const char *pMessageText, USHORT usXPos, USHORT usYPos);

//=============================================================================================================================
//
// Text to speech
//
//=============================================================================================================================

USHORT CTOS_TTSSynthesizedSpeech(char* cpText, char* cpLanguage, char* cpVoiceFileName);
#define d_TTS_VOICE_LANGUAGE_ENGLISH        "en-us"
#define d_TTS_VOICE_LANGUAGE_SPANISH        "es"
#define d_TTS_VOICE_LANGUAGE_FRENCH         "fr"
#define d_TTS_VOICE_LANGUAGE_ITALIAN        "it"
#define d_TTS_VOICE_LANGUAGE_GERMAN         "de"
#define d_TTS_VOICE_LANGUAGE_PORTUGUESE     "pt"

//=============================================================================================================================
//
// BMP Functions
//
//=============================================================================================================================
#define d_BMP_CONVERT_ONE_BIT_COLOR		1
#define d_BMP_CONVERT_RIGHT_ROTATE		2
#define d_BMP_CONVERT_LEFT_ROTATE		3
#define d_BMP_CONVERT_FORMAT_JPEG		4
#define d_BMP_CONVERT_FORMAT_PNG		5

USHORT CTOS_BMPConverter(STR *strInputBMPFile, STR *strOutputBMPFile, BYTE bTag);

#ifdef __cplusplus
}
#endif

#endif
