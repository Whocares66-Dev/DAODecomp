#include "../../include/Graphics/MaterialParamTemp.h"
#include "Graphics/MaterialArtParameter.h"
#define MaterialArtParameter TextureParameter
#define IMemoryFootprint TextureFootprint
#define wstring TextureWstring
#include "Graphics/MaterialArtTexture.h"
#undef wstring
#undef IMemoryFootprint
#undef MaterialArtParameter
#define MaterialArtParameter VectorParameter
#define IMemoryFootprint VectorFootprint
#include "Graphics/MaterialArtVector4f.h"
#undef IMemoryFootprint
#undef MaterialArtParameter
#define MaterialArtParameter FloatParameter
#define IMemoryFootprint FloatFootprint
#include "Graphics/MaterialArtFloat.h"
#undef IMemoryFootprint
#undef MaterialArtParameter
#define MaterialArtParameter MatrixParameter
#define IMemoryFootprint MatrixFootprint
#include "Graphics/MaterialArtMatrix4x4f.h"
#undef IMemoryFootprint
#undef MaterialArtParameter
#define MaterialArtParameter PassParameter
#define MaterialBuilderTemp PassBuilder
#define wstring PassWstring
#define vector PassVector
#define ECString PassString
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
#include "Graphics/MaterialPassTemp.h"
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
#undef ECString
#undef vector
#undef wstring
#undef MaterialBuilderTemp
#undef MaterialArtParameter
class String { public: int WideToLongSigned(); };
int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);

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
        result = reinterpret_cast<Graphics::MaterialArtParameter*>(new Graphics::MaterialArtTexture());
    } else if (name08.EqualsNoCase(L"Float")) {
        result = reinterpret_cast<Graphics::MaterialArtParameter*>(new Graphics::MaterialArtFloat());
    } else if (name08.EqualsNoCase(L"Vector4f") || name08.EqualsNoCase(L"Vector4fArray")) {
        result = reinterpret_cast<Graphics::MaterialArtParameter*>(new Graphics::MaterialArtVector4f());
        reinterpret_cast<Graphics::MaterialArtVector4f*>(result)->unk10 = size;
    } else if (name08.EqualsNoCase(L"Matrix4x4f")) {
        result = reinterpret_cast<Graphics::MaterialArtParameter*>(new Graphics::MaterialArtMatrix4x4f());
    } else {
        return 0;
    }
    if (result != 0) {
        result->SetSamplerName(&name9C);
        result->SetStage(stage);
        result->SetName(&name24);
        result->SetDefault(&name40);
        result->SetMin(&name60);
        result->SetMax(&name7C);
        result->Validate();
    }
    return result;
}

// From src/Rendering/0x00509580_Graphics_MaterialParamTemp_Build.cpp
// FUNCTION: 0x00509580
void Graphics::MaterialParamTemp::Build()
{
    void* art = CreateArt();
    unkD4 = (int)art;
}

// From src/Rendering/0x0050A4A0_Graphics_MaterialParamTemp_ReadAttributes.cpp
// FUNCTION: 0x0050A4A0
void Graphics::MaterialParamTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            ((MaterialPassTemp*)this)->MaterialPassTemp::SetVertexShader(reinterpret_cast<const std::PassWstring&>(std::wstring(attributes[i + 1])));
        }
        else if (_wcsicmp(attributes[i], L"Type") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Default") == 0) {
            ((MaterialPassTemp*)this)->MaterialPassTemp::SetPixelShader(reinterpret_cast<const std::PassWstring&>(std::wstring(attributes[i + 1])));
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

