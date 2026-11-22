#include "CGameObject.h"

namespace std {
class wstring {
public:
    int unk0, unk4, unk8, unkC, unk10, unk14, unk18;
    __declspec(noalias) ~wstring();
    __declspec(noalias) wstring& operator=(const wstring& other);
};
}

namespace Gff4 {
class BlockRef {
public:
    __declspec(noalias) std::wstring GetStringById(unsigned int id, void* defaultValue);
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
    float GetFloat(unsigned int id, float* out);
};
}

class CCModule {
public:
    int SetNamedSlot(const std::wstring& tag, int objectId);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class CCObject : public CGameObject {
public:
    int pad0[(0xB8 - sizeof(CGameObject)) / 4];
    std::wstring field_B8;      // +0xB8
    int pad1[(0x120 - 0xD4) / 4];
    float field_0x120;
    float field_0x124;
    float field_0x128;
    int pad2;
    float field_0x130;
    float field_0x134;
    float field_0x138;
    float field_0x13c;
    int pad3[(0x440 - 0x140) / 4];
    int LoadFromStruct(Gff4::BlockRef* block);
};
class SoundEventInstance;
class CCSoundObject : public CCObject {
public:
    SoundEventInstance* eventInstance;
    std::wstring sound;         // +0x444
    int pad4[(0x47C - 0x460) / 4];
    float volume;               // +0x47C
    float pitch;                // +0x480
    int fadeInMs;               // +0x484
    int fadeOutMs;              // +0x488
    float maxDistanceMult;      // +0x48C
    float coneInside;           // +0x490
    float coneOutside;          // +0x494
    float coneVolume;           // +0x498
    int priority;               // +0x49C
    unsigned char active;       // +0x4A0
    unsigned char playingAsked; // +0x4A1
    unsigned char inWorld;      // +0x4A2
    unsigned char occludable;   // +0x4A3
    int LoadFromSaveStruct(Gff4::BlockRef* saveStruct);
};


// FUNCTION: 0x007C2BE0
int CCSoundObject::LoadFromSaveStruct(Gff4::BlockRef* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    int ok = CCObject::LoadFromStruct(blk);

    ok |= 1;
    saveStruct = 0;
    field_B8 = blk->GetStringById(0x4204, &saveStruct);
    saveStruct = 0;
    active = blk->GetRawDword(0x4205, (unsigned int*)&saveStruct) != 0;
    saveStruct = 0;
    sound = blk->GetStringById(0x4206, &saveStruct);
    saveStruct = 0;
    field_0x120 = blk->GetFloat(0x4207, (float*)&saveStruct);
    saveStruct = 0;
    field_0x124 = blk->GetFloat(0x4208, (float*)&saveStruct);
    saveStruct = 0;
    field_0x128 = blk->GetFloat(0x4209, (float*)&saveStruct);
    saveStruct = 0;
    field_0x130 = blk->GetFloat(0x420a, (float*)&saveStruct);
    saveStruct = 0;
    field_0x134 = blk->GetFloat(0x420b, (float*)&saveStruct);
    saveStruct = 0;
    field_0x138 = blk->GetFloat(0x420c, (float*)&saveStruct);
    saveStruct = 0;
    field_0x13c = blk->GetFloat(0x420d, (float*)&saveStruct);
    saveStruct = 0;
    volume = blk->GetFloat(0x420e, (float*)&saveStruct);
    saveStruct = 0;
    pitch = blk->GetFloat(0x420f, (float*)&saveStruct);
    saveStruct = 0;
    fadeInMs = blk->GetRawDword(0x4210, (unsigned int*)&saveStruct);
    saveStruct = 0;
    fadeOutMs = blk->GetRawDword(0x4211, (unsigned int*)&saveStruct);
    saveStruct = 0;
    maxDistanceMult = blk->GetFloat(0x4212, (float*)&saveStruct);
    saveStruct = 0;
    coneInside = blk->GetFloat(0x4213, (float*)&saveStruct);
    saveStruct = 0;
    coneOutside = blk->GetFloat(0x4214, (float*)&saveStruct);
    saveStruct = 0;
    coneVolume = blk->GetFloat(0x4215, (float*)&saveStruct);
    saveStruct = 0;
    priority = blk->GetRawDword(0x4216, (unsigned int*)&saveStruct);
    saveStruct = 0;
    occludable = blk->GetRawDword(0x4217, (unsigned int*)&saveStruct) != 0;
    int g = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(field_B8, g);
    return ok;
}

