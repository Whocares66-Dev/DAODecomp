namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class V, class A, class S, class N> class Attribute {
public:
    Attribute(const V& value);
    Attribute(const Attribute& other);
    ~Attribute() throw() {}
    int pad[4];
};
}

namespace std {
template<class T> struct vector {
    void resize(unsigned int newSize, T value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Resize(unsigned int count);
};
}

// FUNCTION: 0x007AF0A0
void ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::Resize(unsigned int count)
{
    this->std::vector<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::resize(count, SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>(0));
}
