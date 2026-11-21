extern "C" void __cdecl _invalid_parameter_noinfo();
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
struct wstring { int pad[7]; wstring& operator=(const wstring&); };
template<class T> struct vector {
    int unk0;
    T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (first != 0) { if (i < size()) return ElementAt(i); } return s_default; }
};
}
class SoundEventInstance { public: void SetReverbPresetName(const std::wstring&); };
class SoundEmitter {
public:
    void SetReverbPresetName(const std::wstring& name);
    std::wstring reverbPreset;
    unsigned char registered, dirty;
    short unk1E;
    std::vector<SoundEventInstance*> instances;
};
// FUNCTION: 0x005B76B0
void SoundEmitter::SetReverbPresetName(const std::wstring& name) {
    unsigned count = instances.size();
    for(unsigned i=0; i<count; ++i) instances[i]->SetReverbPresetName(name);
    reverbPreset = name;
}



