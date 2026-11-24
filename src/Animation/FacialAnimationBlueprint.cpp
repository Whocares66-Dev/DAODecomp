#include "../../include/FacialAnimation/FacialAnimationBlueprint.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
void __cdecl _invalid_parameter_noinfo();
namespace FacialAnimation {
struct BoneNode {
    BoneNode* unk0;
    BoneNode* unk4;
    char pad8[0x1c];
    int boneIndex;
};
struct BoneFindResult {
    BoneNode* first;
    BoneNode* second;
    bool found;
};
}
template<class T> unsigned char StringMap<T>::Insert(const ECBase::ECString& key, const unsigned& value) {
    struct Pair {
        ECBase::ECString first;
        unsigned second;
        Pair(const ECBase::ECString& k, unsigned v) : first(k), second(v) {}
    };
    Pair p(key, value); int out[3];
    return *((unsigned char*)insert(out, &p)+8);
}
// From src/Animation/0x0084D4F0_FacialAnimation_FacialAnimationBlueprint_FacialAnimationBlueprint.cpp

// FUNCTION: 0x0084D4F0
FacialAnimation::FacialAnimationBlueprint::FacialAnimationBlueprint(OC3Ent::Face::FxActor* param) : actor(param), boneIndices(0) {
 ECBase::ECString defaultName(L"default_");
 unsigned pos = defaultName.size();
 for (unsigned i = 0; i < param->count; ++i) {
  OC3Ent::Face::FxName* name = param->GetBoneName(i);
  OC3Ent::Face::FxString& text = name->GetAsString();
  ECBase::ECString key(text.Substring(pos, 0xffffffff).ToWide().GetData());
  boneIndices.Insert(key, i);
 }
}

// From src/Animation/0x0084D660_FacialAnimation_FacialAnimationBlueprint_GetMemoryFootprint.cpp

// FUNCTION: 0x0084D660
void FacialAnimation::FacialAnimationBlueprint::GetMemoryFootprint(int* bytes, int* other)
{
    *bytes += sizeof(*this);
    StringMap<int>::Position pos = boneIndices.FirstPosition();
    while (pos.second) {
        *bytes += boneIndices.GetKey(pos).size() * sizeof(wchar_t) + sizeof(int);
        boneIndices.Next(pos);
    }
}

// From src/Animation/0x0084D6D0_FacialAnimation_FacialAnimationBlueprint_GetBoneIndex.cpp
// FUNCTION: 0x0084D6D0
int FacialAnimation::FacialAnimationBlueprint::GetBoneIndex(void* name)
{
    FacialAnimation::BoneFindResult r;
    boneIndices.find_pair(&r, name);
    if (!r.found) {
        return -1;
    }

    FacialAnimation::BoneNode* first = ((volatile FacialAnimation::BoneFindResult&)r).first;
    if (first == 0) {
        _invalid_parameter_noinfo();
    }
    FacialAnimation::BoneNode* second = ((volatile FacialAnimation::BoneFindResult&)r).second;
    if (second == first->unk4) {
        _invalid_parameter_noinfo();
    }
    return second->boneIndex;
}

// From src/Animation/0x0084D720_FacialAnimation_FacialAnimationBlueprint_FacialAnimationBlueprint.cpp
// FUNCTION: 0x0084D720
FacialAnimation::FacialAnimationBlueprint::~FacialAnimationBlueprint()
{
    boneIndices.Reset();
}



