#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Graphics {
struct MaterialState;
}

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    int raw;
    int unk4;
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer() { Release(); }
    void Release();
    void CommitReference();
};
}

class Stub {
public:
    Stub* GetDword_0x0();
    ECBase::ECString* GetAddress_0x8();
};

namespace MaterialStateStorage {
template <class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    __forceinline unsigned size() { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T* ElemAt(unsigned i) {
        if (i < size())
            return &at(i);
        return &s_default;
    }
    __forceinline T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
};
}

namespace Graphics {
class MaterialStateManager {
public:
    virtual ~MaterialStateManager();
    MaterialStateStorage::vector<Multithreading::SynchSafePointer<Graphics::MaterialState> > IMemoryFootprint_data;
    int pad14[5];
    int unk28;
    Multithreading::SynchSafePointer<MaterialState> Load(ECBase::ECString* name, int x);
    Multithreading::SynchSafePointer<MaterialState> FindOrLoad(ECBase::ECString* name);
};
}

// FUNCTION: 0x004FC960
Multithreading::SynchSafePointer<Graphics::MaterialState> Graphics::MaterialStateManager::FindOrLoad(ECBase::ECString* name)
{
    unsigned count = IMemoryFootprint_data.size();
    for (unsigned i = 0; i < count; ++i) {
        Multithreading::SynchSafePointer<MaterialState>* e = IMemoryFootprint_data.ElemAt(i);
        if (e->raw != 0) {
            if (((Stub*)e)->GetDword_0x0()->GetAddress_0x8()->operator==(*name)) {
                Multithreading::SynchSafePointer<MaterialState> p(*e);
                p.CommitReference();
                return p;
            }
        }
    }
    Multithreading::SynchSafePointer<MaterialState> q = Load(name, unk28);
    q.CommitReference();
    return q;
}
