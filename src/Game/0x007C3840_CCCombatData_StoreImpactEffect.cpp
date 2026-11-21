extern "C" void __cdecl _invalid_parameter_noinfo();

class CGameEffect {
public:
    virtual ~CGameEffect();
};
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void push_back(const T& value);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
    T* At(unsigned int index);
    void RemoveAt(unsigned int index);
};
}
class CCCombatData {
public:
    int pad0[0x68/4];
    ECBase::ECDynArray<CGameEffect*> impactEffects;
    void StoreImpactEffect(CGameEffect* effect);
};
// FUNCTION: 0x007C3840
void CCCombatData::StoreImpactEffect(CGameEffect* effect) {
    if (effect) {
        impactEffects.push_back(effect);
        if (impactEffects.size() > 5) {
            if (impactEffects[0]) {
                delete *impactEffects.At(0);
                *impactEffects.At(0) = 0;
            }
            impactEffects.RemoveAt(0);
        }
    }
}
