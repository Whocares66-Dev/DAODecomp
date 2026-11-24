#include "Graphics/MaterialParamTemp.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"

// 0x004C0A10 (the library's String::WideToLongSigned): the text's integer value.
class String { public: int WideToLongSigned(); };
int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);

// FUNCTION: 0x00509340
void Graphics::MaterialParamTemp::SetStage(const ECBase::ECString& value)
{
    stage = (unsigned short)((String*)&value)->WideToLongSigned();
}

// FUNCTION: 0x00509360
void Graphics::MaterialParamTemp::SetSize(const ECBase::ECString& value)
{
    size = ((String*)&value)->WideToLongSigned();
}

// FUNCTION: 0x00509380
void Graphics::MaterialParamTemp::SetSamplerName(const ECBase::ECString& value)
{
    samplerName = value;
}

// FUNCTION: 0x00509390
void Graphics::MaterialParamTemp::SetUsage(const ECBase::ECString& value)
{
    usage = value;
}

// FUNCTION: 0x005093B0
void Graphics::MaterialParamTemp::SetMin(const ECBase::ECString& value)
{
    min = value;
}

// FUNCTION: 0x005093C0
void Graphics::MaterialParamTemp::SetMax(const ECBase::ECString& value)
{
    max = value;
}

// FUNCTION: 0x005093D0
void* Graphics::MaterialParamTemp::CreateArt()
{
    Graphics::MaterialArtParameter* result = 0;
    if (type.EqualsNoCase(L"Texture")) {
        result = new Graphics::MaterialArtTexture();
    } else if (type.EqualsNoCase(L"Float")) {
        result = new Graphics::MaterialArtFloat();
    } else if (type.EqualsNoCase(L"Vector4f") || type.EqualsNoCase(L"Vector4fArray")) {
        result = new Graphics::MaterialArtVector4f();
        static_cast<Graphics::MaterialArtVector4f*>(result)->count = size;
    } else if (type.EqualsNoCase(L"Matrix4x4f")) {
        result = new Graphics::MaterialArtMatrix4x4f();
    } else {
        return 0;
    }
    if (result != 0) {
        result->SetSamplerName(&samplerName);
        result->SetStage(stage);
        result->SetName(&name);
        result->SetDefault(&defaultValue);
        result->SetMin(&min);
        result->SetMax(&max);
        result->Validate();
    }
    return result;
}

// FUNCTION: 0x00509580
void Graphics::MaterialParamTemp::Build()
{
    void* created = CreateArt();
    art = (int)created;
}

// FUNCTION: 0x0050A4A0
void Graphics::MaterialParamTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetParamName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Type") == 0) {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Default") == 0) {
            SetDefault(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Min") == 0) {
            SetMin(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Max") == 0) {
            SetMax(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Usage") == 0) {
            SetUsage(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Size") == 0) {
            SetSize(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x0050AA90
Graphics::MaterialParamTemp::MaterialParamTemp() : MaterialBuilderTemp(0x20)
{
    stage = 0xffff;
    size = 1;
    min.Assign(L"-10000");
    max.Assign(L"10000");
    defaultValue.Assign(L"");
    art = 0;
}

// FUNCTION: 0x0050AB90
Graphics::MaterialParamTemp::~MaterialParamTemp()
{
}

// FUNCTION: 0x0050AC40
int Graphics::MaterialParamTemp::GetParam()
{
    return art;
}
