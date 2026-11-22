#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "EC/ITimer.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> class list {
public:
    int pad[4];
    ~list() throw();
};
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {

}



class Stub {
public:
    static bool ReturnFalse();
    unsigned char GetByte_0xC();
};

class EngineServices {
public:
    static void* Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(void* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

namespace Console {
const wchar_t* __cdecl ExecuteFile(const wchar_t* args);
}

class CClientExoApp {
public:
    bool Initialize();
    void PlayStartupMoviesOrReturnToStartMenu();
};

class CClientOptions {
public:
    char pad0[0x1000];
};

extern CClientOptions* g_ClientOptions;
extern CClientExoApp* g_clientExoApp;
extern unsigned char DAT_00C1D078;

class EclipseGame {
public:
    char pad0[0xb4];
    EC::ITimer* timerB4;
    EC::ITimer* timerB8;
    char pad1[0x208 - 0xbc];
    unsigned char f208;
    unsigned char f209;
    unsigned char f20a;
    char pad2[0x1000];
    bool InitializeGame();
};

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
