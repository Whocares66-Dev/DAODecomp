#include "dao_vc8_intrin.h"
#include "ECBase/ECString.h"
#include "Renderer/FrameBufferInstruction.h"
#include "MaterialObjectRef.h"

// Reuse the instruction and vector declarations without changing the shared
// header's legacy string members for its other consumers.
#define FrameBufferFilter FrameBufferFilterLegacy
#include "Renderer/FrameBufferFilter.h"
#undef FrameBufferFilter

namespace Graphics {
class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    void* CreateInstance(void*);
};
}

namespace Renderer {
// Local declaration keeps the pool string types independent of legacy header aliases.
class FrameBufferFilter {
public:
    virtual ~FrameBufferFilter();
    float* GetFloatParameter(void*); float* GetVector4Parameter(void*); void* GetTextureParameter(void*);
    float* SetFloatParameter(void*, float); float* SetVector4Parameter(void*, float*);
    void* SetTextureParameter(void*, void*);
    void* FindSemantic(wchar_t*); void Refresh(); void Execute();
    FrameBufferFilter(ECBase::ECString*, ECBase::ECString*); void AddInstruction(void*);
    union { bool enabled4; bool enabled; }; bool enabled5; char pad6[2];
    ECBase::ECString name8;
    std::FrameBufferFilterVector<FrameBufferFilterInstructionAccess*> instructions;
    union { Graphics::MaterialObjectInstance* material34; Graphics::MaterialObjectInstance* material; };
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}







extern ECBase::ECString g_emptyString;


namespace ECBase {
template<class T> struct ECDynArray {
    int pad[4];
    void DeleteAll(bool deleteElements);
};
}

// From src/Rendering/0x0045D110_Renderer_FrameBufferFilter_GetFloatParameter.cpp
// FUNCTION: 0x0045D110
float* Renderer::FrameBufferFilter::GetFloatParameter(void* name)
{
    if (this->enabled)
        return this->material->GetFloatParameter(name);
    return 0;
}

// From src/Rendering/0x0045D130_Renderer_FrameBufferFilter_GetVector4Parameter.cpp
// FUNCTION: 0x0045D130
float* Renderer::FrameBufferFilter::GetVector4Parameter(void* name)
{
    if (enabled4)
        return material34->GetVector4Parameter(name);
    return 0;
}

// From src/Rendering/0x0045D150_Renderer_FrameBufferFilter_GetTextureParameter.cpp
// FUNCTION: 0x0045D150
void* Renderer::FrameBufferFilter::GetTextureParameter(void* name)
{
    if (enabled) {
        return material->GetTextureParameter(name);
    }
    return 0;
}

// From src/Rendering/0x0045D170_Renderer_FrameBufferFilter_SetFloatParameter.cpp
// FUNCTION: 0x0045D170
float* Renderer::FrameBufferFilter::SetFloatParameter(void* name, float initial)
{
    if (enabled4 && enabled5) {
        material34->SetFloatParameter(name, &initial, false);
        return material34->GetFloatParameter(name);
    }
    return 0;
}

// From src/Rendering/0x0045D1B0_Renderer_FrameBufferFilter_SetVector4Parameter.cpp
// FUNCTION: 0x0045D1B0
float* Renderer::FrameBufferFilter::SetVector4Parameter(void* name, float* initial)
{
    if (enabled4 && enabled5) {
        material34->SetParameter(name, initial, 0);
        return material34->GetVector4Parameter(name);
    }
    return 0;
}

// From src/Rendering/0x0045D1F0_Renderer_FrameBufferFilter_SetTextureParameter.cpp
// FUNCTION: 0x0045D1F0
void* Renderer::FrameBufferFilter::SetTextureParameter(void* name, void* texture_handle)
{
    if (enabled4 && enabled5) {
        material34->SetTextureParameterFromHandle(name, texture_handle);
        return material34->GetTextureParameter(name);
    }
    return 0;
}

// From src/Rendering/0x0045D230_Renderer_FrameBufferFilter_FindSemantic.cpp
// FUNCTION: 0x0045D230
void* Renderer::FrameBufferFilter::FindSemantic(wchar_t* name)
{
    bool e4 = this->enabled4;
    if (e4 && this->enabled5) {
        if (name != 0) {
            // Integer-backed storage preserves the original EH-only cookie while
            // constructing and destroying a real, correctly aligned ECString.
            struct SemanticName {
                int storage[sizeof(ECBase::ECString) / sizeof(int)];
                __forceinline SemanticName(const wchar_t* text) {
                    ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
                }
                __forceinline ECBase::ECString* get() {
                    return (ECBase::ECString*)storage;
                }
                __forceinline ~SemanticName() {
                    ((ECBase::ECString*)storage)->~ECString();
                }
            } s(name);
            return ((MaterialObjectRef*)this->material34)->FindSemantic(s.get());
        }
        return ((SmartData::Attribute*)this->material34)->Get();
    }
    return 0;
}

// From src/Rendering/0x0045F550_Renderer_FrameBufferFilter_Refresh.cpp
// FUNCTION: 0x0045F550
void Renderer::FrameBufferFilter::Refresh() {
    unsigned i = 0;
    while (i < instructions.size()) {
        instructions[i]->Refresh();
        ++i;
    }
}

// From src/Rendering/0x0045FBD0_Renderer_FrameBufferFilter_Execute.cpp
// FUNCTION: 0x0045FBD0
void Renderer::FrameBufferFilter::Execute()
{
    FrameBufferFilterInstructionAccess** start = instructions.data();
    unsigned count = instructions.size();
    for (unsigned i = 0; i < count; ++i) start[i]->Execute();
}

// From src/Rendering/0x00460430_Renderer_FrameBufferFilter_FrameBufferFilter.cpp
// FUNCTION: 0x00460430
Renderer::FrameBufferFilter::FrameBufferFilter(ECBase::ECString* name, ECBase::ECString* material)
    : instructions(0)
{
    name8 = *name;
    enabled5 = false;
    enabled4 = false;
    material34 = 0;
    if (material->operator!=(&g_emptyString)) {
        Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectInstance* inst = static_cast<Graphics::MaterialObjectInstance*>(mgr->CreateInstance(material));
        material34 = inst;
        if (inst != 0) {
            enabled5 = true;
            enabled4 = true;
        }
    } else {
        enabled4 = true;
    }
}

// From src/Rendering/0x004604E0_Renderer_FrameBufferFilter_FrameBufferFilter.cpp
// FUNCTION: 0x004604E0
Renderer::FrameBufferFilter::~FrameBufferFilter()
{
    ((ECBase::ECDynArray<void*>*)&instructions)->DeleteAll(true);
    if (enabled5) {
        delete material34;
        material34 = 0;
    }
}

// From src/Rendering/0x00460570_Renderer_FrameBufferFilter_AddInstruction.cpp
// FUNCTION: 0x00460570
void Renderer::FrameBufferFilter::AddInstruction(void* instruction)
{
    if (((Renderer::FrameBufferInstruction*)instruction)->unk4)
        ((FrameBufferFilterSupport::FrameBufferFilterVector<void*>*)&instructions)->push_back(instruction);
}

