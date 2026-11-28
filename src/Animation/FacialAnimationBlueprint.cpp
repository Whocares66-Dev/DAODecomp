#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "OC3Ent/Face/FxString.h"

namespace OC3Ent
{
namespace Face
{
class FxName
{
  public:
    FxString &GetAsString();
};
class FxActor
{
  public:
    char pad[16];
    char *entries;
    int unk14;
    unsigned count;
    __forceinline FxName *GetBoneName(unsigned index)
    {
        unsigned offset = index * 0x58;
        offset += (unsigned)entries;
        return (FxName *)(offset + 4);
    }
};
} // namespace Face
} // namespace OC3Ent

namespace FacialAnimation
{
struct BoneFindResult
{
    StringMap<unsigned int, ECBase::ECString>::Map::iterator it;
    bool found;
};
// 0x004C5BF0: address library names this
// stdext::hash_map<std::wstring,?>::find_pair, which does not exist on real VC8
// stdext::hash_map (it is really StringMap::Find).
struct BoneMapHelper : StringMap<unsigned int, ECBase::ECString>::Map
{
    BoneFindResult FUN_004C5BF0(const ECBase::ECString &key);
};
} // namespace FacialAnimation

typedef StringMap<unsigned int, ECBase::ECString>::Map BoneHashMap;
template <> std::pair<BoneHashMap::iterator, bool> BoneHashMap::_Mybase::insert(const BoneHashMap::value_type &);
template <> BoneHashMap::iterator BoneHashMap::_Mybase::lower_bound(const ECBase::ECString &);

// Visible body: lets VC8 see that r does not escape, keeping r.it's
// container/node in esi/edi across _invalid_parameter_noinfo in GetBoneIndex
// (0x0084D6D0).
FacialAnimation::BoneFindResult FacialAnimation::BoneMapHelper::FUN_004C5BF0(const ECBase::ECString &key)
{
    BoneFindResult r;
    r.found = false;
    iterator i = find(key);
    if (i != end())
    {
        r.found = true;
        r.it = i;
    }
    return r;
}

// Visible body in this TU (0x0084D460 sits immediately before 0x0084D4F0 in the
// exe): lets VC8 see that Insert does not mutate the loop counter passed by
// const reference.
template <class T, class K> bool StringMap<T, K>::Insert(const K &key, const T &value)
{
    return map.insert(typename Map::value_type(key, value)).second;
}

// From
// src/Animation/0x0084D4F0_FacialAnimation_FacialAnimationBlueprint_FacialAnimationBlueprint.cpp
// FUNCTION: 0x0084D4F0
FacialAnimation::FacialAnimationBlueprint::FacialAnimationBlueprint(OC3Ent::Face::FxActor *param)
    : actor(param), boneIndices(0)
{
    ECBase::ECString defaultName(L"default_");
    unsigned pos = defaultName.size();
    for (unsigned i = 0; i < param->count; ++i)
    {
        OC3Ent::Face::FxName *name = param->GetBoneName(i);
        OC3Ent::Face::FxString &text = name->GetAsString();
        ECBase::ECString key(text.Substring(pos, 0xffffffff).ToWide().GetData());
        boneIndices.Insert(key, i);
    }
}

// From
// src/Animation/0x0084D660_FacialAnimation_FacialAnimationBlueprint_GetMemoryFootprint.cpp
// FUNCTION: 0x0084D660
void FacialAnimation::FacialAnimationBlueprint::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes += sizeof(*this);
    StringMap<unsigned int, ECBase::ECString>::Cursor pos = boneIndices.First();
    while (pos.second)
    {
        const ECBase::ECString &key = pos.second ? pos.first->first : boneIndices.name;
        *bytes += key.size() * sizeof(wchar_t) + sizeof(int);
        boneIndices.Next(pos);
    }
}

// From
// src/Animation/0x0084D6D0_FacialAnimation_FacialAnimationBlueprint_GetBoneIndex.cpp
// FUNCTION: 0x0084D6D0
int FacialAnimation::FacialAnimationBlueprint::GetBoneIndex(void *name)
{
    FacialAnimation::BoneFindResult r =
        ((FacialAnimation::BoneMapHelper *)&boneIndices.map)->FUN_004C5BF0(*(const ECBase::ECString *)name);
    if (!r.found)
    {
        return -1;
    }
    return (int)r.it->second;
}

// From
// src/Animation/0x0084D720_FacialAnimation_FacialAnimationBlueprint_FacialAnimationBlueprint.cpp
// FUNCTION: 0x0084D720
FacialAnimation::FacialAnimationBlueprint::~FacialAnimationBlueprint()
{
    boneIndices.map.clear();
}
