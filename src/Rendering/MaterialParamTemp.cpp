#include "../../include/Graphics/MaterialParamTemp.h"

class String {
public:
    int WideToLongSigned();   // called with the argument in ecx, no stack args

};



namespace Graphics {
class MaterialArtParameter {
public:
    virtual ~MaterialArtParameter();
    virtual void vf04();
    virtual void vf08();
    virtual void SetStage(unsigned short s);
    virtual void SetSamplerName(const std::wstring& v);
    virtual void SetDefault(const std::wstring& v);
    virtual void NoOp_4(const std::wstring& v);
    virtual void NoOp_4_1C(const std::wstring& v);
    virtual void Validate();
    void SetName(const std::wstring& name);
    int pad04[3];
    int field10;
};
}

namespace Graphics {
class MaterialArtTexture : public MaterialArtParameter {
public:
    int pad[(0x34 - 0x14) / 4];
    MaterialArtTexture();
};
}

namespace Graphics {
class MaterialArtFloat : public MaterialArtParameter {
public:
    int pad[(0x1c - 0x14) / 4];
    MaterialArtFloat();
};
}

namespace Graphics {
class MaterialArtVector4f : public MaterialArtParameter {
public:
    int pad[(0x28 - 0x14) / 4];
    MaterialArtVector4f();
};
}

namespace Graphics {
class MaterialArtMatrix4x4f : public MaterialArtParameter {
public:
    int pad[(0x60 - 0x14) / 4];
    MaterialArtMatrix4x4f();
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
class MaterialPassTemp {
public:
    void SetPixelShader(const std::wstring& value);
    void SetVertexShader(const std::wstring& value);
};
}



// From src/Rendering/0x00509340_Graphics_MaterialParamTemp_SetStage.cpp
// FUNCTION: 0x00509340
void Graphics::MaterialParamTemp::SetStage(const void* value)
{
    stage = (unsigned short)reinterpret_cast<String*>(const_cast<void*>(value))->WideToLongSigned();
}

// From src/Rendering/0x00509360_Graphics_MaterialParamTemp_SetSize.cpp
// FUNCTION: 0x00509360
void Graphics::MaterialParamTemp::SetSize(const void* value)
{
    size = reinterpret_cast<String*>(const_cast<void*>(value))->WideToLongSigned();
}

// From src/Rendering/0x00509380_Graphics_MaterialParamTemp_SetSamplerName.cpp
// FUNCTION: 0x00509380
void Graphics::MaterialParamTemp::SetSamplerName(const std::wstring& value)
{
    name9C = value;
}

// From src/Rendering/0x00509390_Graphics_MaterialParamTemp_SetUsage.cpp
// FUNCTION: 0x00509390
void Graphics::MaterialParamTemp::SetUsage(const std::wstring& v)
{
    usage = v;
}

// From src/Rendering/0x005093B0_Graphics_MaterialParamTemp_SetMin.cpp
// FUNCTION: 0x005093B0
void Graphics::MaterialParamTemp::SetMin(const std::wstring& v)
{
    name60 = v;
}

// From src/Rendering/0x005093C0_Graphics_MaterialParamTemp_SetMax.cpp
// FUNCTION: 0x005093C0
void Graphics::MaterialParamTemp::SetMax(const std::wstring& value) {
    name7C = value;
}

// From src/Rendering/0x005093D0_Graphics_MaterialParamTemp_CreateArt.cpp
// FUNCTION: 0x005093D0
void* Graphics::MaterialParamTemp::CreateArt()
{
    Graphics::MaterialArtParameter* result = 0;
    if (name08.EqualsNoCase(L"Texture")) {
        result = new Graphics::MaterialArtTexture();
    } else if (name08.EqualsNoCase(L"Float")) {
        result = new Graphics::MaterialArtFloat();
    } else if (name08.EqualsNoCase(L"Vector4f") || name08.EqualsNoCase(L"Vector4fArray")) {
        result = new Graphics::MaterialArtVector4f();
        result->field10 = size;
    } else if (name08.EqualsNoCase(L"Matrix4x4f")) {
        result = new Graphics::MaterialArtMatrix4x4f();
    } else {
        return 0;
    }
    if (result != 0) {
        result->SetSamplerName(name9C);
        result->SetStage(stage);
        result->SetName(name24);
        result->SetDefault(name40);
        result->NoOp_4(name60);
        result->NoOp_4_1C(name7C);
        result->Validate();
    }
    return result;
}

// From src/Rendering/0x00509580_Graphics_MaterialParamTemp_Build.cpp
// FUNCTION: 0x00509580
void* Graphics::MaterialParamTemp::Build()
{
    void* art = CreateArt();
    unkD4 = (int)art;
    return art;
}

// From src/Rendering/0x0050A4A0_Graphics_MaterialParamTemp_ReadAttributes.cpp
// FUNCTION: 0x0050A4A0
void Graphics::MaterialParamTemp::ReadAttributes(wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            ((MaterialPassTemp*)this)->SetVertexShader(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Type") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Default") == 0) {
            ((MaterialPassTemp*)this)->SetPixelShader(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Min") == 0) {
            SetMin(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Max") == 0) {
            SetMax(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Usage") == 0) {
            SetUsage(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Size") == 0) {
            SetSize(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x0050AA90_Graphics_MaterialParamTemp_MaterialParamTemp.cpp
// FUNCTION: 0x0050AA90
Graphics::MaterialParamTemp::MaterialParamTemp() : MaterialBuilderTemp(0x20)
{
    stage = 0xffff;
    size = 1;
    reinterpret_cast<ECBase::ECString*>(&name60)->Assign(L"-10000");
    reinterpret_cast<ECBase::ECString*>(&name7C)->Assign(L"10000");
    reinterpret_cast<ECBase::ECString*>(&name40)->Assign(L"");
    unkD4 = 0;
}

// From src/Rendering/0x0050AB90_Graphics_MaterialParamTemp_MaterialParamTemp.cpp
// FUNCTION: 0x0050AB90
Graphics::MaterialParamTemp::~MaterialParamTemp()
{
}

// From src/Rendering/0x0050AC40_Graphics_MaterialParamTemp_GetParam.cpp
// FUNCTION: 0x0050AC40
int Graphics::MaterialParamTemp::GetParam()
{
    return unkD4;
}

