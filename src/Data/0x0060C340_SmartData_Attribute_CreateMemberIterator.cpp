class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

class ObjAt34 {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void* vf40();
    virtual void* vf44();
};

class GameObject {
public:
    char pad0[0x34];
    ObjAt34 sub34;
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xC];
    unsigned int value0C;
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x0060C340
template <>
void* SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    unsigned int id = value0C;
    GameObject* o = g_clientExoApp->GetObjectById(id);
    if (o != 0) {
        ObjAt34* s = &o->sub34;
        return s->vf44();
    }
    return 0;
}
