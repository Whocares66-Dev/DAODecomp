namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* Get();
};
}

typedef SmartData::Attribute<struct AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AbilityAttr;

// FUNCTION: 0x0062BA50
bool operator==(AbilityAttr& a, AbilityAttr& b)
{
    void* x = a.Get();
    void* y = b.Get();
    return x == y;
}
