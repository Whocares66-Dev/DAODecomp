#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/FrameBufferInstruction.h"

namespace Graphics
{
class MaterialObjectInstance;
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
    float *GetFloatParameter(void *name);                     // 0x0045D110
    float *GetVector4Parameter(void *name);                   // 0x0045D130
    void *GetTextureParameter(void *name);                    // 0x0045D150
    float *SetFloatParameter(void *name, float initial);      // 0x0045D170
    float *SetVector4Parameter(void *name, float *initial);   // 0x0045D1B0
    void *SetTextureParameter(void *name, void *handle);      // 0x0045D1F0
    void *FindSemantic(wchar_t *name);                        // 0x0045D230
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
