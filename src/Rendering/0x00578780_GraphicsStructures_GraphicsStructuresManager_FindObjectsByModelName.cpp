#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void push_back(const T&);
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
class ECString { public: bool EqualsNoCase(ECString*); };
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void Clear(bool);
    __forceinline T& operator[](unsigned i) { if (i < this->size()) return std::vector<T>::operator[](i); return s_default; }
};
}
namespace Multithreading {

class ScopedLock { public: int pad[2]; ScopedLock(void*,bool); ~ScopedLock(); bool Lock(int); };
}
namespace GraphicsStructures {
class Object {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual ECBase::ECString* vf0C();
};
class GraphicsStructuresManager {
public:
    int pad0[0x78/4];
    ECBase::ECDynArray<Object*> objects;
    Multithreading::Mutex mutex88;
    bool FindObjectsByModelName(ECBase::ECString* name, ECBase::ECDynArray<unsigned int>* out);
};
}
// FUNCTION: 0x00578780
bool GraphicsStructures::GraphicsStructuresManager::FindObjectsByModelName(ECBase::ECString* name, ECBase::ECDynArray<unsigned int>* out)
{
    Multithreading::ScopedLock lock(&mutex88, false);
    lock.Lock(-1);
    out->Clear(false);
    unsigned count = objects.size();
    for (unsigned i=0; i<count; ++i) {
        if (objects[i]->vf0C()->EqualsNoCase(name))
            out->push_back((const unsigned int&)objects[i]);
    }
    if (out->size() > 0) return true;
    return false;
}
