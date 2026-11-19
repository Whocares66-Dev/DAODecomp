class AbilityInstance;

namespace SmartData {
struct PointerMemberLookup { int pad[1]; };
struct InternalStorage { int pad[1]; };
struct ObserverNotification { int pad[1]; };
template<class V, class L, class S, class N> class Attribute {
public:
    int pad[1];
};
}

namespace std {
template<class T> struct vector {
    void* operator=(void* other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[3];
};
}

namespace ECBase {
struct DynRange {
    int a;
    int b;
    int c;
    DynRange() { a = 0; b = 0; c = 0; }
    void Release();
    ~DynRange() { Release(); }
};

template<class T> class ECDynArray {
public:
    ECDynArray(void* other);
    int pad0;
    DynRange range;
};
}

// FUNCTION: 0x0062CD70
template<class T>
ECBase::ECDynArray<T>::ECDynArray(void* other)
{
    ((std::vector<T>*)this)->operator=(other);
}

template ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>;
