extern int g_emptyString;

namespace SmartData {
class NoMemberLookup {};
class CustomStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    float Get();
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x00735AD0
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    Get();
    return &g_emptyString;
}
