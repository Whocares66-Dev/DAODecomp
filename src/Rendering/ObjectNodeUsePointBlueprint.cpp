// The original translation unit of the object 0x005B0580..0x005B0650 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "Math/VectorUA4f.h"
#include <new>
#include "GUI/HeadPreset.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "Math/Matrix4x4f.h"
#include "Physics/RigidBodyPrototype.h"
#include "Quaternion.h"

template <> __declspec(nothrow) void std::vector<GraphicsStructures::ObjectNodeBlueprint *>::_Tidy();

template <> void std::vector<GraphicsStructures::ModelExport>::_Tidy();

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::ObjectNodeBlueprint *>::~ECDynArray()
{
}

// FUNCTION: 0x005B0580
unsigned GraphicsStructures::ObjectNodeUsePointBlueprint::GetNodeSize()
{
    return 384;
}

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

namespace GraphicsStructures
{
void __stdcall AddExportBinding(Object *owner, void *source, void *destination, unsigned char size);

}

template <> void std::vector<GraphicsStructures::Object::ExportCopy>::reserve(unsigned int);

template <> void std::vector<GraphicsStructures::Object::ExportCopy>::resize(unsigned int);

template <>
StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::Map::mapped_type &StringMap<
    GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::Map::operator[](const ECBase::ECString &);

// FUNCTION: 0x005B0590
void GraphicsStructures::ObjectNodeUsePointBlueprint::GetMemoryFootprint(int *a, int *b)
{
    int &main = *a;
    int &other = *b;
    int baseMain, baseOther;
    main = 0;
    other = 0;
    main += sizeof(ObjectNodeUsePointBlueprint);
    ObjectNodeBlueprint::GetMemoryFootprint(&baseMain, &baseOther);
    main += baseMain;
    other += baseOther;
}

#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/ExportValue.h"

// From
// src/Rendering/0x005B05D0_GraphicsStructures_ObjectNodeUsePoint_ObjectNodeUsePoint.cpp
// FUNCTION: 0x005B05D0
void *GraphicsStructures::ObjectNodeUsePoint::Create(void *where, void *owner, void *blueprint)
{
    void *result = 0;
    void *p = where;
    result = new (where) GraphicsStructures::ObjectNodeUsePoint(owner, blueprint);
    return result;
}
