namespace SmartData {
struct PointerMemberLookup {};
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

struct AbilityInstance;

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

// FUNCTION: 0x0062D160
void ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::Resize(unsigned int count)
{
    AbilityInstance* zero = 0;
    this->std::vector<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::resize(count, zero);
}
