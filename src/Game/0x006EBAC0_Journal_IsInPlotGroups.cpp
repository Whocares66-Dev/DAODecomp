#include "ECBase/ECString.h"

extern "C" void _ReadBarrier(void);
#pragma intrinsic(_ReadBarrier)

namespace ECBase {

template<class T> class ECDynArray {
public:
    struct Bounds {
        T* first;
        T* last;
        __forceinline Bounds(const Bounds& other) : first(other.first) { if (first) last = other.last; }
    };
    int unk0;
    Bounds storage;
    static T s_default;

    __forceinline unsigned size() const {
        Bounds bounds = storage;
        return bounds.first ? static_cast<unsigned>(bounds.last - bounds.first) : 0;
    }

    __forceinline T& operator[](unsigned i) const {
        if (i < size()) {
            T* base = storage.first;
            _ReadBarrier();
            return base[i];
        }
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup;
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class Lookup, class Storage = InternalStorage, class Notify = ObserverNotification>
class Attribute {
public:
    T* Get();
};
}

class PlotGroup {
public:
    char pad0[0x58];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> resRef;
};

class Journal {
public:
    char pad0[0xa0];
    typedef ECBase::ECDynArray<PlotGroup*> PlotGroups;
    SmartData::Attribute<PlotGroups, SmartData::IndexedPointerMemberLookup<PlotGroups> > plotGroups;
    bool IsInPlotGroups(ECBase::ECString* resref);
};

// FUNCTION: 0x006EBAC0
bool Journal::IsInPlotGroups(ECBase::ECString* resref) {
    unsigned i = 0;
    PlotGroups* groups = plotGroups.Get();
    for (; i < groups->size(); ++i) {
        if ((*groups)[i]->resRef.Get()->EqualsNoCase(resref))
            return true;
    }
    return false;
}

