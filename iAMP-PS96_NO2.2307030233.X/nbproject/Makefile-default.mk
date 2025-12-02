#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Include project Makefile
ifeq "${IGNORE_LOCAL}" "TRUE"
# do not include local makefile. User is passing all local related variables already
else
include Makefile
# Include makefile containing local settings
ifeq "$(wildcard nbproject/Makefile-local-default.mk)" "nbproject/Makefile-local-default.mk"
include nbproject/Makefile-local-default.mk
endif
endif

# Environment
MKDIR=gnumkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/iAMP-PS96_NO2.2307030233.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/iAMP-PS96_NO2.2307030233.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
endif

ifeq ($(COMPARE_BUILD), true)
COMPARISON_BUILD=-mafrlcsj
else
COMPARISON_BUILD=
endif

# Object Directory
OBJECTDIR=build/${CND_CONF}/${IMAGE_TYPE}

# Distribution Directory
DISTDIR=dist/${CND_CONF}/${IMAGE_TYPE}

# Source Files Quoted if spaced
SOURCEFILES_QUOTED_IF_SPACED=file/ABIS_User.c file/Ad.c file/Ad7606.c file/DMA.c file/DS1802.c file/Da7512.c file/Delay.c file/EEPROM.c file/Interrupt.c file/Motor.c file/OC.c file/PIN.c file/PWM.c file/Timer.c file/Uart.c file/main.c file/readme.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/file/ABIS_User.o ${OBJECTDIR}/file/Ad.o ${OBJECTDIR}/file/Ad7606.o ${OBJECTDIR}/file/DMA.o ${OBJECTDIR}/file/DS1802.o ${OBJECTDIR}/file/Da7512.o ${OBJECTDIR}/file/Delay.o ${OBJECTDIR}/file/EEPROM.o ${OBJECTDIR}/file/Interrupt.o ${OBJECTDIR}/file/Motor.o ${OBJECTDIR}/file/OC.o ${OBJECTDIR}/file/PIN.o ${OBJECTDIR}/file/PWM.o ${OBJECTDIR}/file/Timer.o ${OBJECTDIR}/file/Uart.o ${OBJECTDIR}/file/main.o ${OBJECTDIR}/file/readme.o
POSSIBLE_DEPFILES=${OBJECTDIR}/file/ABIS_User.o.d ${OBJECTDIR}/file/Ad.o.d ${OBJECTDIR}/file/Ad7606.o.d ${OBJECTDIR}/file/DMA.o.d ${OBJECTDIR}/file/DS1802.o.d ${OBJECTDIR}/file/Da7512.o.d ${OBJECTDIR}/file/Delay.o.d ${OBJECTDIR}/file/EEPROM.o.d ${OBJECTDIR}/file/Interrupt.o.d ${OBJECTDIR}/file/Motor.o.d ${OBJECTDIR}/file/OC.o.d ${OBJECTDIR}/file/PIN.o.d ${OBJECTDIR}/file/PWM.o.d ${OBJECTDIR}/file/Timer.o.d ${OBJECTDIR}/file/Uart.o.d ${OBJECTDIR}/file/main.o.d ${OBJECTDIR}/file/readme.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/file/ABIS_User.o ${OBJECTDIR}/file/Ad.o ${OBJECTDIR}/file/Ad7606.o ${OBJECTDIR}/file/DMA.o ${OBJECTDIR}/file/DS1802.o ${OBJECTDIR}/file/Da7512.o ${OBJECTDIR}/file/Delay.o ${OBJECTDIR}/file/EEPROM.o ${OBJECTDIR}/file/Interrupt.o ${OBJECTDIR}/file/Motor.o ${OBJECTDIR}/file/OC.o ${OBJECTDIR}/file/PIN.o ${OBJECTDIR}/file/PWM.o ${OBJECTDIR}/file/Timer.o ${OBJECTDIR}/file/Uart.o ${OBJECTDIR}/file/main.o ${OBJECTDIR}/file/readme.o

# Source Files
SOURCEFILES=file/ABIS_User.c file/Ad.c file/Ad7606.c file/DMA.c file/DS1802.c file/Da7512.c file/Delay.c file/EEPROM.c file/Interrupt.c file/Motor.c file/OC.c file/PIN.c file/PWM.c file/Timer.c file/Uart.c file/main.c file/readme.c



