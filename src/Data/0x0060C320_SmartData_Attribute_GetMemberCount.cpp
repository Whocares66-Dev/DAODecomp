namespace SmartData {
class ObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    unsigned int objectId0C;
    unsigned int GetMemberCount();
};
}

struct Sub34 {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual unsigned int vf40();
};

struct GameObject {
    char pad0[0x34];
    Sub34 sub34;
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0060C320
template <>
unsigned int SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    unsigned int id = objectId0C;
    GameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        Sub34* s = &obj->sub34;
        return s->vf40();
    }
    return 0;
}
