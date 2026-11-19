struct Stub {
    void* GetAddress_0xC();
    void* CallVirtualSlot0(unsigned int token);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
extern int g_nullAttribute;
class InternalStorage {};
class ObserverNotification {};
class ObjectIDMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* FindMember(unsigned int token);
};
}

// FUNCTION: 0x0060C150
void* SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    unsigned int* p = (unsigned int*)((Stub*)this)->GetAddress_0xC();
    int obj = g_clientExoApp->GetObjectById(*p);
    if (obj != 0) {
        return ((Stub*)(obj + 0x34))->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}
