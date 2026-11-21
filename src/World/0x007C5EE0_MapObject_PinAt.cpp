extern "C" void __cdecl _invalid_parameter_noinfo();

class MapLocation;

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* capacityEnd;
    static T s_default;

    __forceinline unsigned int size() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }

    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(first + n);
    }

    __forceinline T* GetAt(unsigned int n) {
        if (n < size())
            return &ElementAt(n);
        return &s_default;
    }
};
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup;
template<class T> class InternalStorage;
class ObserverNotification;
template<class T, template<class> class Lookup, template<class> class Storage, class Notification>
class Attribute {
public:
    char pad0[0x0c];
    T value;
    __declspec(noinline) T* Get() { return &value; }
};
}

class MapObject {
public:
    char pad0[0xD0];
    SmartData::Attribute<ECBase::ECDynArray<MapLocation*>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> locations;
    MapLocation* PinAt(unsigned int index);
};

// FUNCTION: 0x007C5EE0
MapLocation* MapObject::PinAt(unsigned int index) {
    ECBase::ECDynArray<MapLocation*>* arr = locations.Get();
    if (index < arr->size())
        return *locations.Get()->GetAt(index);
    return 0;
}
