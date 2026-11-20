namespace std { struct wstring; }

namespace stdext {
template<class K, class V>
struct hash_map {
    void find_pair(void* out, void* key);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace FacialAnimation {

struct BoneNode {
    BoneNode* unk0;
    BoneNode* unk4;
    char pad8[0x1c];
    int boneIndex;   // +0x24
};

struct BoneFindResult {
    BoneNode* first;
    BoneNode* second;
    bool found;
};

class FacialAnimationBlueprint {
public:
    int GetBoneIndex(void* name);
private:
    char pad0[8];
    stdext::hash_map<std::wstring, int> boneMap;
};

}

// FUNCTION: 0x0084D6D0
int FacialAnimation::FacialAnimationBlueprint::GetBoneIndex(void* name)
{
    FacialAnimation::BoneFindResult r;
    boneMap.find_pair(&r, name);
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



