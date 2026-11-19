namespace std {
template<class T> struct vector {
    void* operator=(void* other);
};
}

namespace SmartData {
template<class A, class B, class C, class D> struct Attribute;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
typedef Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> IntAttribute;
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x005E3540
void* ECBase::ECDynArray<SmartData::IntAttribute>::operator=(void* other)
{
    std::vector<SmartData::IntAttribute>::operator=(other);
    return this;
}
