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

// FUNCTION: 0x004A97F0
template <>
double SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    unsigned int v = (unsigned int)Get();
    return (double)v;
}
