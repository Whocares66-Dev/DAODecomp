namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class A, class B, class C> struct Attribute { int pad[1]; };
}

namespace std {
template<class C>
bool operator==(const C& a, const C& b);
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    bool operator==(const ECDynArray& other) const;
};
}

// FUNCTION: 0x00633730
template<class T>
bool ECBase::ECDynArray<T>::operator==(const ECDynArray& other) const
{
    return std::operator==(*this, other);
}

bool test_instance_dummy(ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >& a,
                         ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >& b)
{
    return a == b;
}
