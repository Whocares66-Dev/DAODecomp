#include "../../include/Graphics/MaterialEffectParamTemp.h"
#include "Graphics/MaterialArtParameter.h"  // verified class header (tools/adopt.py)
// Isolate the standalone header's duplicate dependency declarations.
#define wstring EffectTextureHeaderWstring
#define IMemoryFootprint EffectTextureHeaderMemoryFootprint
#define MaterialArtParameter EffectTextureHeaderArtParameter
#include "Graphics/MaterialArtEffectTexture.h"  // verified class header (tools/adopt.py)
#undef MaterialArtParameter
#undef IMemoryFootprint
#undef wstring
#define wstring PassHeaderWstring
#define MaterialBuilderTemp PassHeaderBuilderTemp
#define MaterialArtParameter PassHeaderArtParameter
#pragma push_macro("DAO_DECL_WSTRING")
#undef DAO_DECL_WSTRING
#pragma push_macro("DAO_DECL_VECTOR")
#undef DAO_DECL_VECTOR
#pragma push_macro("DAO_DECL_TREENODE")
#undef DAO_DECL_TREENODE
#pragma push_macro("DAO_DECL__TREE")
#undef DAO_DECL__TREE
#pragma push_macro("DAO_DECL_ECSTRING")
#undef DAO_DECL_ECSTRING
#pragma push_macro("DAO_DECL_ECDYNARRAY")
#undef DAO_DECL_ECDYNARRAY
#pragma push_macro("DAO_DECL_MATERIALBUILDERTEMP")
#undef DAO_DECL_MATERIALBUILDERTEMP
#pragma push_macro("DAO_DECL_MATERIALARTPARAMETER")
#undef DAO_DECL_MATERIALARTPARAMETER
#pragma push_macro("DAO_DECL_MATERIALPARAM")
#undef DAO_DECL_MATERIALPARAM
#pragma push_macro("DAO_DECL_MATERIALPASS")
#undef DAO_DECL_MATERIALPASS
#pragma push_macro("DAO_DECL_MATERIALEFFECTPASS")
#undef DAO_DECL_MATERIALEFFECTPASS
#pragma push_macro("DAO_DECL_TREEITER")
#undef DAO_DECL_TREEITER
#pragma push_macro("DAO_DECL_TREEPOSITION")
#undef DAO_DECL_TREEPOSITION
#pragma push_macro("DAO_DECL_FINDRESULT")
#undef DAO_DECL_FINDRESULT
#pragma push_macro("DAO_DECL_INS")
#undef DAO_DECL_INS
#pragma push_macro("DAO_DECL_PARAMPAIR")
#undef DAO_DECL_PARAMPAIR
#pragma push_macro("DAO_DECL_INSERTRESULT")
#undef DAO_DECL_INSERTRESULT
#pragma push_macro("DAO_DECL_MAP")
#undef DAO_DECL_MAP
#pragma push_macro("DAO_DECL_MATERIALPASSTEMP")
#undef DAO_DECL_MATERIALPASSTEMP
#include "Graphics/MaterialPassTemp.h"  // verified class header (tools/adopt.py)
#pragma pop_macro("DAO_DECL_MATERIALPASSTEMP")
#pragma pop_macro("DAO_DECL_MAP")
#pragma pop_macro("DAO_DECL_INSERTRESULT")
#pragma pop_macro("DAO_DECL_PARAMPAIR")
#pragma pop_macro("DAO_DECL_INS")
#pragma pop_macro("DAO_DECL_FINDRESULT")
#pragma pop_macro("DAO_DECL_TREEPOSITION")
#pragma pop_macro("DAO_DECL_TREEITER")
#pragma pop_macro("DAO_DECL_MATERIALEFFECTPASS")
#pragma pop_macro("DAO_DECL_MATERIALPASS")
#pragma pop_macro("DAO_DECL_MATERIALPARAM")
#pragma pop_macro("DAO_DECL_MATERIALARTPARAMETER")
#pragma pop_macro("DAO_DECL_MATERIALBUILDERTEMP")
#pragma pop_macro("DAO_DECL_ECDYNARRAY")
#pragma pop_macro("DAO_DECL_ECSTRING")
#pragma pop_macro("DAO_DECL__TREE")
#pragma pop_macro("DAO_DECL_TREENODE")
#pragma pop_macro("DAO_DECL_VECTOR")
#pragma pop_macro("DAO_DECL_WSTRING")
#undef MaterialArtParameter
#undef MaterialBuilderTemp
#undef wstring

class String {
public:
    unsigned short WideToLongSigned();
};

namespace Math {
struct Vector4f { float v[4]; };
}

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

// From src/Rendering/0x00509DD0_Graphics_MaterialEffectParamTemp_MaterialEffectParamTemp.cpp
// FUNCTION: 0x00509DD0
Graphics::MaterialEffectParamTemp::MaterialEffectParamTemp() : MaterialBuilderTemp(0x800) {
    unk94 = 0xffff;
    unkB4 = 0;
    unkB8 = 0x13;
    unkBC = 0;
}

// From src/Rendering/0x00509EA0_Graphics_MaterialEffectParamTemp_MaterialEffectParamTemp.cpp
// FUNCTION: 0x00509EA0
Graphics::MaterialEffectParamTemp::~MaterialEffectParamTemp() {
}

// From src/Rendering/0x00509F60_Graphics_MaterialEffectParamTemp_SetEffectID.cpp
// FUNCTION: 0x00509F60
void Graphics::MaterialEffectParamTemp::SetEffectID(const std::wstring& value) {
    effectID = value;
}

// From src/Rendering/0x00509F70_Graphics_MaterialEffectParamTemp_SetResourceID.cpp
// FUNCTION: 0x00509F70
void Graphics::MaterialEffectParamTemp::SetResourceID(const std::wstring& value) {
    unk78 = value;
}

// From src/Rendering/0x00509F80_Graphics_MaterialEffectParamTemp_SetStage.cpp
// FUNCTION: 0x00509F80
void Graphics::MaterialEffectParamTemp::SetStage(void* value) {
    unsigned short r = ((String*)value)->WideToLongSigned();
    unk94 = r;
}

// From src/Rendering/0x00509FA0_Graphics_MaterialEffectParamTemp_SetSamplerName.cpp
// FUNCTION: 0x00509FA0
void Graphics::MaterialEffectParamTemp::SetSamplerName(const std::wstring& value)
{
    samplerName = value;
}

// From src/Rendering/0x00509FB0_Graphics_MaterialEffectParamTemp_Build.cpp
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
            tex->SetSamplerName(&samplerName);
            ((Graphics::MaterialArtParameter*)unkBC)->SetStage(unk94);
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

// From src/Rendering/0x0050A8C0_Graphics_MaterialEffectParamTemp_ReadAttributes.cpp
// FUNCTION: 0x0050A8C0
void Graphics::MaterialEffectParamTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    while (attributes[i] != 0) {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            ((MaterialPassTemp*)this)->MaterialPassTemp::SetVertexShader((const std::PassHeaderWstring&)std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"EffectName") == 0) {
            ((MaterialPassTemp*)this)->MaterialPassTemp::SetPixelShader((const std::PassHeaderWstring&)std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"EffectID") == 0) {
            SetEffectID(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"ResourceID") == 0) {
            SetResourceID(std::wstring(attributes[i + 1]));
        }
        i += 2;
    }
}

