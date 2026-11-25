#include "SmartData/Attribute.h"
#include <intrin.h>
#pragma intrinsic(_ReadBarrier)



class Alert {
public:
    int pad0[0x58 / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> typeSetter;
};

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

class NotifList {
public:
    ECBase::ECDynArray<Alert*>* GetAddress_0xC();
};

class Notifications {
public:
    int pad0[0x68 / 4];
    NotifList alerts;
    int FindByType(int type);
};

// FUNCTION: 0x00628500
int Notifications::FindByType(int type)
{
    unsigned i = 0;
    ECBase::ECDynArray<Alert*>* v = alerts.GetAddress_0xC();
    while (i < v->size()) {
        if ((*v)[i]->typeSetter.Get() == type)
            return i;
        ++i;
    }
    return -1;
}
