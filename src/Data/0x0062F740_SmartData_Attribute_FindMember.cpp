struct Stub {
    void* GetAddress_0xC();
    void* CallVirtualSlot0(unsigned int token);
};

namespace SmartData {
extern int g_nullAttribute;

class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* FindMember(unsigned int token);
};
}

class CCCreature;

// FUNCTION: 0x0062F740
template <>
void* SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        return ((Stub*)(*p + 0x34))->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}
