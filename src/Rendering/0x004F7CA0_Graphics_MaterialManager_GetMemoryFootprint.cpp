#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Multithreading {

class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
class SynchSafePointer {
public:
    int unk[2];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

class Stub {
public:
    Graphics::IMemoryFootprint* GetDword_0x0();
};

extern int DAT_00C30988;

namespace std {
template<class T>
struct vector {
    int pad0;
    T* first;
    T* last;
    int pad3;
    static T s_default;
    ~vector();
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline T& AtOrDefault(unsigned int pos) {
        if (first == 0 || pos >= size())
            return s_default;
        return (*this)[pos];
    }
};
}

namespace Graphics {

class MaterialManager : public IMemoryFootprint {
public:
    std::vector<Multithreading::SynchSafePointer> IMemoryFootprint_data;
    Multithreading::Mutex lock;
    virtual ~MaterialManager();
    virtual void GetMemoryFootprint(int* main, int* other);
    virtual void PurgeExpired();
};

}

// FUNCTION: 0x004F7CA0
void Graphics::MaterialManager::GetMemoryFootprint(int* main, int* other)
{
    int a, b;
    Multithreading::ScopedLock guard(&lock, true);
    *main = 0;
    *other = 0;
    *main = *main + 0x34;
    *main = *main + DAT_00C30988 * 2;
    int count = (int)IMemoryFootprint_data.size();
    for (int i = 0; i < count; ++i) {
        if (IMemoryFootprint_data.AtOrDefault(i).unk[0] != 0) {
            Graphics::IMemoryFootprint* m = ((Stub*)&IMemoryFootprint_data.AtOrDefault(i))->GetDword_0x0();
            m->GetMemoryFootprint(&a, &b);
            *main = *main + a;
            *other = *other + b;
        }
    }
}
