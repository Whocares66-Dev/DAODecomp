extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/ScopedLock.h"

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* ptr;
    int unk4;
    T* Get();
};
}
namespace GraphicsStructures {
class ObjectBlueprint : public Graphics::IMemoryFootprint {};
class Object : public Graphics::IMemoryFootprint {};
class Morph { public: virtual void GetMemoryFootprint(int*, int*); };
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline int GetSize() const {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T& checked(unsigned i) {
        if (!(i < (unsigned)GetSize())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (first == 0 || i >= (unsigned)GetSize()) return s_default;
        return checked(i);
    }
};
}
typedef Multithreading::SynchSafePointer<Graphics::IMemoryFootprint> FootprintPointer;
extern FootprintPointer DAT_00C31C1C;
template<> __forceinline FootprintPointer& ECBase::ECDynArray<FootprintPointer>::operator[](unsigned i) {
    if (first == 0 || i >= (unsigned)GetSize()) return DAT_00C31C1C;
    return checked(i);
}
namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned*, unsigned*);
    int unk4[17];
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Morph> > list48;
    ECBase::ECDynArray<FootprintPointer> list58;
    ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> > blueprints;
    ECBase::ECDynArray<Object*> objects;
    int mutex88;
};
}
// FUNCTION: 0x00573A00
void GraphicsStructures::GraphicsStructuresManager::GetMemoryFootprint(unsigned *a, unsigned *b)
{
    int systemBytes;
    int videoBytes;
    Multithreading::ScopedLock lock(&mutex88, false);
    lock.Lock(-1);
    *a = 0;
    *b = 0;
    *a += 0xf4;
    {
        int count = list58.GetSize();
        for (int i = 0; i < count; ++i) {
            if (list58[i].ptr) {
                list58[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *a += systemBytes;
                *b += videoBytes;
            }
        }
    }
    {
        int count = blueprints.GetSize();
        for (int i = 0; i < count; ++i) {
            if (blueprints[i].ptr) {
                blueprints[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *a += systemBytes;
                *b += videoBytes;
            }
        }
    }
    {
        int count = list48.GetSize();
        for (int i = 0; i < count; ++i) {
            if (list48[i].ptr) {
                list48[i].Get()->GetMemoryFootprint(&systemBytes, &videoBytes);
                *a += systemBytes;
                *b += videoBytes;
            }
        }
    }
    {
        int count = objects.GetSize();
        for (int i = 0; i < count; ++i) {
            if (objects[i]) {
                objects[i]->GetMemoryFootprint(&systemBytes, &videoBytes);
                *a += systemBytes;
                *b += videoBytes;
            }
        }
    }
}
