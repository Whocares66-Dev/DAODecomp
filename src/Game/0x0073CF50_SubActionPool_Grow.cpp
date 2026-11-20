namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[0x20 / 4];
};
}

namespace std {
template <class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void resize(unsigned int n);
    void push_back(const T& value);
};
}

class SubAction;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    void* GetAt(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    void resize(unsigned int n);
    int pad0;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

void* __cdecl operator_new(unsigned int size);

class SubActionPool {
public:
    SubActionPool(unsigned int count);
    ~SubActionPool();
    unsigned char Grow(unsigned int count);
    std::vector<void*> blocks;
    ECBase::ECDynArray<SubAction*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x0073CF50
unsigned char SubActionPool::Grow(unsigned int count)
{
    if (count <= 1) {
        count = 1;
    }
    SubAction* p = (SubAction*)operator_new(count << 5);
    if (p == 0) {
        return 0;
    }
    blocks.push_back((void*)p);
    unsigned int used = records.size();
    records.resize(used + count);
    for (unsigned int i = 0; i < count; i++, p = (SubAction*)((char*)p + 0x20)) {
        *(SubAction**)records.GetAt(used + i) = p;
    }
    return 1;
}
