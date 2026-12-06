// The original translation unit of the object 0x00576060..0x00576F40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ModelHierarchyReader.h"
#include "GraphicsStructures/ObjectParams.h"
#include "GraphicsStructures/ConstructObjectTask.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"

template <> std::vector<MeshLightmapRecord>::~vector();

template <> __forceinline ECBase::ECDynArray<MeshLightmapRecord>::~ECDynArray()
{
}

// FUNCTION: 0x00576060
GraphicsStructures::ModelHierarchyReader::~ModelHierarchyReader()
{
}

// FUNCTION: 0x00576A60
GraphicsStructures::ObjectParams::~ObjectParams()
{
}

// FUNCTION: 0x00576AE0
GraphicsStructures::ConstructObjectTask::~ConstructObjectTask()
{
}

// FUNCTION: 0x00576B60
GraphicsStructures::ConstructMergeObjectTask::~ConstructMergeObjectTask()
{
    if (mergePartNames != 0)
    {
        delete static_cast<std::vector<ECBase::ECString> *>(mergePartNames);
        mergePartNames = 0;
    }
}

// FUNCTION: 0x00576E90
GraphicsStructures::ObjectParams::ObjectParams(const ObjectParams &source)
    : name(source.name), name2(source.name2), objectId(source.objectId), detailParam(source.detailParam),
      groupsMask(source.groupsMask), word(source.word), pool(source.pool), meshes(source.meshes)
{
}

// FUNCTION: 0x00576F40
GraphicsStructures::ObjectParams &GraphicsStructures::ObjectParams::operator=(const ObjectParams &source)
{
    name = source.name;
    name2 = source.name2;
    objectId = source.objectId;
    detailParam = source.detailParam;
    groupsMask = source.groupsMask;
    word = source.word;
    pool = source.pool;
    meshes = source.meshes;
    return *this;
}
