#include <windows.h>
#include <string.h>

#pragma pack(push, 1)
namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(char* text);
    ~wstring();
};
}

class ResRef {
public:
    int w[16];
    char tail;
    char* ToCString();
};

struct LocalRes {
    char a;
    char b;
    char c;
    ResRef ref;
};
#pragma pack(pop)

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void* GetItemContainer();
    virtual void vf38();
    virtual void* AsEffectsHolder();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SaveToStruct(void* saveBlock);
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual bool ReadFields(void* a1, void* a2, void* a3);
    virtual void GetDebugString(void* outString);
    virtual void vf64();
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
    virtual void UpdateEffects();
    virtual void ApplyAllEffects(unsigned char param_1);
};

class CCArea : public CGameObject {
public:
    char pad0[0x7C];
    unsigned int pad80[0x10];
    char pad1[0xC];
    char effectsHolderArea[4];
    int ApplyEffectsAfterLoad();
};

// FUNCTION: 0x0067AA80
int CCArea::ApplyEffectsAfterLoad()
{
    LocalRes local;
    memcpy(&local.ref, (char*)this + 0x80, 0x41);
    std::wstring name(local.ref.ToCString());
    ((SEffectsHolder*)((char*)this + 0xCC))->ApplyAllEffects(0);
    ((CGameObject*)this)->vf64();
    return 1;
}
