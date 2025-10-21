#include "base.h"
#include "ShareVar.h"
#include "ShareVar.h"


bool Enable_State_IO = true;
bool Test_Start_IO = false;
bool Test_Stop_IO = false;
uint8 IO_Crc_Test = 1; 
uint8 IO_Out_Test = 2;
uint8 IO_In_Test = 3;
uint8 IO_Motion_Test = 4;
uint8 IO_Force_Test = 5;

bool Connection_Status_IO = false;
bool Test_Status_IO = false;
float Error_Rate_Crc = 100.0f;
uint16 IO_Out_Value = 100;
uint16 IO_In_Value = 100;
uint32 IO_Motion_Value = 100;
float32 IO_Motion_Error = 100;
uint32 IO_Force_Value = 100;
float32 IO_Force_Error = 100;
float32 Test_Time_IO = 0;                        //整个IO测试时常

char Test_software_version[100] = { "0" };
char Test_hardware_version[100] = { "Design version number:,Date of manufacture:,Serial number:" };
bool version_status = false;

SDOEntryDesc entry1001[] = {
    /*Key  **  Name  *********************, Alias* DataType * ObjAccess ************** pVar  ****************** Minimum *** Maximum ** ExtString ** BitOffset ** BitLength ***** */
    {0x00,	"IO Test",                      "",  DT_None,    ACCESS_RW,   Save_None,  0,                          0,          0,      "","",         0,             0},
    {0x01,	"Enable State IO",              "",  DT_Bool,    ACCESS_RW,   Save_None,  &Enable_State_IO,           0,          0,      "","",         0,             0},
    {0x02,	"Test Start IO",                "",  DT_Bool,    ACCESS_RW,   Save_None,  &Test_Start_IO,             0,          0,      "","",         0,             0},
    {0x03,	"Test Stop IO",                 "",  DT_Bool,    ACCESS_RW,   Save_None,  &Test_Stop_IO,              0,          0,      "","",         0,             0},
    {0x04,	"IO Crc Test",                  "",  DT_U8,      ACCESS_RW,   Save_None,  &IO_Crc_Test,               0,          0,      "","",         0,             0},
    {0x05,	"IO Out Test",                  "",  DT_U8,      ACCESS_RW,   Save_None,  &IO_Out_Test,               0,          0,      "","",         0,             0},
    {0x06,  "IO In Test",                   "",  DT_U8,      ACCESS_RW,   Save_None,  &IO_In_Test,                0,          0,      "","",         0,             0},
    {0x07,	"IO Motion Test",               "",  DT_U8,      ACCESS_RW,   Save_None,  &IO_Motion_Test,            0,          0,      "","",         0,             0},
    {0x08,  "IO Force Test",                "",  DT_U8,      ACCESS_RW,   Save_None,  &IO_Force_Test,             0,          0,      "","",         0,             0},

    {0xA1,	"Connection Status IO",         "",  DT_Bool,    ACCESS_RO,   Save_None,  &Connection_Status_IO,      0,          0,      "","",         0,             0},
    {0xA2,	"Test Status IO",               "",  DT_Bool,    ACCESS_RO,   Save_None,  &Test_Status_IO,            0,          0,      "","",         0,             0},
    {0xA3,	"Error_Rate_Crc",               "",  DT_F32,     ACCESS_RO,   Save_None,  &Error_Rate_Crc,            0,          0,      "","",         0,             0},
    {0xA4,	"IO Out Value",                 "",  DT_U16,     ACCESS_RO,   Save_None,  &IO_Out_Value,              0,          0,      "","",         0,             0},
    {0xA5,	"IO In Value",                  "",  DT_U16,     ACCESS_RO,   Save_None,  &IO_In_Value,               0,          0,      "","",         0,             0},
    {0xA6,	"IO Motion Value",              "",  DT_U32,     ACCESS_RO,   Save_None,  &IO_Motion_Value,           0,          0,      "","",         0,             0},
    {0xA7,	"IO Motion Error",              "",  DT_F32,     ACCESS_RO,   Save_None,  &IO_Motion_Error,           0,          0,      "","",         0,             0},
    {0xA8,	"IO Force Value",               "",  DT_U32,     ACCESS_RO,   Save_None,  &IO_Force_Value,            0,          0,      "","",         0,             0},
    {0xA9,	"IO Force Error",               "",  DT_F32,     ACCESS_RO,   Save_None,  &IO_Force_Error,            0,          0,      "","",         0,             0},
    {0xAA,	"Test Time IO",                 "",  DT_F32,     ACCESS_RO,   Save_None,  &Test_Time_IO,              0,          0,      "","",         0,             0},
};

SDOEntryDesc entry2001[] = {
    /*Key  **  Name  *********************, Alias* DataType * ObjAccess ************** pVar  ****************** Minimum *** Maximum ** ExtString ** BitOffset ** BitLength ***** */
    {0x00,	"version",                      "",  DT_None,   ACCESS_RW,   Save_None,  0,                             0,          0,      "","",         0,             0},
    {0x01,	"software version",             "",  DT_Str,    ACCESS_RO,   Save_None,  &Test_software_version,        0,          0,      "","",         0,             0},
    {0x02,	"hardware version",             "",  DT_Str,    ACCESS_RW,   Save_None,  &Test_hardware_version,        0,        500,      "","",         0,             0},
    {0x03,	"version status",               "",  DT_Bool,   ACCESS_RW,   Save_None,  &version_status,               0,          0,      "","",         0,             0},
};

SDOEntryGroup entryGroup[] = {

    {0x1001, entry1001, arraySize(entry1001)},
    {0x2001, entry2001, arraySize(entry2001)},
};
