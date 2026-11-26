#include "ListWithDefault.h"
#include "SmartData/Attribute.h"

class IniFile {
public:
    IniFile();
    __forceinline ~IniFile() { Clear(); }
    void Clear();

    ECBase::ECString path;
    ListWithDefault list;
};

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

