namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    unsigned short vfunction2();
    void* GetTextInto(void* out);
};

template <class T>
void ValueToString(void* value, void* out);
}

// FUNCTION: 0x004A1D60
template <>
void* SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned int v = (unsigned short)vfunction2();
    SmartData::ValueToString<short>(&v, out);
    return out;
}
