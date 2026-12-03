#include <string>
#include <vector>
#include "CCObject.h"
#include "CResGFF.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include <intrin.h>
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "CCTriggerAreaTransition.h"
#include "Gff4/Template.h" // verified class header (tools/adopt.py)
#include <windows.h>
#include "Gff4/RootedFile.h" // verified class header (tools/adopt.py)
#include "Gff4/BlockRef.h"

namespace Gff4
{
}

// Identical body folded by /OPT:ICF into CCTriggerTrap::LoadFromStruct (0x0079A9B0).
int CCTriggerAreaTransition::LoadFromStruct(void *saveStruct)
{
    if (*(int *)saveStruct != 0)
    {
        CCTrigger::LoadFromStruct(saveStruct);
        return 1;
    }
    return 0;
}

// From src/World/0x0079B2C0_CCTriggerAreaTransition_CCTriggerAreaTransition.cpp
// FUNCTION: 0x0079B2C0
CCTriggerAreaTransition::CCTriggerAreaTransition()
{
    this->loadScreenId = 0;
}

// From src/World/0x0079B300_CCTriggerAreaTransition_GetDataClass.cpp
// FUNCTION: 0x0079B300
int CCTriggerAreaTransition::GetDataClass()
{
    return s_saveTemplate;
}

// From src/World/0x0079B930_CCTriggerAreaTransition_DefineSaveStruct.cpp
// FUNCTION: 0x0079B930
void __cdecl CCTriggerAreaTransition::DefineSaveStruct(void *templ, void *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*ConstructedFieldMethod)(unsigned int, Gff4::FieldType);
    AddFieldMethod addField = &Gff4::Template::AddField;
    (((Gff4::Template *)templ)->*reinterpret_cast<ConstructedFieldMethod>(addField))(0x3eee, Gff4::FieldType(5));
}

// From src/World/0x0079BB60_CCTriggerAreaTransition_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BB60
void __cdecl CCTriggerAreaTransition::RegisterSaveStruct(void *registry)
{
    Gff4::Template fr(0x54415254);
    CCTriggerAreaTransition::DefineSaveStruct(&fr, registry);
    CCTriggerAreaTransition::s_saveTemplate = ((Gff4::RootedFile *)registry)->AddTemplate(&fr);
}

int CCTriggerAreaTransition::s_saveTemplate;
