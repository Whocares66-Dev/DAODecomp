// Candidate for 0x00404B10 EclipseGame::ProcessCommandLineOption. Check: python tools/daocheck.py <this file>
#include <windows.h>
#undef CreateDirectory

namespace std {
class wstring {
public:
    int pad0;
    union { wchar_t buf[8]; wchar_t* ptr; } bx;   // +0x4: inline buffer or pointer
    unsigned size;                                 // +0x14
    unsigned res;                                  // +0x18
    wstring();
    wstring(const char* s);
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    wstring& operator=(const wstring& o);
    wstring operator+(const wstring& right);
    void append(const wchar_t* s);
};
}

namespace ECBase {
class ECString {
public:
    unsigned char EqualsNoCase(const wchar_t* s);
    int Find(const wchar_t* s, int start);
};
}

class String {
public:
    int WideToLong();
};

namespace ECFileAccess {
class Aliases {
public:
    std::wstring* Find(const std::wstring& name);
    static Aliases* Get();
};
bool __cdecl CreateDirectory(void* path, bool recursive);
}

namespace Renderer {
void __cdecl SetFlag_0xC1E8B7(unsigned char value);
}

class OnlineFeatures {
public:
    void SetPrcRebootFlag(unsigned char connecting);
};

namespace Console {
class Console {
public:
    struct Vtbl {
        void* slots[10];
        void (__thiscall* vf28)(Console* self, bool b);
    };
    Vtbl* vftablePtr;
    static Console* Get();
};
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    struct Vtbl {
        void* slots[15];
        void (__thiscall* SetIgnoreVoicePosition)(FacialAnimationManager* self, unsigned char flag);
    };
    Vtbl* vftablePtr;
    static FacialAnimationManager* Get();
};
}

class Graphics {
public:
    struct Vtbl {
        void* slots[37];
        void (__thiscall* SetScreenshotSequence)(Graphics* self, std::wstring* path);
    };
    Vtbl* vftablePtr;
};

class CClientExoApp {
public:
    char pad0[0x204];
    int unk204;
};

extern CClientExoApp* g_clientExoApp;
extern Graphics* g_graphics;
extern unsigned char g_captureMovie;
extern float g_shadowRangeOverrideSq;

namespace SpeedTree {
extern float s_lodNearDistanceSq;
extern float s_lodFarDistanceSq;
}

class EclipseGame {
public:
    char pad0[0xd4];
    std::wstring strD4;                 // +0xd4
    std::wstring strF0;                 // +0xf0
    char pad1[0x144 - 0x10c];
    std::wstring str144;                // +0x144
    std::wstring str160;                // +0x160
    char pad2[0x199 - 0x17c];
    unsigned char f199;                 // +0x199
    char pad3[0x19c - 0x19a];
    int unk19C;                         // +0x19c
    char pad4[0x1e8 - 0x1a0];
    int f1E8;                           // +0x1e8
    char pad5[0x1f4 - 0x1ec];
    unsigned char field1F4;             // +0x1f4
    char pad6[0x209 - 0x1f5];
    unsigned char f209;                 // +0x209
    unsigned char f20a;                 // +0x20a
    char pad7[0x210 - 0x20b];
    int unk210;                         // +0x210
    int unk214;                         // +0x214
    char pad8[0x250 - 0x218];
    unsigned char f250;                 // +0x250
    unsigned char f251;                 // +0x251
    char pad9[0x254 - 0x252];
    float unk254;                       // +0x254
    unsigned char f258;                 // +0x258
    unsigned char f259;                 // +0x259
    char pad10[0x270 - 0x25a];
    unsigned char f270;                 // +0x270

    OnlineFeatures* GetOnlineFeatures();
    void ProcessCommandLineOption(ECBase::ECString* key, std::wstring* value, bool applyDirs);
};


// FUNCTION: 0x00404B10
void EclipseGame::ProcessCommandLineOption(ECBase::ECString* key, std::wstring* value, bool applyDirs)
{
    if (key->EqualsNoCase(L"cwd") == 1) {
        if (applyDirs) {
            const wchar_t* dir = value->res >= 8 ? value->bx.ptr : value->bx.buf;
            SetCurrentDirectoryW(dir);
        }
    } else if (key->EqualsNoCase(L"writedir") == 1) {
        if (applyDirs) strD4 = *value;
    } else if (key->EqualsNoCase(L"autologin") == 1) {
        strF0 = *value;
        f1E8 = 0;
    } else if (key->EqualsNoCase(L"width") == 1) {
        unk210 = ((String*)value)->WideToLong();
    } else if (key->EqualsNoCase(L"height") == 1) {
        unk214 = ((String*)value)->WideToLong();
    } else if (key->EqualsNoCase(L"singlecore") == 1) {
        field1F4 = 1;
    } else if (key->EqualsNoCase(L"autoload") == 1) {
        f1E8 = 0;
        g_clientExoApp->unk204 = 0;
        unk19C = 1;
    } else if (key->EqualsNoCase(L"prcreboot")) {
        if (g_clientExoApp != 0) {
            g_clientExoApp->unk204 = 0;
            unk19C = 3;
            GetOnlineFeatures()->SetPrcRebootFlag(1);
        }
    } else if (key->EqualsNoCase(L"capturemovie") == 1) {
        f259 = 1;
        std::wstring path;
        path = (*ECFileAccess::Aliases::Get()->Find(L"LOGS") + *value) + "\\";
        ECFileAccess::CreateDirectory(&path, true);
        Renderer::SetFlag_0xC1E8B7(1);
        g_graphics->vftablePtr->SetScreenshotSequence(g_graphics, &path);
        f250 = 1;
        Console::Console* con = Console::Console::Get();
        con->vftablePtr->vf28(con, true);
        unk254 = 30.0f;
        f20a = 1;
        FacialAnimation::FacialAnimationManager* fam = FacialAnimation::FacialAnimationManager::Get();
        fam->vftablePtr->SetIgnoreVoicePosition(fam, 1);
        f258 = 1;
        g_shadowRangeOverrideSq = 1500.0f;
        g_captureMovie = 1;
        SpeedTree::s_lodNearDistanceSq = 4.611686018427388e18f;
        SpeedTree::s_lodFarDistanceSq = 4.611686018427388e18f;
        f209 = 1;
    } else if (key->EqualsNoCase(L"greenscreen") == 1) {
        f199 = 1;
    } else if (key->EqualsNoCase(L"runcutscene") == 1) {
        std::wstring copy(*value);
        if (((ECBase::ECString*)&copy)->Find(L".cut", 0) == -1) {
            copy.append(L".cut");
        }
        str144 = copy;
        f251 = 1;
    } else if (key->EqualsNoCase(L"cutscenestage") == 1) {
        std::wstring copy(*value);
        str160 = copy;
    } else if (key->EqualsNoCase(L"enabledeveloperconsole") == 1) {
        f270 = 1;
    }
}
