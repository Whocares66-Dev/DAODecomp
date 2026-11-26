#include "CCTriggerTrap.h"
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "Gff4/BlockRef.h"

int CCTriggerTrap::s_saveTemplate;

class CResGFF {
public:
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
};

namespace Gff4 {
}

// From src/World/0x0079A9B0_CCTrigger_LoadFromStruct.cpp
// FUNCTION: 0x0079A9B0
int CCTriggerTrap::LoadFromStruct(void* saveStruct)
{
    if (*(int*)saveStruct != 0) {
        CCTrigger::LoadFromStruct(saveStruct);
        return 1;
    }
    return 0;
}

// From src/World/0x0079B230_CCTriggerTrap_CCTriggerTrap.cpp
// FUNCTION: 0x0079B230
CCTriggerTrap::CCTriggerTrap()
{
    trapDetectable = 1;
    trapDisarmable = 1;
    trapDetection = 0;
    trapDisarm = 0;
    unk520 = -1;
}

// From src/World/0x0079B290_CCTriggerTrap_GetDataClass.cpp
// FUNCTION: 0x0079B290
int CCTriggerTrap::GetDataClass()
{
    return s_saveTemplate;
}

// From src/World/0x0079B8B0_CCTriggerTrap_DefineSaveStruct.cpp
// FUNCTION: 0x0079B8B0
void CCTriggerTrap::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    Gff4::Template* t = (Gff4::Template*)templ;
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddFieldArgumentMethod)(unsigned int, Gff4::FieldType);
    AddFieldArgumentMethod addField = reinterpret_cast<AddFieldArgumentMethod>(
        static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (t->*addField)(0x3ee7, Gff4::FieldType(0));
    (t->*addField)(0x3ee8, Gff4::FieldType(0));
    (t->*addField)(0x3ee9, Gff4::FieldType(5));
    (t->*addField)(0x3eea, Gff4::FieldType(5));
    (t->*addField)(0x3eeb, Gff4::FieldType(5));
}

// From src/World/0x0079BAD0_CCTriggerTrap_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BAD0
void CCTriggerTrap::RegisterSaveStruct(void* registry)
{
    Gff4::Template t(0x50545254);
    DefineSaveStruct(&t, registry);
    s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&t);
}

// From src/World/0x007998C0_CCTriggerTrap_ReadFields.cpp
// FUNCTION: 0x007998C0
int CCTriggerTrap::ReadFields(CResGFF* a1, unsigned int* a2, unsigned int a3)
{
    CCTrigger::ReadFields((CResGFF*)a1, (unsigned int*)a2, (unsigned int)a3);
    trapDisarmable = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDisarmable", (int*)&a3, 0);
    trapDetectable = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDetectable", (int*)&a3, 0);
    trapDisarm = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDisarm", (int*)&a3, 0);
    trapDetection = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDetection", (int*)&a3, 0);
    cursor = 0;
    this->vf64();
    return true;
}

// From src/World/0x00799EE0_CCTriggerTrap_SaveToStruct.cpp
// FUNCTION: 0x00799EE0
void CCTriggerTrap::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    CCTrigger::SaveToStruct(saveStruct);
    *(unsigned char*)&saveStruct = (unsigned char)trapDisarmable;
    blk->SetUInt8(0x3ee8, &saveStruct);
    *(unsigned char*)&saveStruct = (unsigned char)trapDetectable;
    blk->SetUInt8(0x3ee7, &saveStruct);
    blk->SetInt32(0x3ee9, &trapDetection);
    blk->SetInt32(0x3eea, &trapDisarm);
    saveStruct = (void*)unk520;
    blk->SetInt32(0x3eeb, &saveStruct);
}
