#include "../../include/Graphics/MaterialPixelShader.h"

namespace Graphics {
class Driver {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36(void* handle);
    virtual void SetStateValue(ShaderParameterSet* value);
};
}

namespace Graphics {
void* GetSubmitDriver();
}

namespace Graphics {
void* __cdecl GetCurrentDriver();
}

class Stub {
public:
    unsigned int GetVectorByteSize_0x8();
};

// From src/Rendering/0x004FCBE0_Graphics_MaterialPixelShader_Create.cpp
// FUNCTION: 0x004FCBE0
bool Graphics::MaterialPixelShader::Create(Resources resource)
{
    if (unk34 != 0) {
        Driver* drv = (Driver*)GetSubmitDriver();
        drv->vf36(unk34);
        unk34 = 0;
    }
    unk34 = (ShaderParameterSet*)unk20->vf33(resource.Data());
    unk38 = resource.Size();
    return true;
}

// From src/Rendering/0x004FCC80_Graphics_MaterialPixelShader_Bind.cpp
// FUNCTION: 0x004FCC80
bool Graphics::MaterialPixelShader::Bind()
{
    Driver* drv = (Driver*)GetCurrentDriver();
    drv->SetStateValue(unk34);
    return true;
}

// From src/Rendering/0x004FCCA0_Graphics_MaterialPixelShader_IsValid.cpp
// FUNCTION: 0x004FCCA0
bool Graphics::MaterialPixelShader::IsValid()
{
    if (unk34 == 0 || !unk34->IsValid())
        unk28 = false;
    return unk28;
}

// From src/Rendering/0x004FCCC0_Graphics_MaterialPixelShader_ApplyParameters.cpp
// FUNCTION: 0x004FCCC0
void Graphics::MaterialPixelShader::ApplyParameters(void* visitor)
{
    if (unk34 != 0) {
        unk34->ApplyParameters(visitor);
    }
}

// From src/Rendering/0x004FCE20_Graphics_MaterialPixelShader_MaterialPixelShader.cpp
// FUNCTION: 0x004FCE20
Graphics::MaterialPixelShader::~MaterialPixelShader()
{
    if (unk34 != 0) {
        if (unk34->IsValid() == 1) {
            ((Driver*)GetSubmitDriver())->vf36(unk34);
        }
    }
}

// From src/Rendering/0x004FCF50_Graphics_MaterialPixelShader_MaterialPixelShader.cpp
// FUNCTION: 0x004FCF50
Graphics::MaterialPixelShader::MaterialPixelShader(std::wstring* name) : MaterialShader(name, 2)
{
    unk34 = 0;
}

// From src/Rendering/0x004FD110_Graphics_MaterialPixelShader_GetMemoryFootprint.cpp
// FUNCTION: 0x004FD110
void Graphics::MaterialPixelShader::GetMemoryFootprint(unsigned int* total, unsigned int* video)
{
    *total = 0;
    *video = 0;
    Stub* s = (Stub*)((char*)this + 0x30 + (*(int**)((char*)this + 0x30))[1]);
    *total += s->GetVectorByteSize_0x8() + 0x74;
    unsigned int t = *total + unk18 * 2;
    *total = t;
    *total = unk38 + t;
    *video += unk38;
}
