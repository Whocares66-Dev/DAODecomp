#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
class CreatureProperty;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    unsigned Count() const;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T* At(unsigned i) const;
};
}

class CreatureProperty {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void ClearModified();
};

class CreatureProperties {
public:
    ECBase::ECDynArray<CreatureProperty*> properties;
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    bool dirty;
    void ClearAllModified();
};

namespace ECBase {
template <class T>
__forceinline unsigned ECDynArray<T>::Count() const {
    if (!first) return 0;
    return (unsigned)(last-first);
}

template <class T>
__forceinline T* ECDynArray<T>::At(unsigned i) const {
    if (i < size()) return &const_cast<ECDynArray*>(this)->operator[](i);
    return &s_default;
}
}

// FUNCTION: 0x00795DA0
void CreatureProperties::ClearAllModified()
{
    unsigned short n = properties.Count();
    _ReadWriteBarrier();
    if (n > 0) {
        unsigned i = 0;
        unsigned count = n;
        do {
            if (*properties.At(i) != 0) {
                (*properties.At(i))->ClearModified();
            }
            ++i;
            --count;
        } while (count != 0);
    }
}



