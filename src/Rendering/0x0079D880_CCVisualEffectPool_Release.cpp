extern "C" void __cdecl _invalid_parameter_noinfo();

class CCVisualEffect {
public:
    virtual ~CCVisualEffect();
};

namespace Core {
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};
}

namespace ECBase {
template<class T> struct ECDynArray : public Core::Core {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[8];
};

class ScopedLock {
public:
    int pad[2];
    ScopedLock(Mutex* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

class CCVisualEffectPool {
public:
    char pad0[0x10];
    ECBase::ECDynArray<CCVisualEffect*> slots;
    unsigned int inUse;
    Multithreading::Mutex mutex;

    void Release(void* effectSlot);
};

// FUNCTION: 0x0079D880
void CCVisualEffectPool::Release(void* effectSlot)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    idx = slots.VectorIndexOf((unsigned int*)effectSlot);
    if (idx == 0xffffffff)
        return;
    if (idx >= inUse)
        return;
    CCVisualEffect** slot = (CCVisualEffect**)effectSlot;
    (*slot)->~CCVisualEffect();
    inUse = inUse - 1;
    *slots.At(idx) = *slots.At(inUse);
    *slots.At(inUse) = *slot;
    *slot = 0;
}
