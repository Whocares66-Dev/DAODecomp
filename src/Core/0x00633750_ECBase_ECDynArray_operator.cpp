namespace ECBase {
template<class T> class ECDynArray {
public:
    bool operator==(void* other);
    int operator!=(void* other);
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C> struct Attribute { int pad[1]; };
}

// FUNCTION: 0x00633750
int ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator!=(void* other)
{
    return !operator==(other);
}
