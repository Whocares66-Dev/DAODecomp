class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class ExplicitObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    bool HasMember(unsigned int key);
};
}

// FUNCTION: 0x005D7040
template <>
bool SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int key)
{
    int iVar1 = g_clientExoApp->GetObjectById(key);
    return iVar1 != 0;
}
