#include "ResourceHandle.h"

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    void SetLeftOffset(unsigned int offset);
    int pad0[0x838 / 4];
    unsigned int unk838;
};
}

namespace GraphicsStructures {
class ObjectNodePointLightBlueprint {
public:
    char pad0[0x15f];
    bool unk15F;
    bool GetUseVariationTint();
};
}

namespace GraphicsStructures {
class ObjectNodeAmbientLightBlueprint {
public:
    int GetNodeSize();
};
}

namespace Stub {
class ICollectorOwner {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void CollectResourceFootprint(void* collector);
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    void CollectResourceFootprint(void* collector);
};


class ObjectNodeLightProbeBlueprint {
public:
    int unk0[0x14C / 4];
    ResourceHandle envMapHandle;
    void CollectResourceFootprint(void* collector);
};
}

// From src/Rendering/0x0055CC30_GraphicsStructures_FontGlyphBatch_SetLeftOffset.cpp
// FUNCTION: 0x0055CC30
void GraphicsStructures::FontGlyphBatch::SetLeftOffset(unsigned int offset)
{
    unk838 = offset;
}

// From src/Rendering/0x0055F3F0_GraphicsStructures_ObjectNodePointLightBlueprint_GetUseVariationTint.cpp
// FUNCTION: 0x0055F3F0
bool GraphicsStructures::ObjectNodePointLightBlueprint::GetUseVariationTint()
{
    return unk15F;
}

// From src/Rendering/0x0055F440_GraphicsStructures_ObjectNodeAmbientLightBlueprint_GetNodeSize.cpp
// FUNCTION: 0x0055F440
int GraphicsStructures::ObjectNodeAmbientLightBlueprint::GetNodeSize()
{
    return 432;
}

// From src/Rendering/0x0055F710_GraphicsStructures_ObjectNodeLightProbeBlueprint_CollectResourceFootprint.cpp
// FUNCTION: 0x0055F710
void GraphicsStructures::ObjectNodeLightProbeBlueprint::CollectResourceFootprint(void* collector)
{
    ((ObjectNodeBlueprint*)this)->CollectResourceFootprint(collector);
    if (envMapHandle.target != 0) {
        Stub::ICollectorOwner* p = (Stub::ICollectorOwner *)(envMapHandle.GetDword_0x0());
        p->CollectResourceFootprint(collector);
    }
}
