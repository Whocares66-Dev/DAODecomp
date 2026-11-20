namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[2];
};
}

namespace std {
template<class T>
class vector {
public:
    unsigned size();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned count() const { return first == 0 ? 0 : (unsigned)(last - first); }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T* At(unsigned i) { if (i < size()) return &(*this)[i]; return &s_default; }
};
}

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace ECResMan {
class TaskPool {
public:
    ~TaskPool();
    void ReleaseAll();
    std::vector<void*> unk00;
    std::vector<void*> unk10;
    int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x004E9FD0
ECResMan::TaskPool::~TaskPool()
{
    ReleaseAll();
    unsigned i = 0;
    if (unk00.size() > 0) {
        do {
            ECMemory::operator_delete(*((ECBase::ECDynArray<void*>*)&unk00.first)->At(i));
            ++i;
        } while (i < unk00.size());
    }
}
