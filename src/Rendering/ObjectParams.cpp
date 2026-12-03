// The original translation unit of the object 0x00576B60..0x00576FA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectParams.h"

template <> std::vector<MeshLightmapRecord>::~vector();

template <> __forceinline ECBase::ECDynArray<MeshLightmapRecord>::~ECDynArray()
{
}

#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

struct PoolIdScope
{
    unsigned int id;
    PoolIdScope(unsigned int i) : id(i)
    {
        PushPoolId(i);
    }
    ~PoolIdScope()
    {
        PopPoolId(id);
    }
};

// FUNCTION: 0x00576A60
GraphicsStructures::ObjectParams::~ObjectParams()
{
}

// From
// src/Rendering/0x00576B60_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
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
    : name(source.name), name2(source.name2), unk38(source.unk38), unk3C(source.unk3C), groupsMask(source.groupsMask),
      word(source.word), pool(source.pool), meshes(source.meshes)
{
}

// FUNCTION: 0x00576F40
GraphicsStructures::ObjectParams &GraphicsStructures::ObjectParams::operator=(const ObjectParams &source)
{
    name = source.name;
    name2 = source.name2;
    unk38 = source.unk38;
    unk3C = source.unk3C;
    groupsMask = source.groupsMask;
    word = source.word;
    pool = source.pool;
    meshes = source.meshes;
    return *this;
}
