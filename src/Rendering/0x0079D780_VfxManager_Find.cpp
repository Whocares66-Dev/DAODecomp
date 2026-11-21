extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
class Attribute {
public:
    int pad0[3];
    int unkC;
    int Get();
};
}

class CCVisualEffect {
public:
    int unk0;
    SmartData::Attribute field_0x4;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* begin;
    T* end;
    static T s_default;

    __forceinline unsigned Size()
    {
        unsigned count = 0;
        if (begin)
            count = (unsigned)(end - begin);
        return count;
    }

    __forceinline T& ElementAt(unsigned i)
    {
        if (!(i < Size()))
            _invalid_parameter_noinfo();
        return begin[i];
    }

    __forceinline T* At(unsigned i)
    {
        if (i < Size())
            return &ElementAt(i);
        return &s_default;
    }
};
}

class VfxManager {
public:
    int pad0[0x48 / 4];
    ECBase::ECDynArray<CCVisualEffect*> effects;
    CCVisualEffect* Find(unsigned int id);
};

// FUNCTION: 0x0079D780
CCVisualEffect* VfxManager::Find(unsigned int id)
{
    CCVisualEffect* result = 0;
    unsigned i = 0;
    for (;;) {
        if (i >= effects.Size())
            break;
        if ((*effects.At(i))->field_0x4.Get() == id) {
            result = *effects.At(i);
            break;
        }
        ++i;
    }
    return result;
}
