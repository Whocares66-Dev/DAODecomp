namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C> struct Attribute {
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    bool operator==(void* other);
    int operator!=(void* other);
};
}

// FUNCTION: 0x007B6970
int ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::operator!=(void* other)
{
    return !operator==(other);
}
