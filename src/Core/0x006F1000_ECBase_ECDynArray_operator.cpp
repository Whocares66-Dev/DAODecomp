namespace SmartData {
struct TlkString;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class A, class B, class C> struct Attribute;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    bool operator==(void* other);
    int operator!=(void* other);
};
}

// FUNCTION: 0x006F1000
int ECBase::ECDynArray<SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator!=(void* other)
{
    return !operator==(other);
}
