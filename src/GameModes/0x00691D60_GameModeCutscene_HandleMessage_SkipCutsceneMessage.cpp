// Candidate for 0x00691D60 GameModeCutscene::HandleMessage_SkipCutsceneMessage.

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(unsigned int a, unsigned int b, void* str, int c);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    ScriptBackend* GetOnlineFeatures();
};

namespace ECBase {
class ECString {
public:
    static void Format(void* dest, unsigned short* format, ...);
};
}

class CutscenePlayer {
public:
    char pad0[0x10];
    float progress;
    char pad1[0x1b4 - 0x14];
    bool skipFlag1b4;
    bool SeekToNextSkipMarker();
    void Skip();
};

class GameModeCutscene {
public:
    char pad0[0xcd];
    bool skipTelemetrySent;
    char pad1[2];
    CutscenePlayer* player;
    bool HandleMessage_SkipCutsceneMessage(void* m);
};

// FUNCTION: 0x00691D60
bool GameModeCutscene::HandleMessage_SkipCutsceneMessage(void* m)
{
    if (player != 0) {
        if (!skipTelemetrySent) {
            std::wstring text;
            float v = player->progress;
            ECBase::ECString::Format(&text, (unsigned short*)L"%f", (double)v);
            EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45, 0x4d54494d, &text, 0);
            skipTelemetrySent = true;
        }
        bool found = player->SeekToNextSkipMarker();
        if (!found) {
            player->skipFlag1b4 = true;
            player->Skip();
        }
    }
    return true;
}
