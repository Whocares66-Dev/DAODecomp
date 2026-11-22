#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    wstring(const char* text);
    wstring(const wchar_t* text);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int iterator; wchar_t buffer[8]; unsigned size, capacity;
    const wchar_t* c_str() const { return capacity >= 8 ? *(const wchar_t* const*)buffer : buffer; }
};
}

class PortraitRenderer {
public:
    void SavePortraitImage(wchar_t* path);
    void UpdateGraphicsObject();
};

class Owner {
public:
    char pad0[0x78c];
    PortraitRenderer* portrait;
};

namespace SmartData {
class Attribute {
public:
    Owner* Get();
};
}

namespace Renderer {
class Renderer {
public:
    void QueueScreenshot(void* param);
    void SaveQueuedScreenshots();
};
}

class Mid {
public:
    char pad0[0x84];
    Renderer::Renderer* renderer;
};

class Top {
public:
    char pad0[0x84];
    Mid* mid;
};

struct Vec4I {
    int x, y, z, w;
    Vec4I() : x(0),y(0),z(0),w(0) {}
};

namespace Renderer {
class ShaderParameter {
public:
    ShaderParameter(std::wstring n, int a7, int a8, Vec4I value, int a13, unsigned char a14, int a15);
    std::wstring name;
    int pad[(0x40 - 0x1c)/4];
};
}

class GraphicsDevice {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void Slot60();
};
extern GraphicsDevice* g_graphics;

class CCParty {
};

class SaveGame {
public:
    bool CreateCharacterFolder();
    char pad0[0x18];
    std::wstring characterFolderName;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    char pad0[0x14c];
    SaveGame* saveGame;
};
extern CClientExoApp* g_clientExoApp;

namespace ECFileAccess {
class Aliases {
public:
    static unsigned int Get();
    const std::wstring& Find(const std::wstring& name);
};
}

namespace ECBase {
class ECString {
public:
    static void Format(void* dest, unsigned short* format, ...);
};
}

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x5c];
    SmartData::Attribute attr5c;
    char pad1[0x140 - 0x5c - sizeof(SmartData::Attribute)];
    int field140;
    char pad2[0x30c - 0x144];
    Top* field30C;
    void UpdateCharacterPortrait();
};
}

static __forceinline const wchar_t* WCStr(const void* s)
{
    const std::wstring* p = (const std::wstring*)s;
    return p->capacity >= 8 ? *(wchar_t* const*)p->buffer : p->buffer;
}

static __forceinline const wchar_t* Folder(SaveGame* s) { return s->characterFolderName.capacity >= 8 ? *(const wchar_t**)s->characterFolderName.buffer : s->characterFolderName.buffer; }

// FUNCTION: 0x007B2AF0
void GUI::GUIPaperdoll::UpdateCharacterPortrait()
{
    SaveGame* saveGame = g_clientExoApp->saveGame;
    if (saveGame != 0) {
        saveGame->CreateCharacterFolder();
    }
    if (attr5c.Get() != 0) {
        if (attr5c.Get()->portrait != 0) {
            PortraitRenderer* p = attr5c.Get()->portrait;
            p->SavePortraitImage(0);
            attr5c.Get()->portrait->UpdateGraphicsObject();
        }
        std::wstring hero("hero");
        CClientExoApp* app = g_clientExoApp;
        if (app != 0 && app->GetParty() != 0 && app->saveGame != 0) {
            if (saveGame != 0) {
                hero = saveGame->characterFolderName;
            }
            std::wstring out;
            {
                
                ECBase::ECString::Format(&out, (unsigned short*)L"%ls%ls\\%ls.jpg",
                    WCStr(&((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Find(L"PLAYERS")),
                    Folder(app->saveGame), hero.c_str());
            }
            if (field140 == 1) {
                g_graphics->Slot60();
            }
            if (field30C != 0) {
                
                field30C->mid->renderer->QueueScreenshot(&Renderer::ShaderParameter(out, 4, 0, Vec4I(), 0, 1, -1));
                field30C->mid->renderer->SaveQueuedScreenshots();
            }
        }
    }
}
