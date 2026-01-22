/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   error_code.h
 * Author: Louis Lu
 *
 * Created on 2017�????4�????7�????, 下午7:06
 */
//
#ifndef H_ERROR_CODE
#define H_ERROR_CODE

//Common status
#ifndef OK
#define OK                                  0x0000
#endif

//Error Code
#define ERROR_BASE                          ( 0xF000 )
#define ERROR_INVALID_PARAM                 ( ERROR_BASE + 0x01 )
#define ERROR_INSUFFICIENT_BUFFERR          ( ERROR_BASE + 0x02 )
#define ERROR_INVALID_IP_ADDRESS            ( ERROR_BASE + 0x03 )

#define ERROR_XML_NEWXMLDOC_FAILED          ( ERROR_BASE + 0x04 )
#define ERROR_XML_LOADFILE_FAILED           ( ERROR_BASE + 0x05 )
#define ERROR_XML_GETAPPNAME_FAILED         ( ERROR_BASE + 0x06 )
#define ERROR_XML_XMLDOC_NOTINIT            ( ERROR_BASE + 0x07 )
#define ERROR_XML_GETELEMENT_FAILED         ( ERROR_BASE + 0x08 )
#define ERROR_XML_GETATTRIBUTE_FAILED       ( ERROR_BASE + 0x09 )
#define ERROR_XML_NEWELEMENT_FAILED         ( ERROR_BASE + 0x0A )
#define ERROR_XML_NEWTEXT_FAILED            ( ERROR_BASE + 0x0B )
#define ERROR_XML_SAVEFILE_FAILED           ( ERROR_BASE + 0x0C )
#define ERROR_XML                           ( ERROR_BASE + 0x0D )



#endif /* ERROR_CODE_H */

