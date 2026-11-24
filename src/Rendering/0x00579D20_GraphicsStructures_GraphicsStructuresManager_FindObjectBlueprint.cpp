#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures { class ObjectBlueprint; }

namespace Multithreading {


}

namespace ECBase {


template<class T>
class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    int unkC;
    __forceinline int size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned i) { if (!(i < (unsigned)size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T* at(unsigned i) {
        if (first == 0 || i >= (unsigned)size()) return &s_default;
        return &(*this)[i];
    }
};
}

namespace GraphicsStructures {
class ObjectBlueprint;

class GraphicsStructuresManager {
public:
    int pad0[0x68 / 4];
    ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> > blueprints;
    int pad1[4];
    int mutex88;
    __forceinline Multithreading::SynchSafePointer<ObjectBlueprint>* Elem(unsigned i) { return blueprints.at(i); }

    Multithreading::SynchSafePointer<ObjectBlueprint> FindObjectBlueprint(void* name);
};
}

// FUNCTION: 0x00579D20
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::GraphicsStructuresManager::FindObjectBlueprint(void* name)
{
    Multithreading::ScopedLock lock((void*)&this->mutex88, false);
    lock.Lock(-1);
    unsigned count = blueprints.size();
    unsigned i = 0;
    if (i < count) {
        do {
            if (Elem(i)->target != 0) {
                if (Elem(i)->target != 0) {
                    ECBase::ECString* s = (ECBase::ECString*)((char*)Elem(i)->Get() + 8);
                    if (s->EqualsNoCase((ECBase::ECString*)name)) {
                        Multithreading::SynchSafePointer<ObjectBlueprint> local(*Elem(i));
                        local.CommitReference();
                        return local;
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    return Multithreading::SynchSafePointer<ObjectBlueprint>((void*)0);
}
