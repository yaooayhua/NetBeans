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
CC=arm-brcm-linux-gnueabi-gcc
CCC=arm-brcm-linux-gnueabi-g++
CXX=arm-brcm-linux-gnueabi-g++
FC=gfortran
AS=as

# Macros
CND_PLATFORM=Gnueabi-Windows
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
	${OBJECTDIR}/CEMVCLProc.o \
	${OBJECTDIR}/CEMVProc.o \
	${OBJECTDIR}/CMSRProc.o \
	${OBJECTDIR}/DebugFiles/CDetectCard.o \
	${OBJECTDIR}/DebugFiles/CTxnProcess.o \
	${OBJECTDIR}/DebugFiles/CUI.o \
	${OBJECTDIR}/DebugFiles/CallbackFunction.o \
	${OBJECTDIR}/DebugFiles/DebugInfo.o \
	${OBJECTDIR}/DebugFiles/demo.o \
	${OBJECTDIR}/FunBase.o \
	${OBJECTDIR}/PublicFun.o \
	${OBJECTDIR}/main.o


# C Compiler Flags
CFLAGS="-I${SDKUPT1000INC}" -fsigned-char -Wundef -Wstrict-prototypes -Wno-trigraphs -Wimplicit -Wformat 

# CC Compiler Flags
CCFLAGS="-I${SDKUPT1000INC}" -fsigned-char -Wundef -Wno-trigraphs -Wimplicit -Wformat 
CXXFLAGS="-I${SDKUPT1000INC}" -fsigned-char -Wundef -Wno-trigraphs -Wimplicit -Wformat 

# Fortran Compiler Flags
FFLAGS=

# Assembler Flags
ASFLAGS=

# Link Libraries and Options
LDLIBSOPTIONS=-lcaethernet -lcafont -lcafs -lcakms -lcalcd -lcamodem -lcapmodem -lcaprt -lcartc -lcauart -lcauldpm -lcausbh -lcagsm -lcabarcode -lpthread -ldl -lcaclvw -lcatls -lctosapi -lcrypto -lcurl -lssl -lz -lfreetype -lcaclentry -lcaclmdl -lcaemvl2ap

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	"${MAKE}"  -f nbproject/Makefile-${CND_CONF}.mk dist/upt1000/App/VMC_Demo.exe

dist/upt1000/App/VMC_Demo.exe: ${OBJECTFILES}
	${MKDIR} -p dist/upt1000/App
	arm-brcm-linux-gnueabi-g++ -o dist/upt1000/App/VMC_Demo ${OBJECTFILES} ${LDLIBSOPTIONS} -L . "-L${SDKUPT1000LIB}" "-L${SDKUPT1000LIBN}"

${OBJECTDIR}/CEMVCLProc.o: CEMVCLProc.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/CEMVCLProc.o CEMVCLProc.cpp

${OBJECTDIR}/CEMVProc.o: CEMVProc.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/CEMVProc.o CEMVProc.cpp

${OBJECTDIR}/CMSRProc.o: CMSRProc.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/CMSRProc.o CMSRProc.cpp

${OBJECTDIR}/DebugFiles/CDetectCard.o: DebugFiles/CDetectCard.cpp
	${MKDIR} -p ${OBJECTDIR}/DebugFiles
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/DebugFiles/CDetectCard.o DebugFiles/CDetectCard.cpp

${OBJECTDIR}/DebugFiles/CTxnProcess.o: DebugFiles/CTxnProcess.cpp
	${MKDIR} -p ${OBJECTDIR}/DebugFiles
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/DebugFiles/CTxnProcess.o DebugFiles/CTxnProcess.cpp

${OBJECTDIR}/DebugFiles/CUI.o: DebugFiles/CUI.cpp
	${MKDIR} -p ${OBJECTDIR}/DebugFiles
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/DebugFiles/CUI.o DebugFiles/CUI.cpp

${OBJECTDIR}/DebugFiles/CallbackFunction.o: DebugFiles/CallbackFunction.cpp
	${MKDIR} -p ${OBJECTDIR}/DebugFiles
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/DebugFiles/CallbackFunction.o DebugFiles/CallbackFunction.cpp

${OBJECTDIR}/DebugFiles/DebugInfo.o: DebugFiles/DebugInfo.cpp
	${MKDIR} -p ${OBJECTDIR}/DebugFiles
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/DebugFiles/DebugInfo.o DebugFiles/DebugInfo.cpp

${OBJECTDIR}/DebugFiles/demo.o: DebugFiles/demo.cpp
	${MKDIR} -p ${OBJECTDIR}/DebugFiles
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/DebugFiles/demo.o DebugFiles/demo.cpp

${OBJECTDIR}/FunBase.o: FunBase.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/FunBase.o FunBase.cpp

${OBJECTDIR}/PublicFun.o: PublicFun.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/PublicFun.o PublicFun.cpp

${OBJECTDIR}/main.o: main.cpp
	${MKDIR} -p ${OBJECTDIR}
	$(COMPILE.cc) -O2 -DCTOS_API -I/cygdrive/C/Program\ Files/Castles/UPT1000/include -I/cygdrive/C/Program\ Files\ \(x86\)/Castles/UPT1000/include -o ${OBJECTDIR}/main.o main.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${CND_BUILDDIR}/${CND_CONF}

# Subprojects
.clean-subprojects:
