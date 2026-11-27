#include "CScriptEvent.h"
#include <string>
#include <vector>
#include "CDataArrays.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "CResGFF.h"
#include "ECBase/ECDynArray.h"

static __forceinline void AddFieldInline(Gff4::Template* t, unsigned int id, unsigned int v) { t->AddField(id, Gff4::FieldType(v)); }

extern "C" void __cdecl _invalid_parameter_noinfo();

class CGameEffect;

// From src/Scripting/0x0069BAA0_CScriptEvent_InitStaticOnce.cpp
// FUNCTION: 0x0069BAA0
void CScriptEvent::InitStaticOnce()
{
    static bool s_staticInitialized;
    if (!s_staticInitialized) {
        s_staticInitialized = true;
    }
}

// From src/Scripting/0x0069BAC0_CScriptEvent_CScriptEvent.cpp
// FUNCTION: 0x0069BAC0
CScriptEvent::CScriptEvent() : type(0), creator(0xffffffff), target(0xffffffff)
{
    resourceNames = 0;
    attachedPointers = 0;
    InitStaticOnce();
}

// From src/Scripting/0x0069BB30_CScriptEvent_CScriptEvent.cpp
// FUNCTION: 0x0069BB30
CScriptEvent::CScriptEvent(const CDataArrays& dataArrays) : CDataArrays(dataArrays), type(0), creator(0xffffffff), target(0xffffffff)
{
    resourceNames = 0;
    attachedPointers = 0;
}

// FUNCTION: 0x0069BBA0
int CScriptEvent::Equals(const void* other)
{
    const CScriptEvent* o = (const CScriptEvent*)other;
    if (type != o->type) return 0;
    if (creator != o->creator) return 0;
    if (target != o->target) return 0;
    return CDataArrays::Equals((const CDataArrays *)(other));
}

// From src/Scripting/0x0069BC60_CScriptEvent_WriteToResGFF.cpp
// FUNCTION: 0x0069BC60
int CScriptEvent::WriteToResGFF(void* resGff, unsigned int structId)
{
    CResGFF* r = (CResGFF*)resGff;
    r->WriteFieldINT((void*)structId, type, "EventType");
    r->WriteFieldDWORD((void*)structId, creator, "Creator");
    r->WriteFieldDWORD((void*)structId, target, "Target");
    unsigned int local[3] = {0, 0, 0};
    ((CDataArrays*)this)->WriteToSave(resGff, structId, local);
    return 1;
}

// From src/Scripting/0x0069C720_CScriptEvent_CScriptEvent.cpp
// FUNCTION: 0x0069C720
CScriptEvent::~CScriptEvent()
{
    if (attachedPointers != 0) {
        delete attachedPointers;
        attachedPointers = 0;
    }
    if (resourceNames != 0) {
        delete resourceNames;
        resourceNames = 0;
    }
}

// From src/Scripting/0x0069CCA0_CScriptEvent_DefineSaveStruct.cpp
// FUNCTION: 0x0069CCA0
unsigned int CScriptEvent::DefineSaveStruct(void* context)
{
    unsigned int r = CDataArrays::DefineSaveStruct(context);
    Gff4::Template local(0x31454353);
    AddFieldInline(&local, 0x411e, 5);
    AddFieldInline(&local, 0x411f, 4);
    AddFieldInline(&local, 0x4120, 4);
    AddFieldInline(&local, 0x4122, 0xe);
    AddFieldInline(&local, 0x4123, 0x8000000e);
    AddFieldInline(&local, 0x4121, r | 0x40000000);
    return ((Gff4::RootedFile*)context)->AddTemplate(&local);
}

// From src/Scripting/0x0069D120_CScriptEvent_SetEffect.cpp
// FUNCTION: 0x0069D120
void CScriptEvent::SetEffect(unsigned int index, CGameEffect* effect)
{
    if (!attachedPointers)
        attachedPointers = new ECBase::ECDynArray<void*>(0);

    ECBase::ECDynArray<void*>* effects = attachedPointers;
    if (effects) {
        if (index >= effects->size())
            GrowEffectList(index + 1);

        // The first checked lookup accounts for the unused size calculation.
        (void)(*attachedPointers)[index];
        (*attachedPointers)[index] = effect;
    }
}
