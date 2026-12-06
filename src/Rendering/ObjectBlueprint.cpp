// The original translation unit of the object 0x00565F10..0x00568BB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ExportValue.h"
#include "GraphicsStructures/RemoteMaterial.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationPlayer.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

// the exe calls the list's push_back out of line (0x0054B3E0)
template __declspec(noinline) void std::list<GraphicsStructures::ObjectNodeBlueprint *>::push_back(
    GraphicsStructures::ObjectNodeBlueprint *const &value);

#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Physics/PhysicsObject.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Gff4/FlatFile.h"
#include "Core/ListQueue.h"
#include "TwoDimArrayCache.h"

ECBase::ECString g_headBaseNodeName(L"headBase");   // 0x00C31C24
ECBase::ECString g_neckNodeName(L"Neck");           // 0x00C31C40
ECBase::ECString g_mouthBaseNodeName(L"mouthBase"); // 0x00C31C5C

// FUNCTION: 0x00ACF890 `dynamic initializer for 'g_headBaseNodeName''
// FUNCTION: 0x00ACF8B0 `dynamic initializer for 'g_neckNodeName''
// FUNCTION: 0x00ACF8D0 `dynamic initializer for 'g_mouthBaseNodeName''
// FUNCTION: 0x00AD5E80 `dynamic atexit destructor for 'g_headBaseNodeName''
// FUNCTION: 0x00AD5E90 `dynamic atexit destructor for 'g_neckNodeName''
// FUNCTION: 0x00AD5EA0 `dynamic atexit destructor for 'g_mouthBaseNodeName''
// FUNCTION: 0x00ACF8F0 `dynamic initializer for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::s_default''
// FUNCTION: 0x00ACF910 `dynamic initializer for 'ECBase::ECDynArray<GraphicsStructures::ModelExport>::s_default''
// FUNCTION: 0x00ACF930 `dynamic initializer for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::s_default''
// FUNCTION: 0x00AD5EB0 `dynamic atexit destructor for 'ECBase::ECDynArray<GraphicsStructures::ModelExport>::s_default''
// FUNCTION: 0x00AD5EC0 `dynamic atexit destructor for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::s_default''
// FUNCTION: 0x00AD5ED0 `dynamic atexit destructor for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::s_default''

// FUNCTION: 0x00565F10
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> *GraphicsStructures::ObjectBlueprint::GetMesh(unsigned index)
{
    if (index < meshes.Count())
        return &meshes[index];
    const unsigned count = meshes.Count();
    if (count != 0)
    {
        if (!(0U < count))
            _invalid_parameter_noinfo();
        return meshes.RawFirst();
    }
    return &ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> >::s_default;
}

static __forceinline const ECBase::ECString &GetMeshName(ECBase::ECDynArray<ECBase::ECString> &names, unsigned index);

// FUNCTION: 0x00565F70
void GraphicsStructures::ObjectBlueprint::GetMemoryFootprint(int *total, int *other)
{
    __assume(this != 0);
    int *bytes = total;
    *bytes = 0;
    *other = 0;
    *bytes += GetListByteSize() + sizeof(ObjectBlueprint);
    *bytes += name.size() * sizeof(wchar_t);
    for (unsigned i = 0;; ++i)
    {
        ECBase::ECString *const volatile &first = meshNames.RawFirstRef();
        const ECBase::ECString *start = first;
        unsigned count = start ? meshNames.RawLast() - start : 0;
        if (i >= count)
            break;
        *bytes += GetMeshName(meshNames, i).size() * sizeof(wchar_t);
    }
    *bytes += faceFxActorName.size() * sizeof(wchar_t);
    int rootBytes, rootOther;
    rootNodeBlueprint->GetMemoryFootprint(&rootBytes, &rootOther);
    *bytes += rootBytes;
    *other += rootOther;
}

static __forceinline const ECBase::ECString &GetMeshName(ECBase::ECDynArray<ECBase::ECString> &names, unsigned index)
{
    ECBase::ECString *const volatile &first = names.RawFirstRef();
    const ECBase::ECString *start = first;
    unsigned count = start ? names.RawLast() - start : 0;
    if (index < count)
    {
        const ECBase::ECString *name = first + index;
        _ReadWriteBarrier();
        return *name;
    }
    _ReadWriteBarrier();
    return ECBase::ECDynArray<ECBase::ECString>::s_default;
}

