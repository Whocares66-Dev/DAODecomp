#include <string.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
template<class T> struct SynchSafePointer {
    int pad[2];
    SynchSafePointer(void* object = 0);
    ~SynchSafePointer();
};
}

class TintBlock {
public:
    int pad[0x2F];
    TintBlock();
    ~TintBlock();
};

#pragma pack(push, 1)
class CAppearance {
public:
    // scalar fields stored before the TintBlock member is constructed
    struct CAppearance_mid {
        __forceinline CAppearance_mid()
        {
            unk40 = 0.0f;
            unk44 = 0.0f;
            unk48 = 0.0f;
            gender = 0;
            radius = 0.0f;
            unk54 = 0;
            height = 0.0f;
            appearanceType = 0;
            sizeExtent = 0.0f;
            originalAppearanceType = 0;
            loaded = false;
            decapitated = false;
            helmetFullFace = false;
        }
        char padPre[0x0C];
        float unk40;                           // +0x0C (abs 0x40)
        float unk44;                           // +0x10 (abs 0x44)
        float unk48;                           // +0x14 (abs 0x48)
        char pad18[0x1C - 0x18];
        unsigned char gender;                  // +0x1C (abs 0x50)
        char pad1D[0x20 - 0x1D];
        unsigned int unk54;                    // +0x20 (abs 0x54)
        unsigned short appearanceType;         // +0x24 (abs 0x58)
        unsigned short originalAppearanceType; // +0x26 (abs 0x5A)
        bool loaded;                           // +0x28 (abs 0x5C)
        bool decapitated;                      // +0x29 (abs 0x5D)
        bool helmetFullFace;                   // +0x2A (abs 0x5E)
        char pad2B[0x2C - 0x2B];
        float radius;                          // +0x2C (abs 0x60)
        float height;                          // +0x30 (abs 0x64)
        float sizeExtent;                      // +0x34 (abs 0x68)
    };

    struct CAppearance_tail {
        __forceinline CAppearance_tail() { unk118 = 0; }
        unsigned char unk118;                  // abs 0x128
    };

    CAppearance();
    virtual ~CAppearance();
    virtual int ReadFields(void* a, void* b, void* c);
    virtual int LoadFromStruct(void* saveStruct);
    virtual void SaveToStruct(void* saveStruct);

    char pad04[0x10 - 4];
        unsigned int bodyTintMask;             // +0x00 (abs 0x10)
        unsigned int originalBodyTintMask;     // +0x04 (abs 0x14)
        char pad08[4];
        unsigned int skinTint;                 // +0x0C (abs 0x1C)
        unsigned int bodyTint;                 // +0x10 (abs 0x20)
        unsigned int originalBodyTint;         // +0x14 (abs 0x24)
        unsigned int tattooTint;               // +0x18 (abs 0x28)
        unsigned int hairColor;                // +0x1C (abs 0x2C)
        unsigned int eyesColor;                // +0x20 (abs 0x30)

    CAppearance_mid mid;                   // +0x34 (size 0x38)
    TintBlock tintBlock;                   // +0x6C (size 0xBC)
    CAppearance_tail tail;                 // +0x128
    char pad129;
    unsigned short slotBaseItem[7];        // +0x12A
    unsigned char slotVariation[7];        // +0x138
    unsigned char slotHeraldry[7];         // +0x13F
    char pad146[2];
    unsigned int slotMaterialType[7];      // +0x148
    unsigned int slotTintOverride[7];      // +0x164
    float gore[7];                         // +0x180
    unsigned short headPartId[6];          // +0x19C
    unsigned char headPartVariation[6];    // +0x1A8
    char pad1AE[2];
    float headPartGore[6];                 // +0x1B0
    std::wstring headMorphName;            // +0x1C8
    Multithreading::SynchSafePointer<int> morphRef; // +0x1E4
};
#pragma pack(pop)

// FUNCTION: 0x0074A440
CAppearance::CAppearance() : bodyTintMask(0), originalBodyTintMask(0), skinTint(0), bodyTint(0), originalBodyTint(0), tattooTint(0), hairColor(0), eyesColor(0)
{
    memset(slotBaseItem, 0xff, sizeof(slotBaseItem));
    memset(slotVariation, 0xff, sizeof(slotVariation));
    memset(slotHeraldry, 0xff, sizeof(slotHeraldry));
    memset(slotMaterialType, 0xff, sizeof(slotMaterialType));
    memset(slotTintOverride, 0xff, sizeof(slotTintOverride));
    memset(gore, 0, sizeof(gore));
    memset(headPartId, 0xff, sizeof(headPartId));
    memset(headPartVariation, 0xff, sizeof(headPartVariation));
    memset(headPartGore, 0, sizeof(headPartGore));
}
