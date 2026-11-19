class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
extern int g_nullAttribute;

class ExplicitObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* FindMember(unsigned int key);
};
}

// FUNCTION: 0x005D7010
template <>
void* SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int key)
{
    int obj = g_clientExoApp->GetObjectById(key);
    if (obj != 0) {
        return (void*)(obj + 0x34);
    }
    return &SmartData::g_nullAttribute;
}
