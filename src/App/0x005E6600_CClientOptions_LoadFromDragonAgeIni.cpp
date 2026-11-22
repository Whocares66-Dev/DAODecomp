#include "ListWithDefault.h"

class IniFile {
public:
    IniFile();
    __forceinline ~IniFile() { Clear(); }
    void Clear();

    std::wstring path;
    ListWithDefault list;
};

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void Set(T value);
    T Get() const;

    int unk4[2];
    T value;
};
}

class DebugOptions {
public:
    void LoadFromDragonAgeIni();
    char pad0[0x78];
    SmartData::Attribute<bool> unk78;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x251];
    bool unk251;
};

namespace Renderer { void SetMultisampleRequest(int level); }
extern bool g_useVSync;

class CClientOptions {
public:
    bool LoadGroupFromIni(unsigned int group, IniFile* ini);
    bool ApplyIniVersionDefaults();
    void LoadFromDragonAgeIni();

    char pad0[0x450];
    SmartData::Attribute<bool> useVSync;
    char pad460[0x4D0 - 0x460];
    SmartData::Attribute<int> multisample;
    char pad4E0[0x57C - 0x4E0];
    DebugOptions debugOptions;
    char pad604[0x93C - 0x57C - sizeof(DebugOptions)];
    bool unk93C;
};

// The verified list and string declarations represent their buffers as words.
#pragma strict_gs_check(on)
// FUNCTION: 0x005E6600
void CClientOptions::LoadFromDragonAgeIni()
{
    IniFile ini;
    unk93C = false;
    for (int group = 0; group < 6; ++group) {
        bool loaded = LoadGroupFromIni(group, &ini);
        if (group == 4) {
            unk93C = loaded;
        }
    }
    debugOptions.LoadFromDragonAgeIni();
    ApplyIniVersionDefaults();
    const int& level = multisample.Get();
    Renderer::SetMultisampleRequest(level);
    const bool& vsync = useVSync.Get();
    g_useVSync = vsync;
    if (EclipseGame::Get()->unk251) {
        debugOptions.unk78.Set(true);
    }
}

