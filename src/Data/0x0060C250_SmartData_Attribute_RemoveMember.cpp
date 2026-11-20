struct Stub {
    void* GetAddress_0xC();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ObserverHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10(unsigned int a);
};

struct ObjWithHolder {
    char pad0[0x34];
    ObserverHolder holder;
};

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};
class ObjectIDMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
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
    void RemoveMember(unsigned int a);
};
}

typedef void (__thiscall *RemoveFn)(void* self, unsigned int a);

// FUNCTION: 0x0060C250
template <>
void SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RemoveMember(unsigned int a)
{
    unsigned int* p = (unsigned int*)((Stub*)this)->GetAddress_0xC();
    int obj = g_clientExoApp->GetObjectById(*p);
    if (obj != 0)
    {
        ((ObserverHolder*)(obj + 0x34))->vf10(*(volatile unsigned int*)&a);
    }
    this->vf24();
}
