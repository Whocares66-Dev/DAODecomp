// Candidate for 0x00694390 GameMode::SendTimeInModesTelemetry.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char pad[28];
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(unsigned int a, unsigned int b, void* c, int d);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    ScriptBackend* GetOnlineFeatures();
};

extern unsigned int DAT_00C35144;
extern unsigned int DAT_00C35150;
extern unsigned int DAT_00C35154;
extern unsigned int DAT_00C3516C;
extern unsigned int DAT_00C35170;

class GameMode {
public:
    static unsigned int s_timeInModes;
    static void SendTimeInModesTelemetry();
    static void ResetTimeInModes();
};

// FUNCTION: 0x00694390
void GameMode::SendTimeInModesTelemetry()
{
    std::wstring s;
    ECBase::ECString::Format(&s, (unsigned short*)L"Explore_%u", GameMode::s_timeInModes / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, (unsigned short*)L"Combat_%u", DAT_00C35144 / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, (unsigned short*)L"Dialog_%u", DAT_00C35150 / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, (unsigned short*)L"Cutscene_%u", DAT_00C35154 / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, (unsigned short*)L"Chargen_%u", DAT_00C3516C / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, (unsigned short*)L"PartyPick_%u", DAT_00C35170 / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    GameMode::ResetTimeInModes();
}