// FUNCTION: 0x00566410
bool GraphicsStructures::ObjectBlueprint::ExpandObjectBounds(Object *object, char **placement)
{
    if (meshes.size() > 0)
    {
        if (meshes[0].target)
            (void)meshes[0];
        if (meshes[0].target)
            (void)meshes[0];
    }
    ObjectNode *objectRoot = object->rootNode;
    int *reader = reinterpret_cast<int *>(readerWord);
    ObjectNodeBlueprint *root = rootNodeBlueprint;
    bool result = root->UpdateNodeTree(objectRoot, placement, object, this, reader);

    float f1 = boxMin.w != 0.0f ? 1.0f / boxMin.w : 1.0f;
    Math::Vector4f v;
    v.x = boxMin.x * f1;
    v.y = boxMin.y * f1;
    v.z = boxMin.z * f1;
    __m128 *lo = &object->boundsMin.v;
    _mm_store_ps((float *)lo, _mm_min_ps(*lo, _mm_load_ps(&v.x)));

    float f2 = boxMax.w != 0.0f ? 1.0f / boxMax.w : 1.0f;
    Math::Vector4f u;
    u.x = boxMax.x * f2;
    u.y = boxMax.y * f2;
    u.z = boxMax.z * f2;
    __m128 *hi = &object->boundsMax.v;
    *hi = _mm_max_ps(*hi, *(__m128 *)&u);
    return result;
}

static __forceinline GraphicsStructures::ExportValue &GetExportValueAt(GraphicsStructures::Object *object,
                                                                       unsigned int idx)
{
    if (idx < object->exportValues.InlineSize())
        return object->exportValues.RawFirst()[idx];
    return ECBase::ECDynArray<GraphicsStructures::ExportValue>::s_default;
}

// FUNCTION: 0x005665B0
void GraphicsStructures::ObjectBlueprint::BuildExportValues(Object *object)
{
    unsigned int count = exports.size();
    bool unused = false;
    for (unsigned int i = 0; i < count; ++i)
    {
        ModelExport &exp = exports[i];
        unsigned int exportCount = object->exportValues.size();
        if (exp.valueIndex < exportCount)
        {
            ExportValue *val = &GetExportValueAt(object, exp.valueIndex);
            switch (exp.controllerType)
            {
            case 0: {
                void *p = object->GetRemoteMaterialField(exp.variableType, &unused);
                if (p != 0)
                {
                    val->Init2(p, const_cast<wchar_t *>(exp.name.c_str()));
                    val->valueType = 1;
                }
                break;
            }
            case 2: {
                float *p = (float *)object->GetRemoteMaterialField(exp.variableType, &unused);
                if (p != 0)
                {
                    val->Init2(p, const_cast<wchar_t *>(exp.name.c_str()));
                    val->valueType = 2;
                }
                break;
            }
            case 3: {
                float *p = (float *)object->GetRemoteMaterialField(exp.variableType, &unused);
                if (p != 0)
                {
                    val->InitScalar2(p, const_cast<wchar_t *>(exp.name.c_str()));
                    val->valueType = 0;
                }
                break;
            }
            case 9: {
                int *p = (int *)object->GetRemoteMaterialField(exp.variableType, &unused);
                if (p != 0)
                {
                    val->Init(p, const_cast<wchar_t *>(exp.name.c_str()));
                    val->valueType = 3;
                }
                break;
            }
            }
        }
    }
}

// FUNCTION: 0x005671E0 Core::ListQueue<GraphicsStructures::ObjectNodeBlueprint *>::PopFront
namespace Core
{
template <class T> T ListQueue<T>::PopFront()
{
    if (!this->empty())
    {
        T value = this->std::list<T>::front();
        this->erase(this->begin());
        return value;
    }
    return this->defaultValue;
}
} // namespace Core

// FUNCTION: 0x00567A50
template <class T> template <class Pred> void ECBase::ECDynArray<T>::Sort(const Pred &pred)
{
    std::sort(this->begin(), this->end(), pred);
}

// FUNCTION: 0x00567BE0
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectBlueprint::FindNodeByName(
    const ECBase::ECString &name)
{
    Core::ListQueue<ObjectNodeBlueprint *> queue(0);
    ObjectNodeBlueprint *node = rootNodeBlueprint;
    while (node)
    {
        if (*node->GetAddress_0xC0() == name)
            return node;
        ECBase::ECDynArray<ObjectNodeBlueprint *> &children = node->children;
        for (ObjectNodeBlueprint **it = children.Begin(); it != children.End(); ++it)
            queue.push_back(*it);
        node = queue.PopFront();
    }
    return 0;
}

