#include "Graphics/ISceneInstance.h"
#include "AnimBase.h"
#include "AnimBaseVFX.h"
#include "Animation/KeyedEntryList.h"
#include "CAppearance.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "GraphicsStructures/Object.h"
#include "SoundEventInstance.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Quaternion.h"
#include "SoundEmitter.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GdaTables.h"
#include "Math/Vector4f.h"
#include "Multithreading/ScopedLock.h"
#include "SoundManager.h"
#include "Math/Float4.h"
#include <windows.h>
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "AnimBaseHead.h"
#include "AnimBaseParts.h"
#include "CRules.h"
#include "ECResMan/ResMan.h"
#include "LodManager.h"
#include "Map.h"
#include "Resources.h"
#include "Gff4/StructReader.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Physics/PhysicsObject.h"
#include "dao_vc8_intrin.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Graphics/MaterialStateOverride.h"
#include "AnimTbi.h"
#include "TintBlock.h"
#include "AnimBase/TreeClipCache.h"
#include <new>

extern ECBase::ECString g_emptyString;

extern char DAT_00adef14[];

static __forceinline int NodeLength(const ECBase::ECString &tree, AnimBase *self, void *name)
{
    Graphics::IAnimatable *node = self->modelLods->currentModel->AsAnimatable();
    int r = (int)(node->GetClipLength((ECBase::ECString *)name, &tree) * 1000.0);
    return r;
}

static __forceinline void SetNamedAnimation(AnimBase *self, int animId, float blend, const ECBase::ECString &name,
                                            const ECBase::ECString &treeName)
{
    self->SetCurrentAnimation(animId, 1.0f, blend, 0.0f, (void *)&name, (void *)&treeName, true);
}

template <> void std::vector<Math::Float4>::push_back(const Math::Float4 &value);
template <> void ECBase::PoolString::resize(ECBase::PoolString::size_type);
template <> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;
template <> std::vector<TintBlock>::size_type std::vector<TintBlock>::size() const;

static __forceinline void SetVector4Array(Graphics::IRenderableNode *node, const ECBase::ECString &name,
                                          ECBase::ECDynArray<Math::Float4> *values)
{
    static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
        ->SetVector4ArrayParameter((ECBase::ECString *)&name, values, false);
}

extern CRules *g_rules;

extern const unsigned int DAT_00AF046C;

static __forceinline const Vector3 &GetZeroVector()
{
    __pragma(inline_depth(0)) const Vector3 &z = Vector3::Zero();
    __pragma(inline_depth(255)) return z;
}

static __forceinline const ECBase::ECString &TreeNameAt(ECBase::ECDynArray<ECBase::ECString> &names, unsigned int i)
{
    ECBase::ECString *begin = (ECBase::ECString *volatile &)names.RawFirstRef();
    unsigned int count = begin == 0 ? 0 : (unsigned int)(names.RawLastRef() - begin);
    if (i < count)
    {
        return *((ECBase::ECString *volatile &)names.RawFirstRef() + i);
    }
    return ECBase::ECDynArray<ECBase::ECString>::s_default;
}

static __forceinline int ReadEventListOffset(unsigned int offset, char *data)
{
    void *base = reinterpret_cast<void *>(offset);
    int __based(base) *value = (int __based(base) *)(unsigned int)data;
    return *value;
}

static __forceinline Gff4::ListReader ReadEventList(Gff4::StructReader &reader, Gff4::Field *field)
{
    Gff4::ListReader result;
    int offset;
    if (field && (offset = ReadEventListOffset(field->unk08, reader.dataPtr)) != -1)
    {
        result.elementType = static_cast<unsigned short>(field->typeWord);
        result.imageAddress = reinterpret_cast<int>(reader.image);
        result.base = reinterpret_cast<char *>(reader.image) + reader.image->dataBase + offset;
        result.imageSize = reader.imageSize;
    }
    else
    {
        result.base = 0;
        result.imageAddress = 0;
        result.imageSize = 0;
        result.elementType = static_cast<unsigned int>(-1);
    }
    return result;
}

static __forceinline bool HasTreeSuffix(const ECBase::ECString &name, const wchar_t *extension)
{
    ECBase::ECString suffix(extension);
    return name.EndsWithNoCase(suffix, 4);
}

// From src/Animation/0x0069F620_AnimBase_SetWeightRequest.cpp
// FUNCTION: 0x0069F620
void AnimBase::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
}

// From src/Animation/0x006A1180_AnimBase_LoadAppearanceModels.cpp
// FUNCTION: 0x006A1180
bool AnimBase::LoadAppearanceModels(void *animBase, void *nameList, int mask, int unused, void *appearance)
{
    AnimBase *self = (AnimBase *)animBase;
    void *g = 0;
    Math::Vector4f position;
    Math::Vector4f rotation;
    volatile bool result;
    unsigned int key;

    key = 0xffffffff;
    if (appearance != 0)
    {
        CAppearance *ap = static_cast<CAppearance *>(appearance);
        if (ap->originalAppearanceType == ap->appearanceType)
        {
            g = KeyedEntryList::TakeByKey(mask, &key);
        }
        else
        {
            KeyedEntryList::Replace(mask, self->modelLods->currentModel, self->ownerLodLevel);
        }
    }
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    rotation.w = 1.0f;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    bool success = self->LoadModels(nameList, mask, mask, 2, &position.x, &rotation.x, unused, g);
    result = success;
    if (g != 0 && key != 0xffffffff)
    {
        self->SetOwnerLodLevel(key);
        return result;
    }
    return success;
}

