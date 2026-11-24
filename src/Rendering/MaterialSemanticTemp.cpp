#include "Graphics/MaterialSemanticTemp.h"
#include "Graphics/MaterialLogicTemp.h"
#include "Graphics/MaterialSemantic.h"

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// FUNCTION: 0x00508E20
void Graphics::MaterialSemanticTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    const wchar_t** base = attributes;
    if (base[i] != 0) {
        do {
            const wchar_t** p = &base[i];
            if (_wcsicmp(*p, L"Name") == 0 || _wcsicmp(*p, L"ID") == 0) {
                SetName(ECBase::ECString(p[1]));
            } else if (_wcsicmp(*p, L"RenderClass") == 0) {
                SetRenderClass(const_cast<wchar_t*>(p[1]));
            }
            i += 2;
        } while (base[i] != 0);
    }
}

// FUNCTION: 0x00509620
void Graphics::MaterialSemanticTemp::SetLogic(void* child)
{
    if (logic == 0) {
        logic = static_cast<MaterialLogicTemp*>(child);
    }
}

// FUNCTION: 0x00509630
void Graphics::MaterialSemanticTemp::Build()
{
    semantic = new MaterialSemantic();
    // MaterialSemantic.h still declares its strings as std::wstring; the exe's are ECStrings (same layout)
    semantic->SetName(reinterpret_cast<const std::wstring&>(name));
    semantic->SetCategories(reinterpret_cast<const std::wstring&>(renderClass));
    if (logic) {
        MaterialLogicBlock* tree = logic->GetBlock();
        tree->Validate();
        semantic->SetTechniqueTree(tree);
    }
    semantic->SelectTechnique();
    semantic->Validate();
}

// FUNCTION: 0x005096E0
Graphics::MaterialSemanticTemp::~MaterialSemanticTemp()
{
    if (logic) {
        delete logic;
    }
}

// FUNCTION: 0x00509760
void Graphics::MaterialSemanticTemp::SetRenderClass(wchar_t* value)
{
    renderClass.Assign(value);
}

// FUNCTION: 0x0050AC90
Graphics::MaterialSemanticTemp::MaterialSemanticTemp()
    : MaterialBuilderTemp(2)
{
    semantic = 0;
    logic = 0;
}