// FUNCTION: 0x00567D10 ECBase::ECDynArray<GraphicsStructures::ModelExport >::ECDynArray

template <> bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// FUNCTION: 0x00567D80
template <> Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// FUNCTION: 0x00567DD0
template <> Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// FUNCTION: 0x00567E90
GraphicsStructures::ObjectBlueprint::~ObjectBlueprint()
{
    delete rootNodeBlueprint;
}

namespace GraphicsStructures
{
struct ExportCopySourceLess
{
    bool operator()(const GraphicsStructures::Object::ExportCopy &lhs,
                    const GraphicsStructures::Object::ExportCopy &rhs) const
    {
        return lhs.source < rhs.source;
    }
};

} // namespace GraphicsStructures

static __forceinline Math::Vector4f NormalizedW(const Math::Vector4f &value)
{
    Math::Vector4f copy(value);
    copy.NormalizeW();
    return copy;
}

template __declspec(noinline) void std::vector<GraphicsStructures::ExportValue>::resize(unsigned count);

// FUNCTION: 0x00567F80
GraphicsStructures::Object *GraphicsStructures::ObjectBlueprint::InstantiateAsCrust(const ECBase::ECString &objectName,
                                                                                    Object *crustTarget, unsigned a,
                                                                                    unsigned b, unsigned c)
{
    ECBase::ECString copy(objectName);
    if (copy.size() == 0)
    {
        ++instanceCount;
        copy = name;
        unsigned index = (unsigned)copy.find_first_of(L".", 0);
        if (index != ECBase::ECString::npos)
            copy = copy.CheckedSubstring(0, index);
        if (instanceCount > 1)
            copy = copy + static_cast<long>(instanceCount);
    }
    Object *object = new Object(copy, a, b, c, false);
    object->blueprint = Multithreading::SynchSafePointer<ObjectBlueprint>(this);
    object->isCrustEffect = true;
    if (hasRemoteMaterial)
    {
        object->remoteMaterial =
            new RemoteMaterial(object, remoteMaterialDecal, remoteMaterialTint, remoteMaterialFresnelFalloff,
                               remoteMaterialInvertFresnel, remoteMaterialAlpha);
    }
    unsigned treeSize = rootNodeBlueprint->GetTreeSize(reinterpret_cast<int>(crustTarget));
    char *cursor = static_cast<char *>(::operator new(treeSize));
    object->exportValues.resize(exportValueCount);
    unsigned count = 0;
    object->rootNode =
        rootNodeBlueprint->Instantiate(&cursor, &count, object, crustTarget, this, reinterpret_cast<int *>(readerWord));
    object->boundsMin.v = NormalizedW(boxMin).v;
    object->boundsMax.v = NormalizedW(boxMax).v;
    ExportCopySourceLess sourceLess;
    object->exportCopies.Sort(sourceLess);
    object->rootNode->AttachToObject();
    BuildExportValues(object);
    return object;
}

// From src/Rendering/0x00568270_GraphicsStructures_Object_ReleaseContents.cpp
// FUNCTION: 0x00568270
void GraphicsStructures::Object::ReleaseContents(void *object)
{
    Object *o = (Object *)object;
    if (o != 0)
    {
        Graphics::IBaseObject *b = o; // the IBaseObject sub-object (+8)
        unsigned int flags = b->GetFlags();
        if ((flags & 2) == 0 || o->rootNode != 0)
        {
            o->blueprint = 0;
            o->ClearAnimationArrays();
            o->renderableNodes.Clear(false);
            o->lightNodes.Clear(false);
            o->renderableNodes.Clear(false);
            o->emitters.Clear(false);
            CrustHookMap *m = o->crustMap;
            if (m != 0)
            {
                m->Tidy();
                ::operator delete(m);
                o->crustMap = 0;
            }
            if (o->physicsObject != 0)
            {
                delete o->physicsObject;
            }
            o->physicsObject = 0;
            o->rootNode->~ObjectNode();
            if (o->rootNode != 0)
            {
                delete o->rootNode;
            }
            o->rootNode = 0;
            o->SetFlagBits(2);
        }
    }
}

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;

typedef ECBase::ECDynArray<BlueprintPointer> BlueprintParts;

template __declspec(noinline) void std::_Sort(GraphicsStructures::ExportValue *, GraphicsStructures::ExportValue *, int,
                                              std::less<GraphicsStructures::ExportValue>);

// FUNCTION: 0x005683F0
template <> void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Clear()
{
    this->erase(this->begin(), this->end());
}