CFLAGS=
ASFLAGS=
LDLIBSOPTIONS=

############# Tool locations ##########################################
# If you copy a project from one host to another, the path where the  #
# compiler is installed may be different.                             #
# If you open this project with MPLAB X in the new host, this         #
# makefile will be regenerated and the paths will be corrected.       #
#######################################################################
# fixDeps replaces a bunch of sed/cat/printf statements that slow down the build
FIXDEPS=fixDeps

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/iAMP-PS96_NO2.2307030233.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=33EP512MU814
MP_LINKER_FILE_OPTION=,--script=p33EP512MU814.gld
# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/file/ABIS_User.o: file/ABIS_User.c  .generated_files/flags/default/9b60a19119cb85041c6920a33f536104056d5a29 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/ABIS_User.o.d 
	@${RM} ${OBJECTDIR}/file/ABIS_User.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/ABIS_User.c  -o ${OBJECTDIR}/file/ABIS_User.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/ABIS_User.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Ad.o: file/Ad.c  .generated_files/flags/default/e53f508d29b557e468a38d651f09c92e95a01c09 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Ad.o.d 
	@${RM} ${OBJECTDIR}/file/Ad.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Ad.c  -o ${OBJECTDIR}/file/Ad.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Ad.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Ad7606.o: file/Ad7606.c  .generated_files/flags/default/8831406255423a2a28487699894985322cd59f6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Ad7606.o.d 
	@${RM} ${OBJECTDIR}/file/Ad7606.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Ad7606.c  -o ${OBJECTDIR}/file/Ad7606.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Ad7606.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/DMA.o: file/DMA.c  .generated_files/flags/default/4985a13a284178ab3f5ee38cbd07fb2c8d58e8f6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/DMA.o.d 
	@${RM} ${OBJECTDIR}/file/DMA.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/DMA.c  -o ${OBJECTDIR}/file/DMA.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/DMA.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/DS1802.o: file/DS1802.c  .generated_files/flags/default/6634a1c30f30e1479c96c688d173829ae24487e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/DS1802.o.d 
	@${RM} ${OBJECTDIR}/file/DS1802.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/DS1802.c  -o ${OBJECTDIR}/file/DS1802.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/DS1802.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Da7512.o: file/Da7512.c  .generated_files/flags/default/eadd43bf4c136b8f83488942911eb80665a6d7bc .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Da7512.o.d 
	@${RM} ${OBJECTDIR}/file/Da7512.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Da7512.c  -o ${OBJECTDIR}/file/Da7512.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Da7512.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Delay.o: file/Delay.c  .generated_files/flags/default/16cef6b886e6b9297b6ddf50c93993636cb6a000 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Delay.o.d 
	@${RM} ${OBJECTDIR}/file/Delay.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Delay.c  -o ${OBJECTDIR}/file/Delay.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Delay.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/EEPROM.o: file/EEPROM.c  .generated_files/flags/default/281bffd2aed5d3f9b9991884db92aae820546e84 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/EEPROM.o.d 
	@${RM} ${OBJECTDIR}/file/EEPROM.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/EEPROM.c  -o ${OBJECTDIR}/file/EEPROM.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/EEPROM.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Interrupt.o: file/Interrupt.c  .generated_files/flags/default/df637ac3e39893c6b48488f6c7bbd6cb74a98c22 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Interrupt.o.d 
	@${RM} ${OBJECTDIR}/file/Interrupt.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Interrupt.c  -o ${OBJECTDIR}/file/Interrupt.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Interrupt.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Motor.o: file/Motor.c  .generated_files/flags/default/522e2e50418c1c8ab009bd2addf0775e84cc7f5c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Motor.o.d 
	@${RM} ${OBJECTDIR}/file/Motor.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Motor.c  -o ${OBJECTDIR}/file/Motor.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Motor.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/OC.o: file/OC.c  .generated_files/flags/default/ed80fbb3c5e80c4dbbfc1e444d4a62ac2d06b4c9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/OC.o.d 
	@${RM} ${OBJECTDIR}/file/OC.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/OC.c  -o ${OBJECTDIR}/file/OC.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/OC.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/PIN.o: file/PIN.c  .generated_files/flags/default/2d2df858e9aa28b4c0100ba386902525e8414767 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/PIN.o.d 
	@${RM} ${OBJECTDIR}/file/PIN.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/PIN.c  -o ${OBJECTDIR}/file/PIN.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/PIN.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/PWM.o: file/PWM.c  .generated_files/flags/default/b62529411eae093b74c62c13171db057c641620f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/PWM.o.d 
	@${RM} ${OBJECTDIR}/file/PWM.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/PWM.c  -o ${OBJECTDIR}/file/PWM.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/PWM.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Timer.o: file/Timer.c  .generated_files/flags/default/765e2817220a9df384cb2f234e7becaa7c5c6580 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Timer.o.d 
	@${RM} ${OBJECTDIR}/file/Timer.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Timer.c  -o ${OBJECTDIR}/file/Timer.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Timer.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Uart.o: file/Uart.c  .generated_files/flags/default/cd81f81ac46dd898d99591c5fbef50aacfd9619 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Uart.o.d 
	@${RM} ${OBJECTDIR}/file/Uart.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Uart.c  -o ${OBJECTDIR}/file/Uart.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Uart.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/main.o: file/main.c  .generated_files/flags/default/1b03af2257c389c8691c095f4ff8b410fbb82112 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/main.o.d 
	@${RM} ${OBJECTDIR}/file/main.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/main.c  -o ${OBJECTDIR}/file/main.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/main.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/readme.o: file/readme.c  .generated_files/flags/default/1875908ff87e8de1fb970cce15764aa76df82668 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/readme.o.d 
	@${RM} ${OBJECTDIR}/file/readme.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/readme.c  -o ${OBJECTDIR}/file/readme.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/readme.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
