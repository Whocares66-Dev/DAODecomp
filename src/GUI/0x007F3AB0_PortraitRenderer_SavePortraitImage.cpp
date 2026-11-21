// Candidate for 0x007F3AB0 PortraitRenderer::SavePortraitImage.

namespace std {
class wstring {
public:
    wstring(const char* text);
    wstring(const wchar_t* text);
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    void append(const wstring& right);
    const wchar_t* c_str() const {
        return ((const unsigned int*)this)[6] >= 8 ? *(const wchar_t* const*)((const char*)this+4) : (const wchar_t*)((const char*)this+4);
    }
    int allocator;
    char storage[16];
    unsigned length;
    unsigned capacity;
};
}


namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const char* text) : std::wstring(text) {}
    ECString(const wchar_t* text) : std::wstring(text) {}
    ECString() {}
    void Assign(const wchar_t* text);
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

namespace ECFileAccess {
class Aliases {
public:
    static unsigned int Get();
    const void* Find(const std::wstring& name);
};
}

struct Rect4 {
    int left, top, right, bottom;
    Rect4(int l=0, int t=0, int r=0, int b=0) : left(l), top(t), right(r), bottom(b) {}
};

namespace Renderer {
class ShaderParameter {
public:
    ShaderParameter(std::wstring n, int a7, int a8, Rect4 rect, int a13, unsigned char a14, int a15);
    std::wstring name;
    char pad[0x24];
};

class Renderer {
public:
    void QueueScreenshot(const ShaderParameter& param);
};
}

class SaveGame {
public:
    char pad0[0x18];
    ECBase::ECString characterFolderName;
    const wchar_t* CharacterFolder() const {
        return characterFolderName.capacity >= 8 ? *(const wchar_t* const*)characterFolderName.storage : (const wchar_t*)characterFolderName.storage;
    }
};

class CCParty;

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    CCParty* GetParty();
};

class CCCreature {
public:
    ~CCCreature();
    char pad[0xD20];
};

extern CClientExoApp* g_clientExoApp;

class PortraitRenderer {
public:
    char pad0[0x1c];
    Renderer::Renderer* unk1C;
    char pad1[0xd40 - 0x20];
    CCCreature* sourceCreature;
    void SavePortraitImage(const wchar_t* name);
};

__forceinline void* operator new(unsigned int, void* p) { __assume(p != 0); return p; }

// FUNCTION: 0x007F3AB0
void PortraitRenderer::SavePortraitImage(const wchar_t* name)
{
    ECBase::ECString path("hero");
    CClientExoApp* const app = g_clientExoApp;
    if (app != 0 && app->GetParty() != 0 && 0 != app->saveGame) {
        if (name != 0) {
            path.Assign(name);
        } else {
            path = g_clientExoApp->saveGame->characterFolderName;
            ECBase::ECString suffix("_portrait.png");
            path.append(suffix);
        }
        if (unk1C != 0 && sourceCreature != 0) {
            ECBase::ECString result;
            {

                ECBase::ECString::Format(&result, (unsigned short*)L"%ls%ls\\%ls",
                    ((const std::wstring*)((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Find(ECBase::ECString(L"PLAYERS")))->c_str(), app->saveGame->CharacterFolder(), path.c_str());
            }
            unk1C->QueueScreenshot(Renderer::ShaderParameter(result, 3, 0, Rect4(), 0, 1, -1));
        }
    }
}


