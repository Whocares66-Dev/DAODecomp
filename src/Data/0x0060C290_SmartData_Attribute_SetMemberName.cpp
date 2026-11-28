#include "SmartData/ObserverNotification.h"
namespace SmartData
{
class ObjectIDMemberLookup
{
};
class InternalStorage
{
};

class MemberSink
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void SetMemberName(unsigned int a, unsigned int b);
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    void SetMemberName(unsigned int a, unsigned int b);
};
} // namespace SmartData

#include "Stub.h"

class HolderObject
{
  public:
    char pad0[0x34];
    SmartData::MemberSink sink;
};

class CClientExoApp
{
  public:
    HolderObject *GetObjectById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x0060C290
template <>
void SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::SetMemberName(unsigned int a, unsigned int b)
{
    unsigned int id = *(unsigned int *)((Stub *)this)->GetAddress_0xC();
    HolderObject *h = g_clientExoApp->GetObjectById(id);
    if (h)
        h->sink.SetMemberName(a, b);
}
