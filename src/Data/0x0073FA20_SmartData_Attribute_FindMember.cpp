struct Stub {
    void* GetAddress_0xC();
};

class Equipment {};
class ItemLocation {
public:
    int GetItemCount();
    void* GetItemAttributeByIndex(int index);
};

namespace SmartData {
extern int g_nullAttribute;
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* FindMember(unsigned int index);
};
}

// FUNCTION: 0x0073FA20
template <>
void* SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int index)
{
    ItemLocation* loc = *(ItemLocation**)((Stub*)this)->GetAddress_0xC();
    if (loc != 0) {
        unsigned int count = (unsigned int)loc->GetItemCount();
        if (index < count) {
            return loc->GetItemAttributeByIndex(index);
        }
    }
    return &g_nullAttribute;
}
