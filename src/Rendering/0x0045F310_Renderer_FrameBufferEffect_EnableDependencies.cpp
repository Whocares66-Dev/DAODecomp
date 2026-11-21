namespace Renderer {

class FrameBufferEffect;

}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& AtOrDefault(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
}; }

namespace Renderer {

class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
    void UpdateDependencies(unsigned int flags);
    void EnableDependencies();
private:
    char pad0[4];
    unsigned char enabled;
    char pad1[0x70 - 5];
    std::vector<FrameBufferEffect*> requirements;
};

}

// FUNCTION: 0x0045F310
void Renderer::FrameBufferEffect::EnableDependencies() {
    unsigned int count;
    if (requirements.first == 0) {
        count = 0;
    } else {
        count = requirements.last - requirements.first;
    }
    for (unsigned i = 0; i < count; ++i) {
        FrameBufferEffect* effect = requirements.AtOrDefault(i);
        if (!effect->enabled) {
            effect->SetEnabled(true);
            effect->UpdateDependencies(1);
        }
    }
}
