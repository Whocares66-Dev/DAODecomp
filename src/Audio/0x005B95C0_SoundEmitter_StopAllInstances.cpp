extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (first != 0) { if (i < size()) return ElementAt(i); } return s_default; }
};
}
class SoundEventInstance { public: bool Stop(unsigned char immediate); };
class SoundEmitter { public:
    void StopAllInstances();
    int pad0[7]; unsigned char registered, dirty; short unk1E;
    std::vector<SoundEventInstance*> instances;
};
// FUNCTION: 0x005B95C0
void SoundEmitter::StopAllInstances() {
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i) {
        SoundEventInstance* inst = instances[i];
        if (inst) inst->Stop(0);
    }
    dirty = 0;
}
