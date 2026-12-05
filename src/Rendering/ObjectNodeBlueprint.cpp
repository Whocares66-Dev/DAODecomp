// The original translation unit of the object 0x00571520..0x00572500 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "Math/VectorUA4f.h"
#include <new>
#include "GUI/HeadPreset.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "Math/Matrix4x4f.h"
#include "Physics/RigidBodyPrototype.h"
#include "Quaternion.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/ExportValue.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include <vector>

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}

} // namespace ECBase

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintHandle;

typedef GraphicsStructures::Morph::TargetEntry TargetEntry;

typedef GraphicsStructures::Morph::TargetMap TargetMap;

template <class T, class K> typename StringMap<T, K>::Cursor StringMap<T, K>::Find(const K &key)
{
    Cursor r;
    r.second = false;
    typename Map::iterator i = map.find(key);
    if (i != map.end())
    {
        r.second = true;
        r.first = i;
    }
    return r;
}

template <> __declspec(noinline) TargetMap::StringMap(TargetEntry value);

template <> inline __declspec(noinline) TargetMap::~StringMap();

template <> bool TargetMap::Insert(const ECBase::ECString &key, const TargetEntry &value);

template <>
StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::StringMap(GraphicsStructures::Morph::NodeInfo);

#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"
#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "ECMemory/Pools.h"

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

// FUNCTION: 0x00571520
void GraphicsStructures::ObjectNodeBlueprint::CollectResourceFootprint(void *collector)
{
    if (drawBatch)
    {
        drawBatch->CollectResourceFootprint(static_cast<Graphics::MemoryFootprintTally *>(collector));
    }
}

// From
// src/Rendering/0x00571540_GraphicsStructures_ExportValue_GetValuePointer.cpp
// FUNCTION: 0x00571540
void *GraphicsStructures::ExportValue::GetValuePointer()
{
    switch (valueType)
    {
    case 0:
        return target;
    case 1:
        return target;
    case 2:
        return target;
    case 3:
        return target;
    default:
        return 0;
    }
}

// folded in the exe with Stub::GetDword_0x20 (0x009601A0)
template <unsigned int Type> const wchar_t *GraphicsStructures::ExportValue::GetName() const
{
    return name;
}

template __declspec(noinline) const wchar_t *GraphicsStructures::ExportValue::GetName<0>() const;

template __declspec(noinline) const wchar_t *GraphicsStructures::ExportValue::GetName<1>() const;

template __declspec(noinline) const wchar_t *GraphicsStructures::ExportValue::GetName<2>() const;

template __declspec(noinline) const wchar_t *GraphicsStructures::ExportValue::GetName<3>() const;

// FUNCTION: 0x00571570
int GraphicsStructures::ObjectNodeBlueprint::GetTreeSize(int arg)
{
    int total = GetNodeSize();
    unsigned i = 0;
    while (i < children.size())
    {
        total += (*children.GetOrDefault(i))->GetTreeSize(arg);
        ++i;
    }
    return total;
}

// FUNCTION: 0x005715F0
int GraphicsStructures::ObjectNodeBlueprint::GetFilteredTreeSize()
{
    int size = 0;
    if (!IsBone())
        size = GetNodeSize();
    for (unsigned int i = 0; i < children.size(); ++i)
        size += (*children.GetOrDefault(i))->GetFilteredTreeSize();
    return size;
}

// FUNCTION: 0x00571670
bool GraphicsStructures::ObjectNodeBlueprint::UpdateNodeTree(ObjectNode *node, char **a, Object *b, ObjectBlueprint *c,
                                                             int *d)
{
    bool result = *GetAddress_0xC0() == *node->blueprint->GetAddress_0xC0();
    unsigned ni = 0;
    unsigned bi = 0;
    unsigned nodeCount = node->children.size();
    ObjectNodeBlueprint **first = children.RawFirst();
    unsigned bpCount;
    if (!first)
        bpCount = 0;
    else
    {
        ObjectNodeBlueprint **last = children.RawLast();
        __assume(first <= last);
        bpCount = unsigned(last - first);
    }
    if (physicsDescription)
        node->blueprint = this;
    while (bi < bpCount)
    {
        if (ni >= nodeCount)
            break;
        if (!children[bi]->IsBone())
        {
            ++bi;
            continue;
        }
        {
            if (node->children[ni]->blueprint->IsBone())
            {
                result &= children[bi]->UpdateNodeTree(node->children[ni], a, b, c, d);
                ++bi;
            }
            ++ni;
        }
    }
    for (unsigned i = 0; i < bpCount; ++i)
    {
        if (!children[i]->IsBone())
        {
            int count = 0;
            node->AddChild(children[i]->Instantiate(a, &count, b, 0, c, d));
        }
    }
    return result;
}

// FUNCTION: 0x005718A0
void GraphicsStructures::ObjectNodeBlueprint::ComputeBindMatrices(const Math::VectorUA4f &parentRotation,
                                                                  const Vector3 &parentPosition)
{
    Quaternion local_80;
    Quaternion::Multiply(&local_80, reinterpret_cast<const Quaternion &>(parentRotation),
                         *(const Quaternion *)&rotation);
    Math::Vector4f local_70;
    Math::Vector4f local_60;

    Vector3 *pfVar4 = Quaternion::RotateVector(
        (Vector3 *)&local_60, reinterpret_cast<const Quaternion *>(&parentRotation), (const Vector3 *)&translation);
    __m128 rot = *(__m128 *)pfVar4;
    __m128 pos = *reinterpret_cast<const __m128 *>(&parentPosition);
    *(__m128 *)&local_70 = _mm_add_ps(pos, rot);
    Math::Matrix4x4f::FromQuaternionTranslation(bindMatrix, (float *)&local_80, (float *)&local_70);
    struct
    {
        Math::Vector4f row0, row1, row2, row3;
    } local_50;
    float *inv = ((Math::Matrix4x4f *)bindMatrix)->InverseRigid((float *)&local_50);

    *(__m128 *)&bindInverseMatrix[0] = *(__m128 *)&inv[0];
    *(__m128 *)&bindInverseMatrix[4] = *(__m128 *)&inv[4];
    *(__m128 *)&bindInverseMatrix[8] = *(__m128 *)&inv[8];
    *(__m128 *)&bindInverseMatrix[12] = *(__m128 *)&inv[12];

    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++)
    {
        (*(ObjectNodeBlueprint **)children.GetOrDefault(i))
            ->ComputeBindMatrices(*reinterpret_cast<const Math::VectorUA4f *>(&local_80),
                                  *reinterpret_cast<const Vector3 *>(&local_70));
    }
}

// FUNCTION: 0x00571990
void GraphicsStructures::ObjectNodeBlueprint::GetMemoryFootprint(int *a, int *b)
{
    int *total = a;
    *a = 0;
    *b = 0;
    *a += name.GetLength() * sizeof(wchar_t);
    *a += name2.GetLength() * sizeof(wchar_t);
    int childCount = children.InlineSize();
    for (int i = 0; i < childCount; ++i)
    {
        int childMain, childOther;
        (*children.GetOrDefault(i))->GetMemoryFootprint(&childMain, &childOther);
        *total += childMain;
        *b += childOther;
    }
    int exportCount = exportValues.InlineSize();
    for (int i = 0; i < exportCount; ++i)
    {
        const ModelExport &value = *exportValues.GetOrDefault(i);
        *total += value.name.GetLength() * sizeof(wchar_t) + sizeof(ModelExport);
    }
}

// FUNCTION: 0x00571AC0
void GraphicsStructures::ObjectNodeBlueprint::CollectMaterialNames(std::vector<std::wstring> *names)
{
    unsigned count = children.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        children[i]->CollectMaterialNames(names);
    }
}

// From src/Rendering/0x00571B30_GraphicsStructures_Morph_HasNode.cpp
// FUNCTION: 0x00571B30
bool GraphicsStructures::Morph::HasNode(const std::wstring *name)
{
    return nodes.HasKey(*reinterpret_cast<const ECBase::ECString *>(name));
}

// FUNCTION: 0x00571CA0
GraphicsStructures::ObjectNodeBlueprint::~ObjectNodeBlueprint()
{
    unsigned count = children.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNodeBlueprint *child = children[i];
        if (child)
        {
            delete child;
        }
    }
    if (physicsDescription)
    {
        delete reinterpret_cast<Physics::RigidBodyPrototype *>(physicsDescription);
        physicsDescription = 0;
    }
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
unsigned char GraphicsStructures::ObjectNodeBlueprint::GetUseVariationTint()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::ObjectNodeBlueprint::AttachToObject(void *, void *)
{
}

// folded in the exe with Stub::GetAddress_0x40 (0x00571500)
void *GraphicsStructures::ObjectNodeBlueprint::GetAddress_0x40()
{
    return bindMatrix;
}

// folded in the exe with Stub::GetAddress_0x80 (0x00533030)
void *GraphicsStructures::ObjectNodeBlueprint::GetAddress_0x80()
{
    return bindInverseMatrix;
}

// folded in the exe with Stub::GetAddress_0xC0 (0x00571510)
ECBase::ECString *GraphicsStructures::ObjectNodeBlueprint::GetAddress_0xC0()
{
    return &name;
}

// folded in the exe with 0x006EF100
float *GraphicsStructures::ObjectNodeBlueprint::GetRestRotation()
{
    return &rotation.x;
}

// FUNCTION: 0x00571DA0
template <>
inline __declspec(noinline) void ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::Reserve(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

// FUNCTION: 0x00571E20
void GraphicsStructures::ObjectNodeBlueprint::AddExportBinding(Object *owner, void *source, void *destination,
                                                               unsigned char size)
{
    typedef Object::ExportCopy ExportCopy;
    ECBase::ECDynArray<ExportCopy> &copies = owner->exportCopies;
    unsigned count = copies.size();
    _ReadWriteBarrier();
    if (count == copies.capacity())
        copies.Reserve(count + 4);
    copies.resize(count + 1);
    ExportCopy &copy = copies[count];
    copy.size = size;
    copy.source = source;
    copy.destination = destination;
}

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

template __declspec(noinline) void std::vector<GraphicsStructures::Object::ExportCopy>::resize(unsigned int);

// FUNCTION: 0x00571ED0
GraphicsStructures::ObjectNodeBlueprint::ObjectNodeBlueprint()
    : rotation(true), translation(0.0f, 0.0f, 0.0f), scale(1.0f, 1.0f, 1.0f), children(0), soundMaterial(0),
      exportValues(0)
{
    physicsDescription = 0;
    drawBatch = 0;
}

// FUNCTION: 0x00571F90
void GraphicsStructures::ObjectNodeBlueprint::BindExportValues(Object *target, ObjectNode *node)
{
    unsigned int count = exportValues.InlineSize();
    unsigned char isObjectLevel = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        ModelExport &entry = exportValues[i];
        if (entry.valueIndex < target->exportValues.InlineSize())
        {
            bool bound = false;
            ExportValue &value = target->exportValues[entry.valueIndex];
            if (value.valueType != 4)
                bound = true;
            switch (entry.controllerType)
            {
            case 0: {
                void *source = node->GetExportValue(entry.variableType, &isObjectLevel);
                if (bound)
                    AddExportBinding(target, value.GetValuePointer(), source, 16);
                else
                {
                    value.Init2(source, const_cast<wchar_t *>(entry.name.c_str()));
                    value.valueType = 1;
                }
                break;
            }
            case 2: {
                float *source = static_cast<float *>(node->GetExportValue(entry.variableType, &isObjectLevel));
                if (bound)
                    AddExportBinding(target, value.GetValuePointer(), source, 16);
                else
                {
                    value.Init2(source, const_cast<wchar_t *>(entry.name.c_str()));
                    value.valueType = 2;
                }
                break;
            }
            case 3: {
                float *source = static_cast<float *>(node->GetExportValue(entry.variableType, &isObjectLevel));
                if (bound)
                    AddExportBinding(target, value.GetValuePointer(), source, 4);
                else
                {
                    value.InitScalar2(source, const_cast<wchar_t *>(entry.name.c_str()));
                    value.valueType = 0;
                }
                break;
            }
            case 9: {
                int *source = static_cast<int *>(node->GetExportValue(entry.variableType, &isObjectLevel));
                if (bound)
                    AddExportBinding(target, value.GetValuePointer(), source, 16);
                else
                {
                    value.Init(source, const_cast<wchar_t *>(entry.name.c_str()));
                    value.valueType = 3;
                }
                break;
            }
            }
        }
    }
}

// FUNCTION: 0x00572230
void GraphicsStructures::ObjectNodeBlueprint::InitNode(void *ownerPointer, void *, void *nodePointer, void *)
{
    Object *owner = static_cast<Object *>(ownerPointer);
    ObjectNode *node = static_cast<ObjectNode *>(nodePointer);
    node->localRotation.x = rotation.x;
    node->localRotation.y = rotation.y;
    node->localRotation.z = rotation.z;
    node->localRotation.w = rotation.w;
    node->restTranslation.v = translation.v;
    node->localScale.v = scale.v;
    node->owner = owner;
    node->instantiated = 0;
    BindExportValues(owner, node);
}

template <>
StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::Map::mapped_type &StringMap<
    GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::Map::operator[](const ECBase::ECString &);

// FUNCTION: 0x00572290
void GraphicsStructures::ObjectNodeBlueprint::ApplyMorph(void *morphHandle, const void *weights, char apply)
{
    Multithreading::SynchSafePointer<Morph> &morph =
        *static_cast<Multithreading::SynchSafePointer<Morph> *>(morphHandle);
    if (!apply || !morph.IsValid())
    {
        return;
    }

    Vector3 sum(0.0f, 0.0f, 0.0f);
    ECBase::ECString *key = GetAddress_0xC0();
    // Morph's existing HasNode declaration still uses the legacy key type.
    bool hasNode = morph.Get()->HasNode(reinterpret_cast<const std::wstring *>(key));
    typedef ECBase::ECDynArray<GUI::HeadPreset::ModelWeight> ModelWeights;
    const ModelWeights &modelWeights = *static_cast<const ModelWeights *>(weights);
    for (unsigned i = 0; i < modelWeights.size(); ++i)
    {
        if (hasNode || modelWeights[i].weight != 0.0f)
        {
            const GUI::HeadPreset::ModelWeight &modelWeight = modelWeights[i];
            const Multithreading::SynchSafePointer<ObjectBlueprint> &blueprint =
                reinterpret_cast<const Multithreading::SynchSafePointer<ObjectBlueprint> &>(modelWeight.handle);
            ObjectNodeBlueprint *node = morph.Get()->FindBlueprintNode(blueprint, *key);
            if (node)
            {
                Math::Vector4f base;
                reinterpret_cast<Vector3 *>(&base)->CopyXYZ(&sum);
                Math::Vector4f diff;
                diff.v = _mm_sub_ps(node->translation.v, translation.v);
                float factor = modelWeights[i].weight;
                Math::Vector4f scaled(factor * diff.x, factor * diff.y, factor * diff.z);
                Math::Vector4f result;
                result.v = _mm_add_ps(base.v, scaled.v);
                sum.x = result.x;
                sum.y = result.y;
                sum.z = result.z;
            }
        }
    }
    const Vector3 &(*const getZero)() = &Vector3::Zero;
    if (hasNode || Vector3::NotEquals(&sum, &getZero()))
    {
        Morph *target = morph.Get();
        typedef StringMap<Morph::NodeInfo, ECBase::ECString> NodeMap;
        Vector3 &result = reinterpret_cast<NodeMap::Map &>(target->nodes.map)[*key].translation;
        result.x = sum.x;
        result.y = sum.y;
        result.z = sum.z;
    }
}

// FUNCTION: 0x005724A0
void GraphicsStructures::ConstructCrustObjectTask::SetParameters(Multithreading::Event *event,
                                                                 const ECBase::ECString &name,
                                                                 const ECBase::ECString &effectName,
                                                                 Graphics::IBaseObject *target, int maxInt, int pool,
                                                                 int a4, int a5, int mask)
{
    doneEvent = event;
    first = name;
    second = effectName;
    crustTarget = target;
    maxLimit = maxInt;
    poolId = pool;
    paramA = a4;
    paramB = a5;
    groupsMask = mask;
}
