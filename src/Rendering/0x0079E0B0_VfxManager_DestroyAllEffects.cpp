extern "C" void __cdecl _invalid_parameter_noinfo();
class CCVisualEffect;
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned size() { return first == 0 ? 0 : (unsigned)(((int)last - (int)first) >> 2); }
    __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (first && i < size()) return ElementAt(i); return s_default; }
};
}
class VfxManager {
public:
    char pad0[0x48];
    ECBase::ECDynArray<CCVisualEffect*> effects;
    void DestroyEffect(CCVisualEffect* effect);
    void DestroyAllEffects();
};
// FUNCTION: 0x0079E0B0
void VfxManager::DestroyAllEffects()
{
    if (effects.first != 0) {
        unsigned count = ((int)effects.last - (int)effects.first) >> 2;
        if (count != 0) do {
            DestroyEffect(effects[count - 1]);
            --count;
        } while (count > 0);
    }
}
