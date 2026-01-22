///** 
//**	A Template for developing new terminal application
//**/
//
//#include <string.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <stdarg.h>
///** These two files are necessary for calling CTOS API **/
//#include <ctosapi.h>
//#include "Common.h"
//#include "DebugInfo.h"
//#include "StdafxHead.h"
//
//
///*==========================================*
//* D E F I N E S *
//*==========================================*/
//#define PPP_TO_MS       15000
//#define CONNECT_TO_MS    5000
//#define CONNECT_RETRY       2
//#define d_BUFF_SIZE       128
//#define PING_S             10
//
//CDebugInfo g_cDebug;
//
//
///** 
//** The main entry of the terminal application 
//**/
//int main(void)
//{
//    DEBUG_ENABLE(1, 0, DEBUGINFO_NORMAL, NULL);
//    DEBUG_INFO(DEBUGINFO_NORMAL, "Begin");
//    DEBUG_ENTRY();
//    CByteStream cTest;
//    cTest << (const char*)"1234";
//    int a = atoi((const char*)cTest.GetBuffer());
//    DEBUG_INFO(DEBUGINFO_NORMAL, "a %d",a);	
//}
