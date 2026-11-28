#include <new>
#include "GraphicsStructures/ObjectNodeWeapontrail.h"

#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/Batch.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObjectInstance.h"

namespace GraphicsStructures
{

// FUNCTION: 0x005B0C70
void ObjectNodeWeapontrail::RenderPasses(void *context, void *pass, void *index)
{
    if (enabled || fading)
    {
        materialInstance->RenderPasses(GetDrawBatch(), context, reinterpret_cast<void *>(1),
                                       static_cast<Graphics::MaterialPass *>(pass),
                                       reinterpret_cast<unsigned int>(index));
    }
}

// FUNCTION: 0x005B0CD0
void ObjectNodeWeapontrail::GetMemoryFootprint(int *size, int *shared)
{
    int *ownBytes = size;
    int *sharedBytes = shared;
    *ownBytes = 0;
    *sharedBytes = 0;
    *ownBytes += sizeof(ObjectNodeWeapontrail);
    int own, other;
    if (drawBatch != 0)
    {
        static_cast<Graphics::Batch *volatile &>(drawBatch)->GetMemoryFootprint(&own, &other);
        *ownBytes += own;
        *sharedBytes += other;
    }
    ObjectNode::GetMemoryFootprint(&own, &other);
    *ownBytes += own;
    *sharedBytes += other;
}

// FUNCTION: 0x005B0D50
void ObjectNodeWeapontrail::CollectResourceFootprint(void *visitor)
{
    Graphics::MemoryFootprintTally *tally = static_cast<Graphics::MemoryFootprintTally *>(visitor);
    ObjectNode::CollectResourceFootprint(visitor);
    if (field1b4 != 0)
    {
        field1b4->CollectResourceFootprint(tally);
    }
    if (field1b8 != 0)
    {
        field1b8->CollectResourceFootprint(tally);
    }
    if (drawBatch != 0)
    {
        drawBatch->CollectResourceFootprint(tally);
    }
}

// FUNCTION: 0x005B0E20
ObjectNodeWeapontrail::~ObjectNodeWeapontrail()
{
    ::operator delete(segments);
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    driver->DestroyStream(static_cast<D3DDriver::D3DVertexStream *volatile &>(field1b4));
    driver->DestroyStream(field1b8);
}

// FUNCTION: 0x005B1820
void ObjectNodeWeapontrail::UpdateBonePalette()
{
    if (enabled == 0 && fading == 0)
    {
        return;
    }
    UpdateTrail();
}

// FUNCTION: 0x005B1840
void ObjectNodeWeapontrail::Render(void *context)
{
    if (enabled || fading)
    {
        UpdateTrail();
        materialInstance->Render(drawBatch, context, reinterpret_cast<void *>(1));
    }
}

} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x005B1A00
void *ObjectNodeWeapontrail_Construct(void *mem, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (mem) ObjectNodeWeapontrail(owner, blueprint);
}
} // namespace GraphicsStructures

// FUNCTION: 0x005B1900
GraphicsStructures::ObjectNodeWeapontrail::ObjectNodeWeapontrail(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint), previousRotation(0.0f, 0.0f, 0.0f, 1.0f)
{
    enabled = false;
    resetPending = false;
    fadeProgress = 0.0f;
    fading = false;
}
