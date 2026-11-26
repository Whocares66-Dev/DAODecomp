#include "Eclipse/PlatformWin32.h"
#include "EclipseGame.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "EC/ITimer.h"  // verified class header (tools/adopt.py)
#include <list>
#include <string>
#include <vector>
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "Stub.h"

extern EclipseGame* g_eclipseGame;

namespace Graphics { class ISceneInstance; }

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual bool unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20(int flag);
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38(Graphics::ISceneInstance* scene);
};

extern GraphicsDevice* g_graphics;

namespace Multithreading {

}




namespace EngineServices {
void* Get();
void* GetLog();
}

namespace ECLog {
void Log(void* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
}

namespace Console {
const wchar_t* __cdecl ExecuteFile(const wchar_t* args);
}



extern CClientOptions* g_ClientOptions;
extern CClientExoApp* g_clientExoApp;
extern unsigned char DAT_00C1D078;

// From src/App/0x00402010_EclipseGame_ShutdownGraphics.cpp
// FUNCTION: 0x00402010
bool EclipseGame::ShutdownGraphics()
{
    g_graphics->unk38(mainScene);
    mainScene = 0;
    g_graphics->unk20(0);
    bool a = g_graphics->unkC();
    bool b = platform->DestroyMainWindow();
    bool r = a & b;
    return r;
}

// From src/App/0x00404350_EclipseGame_InitializeGame.cpp
// FUNCTION: 0x00404350
bool EclipseGame::InitializeGame()
{
    timerB4 = new EC::ITimer();
    reinterpret_cast<double (__thiscall *)(EC::ITimer*, float)>((*reinterpret_cast<void***>(timerB4))[1])(timerB4, 0.0f);
    timerB8 = new EC::ITimer();
    reinterpret_cast<double (__thiscall *)(EC::ITimer*, float)>((*reinterpret_cast<void***>(timerB8))[1])(timerB8, 0.0f);
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x58f, 0x16, L"Initialize - ClientApp Start Services");
        }
    }
    if (!g_clientExoApp->Initialize()) {
        return false;
    }
    CClientOptions* opts = g_ClientOptions;
    f208 = ((Stub*)((char*)opts + 0x694))->GetByte_0xC();
    if (f20a == 0) {
        f20a = ((Stub*)((char*)opts + 0x6a4))->GetByte_0xC();
    }
    if (f209 == 0) {
        f209 = ((Stub*)((char*)opts + 0x530))->GetByte_0xC();
    }
    if (((Stub*)((char*)opts + 0x604))->GetByte_0xC() != 0) {
        ((char*)EngineServices::GetLog())[0x87a] = 1;
    }
    DAT_00C1D078 = 0;
    Console::ExecuteFile(L"Startup");
    g_clientExoApp->PlayStartupMoviesOrReturnToStartMenu();
    return true;
}

// From src/App/0x00407E00_EclipseGame_Destroy.cpp
// FUNCTION: 0x00407E00
void __cdecl EclipseGame::Destroy(void)
{
    if (g_eclipseGame != 0) {
        delete g_eclipseGame;
        g_eclipseGame = 0;
    }
}