// FUNCTION: 0x006A1470
bool __cdecl AnimBase::LoadAppearanceTree(AnimBase *animBase, int row, int arg3, unsigned int columnHash,
                                          unsigned char gender, unsigned char gender2, unsigned char isOverride)
{
    ECBase::ECString oldTree;
    ECBase::ECString newTree;
    bool hasOld = g_rules->GetString(2, row, columnHash, &oldTree);
    bool hasNew = g_rules->GetString(2, arg3, columnHash, &newTree);
    bool changed = false;

    if (hasOld && gender2 == 2 && oldTree.size() != 0)
    {
        unsigned int idx = oldTree.find(L'.', 0);
        if (idx != 0xffffffff)
        {
            ECBase::ECString femTree = oldTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(&femTree))
            {
                oldTree = femTree;
            }
        }
    }
    if (hasNew && gender == 2 && newTree.size() != 0)
    {
        unsigned int idx = newTree.find(L'.', 0);
        if (idx != 0xffffffff)
        {
            ECBase::ECString femTree = newTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(&femTree))
            {
                newTree = femTree;
            }
        }
    }
    bool diff = oldTree != &newTree;
    int position = 0;
    if (hasOld && (!hasNew || diff))
    {
        position = animBase->FindTreeIndex(oldTree);
        animBase->RemoveTree(&oldTree, 0xf);
        changed = true;
    }
    if (hasNew)
    {
        unsigned int flags = 0x0f;
        if (isOverride != 0)
        {
            flags = 0x1f;
        }
        animBase->AddTree(newTree, flags);
        if (changed)
        {
            animBase->SetBlendTreePriority(&newTree, position);
        }
        changed = true;
    }
    return changed;
}

// From src/Animation/0x00A385B0_AnimBase_ClipEventsEntry_ClipEventsEntry.cpp
// FUNCTION: 0x00A385B0
AnimBase::ClipEventsEntry::ClipEventsEntry(const ECBase::ECString &clipName, unsigned id)
    : listData(0), listImage(0), listImageSize(0), listType(0), animId(id), valid(0)
{
    resource = Resources::Find((void *)&(clipName + L".evt"), DAT_00AF046C);
    if (resource.resource)
    {
        unsigned size = resource.Size();
        Gff4::ImageView view;
        view.data = resource.Data();
        view.size = size;
        if (view.IsValid())
        {
            Gff4::StructReader sr = view.GetRootStructReader();
            Gff4::Field *fld = sr.GetTemplateView().FindFieldById(0xfb4);
            *reinterpret_cast<Gff4::ListReader *>(&listData) = ReadEventList(sr, fld);
            if (listData)
            {
                valid = 1;
                unsigned idx = const_cast<ECBase::ECString &>(clipName).rfind(L".");
                unsigned count = clipName.size() - idx - 1;
                name = const_cast<ECBase::ECString &>(clipName).Right(count);
            }
        }
    }
}

static __forceinline TintBlock *OverrideAtChest(ECBase::ECDynArray<TintBlock> *vec, const volatile unsigned int &i,
                                                unsigned int offset)
{
    TintBlock *first = vec->RawFirst();
    if (first != 0)
    {
        unsigned int n = static_cast<unsigned int>(vec->RawLast() - first);
        if (i < n)
        {
            return reinterpret_cast<TintBlock *>(reinterpret_cast<char *>((TintBlock *volatile &)vec->RawFirstRef()) +
                                                 offset);
        }
    }
    return &ECBase::ECDynArray<TintBlock>::s_default;
}

static __forceinline TintBlock *OverrideChecked(ECBase::ECDynArray<TintBlock> *vec, unsigned int i, unsigned int offset)
{
    unsigned int count = vec->RawFirst() ? static_cast<unsigned int>(vec->RawLast() - vec->RawFirst()) : 0;
    if (i >= count)
    {
        _invalid_parameter_noinfo();
    }
    return reinterpret_cast<TintBlock *>(reinterpret_cast<char *>(vec->RawFirst()) + offset);
}

static __forceinline TintBlock *OverrideAt(ECBase::ECDynArray<TintBlock> *vec, unsigned int i, unsigned int offset)
{
    unsigned int n = vec->RawFirst() ? static_cast<unsigned int>(vec->RawLast() - vec->RawFirst()) : 0;
    if (i < n)
    {
        return OverrideChecked(vec, i, offset);
    }
    return &ECBase::ECDynArray<TintBlock>::s_default;
}

static __forceinline void StripAnbSuffix(ECBase::ECString &s)
{
    if (s.EndsWithNoCase(L".anb", 4))
    {
        s.resize(s.size() - 4);
    }
}

static __forceinline void SetHeraldryTexture(const ECBase::ECString &name, ECBase::ECDynArray<void *> &list,
                                             unsigned int index, void *texture)
{
    void **p = reinterpret_cast<void **>(list.At(index));
    static_cast<Graphics::MaterialObjectInstance *>(static_cast<Graphics::IRenderableNode *>(*p)->GetMaterialInstance())
        ->SetTextureParameter(name, *static_cast<const ECBase::ECString *>(texture));
}

static __forceinline void SetGoreThreshold(Graphics::MaterialObjectInstance *mo, const ECBase::ECString &name,
                                           float *value)
{
    mo->SetFloatParameter((void *)&name, value, false);
}

template <> void WStringMap<void *>::Map::_Mybase::const_iterator::_Inc();
template <>
WStringMap<void *>::Map::_Mybase::iterator WStringMap<void *>::Map::_Mybase::erase(
    WStringMap<void *>::Map::_Mybase::iterator);
template <>
std::multimap<ECBase::ECString, void *>::_Mybase::iterator std::multimap<ECBase::ECString, void *>::_Mybase::erase(
    std::multimap<ECBase::ECString, void *>::_Mybase::iterator,
    std::multimap<ECBase::ECString, void *>::_Mybase::iterator);
