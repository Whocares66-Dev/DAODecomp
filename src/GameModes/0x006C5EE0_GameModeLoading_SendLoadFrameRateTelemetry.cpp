#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

namespace ECBase {
namespace ECString {
void Format(void* dest, const wchar_t* fmt, ...);
}
}

class OnlineFeatures;

DWORD __stdcall FUN_0041E870();

class EclipseGame;

namespace Stub {
class EclipseGameThunk {
public:
    static EclipseGame* Get();
};
}

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(unsigned a, unsigned b, std::wstring* msg, int c);
};

class EclipseGame {
public:
    char pad0[0x25c];
    int field25c;
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class GameModeLoading {
public:
    char pad0[0x150];
    int field150;
    void SendLoadFrameRateTelemetry();
};

// FUNCTION: 0x006C5EE0
void GameModeLoading::SendLoadFrameRateTelemetry()
{
    EclipseGame* g = EclipseGame::Get();
    int frames = g->field25c;
    g->field25c = 0;
    DWORD elapsed = FUN_0041E870() - field150;
    float rate = (float)frames / ((float)elapsed / 1000.0);
    if (Stub::EclipseGameThunk::Get() != 0) {
        std::wstring telemetry;
        ECBase::ECString::Format(&telemetry, L"%f", (double)rate);
        ((ScriptBackend*)Stub::EclipseGameThunk::Get()->GetOnlineFeatures())->ForScript_SendOnlineTelemetry(0x47414d45, 0x48464d52, &telemetry, 0);
    }
}
