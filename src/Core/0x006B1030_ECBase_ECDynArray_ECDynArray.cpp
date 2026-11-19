namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class A, class B, class C, class D> class Attribute { public: int pad[4]; };
}

namespace std {
template<class T> class vector {
public:
    vector() : first(0), last(0), end(0) {}
    void _Tidy();
    ~vector() { _Tidy(); }
    void* operator=(void* other);
    int pad0;
    int first;
    int last;
    int end;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(void* other);
};
}

// FUNCTION: 0x006B1030
template<class T> ECBase::ECDynArray<T>::ECDynArray(void* other)
{
    std::vector<T>::operator=(other);
}

template ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;
