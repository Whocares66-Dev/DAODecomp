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

#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "GraphicsStructures/VertexElement.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Math/Vector3f.h"
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/Object.h"

namespace
{
struct TrailSegment
{
    Vector3f start;
    Vector3f end;
};

struct TrailVertex
{
    D3DCOLOR color;
    float u;
    float v;
};

__forceinline void SetElement(GraphicsStructures::VertexElement &element, int stream, int type, int usage, int offset)
{
    element.stream = stream;
    element.type = type;
    element.usage = usage;
    element.usageIndex = 0;
    element.offset = offset;
    element.method = D3DDECLMETHOD_DEFAULT;
}

// Builds the trail's vertex streams and draw batch and registers the node for
// rendering. Kept as an inline helper: inside it `node` is a parameter, so the
// compiler knows it cannot point at the local declaration array, which decides
// the instruction order before the segment allocation.
__forceinline void BuildTrailGeometry(const GraphicsStructures::ObjectNodeWeapontrailBlueprint *blueprint,
                                      GraphicsStructures::ObjectNodeWeapontrail *node,
                                      GraphicsStructures::Object *owner, Graphics::GraphicsDriver *driver)
{
    using namespace GraphicsStructures;
    VertexElement decl[4];
    SetElement(decl[0], 0, D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0);
    SetElement(decl[1], 1, D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0);
    SetElement(decl[2], 1, D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_TEXCOORD, sizeof(D3DCOLOR));
    decl[3].stream = -1;
    const unsigned segments = static_cast<unsigned>(blueprint->unk134 * 120.0);

    node->segmentCount = segments;
    node->segments = new TrailSegment[segments];

    node->field1b4 = static_cast<D3DDriver::D3DVertexStream *>(
        driver->CreateVertexStream(0, node->segmentCount * sizeof(TrailSegment), 3, 1, false, false));

    TrailVertex *verts = static_cast<TrailVertex *>(::operator new(node->segmentCount * 2 * sizeof(TrailVertex)));
    for (int i = 0; i < node->segmentCount; ++i)
    {
        verts[i * 2].u = static_cast<float>(i) / (node->segmentCount - 1);
        verts[i * 2].color = 0xffffffff;
        verts[i * 2].v = 0.0f;
        verts[i * 2 + 1].u = static_cast<float>(i) / (node->segmentCount - 1);
        verts[i * 2 + 1].color = 0xffffffff;
        verts[i * 2 + 1].v = 1.0f;
    }
    node->field1b8 = static_cast<D3DDriver::D3DVertexStream *>(
        driver->CreateVertexStream(verts, node->segmentCount * 2 * sizeof(TrailVertex), 2, 1, false, false));
    ::operator delete(verts);

    Renderer::VertexStreamEntry positions(node->field1b4, sizeof(Vector3f));
    Renderer::VertexStreamEntry attributes;
    attributes.stream = node->field1b8;
    attributes.number = 1;
    attributes.byteOffset = 0;
    attributes.stride = sizeof(TrailVertex);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(positions);
    streams.push_back(attributes);

    node->drawBatch = driver->CreateBatchWithPrimitive(&streams, 0, 1, 0, 0, reinterpret_cast<int>(decl), 1);
    owner->AddRenderableNode(&static_cast<Graphics::IRenderableNode &>(*node));
}
} // namespace

// FUNCTION: 0x005B1A60
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeWeapontrailBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint, int *driverArg)
{
    Graphics::GraphicsDriver *driver = reinterpret_cast<Graphics::GraphicsDriver *>(driverArg);
    ObjectNodeWeapontrail *node =
        static_cast<ObjectNodeWeapontrail *>(ObjectNodeWeapontrail_Construct(*cursor, owner, this));
    *cursor += sizeof(ObjectNodeWeapontrail);
    InitNode(owner, auxiliary, node, driver);

    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    delete node->materialInstance;
    node->materialInstance = static_cast<Graphics::MaterialObjectInstance *>(mgr->CreateInstance(&name2));
    node->length = unk130;

    unsigned count = children.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, driverArg);
        if (child != 0)
        {
            node->AddChild(child);
        }
    }

    BuildTrailGeometry(this, node, owner, driver);
    return node;
}
