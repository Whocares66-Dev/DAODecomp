class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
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
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void RequestAILevelUpdate(bool current);
};
class CCCreature { public: char pad0[0x120]; float position; };
#include "ResourceHandle.h"
// Candidate for 0x006880E0 CCArea::SetCurrent.

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T>
class ECDynArray {
public:
    T* first;
    T* last;
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    static T s_default;
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    T* Ptr(unsigned int i) {
        if (i < size()) return &(*this)[i];
        return &s_default;
    }
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer : public ResourceHandle {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

class Stub {
public:
    void* GetAddress_0xC();
    float GetFloat_0xC();
};

__declspec(noinline) float Stub::GetFloat_0xC() { return *(float*)((char*)this + 0xC); }

class SoundManager {
public:
    static SoundManager* Get();
    void SetReverbPresets(void* names);
};

class CCParty {
public:
    char pad0[0x4ab];
    unsigned char inventoryFullTelemetrySent;
    void UpdatePortraitsForArea();
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCObject* GetObjectById(unsigned int id);
    CCCreature* GetControlledCreature();
};

class ExploredAreaMap {
public:
    void MakeCurrent();
    void MarkPosition(const float* position);
};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<int> Load(void* name, int flags, unsigned char allowAsync);
};
int GetTextureWidth(void* name);
int GetTextureHeight(void* name);
}

class CCArea {
public:
    char pad0[0x334];
    unsigned char isCurrent;
    char pad1[0x414 - 0x335];
    int reverbPresets[4];
    char pad2[0x4d0 - 0x424];
    Stub minimapAttribute;
    char pad3[0x4f8 - 0x4d1];
    ExploredAreaMap* exploredAreaMap;
    char pad4[0x54c - 0x4fc];
    Stub minimapWidth;
    char pad5[0x55c - 0x54d];
    Stub minimapHeight;
    char pad6[0x56c - 0x55d];
    ResourceHandle field56c;
    char pad7[0x578 - 0x574];
    float mapPixelsX;
    float mapPixelsY;
    char pad8[0x694 - 0x580];
    ECBase::ECDynArray<unsigned int> objectIds;

    void SetCurrent(bool current);
    void ApplyReverbPreset(float fadeTime);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x006880E0
void CCArea::SetCurrent(bool current)
{
    if (current) {
        if (isCurrent != current) {
            CCParty* party = g_clientExoApp->GetParty();
            if (party != 0) {
                party->inventoryFullTelemetrySent = 0;
            }
        }
    }
    isCurrent = current;
    for (unsigned int i = 0; i < objectIds.size(); ++i) {
        CCObject* obj = g_clientExoApp->GetObjectById(*objectIds.Ptr(i));
        if (obj != 0) {
            obj->RequestAILevelUpdate(current);
        }
    }
    if (current) {
        if (exploredAreaMap != 0) {
            exploredAreaMap->MakeCurrent();
            char* c = (char*)g_clientExoApp->GetControlledCreature();
            if (c != 0) {
                exploredAreaMap->MarkPosition((const float*)(c + 0x120));
            }
        }
        SoundManager::Get()->SetReverbPresets(reverbPresets);
        ApplyReverbPreset(0.0f);
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            party->UpdatePortraitsForArea();
        }
        int height;
        void* name = minimapAttribute.GetAddress_0xC();
        {
            field56c = TexManager::TextureManager::Get()->Load(name, 1, 0);
        }
        int width = TexManager::GetTextureWidth(name);
        height = TexManager::GetTextureHeight(name);
        mapPixelsX = minimapWidth.GetFloat_0xC() * (float)width;
        mapPixelsY = minimapHeight.GetFloat_0xC() * (float)height;
        return;
    }
    ((General::SafePointer*)&field56c)->Assign(0);
}
