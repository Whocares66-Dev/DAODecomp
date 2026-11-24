#include "Math/Vector4f.h"
#include "Graphics/MaterialEffectParamTemp.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtEffectTexture.h"

class String {
public:
    unsigned short WideToLongSigned();  // 0x004C0A10
};


namespace Renderer {
void* __cdecl FindFrameBufferEffect(void* name);
}

namespace Renderer {
void __cdecl ProcessFBEffectRequests();
}

namespace Renderer {
void __cdecl QueueFBEffectRequest(void* owner, void* file, void* effect);
}

namespace Renderer {
class FrameBufferEffect {
public:
    void* FindResource(void* name);
    void SetEnabled(bool enabled);
};
}

namespace Graphics {

}

namespace Graphics {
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
}

namespace Graphics {
template<class T> class TemplateShaderParamRef {
public:
    static void* Create(const void* name);
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// FUNCTION: 0x00509DD0
Graphics::MaterialEffectParamTemp::MaterialEffectParamTemp() : MaterialBuilderTemp(0x800) {
    stage = 0xffff;
    param = 0;
    paramKind = 0x13;
    art = 0;
}

// FUNCTION: 0x00509EA0
Graphics::MaterialEffectParamTemp::~MaterialEffectParamTemp() {
}

// FUNCTION: 0x00509F60
void Graphics::MaterialEffectParamTemp::SetEffectID(const ECBase::ECString& value) {
    effectID = value;
}

// FUNCTION: 0x00509F70
void Graphics::MaterialEffectParamTemp::SetResourceID(const ECBase::ECString& value) {
    resourceID = value;
}

// FUNCTION: 0x00509F80
void Graphics::MaterialEffectParamTemp::SetStage(const ECBase::ECString& value) {
    unsigned short r = ((String*)&value)->WideToLongSigned();
    stage = r;
}

// FUNCTION: 0x00509FA0
void Graphics::MaterialEffectParamTemp::SetSamplerName(const ECBase::ECString& value)
{
    samplerName = value;
}

// FUNCTION: 0x00509FB0
void Graphics::MaterialEffectParamTemp::Build()
{
    Renderer::FrameBufferEffect* fb = (Renderer::FrameBufferEffect*)Renderer::FindFrameBufferEffect(&effectID);
    if (fb == 0) {
        Renderer::QueueFBEffectRequest(0, &effectName, &effectID);
        Renderer::ProcessFBEffectRequests();
        fb = (Renderer::FrameBufferEffect*)Renderer::FindFrameBufferEffect(&effectID);
    }
    void* res = fb->FindResource(&resourceID);
    fb->SetEnabled(true);
    if (res != 0) {
        switch (*((int*)res + 1)) {
        case 0:
        case 1: {
            MaterialArtEffectTexture* tex = new MaterialArtEffectTexture();
            art = (int)tex;
            tex->SetSamplerName(&samplerName);
            ((Graphics::MaterialArtParameter*)art)->SetStage(stage);
            ((Graphics::MaterialArtParameter*)art)->SetName(&name);
            ((MaterialArtEffectTexture*)art)->SetEffectSource(&effectID, &resourceID);
            goto done;
        }
        default:
            param = 0;
            return;
        case 3: {
            ShaderParamValue* sp = (ShaderParamValue*)TemplateShaderParamRef<float>::Create(&name);
            param = (int)sp;
            sp->vf2C(res);
            break;
        }
        case 4: {
            ShaderParamValue* sp = (ShaderParamValue*)TemplateShaderParamRef<Math::Vector4f>::Create(&name);
            param = (int)sp;
            sp->vf2C((char*)res + 0x2c);
            break;
        }
        }
    }
done:
    if (param != 0) {
        *(int*)(param + 0x20) = paramKind;
    }
}

// FUNCTION: 0x0050A8C0
void Graphics::MaterialEffectParamTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    while (attributes[i] != 0) {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetParamName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"EffectName") == 0) {
            SetEffectName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"EffectID") == 0) {
            SetEffectID(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"ResourceID") == 0) {
            SetResourceID(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    }
}
