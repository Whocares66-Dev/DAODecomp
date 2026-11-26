#include "SmartData/ObserverNotification.h"
namespace SmartData {
class ObjectIDMemberLookup {};
class InternalStorage {};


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
    virtual int vfunction20();
    int unk04[2];
    unsigned int value0C;
};
}

class Component {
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
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual int vf4C();
};

class GameObjectBase {
public:
    char pad0[0x34];
    Component sub34;
};

class CClientExoApp {
public:
    GameObjectBase* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0060C360
template <>
int SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vfunction20()
{
    unsigned int id = value0C;
    GameObjectBase* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        return obj->sub34.vf4C();
    }
    return 0;
}
