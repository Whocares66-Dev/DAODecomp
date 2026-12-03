#include "GraphicsStructures/ObjectParams.h"

template <> ECBase::ECDynArray<MeshLightmapRecord>::ECDynArray(unsigned int count);
// FUNCTION: 0x00576D80 ECBase::ECDynArray::operator=
template __declspec(noinline) ECBase::ECDynArray<MeshLightmapRecord> &ECBase::ECDynArray<MeshLightmapRecord>::operator=(
    const ECDynArray &);
// FUNCTION: 0x00575740 std::vector::~vector
template __declspec(noinline) std::vector<MeshLightmapRecord>::~vector();
template <> __forceinline ECBase::ECDynArray<MeshLightmapRecord>::~ECDynArray()
{
}

// FUNCTION: 0x00576A60
GraphicsStructures::ObjectParams::~ObjectParams()
{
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

// FUNCTION: 0x00578170
GraphicsStructures::ObjectParams::ObjectParams() : unk38(-1), unk3C(-1), groupsMask(0), meshes(0)
{
}
