struct Stub {
    void* GetAddress_0xC();
    void* CallVirtualSlot0(unsigned int token);
};

class AbilityInstance {};

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
extern int g_nullAttribute;

template <class T, class L, class S, class N>
class Attribute {
public:
    void* FindMember(unsigned int token);
};
}

// FUNCTION: 0x006A4990
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        return ((Stub*)(*p + 0x1c))->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}
