#include "../../include/Graphics/MaterialTemp.h"

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

extern "C" void __cdecl _invalid_parameter_noinfo();

class Core {
public:
    void VectorClear(char clear);
};


// From src/Rendering/0x00508D60_Graphics_MaterialTemp_ReadAttributes.cpp
// FUNCTION: 0x00508D60
void Graphics::MaterialTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x0050B2E0_Graphics_MaterialTemp_Build.cpp
// FUNCTION: 0x0050B2E0
void Graphics::MaterialTemp::Build()
{
    unsigned i;
    unsigned count;
    Material* o = handle.Get();
    o->vf28(name);
    count = semantics.Count();
    for (i = 0; i < count; ++i) {
        MaterialSemantic* r = (*semantics.SlotAt(i))->vf18();
        Material* o2 = handle.Get();
        o2->AddSemantic(r);
    }
}

// From src/Rendering/0x0050C170_Graphics_MaterialTemp_AddSemantic.cpp
// FUNCTION: 0x0050C170
void Graphics::MaterialTemp::AddSemantic(unsigned int child)
{
    if (child != 0) {
        semantics.push_back(child);
    }
}

// From src/Rendering/0x0050C190_Graphics_MaterialTemp_MaterialTemp.cpp
// FUNCTION: 0x0050C190
Graphics::MaterialTemp::~MaterialTemp()
{
    unsigned int i = semantics.size();
    while (i != 0) {
        --i;
        delete semantics.At(i);
        semantics.At(i) = 0;
    }
    ((Core*)&semantics)->VectorClear(0);
}

// From src/Rendering/0x0050C280_Graphics_MaterialTemp_SetName.cpp
// FUNCTION: 0x0050C280
void Graphics::MaterialTemp::SetName(const std::wstring& n)
{
    name = n;
}

// From src/Rendering/0x0050CFC0_Graphics_MaterialTemp_MaterialTemp.cpp
// FUNCTION: 0x0050CFC0
Graphics::MaterialTemp::MaterialTemp(Multithreading::SynchSafePointer<Material> material)
    : MaterialBuilderTemp(1), semantics(0), name(), handle(0)
{
    ((ResourceHandle*)&handle)->operator=((const Multithreading::SynchSafePointer<int>&)material);
}

// From src/Rendering/0x0050D070_Graphics_MaterialTemp_GetMaterial.cpp
// FUNCTION: 0x0050D070
void* Graphics::MaterialTemp::GetMaterial(void* out)
{
    volatile int tmp = 0;
    Multithreading::SynchSafePointer<int>* p = (Multithreading::SynchSafePointer<int>*)out;
    p->Multithreading::SynchSafePointer<int>::SynchSafePointer(&handle);
    return out;
}

