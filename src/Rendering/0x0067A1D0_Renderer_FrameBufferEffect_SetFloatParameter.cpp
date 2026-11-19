namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    int pad[7];
};
}

namespace Renderer {

class FBFloat32Resource {
public:
    void SetValue(float v);
    int unk0;
    int kind;
};

class FrameBufferEffect {
public:
    void* FindResource(void* name);
    static void __stdcall SetFloatParameter(FrameBufferEffect* effect, const wchar_t* name, float value);
private:
    char pad0[0x24];
};

}

// FUNCTION: 0x0067A1D0
void __stdcall Renderer::FrameBufferEffect::SetFloatParameter(FrameBufferEffect* effect, const wchar_t* name, float value)
{
    FBFloat32Resource* r;
    {
        std::wstring s(name);
        r = (FBFloat32Resource*)effect->FindResource(&s);
    }
    if (r != 0 && r->kind == 3) {
        r->SetValue(value);
    }
}
