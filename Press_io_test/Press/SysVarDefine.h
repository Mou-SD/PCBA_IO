#ifndef __SysVarDefine_H
#define __SysVarDefine_H

#include "base.h"

#include "syspara.h"

extern SDOEntryGroup		entryGroup[2];

// entry3001
extern bool Enable_State_IO;
extern bool Test_Start_IO;
extern bool Test_Stop_IO;
extern uint8 IO_Crc_Test;
extern uint8 IO_Out_Test;
extern uint8 IO_In_Test;
extern uint8 IO_Motion_Test;
extern uint8 IO_Force_Test;
extern bool Connection_Status_IO;
extern bool Test_Status_IO;
extern float Error_Rate_Crc;
extern uint16 IO_Out_Value;
extern uint16 IO_In_Value;
extern uint32 IO_Motion_Value;
extern float32 IO_Motion_Error;
extern uint32 IO_Force_Value;
extern float32 IO_Force_Error;
extern float32 Test_Time_IO;

extern char Test_software_version[100];
extern char Test_hardware_version[100];
extern bool version_status;


#endif