else
${OBJECTDIR}/file/ABIS_User.o: file/ABIS_User.c  .generated_files/flags/default/2411689dc995cb4b5bae3cc2aaa02599fc9b8e68 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/ABIS_User.o.d 
	@${RM} ${OBJECTDIR}/file/ABIS_User.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/ABIS_User.c  -o ${OBJECTDIR}/file/ABIS_User.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/ABIS_User.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Ad.o: file/Ad.c  .generated_files/flags/default/b08ad128c642962112fe9efc10b877ceea1f4388 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Ad.o.d 
	@${RM} ${OBJECTDIR}/file/Ad.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Ad.c  -o ${OBJECTDIR}/file/Ad.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Ad.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Ad7606.o: file/Ad7606.c  .generated_files/flags/default/2351d657329b7368ffb0c193d1153ca8cf989803 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Ad7606.o.d 
	@${RM} ${OBJECTDIR}/file/Ad7606.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Ad7606.c  -o ${OBJECTDIR}/file/Ad7606.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Ad7606.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/DMA.o: file/DMA.c  .generated_files/flags/default/1e34e7eeb940bea438169843859ccd07c339327f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/DMA.o.d 
	@${RM} ${OBJECTDIR}/file/DMA.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/DMA.c  -o ${OBJECTDIR}/file/DMA.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/DMA.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/DS1802.o: file/DS1802.c  .generated_files/flags/default/6095d03dba92a46f2b04560cb1ed040273aff5f5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/DS1802.o.d 
	@${RM} ${OBJECTDIR}/file/DS1802.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/DS1802.c  -o ${OBJECTDIR}/file/DS1802.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/DS1802.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Da7512.o: file/Da7512.c  .generated_files/flags/default/6a6aa5ae6059574da5c6a69b7a80aca105633f94 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Da7512.o.d 
	@${RM} ${OBJECTDIR}/file/Da7512.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Da7512.c  -o ${OBJECTDIR}/file/Da7512.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Da7512.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Delay.o: file/Delay.c  .generated_files/flags/default/13500bb07a2a27367cee447a54eea80153f5814b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Delay.o.d 
	@${RM} ${OBJECTDIR}/file/Delay.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Delay.c  -o ${OBJECTDIR}/file/Delay.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Delay.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/EEPROM.o: file/EEPROM.c  .generated_files/flags/default/1f91fa07da668c3e3bad5d5f9c2166f8885f084e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/EEPROM.o.d 
	@${RM} ${OBJECTDIR}/file/EEPROM.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/EEPROM.c  -o ${OBJECTDIR}/file/EEPROM.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/EEPROM.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Interrupt.o: file/Interrupt.c  .generated_files/flags/default/ed26d7e985d54e514d87a07ac24d27c33ff077e4 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Interrupt.o.d 
	@${RM} ${OBJECTDIR}/file/Interrupt.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Interrupt.c  -o ${OBJECTDIR}/file/Interrupt.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Interrupt.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Motor.o: file/Motor.c  .generated_files/flags/default/f771509d7cf3b31e910c03d31f9faf8693663ac2 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Motor.o.d 
	@${RM} ${OBJECTDIR}/file/Motor.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Motor.c  -o ${OBJECTDIR}/file/Motor.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Motor.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/OC.o: file/OC.c  .generated_files/flags/default/160fab5989444071a23587cf8422efd38a4545e8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/OC.o.d 
	@${RM} ${OBJECTDIR}/file/OC.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/OC.c  -o ${OBJECTDIR}/file/OC.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/OC.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/PIN.o: file/PIN.c  .generated_files/flags/default/90897a9fac9b0fa7c292bd8377d9ef3b5f27c275 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/PIN.o.d 
	@${RM} ${OBJECTDIR}/file/PIN.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/PIN.c  -o ${OBJECTDIR}/file/PIN.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/PIN.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/PWM.o: file/PWM.c  .generated_files/flags/default/9dadca3018184f0f9def8b1a0d41e1c9e23c4d0d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/PWM.o.d 
	@${RM} ${OBJECTDIR}/file/PWM.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/PWM.c  -o ${OBJECTDIR}/file/PWM.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/PWM.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Timer.o: file/Timer.c  .generated_files/flags/default/62372ce105b84579d7b6ff32c7a809138fa9d9f9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Timer.o.d 
	@${RM} ${OBJECTDIR}/file/Timer.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Timer.c  -o ${OBJECTDIR}/file/Timer.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Timer.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/Uart.o: file/Uart.c  .generated_files/flags/default/a43f17a5b8e12123588525fcf0191e5c744d733b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/Uart.o.d 
	@${RM} ${OBJECTDIR}/file/Uart.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/Uart.c  -o ${OBJECTDIR}/file/Uart.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/Uart.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/main.o: file/main.c  .generated_files/flags/default/515e2dee43d2772eb9e667abfe390010f58be5b2 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/main.o.d 
	@${RM} ${OBJECTDIR}/file/main.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/main.c  -o ${OBJECTDIR}/file/main.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/main.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/file/readme.o: file/readme.c  .generated_files/flags/default/8b5b5e37ff6405d1b68443603e21b3f0ee56e7c5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/file" 
	@${RM} ${OBJECTDIR}/file/readme.o.d 
	@${RM} ${OBJECTDIR}/file/readme.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  file/readme.c  -o ${OBJECTDIR}/file/readme.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/file/readme.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -mlarge-data -mlarge-scalar -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assemble
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assemblePreproc
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${DISTDIR}/iAMP-PS96_NO2.2307030233.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/iAMP-PS96_NO2.2307030233.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -D__DEBUG=__DEBUG   -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)   -mreserve=data@0x1000:0x101B -mreserve=data@0x101C:0x101D -mreserve=data@0x101E:0x101F -mreserve=data@0x1020:0x1021 -mreserve=data@0x1022:0x1023 -mreserve=data@0x1024:0x1027 -mreserve=data@0x1028:0x104F   -Wl,--local-stack,,--defsym=__MPLAB_BUILD=1,--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D__DEBUG=__DEBUG,,$(MP_LINKER_FILE_OPTION),--stack=16,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  
	
else
${DISTDIR}/iAMP-PS96_NO2.2307030233.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/iAMP-PS96_NO2.2307030233.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -omf=elf -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -Wl,--local-stack,,--defsym=__MPLAB_BUILD=1,$(MP_LINKER_FILE_OPTION),--stack=16,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  
	${MP_CC_DIR}\\xc16-bin2hex ${DISTDIR}/iAMP-PS96_NO2.2307030233.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} -a  -omf=elf   
	
endif


# Subprojects
.build-subprojects:


# Subprojects
.clean-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${OBJECTDIR}
	${RM} -r ${DISTDIR}

# Enable dependency checking
.dep.inc: .depcheck-impl

DEPFILES=$(wildcard ${POSSIBLE_DEPFILES})
ifneq (${DEPFILES},)
include ${DEPFILES}
endif
