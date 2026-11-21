

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
};
}

namespace ECBase { class ECString; }

namespace Renderer {
class FBFloat32Resource {
public:
    int unk0;
    int kind;
    void SetValue(float v);
};

class FrameBufferEffect {
public:
    void* FindResource(void* name);
};

class FrameBufferEffects {
public:
    FrameBufferEffect* Find(ECBase::ECString* name);
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPopFloat(float* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern Renderer::FrameBufferEffects* g_currentFrameBufferEffects;

class ScriptCommand {
public:
    int FB_SETEFFECTRESOURCE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651880
int ScriptCommand::FB_SETEFFECTRESOURCE(int, int)
{

    std::wstring name;
    std::wstring res;
    float value;
    if (!g_pVirtualMachine->StackPopString(&name)) return -639;
    if (!g_pVirtualMachine->StackPopString(&res)) return -639;
    if (!g_pVirtualMachine->StackPopFloat(&value)) return -639;
        if (g_currentFrameBufferEffects != 0) {
            Renderer::FrameBufferEffect* e = g_currentFrameBufferEffects->Find((ECBase::ECString*)&name);
            if (e == 0) return 0;
            {
                Renderer::FBFloat32Resource* r = (Renderer::FBFloat32Resource*)e->FindResource(&res);
                if (r != 0 && r->kind == 3)
                    r->SetValue(value);
            }
        }
    return 0;

}
