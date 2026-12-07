#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"
#include "Multithreading/SynchSafePointer.h"
#include "Renderer/FrameBufferInstruction.h"
namespace Graphics { class MaterialSemantic; }

namespace Graphics
{
class MaterialObjectInstance;
}

namespace Graphics
{
class Texture;
}
namespace Renderer
{
// A frame-buffer filter: a material instance and the instructions that run it.
// 0x38 bytes (constructor 0x00460430, destructor 0x004604E0, its own source
// file src/Rendering/FrameBufferFilter.cpp).
class FrameBufferFilter
{
  public:
    FrameBufferFilter(ECBase::ECString *name,
                      ECBase::ECString *material);            // 0x00460430
    virtual ~FrameBufferFilter();                             // 0x004604E0
    float *GetFloatParameter(const ECBase::ECString *name);               // 0x0045D110
    Math::VectorUA4f *GetVector4Parameter(const ECBase::ECString *name);               // 0x0045D130
    Multithreading::SynchSafePointer<Graphics::Texture> *GetTextureParameter(const ECBase::ECString *name);               // 0x0045D150
    float *SetFloatParameter(const ECBase::ECString *name, float initial);      // 0x0045D170
    Math::VectorUA4f *SetVector4Parameter(const ECBase::ECString *name, const Math::VectorUA4f *initial);   // 0x0045D1B0
    Multithreading::SynchSafePointer<Graphics::Texture> *SetTextureParameter(const ECBase::ECString *name, Multithreading::SynchSafePointer<Graphics::Texture> *handle);      // 0x0045D1F0
    Graphics::MaterialSemantic *FindSemantic(wchar_t *name);                        // 0x0045D230
    void Refresh();                                           // 0x0045F550
    void Execute();                                           // 0x0045FBD0
    void AddInstruction(FrameBufferInstruction *instruction); // 0x00460570

    bool enabled;                                              // +0x04 (the filter is usable)
    bool ownsMaterial;                                         // +0x05 (a material instance was created)
    ECBase::ECString name;                                     // +0x08
    ECBase::ECDynArray<FrameBufferInstruction *> instructions; // +0x24
    Graphics::MaterialObjectInstance *material;                // +0x34
};
} // namespace Renderer
