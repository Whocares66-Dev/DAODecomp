#include "Renderer/FrameBufferFilter.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "MaterialObjectRef.h"

extern ECBase::ECString g_emptyString;

// push_back is out of line in the exe (0x0049D170, one folded body for 4-byte
// elements)
template <>
void std::vector<Renderer::FrameBufferInstruction *>::push_back(Renderer::FrameBufferInstruction *const &value);

// From
// src/Rendering/0x0045D110_Renderer_FrameBufferFilter_GetFloatParameter.cpp
// FUNCTION: 0x0045D110
float *Renderer::FrameBufferFilter::GetFloatParameter(void *name)
{
    if (enabled)
        return material->GetFloatParameter(name);
    return 0;
}

// From
// src/Rendering/0x0045D130_Renderer_FrameBufferFilter_GetVector4Parameter.cpp
// FUNCTION: 0x0045D130
float *Renderer::FrameBufferFilter::GetVector4Parameter(void *name)
{
    if (enabled)
        return material->GetVector4Parameter(name);
    return 0;
}

// From
// src/Rendering/0x0045D150_Renderer_FrameBufferFilter_GetTextureParameter.cpp
// FUNCTION: 0x0045D150
void *Renderer::FrameBufferFilter::GetTextureParameter(void *name)
{
    if (enabled)
    {
        return material->GetTextureParameter(name);
    }
    return 0;
}

// From
// src/Rendering/0x0045D170_Renderer_FrameBufferFilter_SetFloatParameter.cpp
// FUNCTION: 0x0045D170
float *Renderer::FrameBufferFilter::SetFloatParameter(void *name, float initial)
{
    if (enabled && ownsMaterial)
    {
        material->SetFloatParameter(name, &initial, false);
        return material->GetFloatParameter(name);
    }
    return 0;
}

// From
// src/Rendering/0x0045D1B0_Renderer_FrameBufferFilter_SetVector4Parameter.cpp
// FUNCTION: 0x0045D1B0
float *Renderer::FrameBufferFilter::SetVector4Parameter(void *name, float *initial)
{
    if (enabled && ownsMaterial)
    {
        material->SetParameter(name, initial, 0);
        return material->GetVector4Parameter(name);
    }
    return 0;
}

// From
// src/Rendering/0x0045D1F0_Renderer_FrameBufferFilter_SetTextureParameter.cpp
// FUNCTION: 0x0045D1F0
void *Renderer::FrameBufferFilter::SetTextureParameter(void *name, void *texture_handle)
{
    if (enabled && ownsMaterial)
    {
        material->SetTextureParameterFromHandle(name, texture_handle);
        return material->GetTextureParameter(name);
    }
    return 0;
}

// From src/Rendering/0x0045D230_Renderer_FrameBufferFilter_FindSemantic.cpp
// FUNCTION: 0x0045D230
void *Renderer::FrameBufferFilter::FindSemantic(wchar_t *name)
{
    bool e4 = enabled;
    if (e4 && ownsMaterial)
    {
        if (name != 0)
        {
            // Integer-backed storage preserves the original EH-only cookie while
            // constructing and destroying a real, correctly aligned ECString.
            struct SemanticName
            {
                int storage[sizeof(ECBase::ECString) / sizeof(int)];
                __forceinline SemanticName(const wchar_t *text)
                {
                    ((ECBase::ECString *)storage)->ECBase::ECString::ECString(text);
                }
                __forceinline ECBase::ECString *get()
                {
                    return (ECBase::ECString *)storage;
                }
                __forceinline ~SemanticName()
                {
                    ((ECBase::ECString *)storage)->~ECString();
                }
            } s(name);
            return ((MaterialObjectRef *)material)->FindSemantic(s.get());
        }
        return material->GetSemantic();
    }
    return 0;
}

// From src/Rendering/0x0045F550_Renderer_FrameBufferFilter_Refresh.cpp
// FUNCTION: 0x0045F550
void Renderer::FrameBufferFilter::Refresh()
{
    unsigned i = 0;
    while (i < instructions.size())
    {
        instructions[i]->Refresh();
        ++i;
    }
}

// From src/Rendering/0x0045FBD0_Renderer_FrameBufferFilter_Execute.cpp
// FUNCTION: 0x0045FBD0
void Renderer::FrameBufferFilter::Execute()
{
    FrameBufferInstruction *const *start = instructions.GetData();
    unsigned count = instructions.size();
    for (unsigned i = 0; i < count; ++i)
        start[i]->Execute();
}

// From
// src/Rendering/0x00460430_Renderer_FrameBufferFilter_FrameBufferFilter.cpp
// FUNCTION: 0x00460430
Renderer::FrameBufferFilter::FrameBufferFilter(ECBase::ECString *name, ECBase::ECString *materialName) : instructions(0)
{
    this->name = *name;
    ownsMaterial = false;
    enabled = false;
    this->material = 0;
    if (materialName->operator!=(&g_emptyString))
    {
        Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectInstance *inst =
            static_cast<Graphics::MaterialObjectInstance *>(mgr->CreateInstance(materialName));
        this->material = inst;
        if (inst != 0)
        {
            ownsMaterial = true;
            enabled = true;
        }
    }
    else
    {
        enabled = true;
    }
}

// From
// src/Rendering/0x004604E0_Renderer_FrameBufferFilter_FrameBufferFilter.cpp
// FUNCTION: 0x004604E0
Renderer::FrameBufferFilter::~FrameBufferFilter()
{
    instructions.DeleteAll(true);
    if (ownsMaterial)
    {
        delete material;
        material = 0;
    }
}

// From src/Rendering/0x00460570_Renderer_FrameBufferFilter_AddInstruction.cpp
// FUNCTION: 0x00460570
void Renderer::FrameBufferFilter::AddInstruction(FrameBufferInstruction *instruction)
{
    if (instruction->enabled)
        instructions.push_back(instruction);
}
