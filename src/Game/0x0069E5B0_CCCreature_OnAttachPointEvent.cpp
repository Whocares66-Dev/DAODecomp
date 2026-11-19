// Candidate for 0x0069E5B0 CCCreature::OnAttachPointEvent.

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ScriptBackend {
public:
    float ForScript_StringToFloat();
};

class SyncAlign {
public:
    int partnerId;     // 0x00
    int pad[3];
    void AttachRecord(unsigned char flag);
    void SetRate(float rate);
};

class CCCreature {
public:
    char pad0[0x744];
    SyncAlign syncAlign;   // 0x744
    bool OnAttachPointEvent(void* event);
};

// FUNCTION: 0x0069E5B0
bool CCCreature::OnAttachPointEvent(void* event)
{
    static int s_syncAlignAttachPointEnabled;
    if (syncAlign.partnerId != -1 && s_syncAlignAttachPointEnabled != 0)
    {
        bool flag = *(int*)event == 0x25;
        const wchar_t* str = *(const wchar_t**)((char*)event + 0x1c);
        std::wstring s(str);
        float f = ((ScriptBackend*)&s)->ForScript_StringToFloat();
        float zero = 0.0f;
        if (f > zero)
        {
            syncAlign.AttachRecord(flag);
        }
        syncAlign.SetRate(f);
    }
    return true;
}
