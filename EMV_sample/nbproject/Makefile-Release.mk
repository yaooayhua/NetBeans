#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Environment
MKDIR=mkdir
CP=cp
GREP=grep
NM=nm
CCADMIN=CCadmin
RANLIB=ranlib
CC=arm-oe-linux-gnueabi-gcc
CCC=arm-oe-linux-gnueabi-g++
CXX=arm-oe-linux-gnueabi-g++
FC=gfortran
AS=as

# Macros
CND_PLATFORM=OE-Gnueabi_1-Windows
CND_DLIB_EXT=dll
CND_CONF=Release
CND_DISTDIR=dist
CND_BUILDDIR=build

# Include project Makefile
include NbMakefile

# Object Directory
OBJECTDIR=${CND_BUILDDIR}/${CND_CONF}/${CND_PLATFORM}

# Object Files
OBJECTFILES= \
	${OBJECTDIR}/CDetectCard.o \
	${OBJECTDIR}/CEMVCLProc.o \
	${OBJECTDIR}/CEMVProc.o \
	${OBJECTDIR}/CMSRProc.o \
	${OBJECTDIR}/CTxnProcess.o \
	${OBJECTDIR}/CUI.o \
	${OBJECTDIR}/CallbackFunction.o \
	${OBJECTDIR}/DebugFiles/appmain.o \
	${OBJECTDIR}/_ext/28af7069/DebugInfo.o \
	${OBJECTDIR}/FunBase.o \
	${OBJECTDIR}/PublicFun.o


# C Compiler Flags
CFLAGS="-I${SDKV1INC}" -fsigned-char -Wundef -Wstrict-prototypes -Wno-trigraphs -Wimplicit -Wformat 

# CC Compiler Flags
CCFLAGS="-I${SDKV1INC}" -fsigned-char -Wundef -Wno-trigraphs -Wimplicit -Wformat 
CXXFLAGS="-I${SDKV1INC}" -fsigned-char -Wundef -Wno-trigraphs -Wimplicit -Wformat 

# Fortran Compiler Flags
FFLAGS=

# Assembler Flags
ASFLAGS=

# Link Libraries and Options
LDLIBSOPTIONS=-L../../../FW/V1M_9W10_EMV_VA417_EMVCL_VA225/VEGA1000M/lib -L../../../lib_cp3.0 -Wl,-rpath,'.' -lpthread -ldl -lctosapi -lz -lfreetype -lcaemvl2 -lcaemvl2ap -lcaclmdl -lcaclmdl -lcaemvl2 -lctosapi -lcaclmdl -lcaemvl2 -lcomm -lmisc -lmiscex

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	"${MAKE}"  -f nbproject/Makefile-${CND_CONF}.mk dist/V1/App/EMV_sample.exe

dist/V1/App/EMV_sample.exe: ${OBJECTFILES}
	${MKDIR} -p dist/V1/App
	arm-oe-linux-gnueabi-g++ -o dist/V1/App/EMV_sample ${OBJECTFILES} ${LDLIBSOPTIONS} -L . "-L${SDKV1LIB}" "-L${SDKV1LIBN}"

${OBJECTDIR}/CDetectCard.o: CDetectCard.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/CDetectCard.o CDetectCard.cpp

${OBJECTDIR}/CEMVCLProc.o: CEMVCLProc.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/CEMVCLProc.o CEMVCLProc.cpp

${OBJECTDIR}/CEMVProc.o: CEMVProc.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/CEMVProc.o CEMVProc.cpp

${OBJECTDIR}/CMSRProc.o: CMSRProc.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/CMSRProc.o CMSRProc.cpp

${OBJECTDIR}/CTxnProcess.o: CTxnProcess.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/CTxnProcess.o CTxnProcess.cpp

${OBJECTDIR}/CUI.o: CUI.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/CUI.o CUI.cpp

${OBJECTDIR}/CallbackFunction.o: CallbackFunction.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/CallbackFunction.o CallbackFunction.cpp

${OBJECTDIR}/DebugFiles/appmain.o: DebugFiles/appmain.cpp
	${MKDIR} -p ${OBJECTDIR}/DebugFiles
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/DebugFiles/appmain.o DebugFiles/appmain.cpp

${OBJECTDIR}/_ext/28af7069/DebugInfo.o: /cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample/DebugInfo.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/28af7069
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/_ext/28af7069/DebugInfo.o /cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample/DebugInfo.cpp

${OBJECTDIR}/FunBase.o: FunBase.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/FunBase.o FunBase.cpp

${OBJECTDIR}/PublicFun.o: PublicFun.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/VEGA1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/VEGA1000/include -IDebugFiles -I../../.. -I../../../lib_cp3.0 -I/cygdrive/E/Code/NetBeans/NetBeansProjects/EMV_sample -o ${OBJECTDIR}/PublicFun.o PublicFun.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${CND_BUILDDIR}/${CND_CONF}

# Subprojects
.clean-subprojects:
