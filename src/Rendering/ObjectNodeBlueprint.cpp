// The first two getters share code with other classes. The first distinct blueprint function is at 0x00571520.

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "Math/VectorUA4f.h"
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
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"
#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "dao_vc8_intrin.h"
#include <new>
#include <vector>

// The two-argument overloads are emitted by Object.cpp and ObjectBlueprint.cpp.
extern template void std::vector<GraphicsStructures::Object::ExportCopy>::resize(
    unsigned int, GraphicsStructures::Object::ExportCopy);
extern template void std::vector<GraphicsStructures::ModelExport>::resize(unsigned int,
                                                                          GraphicsStructures::ModelExport);

template __declspec(noinline) void std::vector<GraphicsStructures::Object::ExportCopy>::resize(unsigned int);

// FUNCTION: 0x00571500
Math::Matrix4x4f *GraphicsStructures::ObjectNodeBlueprint::GetBindMatrix()
{
    return &bindMatrix;
}

// FUNCTION: 0x00571510
ECBase::ECString *GraphicsStructures::ObjectNodeBlueprint::GetName()
{
    return &name;
}

// FUNCTION: 0x00571520
void GraphicsStructures::ObjectNodeBlueprint::CollectResourceFootprint(Graphics::MemoryFootprintTally *collector)
{
    if (drawBatch)
    {
        drawBatch->CollectResourceFootprint(collector);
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
        return vectorTarget;
    case 2:
        return rotationTarget;
    case 3:
        return pointTarget;
    default:
        return 0;
    }
}

// FUNCTION: 0x00571570
int GraphicsStructures::ObjectNodeBlueprint::GetTreeSize(Object *arg)
{
    int total = GetNodeSize();
    unsigned i = 0;
    while (i < children.size())
    {
        total += children[i]->GetTreeSize(arg);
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
        size += children[i]->GetFilteredTreeSize();
    return size;
}

// FUNCTION: 0x00571670
bool GraphicsStructures::ObjectNodeBlueprint::UpdateNodeTree(ObjectNode *node, char **a, Object *b, ObjectBlueprint *c,
                                                             Graphics::GraphicsDriver *d)
{
    bool result = *GetName() == *node->blueprint->GetName();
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
void GraphicsStructures::ObjectNodeBlueprint::ComputeBindMatrices(const Quaternion &parentRotation,
                                                                  const Vector3f &parentPosition)
{
    Quaternion worldRotation;
    Quaternion::Multiply(&worldRotation, parentRotation, rotation);
    Math::Vector4f offset;
    const Math::Vector4f *rotated = Quaternion::RotateVector(&offset, &parentRotation, (const Vector3 *)&translation);
    __m128 delta = rotated->v;
    __m128 pos = parentPosition.simd;
    Vector3f position(_mm_add_ps(pos, delta));
    Math::Matrix4x4f::FromQuaternionTranslation(bindMatrix.m, &worldRotation.x, &position.x);
    Math::Matrix4x4f inverse;
    const Math::Matrix4x4f *inv = bindMatrix.InverseRigid(&inverse);
    bindInverseMatrix.row[0] = inv->row[0];
    bindInverseMatrix.row[1] = inv->row[1];
    bindInverseMatrix.row[2] = inv->row[2];
    bindInverseMatrix.row[3] = inv->row[3];
    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++)
    {
        children[i]->ComputeBindMatrices(worldRotation, position);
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
        children[i]->GetMemoryFootprint(&childMain, &childOther);
        *total += childMain;
        *b += childOther;
    }
    int exportCount = exportValues.InlineSize();
    for (int i = 0; i < exportCount; ++i)
    {
        const ModelExport &value = exportValues[i];
        *total += value.name.GetLength() * sizeof(wchar_t) + sizeof(ModelExport);
    }
}

// FUNCTION: 0x00571AC0
void GraphicsStructures::ObjectNodeBlueprint::CollectMaterialNames(std::vector<ECBase::ECString> *names)
{
    unsigned count = children.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        children[i]->CollectMaterialNames(names);
    }
}

// From src/Rendering/0x00571B30_GraphicsStructures_Morph_HasNode.cpp
// FUNCTION: 0x00571B30
bool GraphicsStructures::Morph::HasNode(const ECBase::ECString *name)
{
    return nodes.HasKey(*name);
}

// FUNCTION: 0x00571B80 std::vector<GraphicsStructures::Object::ExportCopy>::reserve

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
        delete physicsDescription;
        physicsDescription = 0;
    }
}

// Base node type queries return false or null unless the derived blueprint overrides them.
namespace GraphicsStructures
{
bool ObjectNodeBlueprint::vf20()
{
    return false;
}

bool ObjectNodeBlueprint::IsMesh()
{
    return false;
}

bool ObjectNodeBlueprint::IsBone()
{
    return false;
}

bool ObjectNodeBlueprint::IsPointLight()
{
    return false;
}

bool ObjectNodeBlueprint::IsAmbientLight()
{
    return false;
}

bool ObjectNodeBlueprint::IsLightProbe()
{
    return false;
}

bool ObjectNodeBlueprint::IsEmitter()
{
    return false;
}

bool ObjectNodeBlueprint::IsTerrain()
{
    return false;
}

bool ObjectNodeBlueprint::IsCloth()
{
    return false;
}

bool ObjectNodeBlueprint::IsCrust()
{
    return false;
}

bool ObjectNodeBlueprint::IsUsePoint()
{
    return false;
}

bool ObjectNodeBlueprint::IsSnaptoPoint()
{
    return false;
}

bool ObjectNodeBlueprint::IsEmitterTarget()
{
    return false;
}

bool ObjectNodeBlueprint::IsWeapontrail()
{
    return false;
}

bool ObjectNodeBlueprint::IsEmitterGroup()
{
    return false;
}

ObjectNodeMeshBlueprint *ObjectNodeBlueprint::vf68()
{
    return 0;
}

ObjectNodeMeshBlueprint *ObjectNodeBlueprint::GetMeshBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetBoneBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetPointLightBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetAmbientLightBlueprint()
{
    return 0;
}

ObjectNodeLightProbeBlueprint *ObjectNodeBlueprint::GetLightProbeBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetEmitterBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetTerrainBlueprint()
{
    return 0;
}

ObjectNodeClothBlueprint *ObjectNodeBlueprint::GetClothBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetCrustBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetUsePointBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetSnaptoPointBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetEmitterTargetBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetWeapontrailBlueprint()
{
    return 0;
}

ObjectNodeBlueprint *ObjectNodeBlueprint::GetEmitterGroupBlueprint()
{
    return 0;
}
} // namespace GraphicsStructures

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
unsigned char GraphicsStructures::ObjectNodeBlueprint::GetUseVariationTint()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::ObjectNodeBlueprint::AttachToObject(Object *, GraphicsStructures::ObjectNode *)
{
}

// folded in the exe with Stub::GetAddress_0x80 (0x00533030)
Math::Matrix4x4f *GraphicsStructures::ObjectNodeBlueprint::GetInverseBindMatrix()
{
    return &bindInverseMatrix;
}

// folded in the exe with 0x006EF100
const Quaternion &GraphicsStructures::ObjectNodeBlueprint::GetRestRotation() const
{
    return rotation;
}

// FUNCTION: 0x00571DA0 ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::Reserve

// FUNCTION: 0x00571DF0 std::vector<GraphicsStructures::Object::ExportCopy>::resize(unsigned int)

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
                Vector3f *source = static_cast<Vector3f *>(node->GetExportValue(entry.variableType, &isObjectLevel));
                if (bound)
                    AddExportBinding(target, value.GetValuePointer(), source, 16);
                else
                {
                    value.Init(source, entry.name.c_str());
                    value.valueType = 1;
                }
                break;
            }
            case 2: {
                Quaternion *source =
                    static_cast<Quaternion *>(node->GetExportValue(entry.variableType, &isObjectLevel));
                if (bound)
                    AddExportBinding(target, value.GetValuePointer(), source, 16);
                else
                {
                    value.Init(source, entry.name.c_str());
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
                    value.Init(source, entry.name.c_str());
                    value.valueType = 0;
                }
                break;
            }
            case 9: {
                Math::PointUA4f *source =
                    static_cast<Math::PointUA4f *>(node->GetExportValue(entry.variableType, &isObjectLevel));
                if (bound)
                    AddExportBinding(target, value.GetValuePointer(), source, 16);
                else
                {
                    value.Init(source, entry.name.c_str());
                    value.valueType = 3;
                }
                break;
            }
            }
        }
    }
}

// FUNCTION: 0x00572230
void GraphicsStructures::ObjectNodeBlueprint::InitNode(Object *owner, void *, ObjectNode *node,
                                                       Graphics::GraphicsDriver *)
{
    node->localRotation = rotation;
    node->restTranslation.v = translation.v;
    node->localScale.v = scale.v;
    node->owner = owner;
    node->instantiated = 0;
    BindExportValues(owner, node);
}

// FUNCTION: 0x00572290
void GraphicsStructures::ObjectNodeBlueprint::ApplyMorph(const Multithreading::SynchSafePointer<Morph> *morphHandle,
                                                         const ModelWeights *weights, char apply)
{
    const Multithreading::SynchSafePointer<Morph> &morph = *morphHandle;
    if (!apply || !morph.IsValid())
    {
        return;
    }

    Vector3 sum(0.0f, 0.0f, 0.0f);
    ECBase::ECString *key = GetName();
    bool hasNode = morph.Get()->HasNode(key);
    const ModelWeights &modelWeights = *weights;
    for (unsigned i = 0; i < modelWeights.size(); ++i)
    {
        if (hasNode || modelWeights[i].weight != 0.0f)
        {
            const GUI::HeadPreset::ModelWeight &modelWeight = modelWeights[i];
            ObjectNodeBlueprint *node = morph.Get()->FindBlueprintNode(modelWeight.handle, *key);
            if (node)
            {
                Math::Vector4f base;
                base.CopyXYZ(&sum.x);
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
    if (hasNode || Vector3::NotEquals(&sum, &Vector3::Zero()))
    {
        Morph *target = morph.Get();
        Vector3 &result = target->nodes[*key].translation;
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
