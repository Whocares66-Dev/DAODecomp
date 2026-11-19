namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int Get();
    double GetNumber();
};
}

// FUNCTION: 0x00403A50
template <>
double SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    return (double)Get();
}
