#include "../../include/CGameObject.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace ECBase {

}

namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
};
}

namespace Gff4 {
struct FieldId {
        unsigned int value;
        FieldId(unsigned int v) : value(v) {}
        FieldId(const FieldId& o) : value(o.value) {}
    };
}

namespace Gff4 {
class Template {
    public:
        void AddField(unsigned int typeWord, FieldId id);
    };
}

// From src/Game/0x006042C0_CGameObject_ReadFields.cpp
// FUNCTION: 0x006042C0
int CGameObject::ReadFields(void* a1, void* a2, void* a3) {
    return 1;
}

// From src/Game/0x00A57F70_CGameObject_GetDebugString.cpp
// FUNCTION: 0x00A57F70
void CGameObject::GetDebugString(void* outString) {
    if (vf1C()) {
        ((ECBase::ECString*)outString)->Assign(L"CModule");
        return;
    }
    if (vf08()) {
        ((ECBase::ECString*)outString)->Assign(L"CArea");
        return;
    }
    if (vf10()) {
        ((ECBase::ECString*)outString)->Assign(L"CCreature");
        return;
    }
    if (vf14()) {
        ((ECBase::ECString*)outString)->Assign(L"CItem");
        return;
    }
    if (vf28()) {
        ((ECBase::ECString*)outString)->Assign(L"CTrigger");
        return;
    }
    if (vf30()) {
        ((ECBase::ECString*)outString)->Assign(L"CWaypoint");
        return;
    }
    if (vf20()) {
        ((ECBase::ECString*)outString)->Assign(L"CProjectile");
        return;
    }
    if (vf24()) {
        ((ECBase::ECString*)outString)->Assign(L"CPlaceable");
        return;
    }
    if (vf0C()) {
        ((ECBase::ECString*)outString)->Assign(L"CAreaOfEffectObject");
        return;
    }
    if (vf2C()) {
        ((ECBase::ECString*)outString)->Assign(L"CCVisualEffect");
        return;
    }
    if (vf18()) {
        ((ECBase::ECString*)outString)->Assign(L"CCObject");
        return;
    }
    ((ECBase::ECString*)outString)->Assign(L"CGameObject");
}

// From src/Game/0x00A581F0_CGameObject_IsOfTypeMask.cpp
// FUNCTION: 0x00A581F0
bool CGameObject::IsOfTypeMask(unsigned int mask) {
    return ((1u << (typeId - 1)) & mask) != 0;
}

// From src/Game/0x00A58230_CGameObject_CGameObject.cpp
// FUNCTION: 0x00A58230
CGameObject::~CGameObject() {
}

// From src/Game/0x00A58240_CGameObject_CGameObject.cpp
// FUNCTION: 0x00A58240
CGameObject::CGameObject(unsigned char objectType, unsigned int objectId)
    : CGameObject_data(0u)
{
    CGameObject_data.vf54(objectId);
    this->objectType = objectType;
}

// From src/Game/0x00A582C0_CGameObject_SaveToStruct.cpp
// FUNCTION: 0x00A582C0
void CGameObject::SaveToStruct(void* saveBlock)
{
    int value = CGameObject_data.Get();
    ((Gff4::BlockRef*)saveBlock)->SetInt32(0x17, &value);
}

// From src/Game/0x00A582E0_CGameObject_DefineObjectIdField.cpp
// FUNCTION: 0x00A582E0
void CGameObject::DefineObjectIdField(void* saveTemplate) {
    ((Gff4::Template*)saveTemplate)->AddField(0x17, Gff4::FieldId(5));
}
