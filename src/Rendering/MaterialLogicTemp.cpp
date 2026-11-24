#include "Graphics/MaterialLogicTemp.h"
#include "Graphics/MaterialTechniqueTemp.h"
#include "Graphics/MaterialTechnique.h"

// MaterialLogicBlock.h still carries its own array view (a cluster of its own): keep it apart from the real
// ECDynArray here, as before. Build calls three of its members the header does not declare yet.
#define ECDynArray LogicBlockArray
#define AddChild(child) AddChild(child); void SetName(const ECBase::ECString&); void SetTestFlags(unsigned int)
#include "Graphics/MaterialLogicBlock.h"
#undef AddChild
#undef ECDynArray

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

class Core {
public:
    void VectorClear(char clear);  // 0x0086B9A0 (folded)
};

// FUNCTION: 0x00508F10
void Graphics::MaterialLogicTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Note") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x00509590
void Graphics::MaterialLogicTemp::AddTestFlags(unsigned int flags)
{
    testFlags |= flags;
}

// FUNCTION: 0x005095E0
void Graphics::MaterialLogicTemp::SetTechnique(void* child)
{
    if (technique == 0) {
        technique = (MaterialTechniqueTemp*)child;
    }
}

// FUNCTION: 0x0050AE10
void Graphics::MaterialLogicTemp::Build() {
 block = new MaterialLogicBlock();
 block->SetName(name);
 block->SetTestFlags(testFlags);
 unsigned n = data.size();
 for (unsigned i=0; i<n; ++i) {
  MaterialLogicBlock* child = data[i]->GetBlock();
  block->AddChild((unsigned)child);
 }
 if (technique) {
  MaterialTechnique* t = technique->GetTechnique();
  block->SetTechnique(t);
  t->Validate();
 }
}

// FUNCTION: 0x0050BB20
Graphics::MaterialLogicTemp::~MaterialLogicTemp()
{
    unsigned int i = data.size();
    while (i != 0) {
        --i;
        delete data[i];
        data[i] = 0;
    }
    ((Core*)&data)->VectorClear(0);
    if (technique != 0) {
        delete technique;
    }
}

// FUNCTION: 0x0050C070
Graphics::MaterialLogicTemp::MaterialLogicTemp()
    : Graphics::MaterialBuilderTemp(4)
{
    testFlags = 0;
    block = 0;
    technique = 0;
}
