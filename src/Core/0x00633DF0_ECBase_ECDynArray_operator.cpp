namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C> struct Attribute {
    int pad0;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void FUN_00633920(void* other);
    void* operator=(void* other);
    int pad0;
};
}

// FUNCTION: 0x00633DF0
void* ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>::operator=(void* other)
{
    FUN_00633920(other);
    return this;
}
