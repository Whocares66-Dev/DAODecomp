// The original translation unit of the object 0x0069F5E0..0x0069F6A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SoundEmitter.h"
#include "SoundEventInstance.h"
#include "SoundManager.h"
#include "Quaternion.h"
#include "Graphics/ISceneInstance.h"
#include "AnimBase.h"
#include "AnimBaseVFX.h"
#include "Animation/KeyedEntryList.h"
#include "CAppearance.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "GraphicsStructures/Object.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GdaTables.h"
#include "Math/Vector4f.h"
#include "Multithreading/ScopedLock.h"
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

#include "CommandParameterBlock.h"

// FUNCTION: 0x0069F5E0
void SoundEmitter::SetPosition(const Math::Vector4f *pos)
{
    if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&position), reinterpret_cast<const Vector3 *>(pos)))
    {
        position.v = pos->v;
        dirty = 1;
    }
}

// From src/Animation/0x0069F620_AnimBase_SetWeightRequest.cpp
// FUNCTION: 0x0069F620
void AnimBase::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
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

// FUNCTION: 0x0069F670
CommandParameterBlock::CommandParameterBlock()
{
    unkC = 1.0f;
    unk0 = 0;
    unk4 = 0;
    unk8 = 1;
}
