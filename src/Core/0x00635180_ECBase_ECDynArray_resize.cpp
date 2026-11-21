namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class A = NoMemberLookup, class B = InternalStorage, class C = ObserverNotification> class Attribute {
public:
    int unk0[4];
    Attribute(const T& value);
    Attribute(const Attribute& other);
    ~Attribute() {}
};
}
namespace std {
template<class T> class vector {
public:
    void resize(unsigned int count, T value);
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void resize(unsigned int count);
};
}
// FUNCTION: 0x00635180
void ECBase::ECDynArray<SmartData::Attribute<bool>>::resize(unsigned int count)
{
    std::vector<SmartData::Attribute<bool>>::resize(count, SmartData::Attribute<bool>(false));
}


