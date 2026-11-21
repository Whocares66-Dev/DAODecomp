#include "../../include/Graphics/MaterialSemanticTemp.h"

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// From src/Rendering/0x00508E20_Graphics_MaterialSemanticTemp_ReadAttributes.cpp
// FUNCTION: 0x00508E20
void Graphics::MaterialSemanticTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    const wchar_t** base = attributes;
    if (base[i] != 0) {
        do {
            const wchar_t** p = &base[i];
            if (_wcsicmp(*p, L"Name") == 0 || _wcsicmp(*p, L"ID") == 0) {
                SetName(std::wstring(p[1]));
            } else if (_wcsicmp(*p, L"RenderClass") == 0) {
                SetRenderClass(const_cast<wchar_t*>(p[1]));
            }
            i += 2;
        } while (base[i] != 0);
    }
}

// From src/Rendering/0x00509620_Graphics_MaterialSemanticTemp_SetLogic.cpp
// FUNCTION: 0x00509620
void Graphics::MaterialSemanticTemp::SetLogic(void* child)
{
    if (logic == 0) {
        logic = static_cast<MaterialLogic*>(child);
    }
}

// From src/Rendering/0x00509630_Graphics_MaterialSemanticTemp_Build.cpp
// FUNCTION: 0x00509630
void Graphics::MaterialSemanticTemp::Build()
{
    semantic = new MaterialSemantic();
    semantic->SetName(name);
    semantic->SetCategories(renderClass);
    if (logic) {
        MaterialLogicBlock* tree = logic->v14();
        tree->Validate();
        semantic->SetTechniqueTree(tree);
    }
    semantic->SelectTechnique();
    semantic->Validate();
}

// From src/Rendering/0x005096E0_Graphics_MaterialSemanticTemp_MaterialSemanticTemp.cpp
// FUNCTION: 0x005096E0
Graphics::MaterialSemanticTemp::~MaterialSemanticTemp()
{
    if (logic) {
        delete logic;
    }
}

// From src/Rendering/0x00509760_Graphics_MaterialSemanticTemp_SetRenderClass.cpp
// FUNCTION: 0x00509760
void Graphics::MaterialSemanticTemp::SetRenderClass(wchar_t* value)
{
    reinterpret_cast<ECBase::ECString&>(renderClass).Assign(value);
}

// From src/Rendering/0x0050AC90_Graphics_MaterialSemanticTemp_MaterialSemanticTemp.cpp
// FUNCTION: 0x0050AC90
Graphics::MaterialSemanticTemp::MaterialSemanticTemp()
    : MaterialBuilderTemp(2)
{
    name;
    renderClass;
    semantic = 0;
    logic = 0;
}

