extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class Material; }
namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
};
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
private:
    int pad[2];
};
template<class T> class SynchSafePointer {
public:
    T* ptr; int unk4;
};
}

namespace std {
template<class T>
struct vector {
    int pad0;
    T* first;
    T* last;
    int pad1;
    static T s_default;
    void erase_at(unsigned int index);
    ~vector();
    __forceinline int size() const { if (first == 0) return 0; return (int)(last-first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& AtOrDefault(unsigned i) {
        if (first == 0 || i >= size()) return s_default;
        return (*this)[i];
    }
};
}

namespace Graphics {

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialManager : public IMemoryFootprint {
public:
    std::vector<Multithreading::SynchSafePointer<Graphics::Material> > IMemoryFootprint_data;
    Multithreading::Mutex lock;
    MaterialManager();
    virtual ~MaterialManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void PurgeExpired();
};

}



// FUNCTION: 0x004F7E40
void Graphics::MaterialManager::PurgeExpired()
{
    Multithreading::ScopedLock guard(&lock, false);
    guard.Lock(-1);
    std::vector<Multithreading::SynchSafePointer<Graphics::Material> >* vec = &this->IMemoryFootprint_data;
    unsigned index = vec->size();
    while (index != 0) {
        --index;
        if (vec->AtOrDefault(index).ptr == 0) vec->erase_at(index);
    }
    guard.Unlock();
}



