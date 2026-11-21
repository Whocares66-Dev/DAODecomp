extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GUI { namespace HeadPreset { struct ModelWeight { char pad0[8]; float weight; }; } }
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& At(int i) { if (first && (unsigned)i < size()) return ElementAt(i); return s_default; }
    static T s_default;
};
}
namespace GUI {
struct PaperdollData { char pad0[0x20]; ECBase::ECDynArray<HeadPreset::ModelWeight> arr; };
class GUIPaperdoll {
public:
    int FindMorphTarget(void* name);
    float GetMorphTargetWeight(void* name);
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
};
}
// FUNCTION: 0x007FF610
float GUI::GUIPaperdoll::GetMorphTargetWeight(void* name) {
    int idx = FindMorphTarget(name);
    if (idx < 0) return 0.0f;
    PaperdollData* h = field_0x1E4;
    ECBase::ECDynArray<HeadPreset::ModelWeight>* a = &h->arr;
    return a->At(idx).weight;
}

