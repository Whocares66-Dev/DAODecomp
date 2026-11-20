namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
}

namespace std {
template<class T>
class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* _Myend;
    void reserve(unsigned int n);
    void ReserveIfLarger(unsigned int n);
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttributeInt;

// FUNCTION: 0x00756510 std::vector<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::ReserveIfLarger
template<> void std::vector<AttributeInt>::ReserveIfLarger(unsigned int n)
{
    int count;
    if (first == 0) {
        count = 0;
    } else {
        count = (char*)last - (char*)first;
        count >>= 4;
    }
    if (n > (unsigned int)count) {
        reserve(n);
    }
}
