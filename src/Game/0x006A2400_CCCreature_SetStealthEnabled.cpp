// Candidate for 0x006A2400 CCCreature::SetStealthEnabled.

namespace std {
class wstring {
public:
    int pad[3];
    wchar_t buf[8];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SoundEventInstance {
public:
    void SetVolume(float db);
};

class SoundManager {
public:
    static void* Get();
};

class CClientExoApp {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(unsigned int a, unsigned int b, std::wstring* c, int d);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    void* GetOnlineFeatures();
};

class Stub {
public:
    int pad[4];
    unsigned char GetByte_0xC();
};

class CCCreature {
public:
    char pad0[0x4F8];
    Stub isInParty;               // 0x4F8 (0x10 bytes)
    char pad1[0x7F0 - 0x508];
    int stealthMode;              // 0x7F0
    int pad2;
    unsigned char handItemStealthDirty; // 0x7F8
    char pad3[0x948 - 0x7F9];
    SoundEventInstance* field_0x948;
    SoundEventInstance* field_0x94C;
    char pad5[0x95C - 0x950];
    SoundEventInstance* field_0x95C;
    SoundEventInstance* field_0x960;
    char pad4[0xD00 - 0x964];
    float timeSinceFullUpdate;    // 0xD00

    void SetStealthEnabled(int enabled);
};

// FUNCTION: 0x006A2400
void CCCreature::SetStealthEnabled(int enabled)
{
    if (enabled == stealthMode)
    {
        if (g_clientExoApp->GetGameMode() != 9)
            return;
    }
    float volume = 0.0f;
    stealthMode = enabled;
    if (enabled != 0)
    {
        timeSinceFullUpdate = -1.0f;
        volume = *(float*)((char*)SoundManager::Get() + 0x28);
        if (g_clientExoApp->GetGameMode() != 9)
        {
            if (isInParty.GetByte_0xC() != 0)
            {
                if (EclipseGame::Get() != 0)
                {
                    std::wstring s(L"1");
                    ((ScriptBackend*)EclipseGame::Get()->GetOnlineFeatures())->ForScript_SendOnlineTelemetry(0x47414d45, 0x47535448, &s, 0);
                }
            }
        }
    }
    field_0x948->SetVolume(volume);
    field_0x94C->SetVolume(volume);
    field_0x95C->SetVolume(volume);
    field_0x960->SetVolume(volume);
    handItemStealthDirty = 1;
}
