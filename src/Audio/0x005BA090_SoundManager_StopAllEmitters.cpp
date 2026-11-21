extern "C" void __cdecl _invalid_parameter_noinfo();
class SoundEmitter { public: void StopAllInstances(); };
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& ElementAt(unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T* GetOrDefault(unsigned i) {
        if (first != 0) {
            if (i < size()) return &ElementAt(i);
        }
        return &s_default;
    }
};
}
class SoundManager {
public:
    char pad0[0xe4];
    std::vector<SoundEmitter*> emitters;
    void StopAllEmitters();
};
// FUNCTION: 0x005BA090
void SoundManager::StopAllEmitters() {
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i) {
        SoundEmitter* e = *emitters.GetOrDefault(i);
        if (e) e->StopAllInstances();
    }
}
