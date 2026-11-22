// The temp header carries a Validate-only declaration for the technique.
#define MaterialTechnique TempTechniqueDeclaration
#include "../../include/Graphics/MaterialLogicTemp.h"
#undef MaterialTechnique

// Both headers define their own container templates. Keep the temp container
// names for its emitted constructor and destructor.
#define vector LogicBlockVector
#define ECDynArray LogicBlockArray
// These nonvirtual methods are called by Build but omitted from the block header.
#define ValidatePasses() ValidatePasses(); bool Validate()
#define AddChild(child) AddChild(child); void SetName(const std::wstring&); void SetTestFlags(unsigned int)
#include "Graphics/MaterialLogicBlock.h"
#undef AddChild
#undef ValidatePasses
#undef ECDynArray
#undef vector
int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

extern "C" void __cdecl _invalid_parameter_noinfo();

extern void* DAT_00c31250;

class Core {
public:
    void VectorClear(char clear);
};

// From src/Rendering/0x00508F10_Graphics_MaterialLogicTemp_ReadAttributes.cpp
// FUNCTION: 0x00508F10
void Graphics::MaterialLogicTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Note") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x00509590_Graphics_MaterialLogicTemp_AddTestFlags.cpp
// FUNCTION: 0x00509590
void Graphics::MaterialLogicTemp::AddTestFlags(unsigned int flags)
{
    unk34 |= flags;
}

// From src/Rendering/0x005095E0_Graphics_MaterialLogicTemp_SetTechnique.cpp
// FUNCTION: 0x005095E0
void Graphics::MaterialLogicTemp::SetTechnique(void* child)
{
    if (technique == 0) {
        technique = (MaterialLogicTemp*)child;
    }
}

// From src/Rendering/0x0050AE10_Graphics_MaterialLogicTemp_Build.cpp
// FUNCTION: 0x0050AE10
void Graphics::MaterialLogicTemp::Build() {
 unk38 = new MaterialLogicBlock();
 unk38->SetName(name);
 unk38->SetTestFlags(unk34);
 unsigned n = size();
 for (unsigned i=0; i<n; ++i) {
  void* child = data.At(i)->vf14();
  unk38->AddChild((unsigned)child);
 }
 if (technique) {
  MaterialTechnique* t = (MaterialTechnique*)technique->vf14();
  unk38->SetTechnique(t);
  t->Validate();
 }
}

// From src/Rendering/0x0050BB20_Graphics_MaterialLogicTemp_MaterialLogicTemp.cpp
// FUNCTION: 0x0050BB20
Graphics::MaterialLogicTemp::~MaterialLogicTemp()
{
    unsigned int i = data.size();
    while (i != 0) {
        --i;
        delete data.At(i);
        data.At(i) = 0;
    }
    ((Core*)&data)->VectorClear(0);
    if (technique != 0) {
        delete technique;
    }
}

// From src/Rendering/0x0050C070_Graphics_MaterialLogicTemp_MaterialLogicTemp.cpp
// FUNCTION: 0x0050C070
Graphics::MaterialLogicTemp::MaterialLogicTemp()
    : Graphics::MaterialBuilderTemp(4)
{
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
}


