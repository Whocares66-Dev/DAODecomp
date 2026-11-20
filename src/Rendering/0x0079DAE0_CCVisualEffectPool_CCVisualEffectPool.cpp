extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray {
    static T s_default;
};
}

void __cdecl operator_delete(void* p);

namespace std {
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned int inl_size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < inl_size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& At(unsigned int i) {
        if (i < inl_size()) return (*this)[i];
        return *(T*)&ECBase::ECDynArray<void*>::s_default;
    }
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    ~Mutex();
};
}

class CCVisualEffect;

class CCVisualEffectPool {
public:
    std::vector<void*> blocks;
    std::vector<CCVisualEffect*> slots;
    unsigned int inUse;
    Multithreading::Mutex mutex;

    ~CCVisualEffectPool();
    void ReleaseAll();
};

// FUNCTION: 0x0079DAE0
CCVisualEffectPool::~CCVisualEffectPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (blocks.size() > 0) {
        do {
            operator_delete(blocks.At(i));
            ++i;
        } while (i < blocks.size());
    }
}
