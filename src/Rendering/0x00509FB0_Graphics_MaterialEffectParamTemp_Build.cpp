namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Math {
struct Vector4f { float v[4]; };
}

namespace Renderer {
void* __cdecl FindFrameBufferEffect(void* name);
void __cdecl ProcessFBEffectRequests();
void __cdecl QueueFBEffectRequest(void* owner, void* file, void* effect);
class FrameBufferEffect {
public:
    void* FindResource(void* name);
    void SetEnabled(bool enabled);
};
}

namespace Graphics {
class MaterialArtParameter {
public:
    void SetName(void* name);
};

class MaterialArtEffectTexture {
public:
    int pad4[(0x6c - 4) / 4];
    MaterialArtEffectTexture();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(unsigned short v);
    virtual void vf10(void* name);
    void SetEffectSource(const void* effectName, const void* resourceName);
};

class ShaderParamValue {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(void* v);
};

template<class T> class TemplateShaderParamRef {
public:
    static void* Create(const void* name);
};

class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    int unk4;
};

class MaterialEffectParamTemp : public MaterialBuilderTemp {
public:
    MaterialEffectParamTemp();
    virtual void vf10();
    virtual ~MaterialEffectParamTemp();
    virtual void Build();
    virtual void ReadAttributes();
    void vf0C();
    std::wstring unk08;
    std::wstring unk24;
    std::wstring unk40;
    std::wstring effectID;
    std::wstring unk78;
    unsigned short unk94;
    unsigned short pad96;
    std::wstring unk98;
    int unkB4;
    int unkB8;
    int unkBC;
};
}

// FUNCTION: 0x00509FB0
void Graphics::MaterialEffectParamTemp::Build()
{
    Renderer::FrameBufferEffect* fb = (Renderer::FrameBufferEffect*)Renderer::FindFrameBufferEffect(&effectID);
    if (fb == 0) {
        Renderer::QueueFBEffectRequest(0, &unk40, &effectID);
        Renderer::ProcessFBEffectRequests();
        fb = (Renderer::FrameBufferEffect*)Renderer::FindFrameBufferEffect(&effectID);
    }
    void* res = fb->FindResource(&unk78);
    fb->SetEnabled(true);
    if (res != 0) {
        switch (*((int*)res + 1)) {
        case 0:
        case 1: {
            MaterialArtEffectTexture* tex = new MaterialArtEffectTexture();
            unkBC = (int)tex;
            tex->vf10(&unk98);
            ((MaterialArtEffectTexture*)unkBC)->vf0C(unk94);
            ((Graphics::MaterialArtParameter*)unkBC)->SetName(&unk24);
            ((MaterialArtEffectTexture*)unkBC)->SetEffectSource(&effectID, &unk78);
            goto done;
        }
        default:
            unkB4 = 0;
            return;
        case 3: {
            ShaderParamValue* sp = (ShaderParamValue*)TemplateShaderParamRef<float>::Create(&unk24);
            unkB4 = (int)sp;
            sp->vf2C(res);
            break;
        }
        case 4: {
            ShaderParamValue* sp = (ShaderParamValue*)TemplateShaderParamRef<Math::Vector4f>::Create(&unk24);
            unkB4 = (int)sp;
            sp->vf2C((char*)res + 0x2c);
            break;
        }
        }
    }
done:
    if (unkB4 != 0) {
        *(int*)(unkB4 + 0x20) = unkB8;
    }
}
