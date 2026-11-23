#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T, std::allocator<T> > {
public:
    static T s_default;
    void Clear(bool);
    __forceinline T& operator[](unsigned i) { if (i < this->size()) return std::vector<T, std::allocator<T> >::operator[](i); return s_default; }
};
}
namespace Multithreading {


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
