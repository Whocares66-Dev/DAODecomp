extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
};

template<class T> class ECDynArray {
public:
    static T s_default;
};
template<class T> T ECDynArray<T>::s_default;
}

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual void vf00();
    virtual void vf04();
    virtual ECBase::ECString* vf08();
};

class GraphicsStructuresManager {
public:
    char pad0[0x7c];
    Object** list7C;
    Object** list80;
    char pad1[0x88 - 0x84];
    int mutex88;
    void* FindByName(void* name);
    __forceinline Object** ElemAt(unsigned i) {
        if (i < size())
            return &at(i);
        return &ECBase::ECDynArray<Object*>::s_default;
    }
    __forceinline Object*& at(unsigned pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(list7C + pos);
    }
    __forceinline unsigned size() { return list7C == 0 ? 0 : (unsigned)(list80 - list7C); }
};
}

// FUNCTION: 0x005738F0
void* GraphicsStructures::GraphicsStructuresManager::FindByName(void* name)
{
    Multithreading::ScopedLock lock(&mutex88, false);
    lock.Lock(-1);
    unsigned count = size();
    for (unsigned i = 0; i < count; ++i) {
        if (ElemAt(i)[0]->vf08()->EqualsNoCase((ECBase::ECString*)name)) {
            return *ElemAt(i);
        }
    }
    return 0;
}
