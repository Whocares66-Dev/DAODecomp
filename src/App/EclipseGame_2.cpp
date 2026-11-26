#include "EclipseGame.h"
#include "Input.h"
#include "Input/DeviceStates.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "ECBase/ECString.h"
#include "ECFileAccess/FileAccess.h"

extern EclipseGame* g_eclipseGame;

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual bool unk10();
};

extern GraphicsDevice* g_graphics;

namespace FacialAnimation {
class FacialAnimationManager {
public:
    static FacialAnimationManager* Get();
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual bool unkC();
};
}

class EngineServices {
public:
    bool GetByte_0xE4();
    static EngineServices* Get();
};

// Declare the file interface locally: its shared header defines a std::wstring stand-in.


// Inline adapters preserve the temporary addresses used by the original callers.
class CommandString : public ECBase::ECString {
public:
    __forceinline CommandString() {}
    __forceinline CommandString(const wchar_t* s) : ECBase::ECString(s) {}
    __forceinline CommandString(const char* s) : ECBase::ECString(s) {}
    __forceinline CommandString& operator=(const ECBase::ECString& s) { ECBase::ECString::operator=(s); return *this; }
};

extern ECBase::ECString g_emptyString;
extern unsigned DAT_00AF0444;
extern unsigned DAT_00AF0458;



#define TRIM(s) (s).Trim(L"\n\r \t=")

#pragma inline_depth(0)

// From src/App/0x00401FA0_EclipseGame_ShutdownStart.cpp
// FUNCTION: 0x00401FA0
bool EclipseGame::ShutdownStart()
{
    return g_graphics->unk10();
}

// From src/App/0x00402000_EclipseGame_ShutdownFacialAnimation.cpp
// FUNCTION: 0x00402000
bool EclipseGame::ShutdownFacialAnimation()
{
    return FacialAnimation::FacialAnimationManager::Get()->unkC();
}

// From src/App/0x004028A0_EclipseGame_IsInputSuspended.cpp
// FUNCTION: 0x004028A0
bool EclipseGame::IsInputSuspended()
{
    if (EngineServices::Get() != 0) {
        return EngineServices::Get()->GetByte_0xE4();
    }
    return false;
}

// From src/App/0x00402E10_EclipseGame_InitializeInput.cpp
// FUNCTION: 0x00402E10
bool EclipseGame::InitializeInput()
{
    Input::DeviceStates::Get();
    return true;
}

// From src/App/0x00405A40_EclipseGame_ProcessCommandIni.cpp
// FUNCTION: 0x00405A40
void EclipseGame::ProcessCommandIni()
{
    ECFileAccess::FileAccess* f = new ECFileAccess::FileAccess((void*)&CommandString(L".\\command.ini"), DAT_00AF0444, DAT_00AF0458, 2);
    ECBase::ECString text;
    CommandString key;
    ECBase::ECString value;
    unsigned nl = 0;
    unsigned pos = 0;
    if (f) {
        char* buf = (char*)::operator new(f->Size() + 1);
        if (buf) {
            unsigned n = f->Read(buf, 1, f->Size());
            if (n > 0) {
                text = CommandString(buf);
                while (pos < n) {
                    if (nl > n) break;
                    nl = text.find(10, pos);
                    if (nl <= n) {
                        unsigned eq = (unsigned)text.find_first_of(L" =", pos);
                        if (eq < nl) {
                            key = TRIM(text.CheckedSubstring(pos, eq - pos));
                            value = TRIM(text.CheckedSubstring(eq + 1, nl - eq));
                        } else {
                            key = TRIM(text.CheckedSubstring(pos, nl - pos));
                            value = g_emptyString;
                        }
                        ProcessCommandLineOption(&key, &value, false);
                        pos = nl + 1;
                    }
                }
            }
            ::operator delete(buf);
        }
        delete f;
    }
}

// From src/App/0x0040DF70_EclipseGame_Create.cpp
// FUNCTION: 0x0040DF70
void* EclipseGame::Create(void* platform)
{
    EclipseGame* p = new EclipseGame((Eclipse::PlatformWin32 *)(platform));
    g_eclipseGame = p;
    return p;
}
