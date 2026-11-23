// Candidate for 0x00404B10 EclipseGame::ProcessCommandLineOption.
#define _interlockedbittestandset _windows_interlockedbittestandset
#define _interlockedbittestandreset _windows_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef CreateDirectory

using ECBase::ECString;
__forceinline unsigned char CommandOptionEqual(ECString* key, const wchar_t* text) {
    bool equal = key->EqualsNoCase(text);
    return reinterpret_cast<unsigned char&>(equal);
}

// Out-of-line game string operations not yet declared in ECString.h.
struct StringOperations {
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString&);
    ECString* FUN_004C36C0(const wchar_t*);
    ECString* FUN_004C2480(const wchar_t*);
    ECString* FUN_004C4140(const char*);
    ECString FUN_004C3360(const ECString&) const;
};
inline void Assign(ECBase::ECString* to, const ECBase::ECString& from) { reinterpret_cast<StringOperations*>(to)->FUN_004C2AB0(from); }
inline ECString Concat(const ECString* left, const ECString& right) { return reinterpret_cast<const StringOperations*>(left)->FUN_004C3360(right); }

// Own the temporary initialized by either of the game's literal constructors.
struct LiteralString {
    unsigned data[sizeof(ECString) / sizeof(unsigned)];
    LiteralString(const char* s) { reinterpret_cast<StringOperations*>(data)->FUN_004C4140(s); }
    LiteralString(const wchar_t* s) { reinterpret_cast<StringOperations*>(data)->FUN_004C2480(s); }
    ECString& get() { return *reinterpret_cast<ECString*>(data); }
    ~LiteralString() { get().~ECString(); }
};

class String { public: int WideToLong(); };
namespace ECFileAccess {
class Aliases {
public:
    ECString* Find(const ECString& name);
    static Aliases* Get();
};
bool __cdecl CreateDirectory(void* path, bool recursive);
}
namespace Renderer { void __cdecl SetFlag_0xC1E8B7(unsigned char value); }
class OnlineFeatures { public: void SetPrcRebootFlag(unsigned char connecting); };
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
struct GraphicsScreenshotVTable {
    void* slots[37];
    void (__thiscall* SetScreenshotSequence)(Graphics* self, ECBase::ECString* path);
};
class CClientExoApp { public: char pad0[0x204]; int unk204; };
extern CClientExoApp* g_clientExoApp;
extern Graphics* g_graphics;
extern unsigned char g_captureMovie;
extern float g_shadowRangeOverrideSq;
namespace SpeedTree { extern float s_lodNearDistanceSq, s_lodFarDistanceSq; }

class EclipseGame {
public:
    char pad0[0xd4];
    ECBase::ECString strD4;
    ECBase::ECString strF0;
    char pad1[0x144 - 0x10c];
    ECBase::ECString str144;
    ECBase::ECString str160;
    char pad2[0x199 - 0x17c];
    unsigned char f199;
    char pad3[0x19c - 0x19a];
    int unk19C;
    char pad4[0x1e8 - 0x1a0];
    int f1E8;
    char pad5[0x1f4 - 0x1ec];
    unsigned char field1F4;
    char pad6[0x209 - 0x1f5];
    unsigned char f209;
    unsigned char f20a;
    char pad7[0x210 - 0x20b];
    int unk210;
    int unk214;
    char pad8[0x250 - 0x218];
    unsigned char f250;
    unsigned char f251;
    char pad9[0x254 - 0x252];
    float unk254;
    unsigned char f258;
    unsigned char f259;
    char pad10[0x270 - 0x25a];
    unsigned char f270;
    OnlineFeatures* GetOnlineFeatures();
    void ProcessCommandLineOption(ECString* key, ECBase::ECString* value, bool applyDirs);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x00404B10
void EclipseGame::ProcessCommandLineOption(ECString* key, ECBase::ECString* value, bool applyDirs)
{
    if (CommandOptionEqual(key, L"cwd") == 1) {
        if (applyDirs) SetCurrentDirectoryW(value->c_str());
    } else if (CommandOptionEqual(key, L"writedir") == 1) {
        if (applyDirs) Assign(&strD4, *value);
    } else if (CommandOptionEqual(key, L"autologin") == 1) {
        Assign(&strF0, *value);
        f1E8 = 0;
    } else if (CommandOptionEqual(key, L"width") == 1) {
        unk210 = ((String*)value)->WideToLong();
    } else if (CommandOptionEqual(key, L"height") == 1) {
        unk214 = ((String*)value)->WideToLong();
    } else if (CommandOptionEqual(key, L"singlecore") == 1) {
        field1F4 = 1;
    } else if (CommandOptionEqual(key, L"autoload") == 1) {
        f1E8 = 0;
        g_clientExoApp->unk204 = 0;
        unk19C = 1;
    } else if (key->EqualsNoCase(L"prcreboot")) {
        if (g_clientExoApp != 0) {
            g_clientExoApp->unk204 = 0;
            unk19C = 3;
            GetOnlineFeatures()->SetPrcRebootFlag(1);
        }
    } else if (CommandOptionEqual(key, L"capturemovie") == 1) {
        f259 = 1;
        ECString path;
        reinterpret_cast<StringOperations*>(&path)->FUN_004C2AB0(
            reinterpret_cast<StringOperations*>(&reinterpret_cast<StringOperations*>(
                ECFileAccess::Aliases::Get()->Find(LiteralString(L"LOGS").get()))->FUN_004C3360(*static_cast<ECString*>(value)))->FUN_004C3360(LiteralString("\\").get()));
        ECFileAccess::CreateDirectory(&path, true);
        Renderer::SetFlag_0xC1E8B7(1);
        ((GraphicsScreenshotVTable*)g_graphics->unk0)->SetScreenshotSequence(g_graphics, &path);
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
    } else if (CommandOptionEqual(key, L"greenscreen") == 1) {
        f199 = 1;
    } else if (CommandOptionEqual(key, L"runcutscene") == 1) {
        ECString copy(*static_cast<ECString*>(value));
        if (copy.Find(L".cut", 0) == -1) reinterpret_cast<StringOperations*>(&copy)->FUN_004C36C0(L".cut");
        Assign(&str144, copy);
        f251 = 1;
    } else if (CommandOptionEqual(key, L"cutscenestage") == 1) {
        ECString copy(*static_cast<ECString*>(value));
        Assign(&str160, copy);
    } else if (CommandOptionEqual(key, L"enabledeveloperconsole") == 1) {
        f270 = 1;
    }
}
