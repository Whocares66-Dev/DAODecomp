extern int g_emptyString;
extern int g_clientExoApp;

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};
class ObjectIDMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    unsigned int Get();
    void* GetMemberName(unsigned int key);
};
}

class MemberNameSource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void* GetMemberName(unsigned int key);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

// FUNCTION: 0x0060C2F0
template <>
void* SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    unsigned int id = Get();
    int obj = ((CClientExoApp*)g_clientExoApp)->GetObjectById(id);
    if (obj != 0) {
        MemberNameSource* src = (MemberNameSource*)(obj + 0x34);
        return src->GetMemberName(key);
    }
    return &g_emptyString;
}
