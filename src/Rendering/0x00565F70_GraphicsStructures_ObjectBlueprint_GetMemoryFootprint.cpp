// Declare only the barrier intrinsic to avoid the SDK/intrin.h overload conflict.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
// The holder header carries a minimal vector declaration; keep it distinct
// from the standard library vector brought in by ECString.
#define vector HolderVector
#include "Multithreading/SynchSafePointerList.h"
#undef vector
namespace Multithreading {
// Folded helper: the sole argument is the holder-list base in ecx.
unsigned __fastcall GetVectorByteSize_0x8(const SynchSafePointerListBase* holders);
}
namespace ECBase {
template<class T> class ECDynArray;
template<> class ECDynArray<ECString> {
    typedef ECString T;
public:
    static T s_default;
    int unk0;
    T* volatile first;
    T* last;
    T* end;
    __forceinline unsigned size() const {
        T* f = first;
        return f ? last - f : 0;
    }
    __forceinline T& operator[](unsigned i) const;
};
__forceinline ECString& ECDynArray<ECString>::operator[](unsigned i) const {
    T* f = first;
    unsigned count = f ? last - f : 0;
    if (i < count) {
        T* item = first + i;
        _ReadWriteBarrier();
        return *item;
    }
    _ReadWriteBarrier();
    return s_default;
}
}
namespace GraphicsStructures {
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {};
class ObjectBlueprint : public Multithreading::SynchSafePointerList<ObjectBlueprint>, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectBlueprint();
    virtual void GetMemoryFootprint(int* total, int* other);
    std::wstring name8;
    ECBase::ECDynArray<ECBase::ECString> meshNames;
    int pad34[4];
    ObjectNodeBlueprint* rootNodeBlueprint;
    unsigned readerWord;
    std::wstring faceFxActorName;
};
}
// FUNCTION: 0x00565F70
void GraphicsStructures::ObjectBlueprint::GetMemoryFootprint(int* total, int* other) {
    __assume(this != 0);
    int* bytes = total;
    *bytes = 0;
    *other = 0;
    *bytes += Multithreading::GetVectorByteSize_0x8(this) + 0x160;
    *bytes += name8._Mysize * sizeof(wchar_t);
    for (unsigned i = 0; ; ++i) {
        ECBase::ECString* first = meshNames.first;
        unsigned n = first ? meshNames.last - first : 0;
        if (i >= n) break;
        *bytes += meshNames[i].size() * sizeof(wchar_t);
    }
    *bytes += faceFxActorName._Mysize * sizeof(wchar_t);
    int rootBytes, rootOther;
    rootNodeBlueprint->GetMemoryFootprint(&rootBytes, &rootOther);
    *bytes += rootBytes;
    *other += rootOther;
}
