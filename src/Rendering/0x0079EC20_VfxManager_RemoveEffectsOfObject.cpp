extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SmartData {
class Attribute {
public:
    int Get();
    int pad0[3];
    int unkC;
};
}

class CCVisualEffect {
public:
    char pad0[4];
    SmartData::Attribute field_0x4;
    char pad1[0x43c];
    unsigned int owner;
    unsigned int crustTarget;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned int size() {
        return first == 0 ? 0 : (unsigned int)(((int)last - (int)first) >> 2);
    }
    T& ElementAt(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& operator[](unsigned int i) {
if (first && i < size()) return ElementAt(i);
        return s_default;
    }
};
}

class VfxManager {
public:
    char pad0[0x48];
    ECBase::ECDynArray<CCVisualEffect*> effects;
    void Remove(unsigned int id, bool flag);
    void DestroyEffect(CCVisualEffect* effect);
    void RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully);
};

// FUNCTION: 0x0079EC20
void VfxManager::RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully)
{
    if (effects.first != 0) {
        unsigned int n = ((int)effects.last - (int)effects.first) >> 2;
        if (n != 0) do {
            n--;
            CCVisualEffect* effect = effects[n];
            if (effect->owner == objectId || effect->crustTarget == objectId) {
                if (stopGracefully) {
                    Remove(effect->field_0x4.Get(), false);
                }
                else {
                    DestroyEffect(effect);
                }
            }
        } while (n > 0);
    }
}



