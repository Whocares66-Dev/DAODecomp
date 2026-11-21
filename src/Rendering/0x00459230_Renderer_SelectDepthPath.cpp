#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class Stub {
public:
    char GetByte_0xC();
};

class CClientOptions {
public:
    char pad0[0x510];
    Stub optStub;
};

extern CClientOptions* g_ClientOptions;
extern int g_multisampleRequest;

namespace Graphics { struct Caps { int pad0[5]; unsigned char flag14; }; }
namespace D3DDriver {
class D3DGraphicsDriver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4();
    virtual Graphics::Caps* vfA8();
};

class D3DGraphicsDriverManager {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual D3DGraphicsDriver* GetDriver();
    static D3DGraphicsDriverManager* Get();
};
}

namespace Renderer {
    class FrameBufferEffect {
    public:
        void SetEnabled(bool enabled);
    };

    FrameBufferEffect* FindFrameBufferEffect(const std::wstring& name);
    void QueueFBEffectRequest(FrameBufferEffect* owner, const std::wstring& file, const std::wstring& effect);
    void ProcessFBEffectRequests();
    void SetDepthPassColorWrite(unsigned char enable);
    void SelectDepthPath();
}

// FUNCTION: 0x00459230
void Renderer::SelectDepthPath()
{
    Renderer::FrameBufferEffect* fx;
    { std::wstring name(L"da_depth"); fx = FindFrameBufferEffect(name); }
    if (fx == 0) {
        {
            std::wstring a(L"da_depth");
            std::wstring b(L"da_depth");
            QueueFBEffectRequest(fx, b, a);
        }
        ProcessFBEffectRequests();
        { std::wstring name(L"da_depth"); fx = FindFrameBufferEffect(name); }
        if (fx == 0) {
            return;
        }
    }
    D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
    D3DDriver::D3DGraphicsDriver* dev = m->GetDriver();
    Graphics::Caps* r = dev->vfA8();
    bool cond = (g_ClientOptions != 0) && g_ClientOptions->optStub.GetByte_0xC();
    if (((unsigned)g_multisampleRequest > 0u || cond || r->flag14 != 0) == true) {
        SetDepthPassColorWrite(1);
        fx->SetEnabled(false);
    } else {
        SetDepthPassColorWrite(0);
        fx->SetEnabled(true);
    }
}


