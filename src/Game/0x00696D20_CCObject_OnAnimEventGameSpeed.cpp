// Candidate for 0x00696D20 CCObject::OnAnimEventGameSpeed.

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ScriptBackend {
public:
    float ForScript_StringToFloat();
};

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

class CClientExoApp {
public:
    int pad0[0x20];
    void SetTimeScale(float scale, float rampSeconds, unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    virtual void vf00();
    SmartData::Attribute field_0x4;
    unsigned char OnAnimEventGameSpeed(void* eventRecord);
};

// FUNCTION: 0x00696D20
unsigned char CCObject::OnAnimEventGameSpeed(void* eventRecord)
{
    static const float s_rampSeconds = 0.1f;
    std::wstring name(*(const wchar_t**)((char*)eventRecord + 0x1c));
    float scale = ((ScriptBackend*)&name)->ForScript_StringToFloat();
    if (scale > 0.0f) {
        unsigned int id = field_0x4.Get();
        g_clientExoApp->SetTimeScale(scale, s_rampSeconds, id);
    }
    return 1;
}
