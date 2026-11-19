class CClientExoApp;
class CObjectStub;

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class ObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    unsigned int Get();
    int GetMemberId(unsigned int a);
};
}

class CClientExoApp {
public:
    CObjectStub* GetObjectById(unsigned int id);
};

class SubObject {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual int vf06(unsigned int a);
};

// FUNCTION: 0x0060C2C0
template <>
int SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(unsigned int a)
{
    unsigned int id = Get();
    CObjectStub* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        return ((SubObject*)((char*)obj + 0x34))->vf06(a);
    }
    return 0;
}
