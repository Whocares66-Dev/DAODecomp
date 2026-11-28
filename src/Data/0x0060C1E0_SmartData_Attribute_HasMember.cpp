#include "SmartData/ObserverNotification.h"
namespace SmartData
{
class ObjectIDMemberLookup
{
};
class InternalStorage
{
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    unsigned int Get();
    bool HasMember(unsigned int a);
};
} // namespace SmartData

class SubObj
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual bool vf08(unsigned int a);
};

class GameObj
{
  public:
    char pad0[0x34];
    SubObj sub34;
};

class CClientExoApp
{
  public:
    GameObj *GetObjectById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x0060C1E0
template <>
bool SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int a)
{
    GameObj *o = g_clientExoApp->GetObjectById(Get());
    if (o != 0)
        return o->sub34.vf08(a);
    return false;
}