// FUNCTION: 0x00568430 std::vector<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::operator=
// FUNCTION: 0x00568570 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Assign

// FUNCTION: 0x00568590
GraphicsStructures::Object *GraphicsStructures::ObjectBlueprint::Instantiate(const ECBase::ECString &requestedName,
                                                                             unsigned int a, unsigned int b, int c,
                                                                             const BlueprintParts &parts)
{
    Object *object;
    {
        ECBase::ECString objectName(requestedName);
        if (objectName.empty())
        {
            ++instanceCount;
            objectName = name;
            unsigned int dot = objectName.find_first_of(L".", 0);
            if (dot != ECBase::ECString::npos)
                objectName = objectName.CheckedSubstring(0, dot);
            if (instanceCount > 1)
                objectName = objectName + static_cast<long>(instanceCount);
        }

        object = new Object(objectName, a, b, c, false);
    }
    object->boundsMin.v = NormalizedW(boxMin).v;
    object->boundsMax.v = NormalizedW(boxMax).v;

    object->boneNodes.Resize(intArraySize, 0);
    object->blueprint = BlueprintPointer(this);
    if (hasRemoteMaterial)
        object->remoteMaterial =
            new RemoteMaterial(object, remoteMaterialDecal, remoteMaterialTint, remoteMaterialFresnelFalloff,
                               remoteMaterialInvertFresnel, remoteMaterialAlpha);

    unsigned int bytes = rootNodeBlueprint->GetTreeSize(0);
    for (unsigned int i = 0; i < parts.size(); ++i)
        bytes += const_cast<BlueprintParts &>(parts)[i].Get()->rootNodeBlueprint->GetFilteredTreeSize();

    char *cursor = static_cast<char *>(::operator new(bytes));
    object->exportValues.resize(exportValueCount);
    unsigned int nodeIndex = 0;
    object->rootNode =
        rootNodeBlueprint->Instantiate(&cursor, &nodeIndex, object, 0, this, reinterpret_cast<int *>(readerWord));
    for (unsigned int j = 0; j < parts.size(); ++j)
        const_cast<BlueprintParts &>(parts)[j].Get()->ExpandObjectBounds(object, &cursor);
    object->parts.Assign(parts);

    if (faceFxActor && !object->GetFacialAnimationPlayer())
    {
        FacialAnimation::FacialAnimationPlayer *player = static_cast<FacialAnimation::FacialAnimationPlayer *>(
            FacialAnimation::FacialAnimationManager::Get()->CreatePlayer(faceFxActor));
        if (player)
            player->SetAnimatable(static_cast<FacialAnimation::IFaceAnimatable *>(object), true);
    }
    if (object->GetFlags() & 0x100)
    {
        Renderer::LightStateOwner *state =
            static_cast<Renderer::LightStateOwner *>(GraphicsStructuresManager::Get()->AcquireLightState());
        state->useOwnerBounds = true;
        state->SetMode(1);
        object->SetLightState(state);
    }

    object->rootNode->AttachToObject();
    BuildExportValues(object);
    ObjectNode *root = object->rootNode;
    root->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
    if (sortExportValues)
        std::sort(std::_Checked_base(object->exportValues.begin()), std::_Checked_base(object->exportValues.end()),
                  std::less<ExportValue>());
    return object;
}

// FUNCTION: 0x00568A30
GraphicsStructures::ObjectBlueprint::ObjectBlueprint()
    : meshNames(0), meshes(0), rootNodeBlueprint(0), faceFxActor(0), isReady(1), instanceCount(0), intArraySize(0),
      sortExportValues(false), exportValueCount(0), exports(0), hasRemoteMaterial(false),
      remoteMaterialInvertFresnel(false), remoteMaterialFresnelFalloff(1.0f),
      remoteMaterialTint(1.0f, 1.0f, 1.0f, 1.0f), remoteMaterialAlpha(0.0f), presimulateTime(0.0f),
      boxMin(0.0f, 0.0f, 0.0f, 0.0f), boxMax(0.0f, 0.0f, 0.0f, 0.0f), volume(0.0f), unk104(0)
{
}

class CAIEvent;
class Command;

template Command *Core::ListQueue<Command *>::PopFront();
template TwoDimArrayCache::Entry *Core::ListQueue<TwoDimArrayCache::Entry *>::PopFront();
template GraphicsStructures::ObjectNode *Core::ListQueue<GraphicsStructures::ObjectNode *>::PopFront();
template CAIEvent *Core::ListQueue<CAIEvent *>::PopFront();
