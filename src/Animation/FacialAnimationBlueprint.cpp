#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "ECBase/ECStringHashParams.h"
#include "OC3Ent/Face/FxString.h"

#include "OC3Ent/Face/FxActor.h"

typedef StringMap<unsigned int, ECBase::ECString>::Map BoneHashMap;
template <> std::pair<BoneHashMap::iterator, bool> BoneHashMap::_Mybase::insert(const BoneHashMap::value_type &);

// Visible COMDAT body: lets VC8 see that result does not escape, keeping its
// container/node in esi/edi across _invalid_parameter_noinfo in GetBoneIndex
// (0x0084D6D0), while matching MaterialParameterNames.cpp's StringMap::FUN_004C5BF0.
template <>
inline __declspec(noinline) StringMap<unsigned int, ECBase::ECString>::Cursor StringMap<
    unsigned int, ECBase::ECString>::FUN_004C5BF0(const ECBase::ECString &key)
{
    Cursor result;
    BoneHashMap::iterator entry = map.find(key);
    if (entry != map.end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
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
    for (unsigned i = 0; i < param->bones.bones.count; ++i)
    {
        unsigned offset = i * sizeof(OC3Ent::Face::FxMasterBoneListEntry);
        offset += (unsigned)param->bones.bones.data;
        OC3Ent::Face::FxString &text = ((OC3Ent::Face::FxMasterBoneListEntry *)offset)->bone.name.GetAsString();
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
    StringMap<unsigned int, ECBase::ECString>::Cursor r =
        boneIndices.FUN_004C5BF0(*static_cast<const ECBase::ECString *>(name));
    if (!r.second)
    {
        return -1;
    }
    return (int)r.first->second;
}

// From
// src/Animation/0x0084D720_FacialAnimation_FacialAnimationBlueprint_FacialAnimationBlueprint.cpp
// FUNCTION: 0x0084D720
FacialAnimation::FacialAnimationBlueprint::~FacialAnimationBlueprint()
{
    boneIndices.map.clear();
}

// the exe folds this body with Stub::GetDword_0x14 (0x0041F060)
unsigned int FacialAnimation::FacialAnimationBlueprint::vf0C()
{
    return boneIndices.map.size();
}
