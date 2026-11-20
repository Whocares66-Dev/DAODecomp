namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class V, class L, class S, class N> class Attribute {
public:
    Attribute(const bool& value);
    Attribute(const Attribute& other);
    char pad[16];
};
}

struct Guard {
    Guard() {}
    ~Guard();
};

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int n, T v);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    int pad0;
    T* first;
    T* last;
    T* capacityEnd;
    Guard guard;
};
}

// FUNCTION: 0x00635100
template<class T> ECBase::ECDynArray<T>::ECDynArray(unsigned int count)
    : first(0), last(0), capacityEnd(0)
{
    if (count > 0) {
        ((std::vector<T>*)this)->resize(count, T(false));
    }
}

template ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::ECDynArray(unsigned int);
