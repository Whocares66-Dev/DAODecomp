struct Stub { void* GetAddress_0xC(); };
class ObjectIDMemberLookup {};
namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class T> class ECHashParams {}; }
namespace SmartData {
class IAttribute;
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void AddMember(unsigned int, void*);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    void NotifyIgnoringArgs(unsigned int a, unsigned int b);
};
}
class CCObject {
public:
    char pad0[0x34];
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> members;
};
class CClientExoApp { public: CCObject* GetObjectById(unsigned int id); };
extern CClientExoApp* g_clientExoApp;
// FUNCTION: 0x0060C210
template<>
void SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::NotifyIgnoringArgs(unsigned int a, unsigned int b)
{
    unsigned int* id = (unsigned int*)((Stub*)this)->GetAddress_0xC();
    CCObject* obj = g_clientExoApp->GetObjectById(*id);
    if (obj != 0) {
        unsigned int bb = (volatile unsigned int&)b;
        obj->members.AddMember(a, (void*)bb);
    }
    this->vf24();
}
