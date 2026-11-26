#include <string>
#include "Multithreading/SynchSafePointer.h"
#include "TintBlock.h"
#include "CScriptEvent.h"
#include "CDataArrays.h"

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
template<int N> struct Pad { char bytes[N]; __forceinline Pad(const Pad&) {} };


namespace Multithreading {
}



struct U7 {
    unsigned v[7];
};

class CAppearance {
public:

    virtual ~CAppearance();
    virtual int ReadFields(void* a, void* b, void* c);
    virtual int LoadFromStruct(void* saveStruct);
    virtual void SaveToStruct(void* saveStruct);

    Pad<12> pad04;
    unsigned int bodyTintMask;             // +0x10
    unsigned int originalBodyTintMask;     // +0x14
    unsigned char tattoo;                  // +0x18
    Pad<0x1C - 0x19> pad19;
    unsigned int skinTint;                 // +0x1C
    unsigned int bodyTint;                 // +0x20
    unsigned int originalBodyTint;         // +0x24
    unsigned int tattooTint;               // +0x28
    unsigned int hairColor;                // +0x2C
    unsigned int eyesColor;                // +0x30
    Pad<0x40 - 0x34> pad34;
    float f40;                             // +0x40
    float f44;                             // +0x44
    float f48;                             // +0x48
    Pad<0x50 - 0x4c> pad4c;
    unsigned char gender;                  // +0x50
    Pad<0x54 - 0x51> pad51;
    unsigned int field54;                  // +0x54
    unsigned short appearanceType;         // +0x58
    unsigned short originalAppearanceType; // +0x5A
    bool loaded;                           // +0x5C
    bool decapitated;                      // +0x5D
    bool helmetFullFace;                   // +0x5E
    Pad<0x60 - 0x5F> pad5f;
    float radius;                          // +0x60
    float height;                          // +0x64
    float sizeExtent;                      // +0x68
    TintBlock tintBlock;               // +0x6C (0xBC bytes)
    unsigned char field128;                // +0x128
    unsigned short slotBaseItem[7];        // +0x12A
    unsigned char slotVariation[7];        // +0x138
    unsigned char slotHeraldry[7];         // +0x13F
    Pad<0x148 - 0x146> pad146;
    U7 slotMaterialType;                   // +0x148
    U7 slotTintOverride;                   // +0x164
    float gore[7];                         // +0x180
    unsigned short headPartId[6];          // +0x19C
    unsigned char headPartVariation[6];    // +0x1A8
    Pad<0x1B0 - 0x1AE> pad1ae;
    float headPartGore[6];                 // +0x1B0
    std::wstring headMorphName;           // +0x1C8
    Multithreading::SynchSafePointer<void> morphRef;                       // +0x1E4
};

class SlotItemLocation {
public:
    bool SameKey(const SlotItemLocation& a, const SlotItemLocation& b) const;
private:
    int pad0[2];
    int unk8;
};

namespace SmartData {
class Attribute {
public:
    unsigned Get();
    int pad[1];
};
}



class CCObject {
public:
    char pad0[4];
    SmartData::Attribute attr;
    void RunEventScript(CScriptEvent*& ev);
};

namespace Orders {
void OrderReceived(CCObject* param_1, unsigned param_2);
}

// From src/Game/0x007F41D0_CAppearance_CAppearance_constCAppearance.cpp
// FUNCTION: 0x007F41D0 CAppearance::CAppearance
CAppearance* copyAppearance(const CAppearance& src) { return new CAppearance(src); }

// From src/Game/0x007F4DC0_SlotItemLocation_SameKey.cpp
// FUNCTION: 0x007F4DC0
bool SlotItemLocation::SameKey(const SlotItemLocation& a, const SlotItemLocation& b) const
{
    return a.unk8 == b.unk8;
}

// From src/Game/0x007F6370_Orders_OrderReceived.cpp
// FUNCTION: 0x007F6370
void Orders::OrderReceived(CCObject* param_1, unsigned param_2)
{
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x5a;
    ev->creator = param_1->attr.Get();
    ev->target = param_2;
    param_1->RunEventScript(ev);
}
