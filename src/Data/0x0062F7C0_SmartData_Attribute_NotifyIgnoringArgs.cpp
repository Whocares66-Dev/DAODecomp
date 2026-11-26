#include "SmartData/ObserverNotification.h"
#include "Stub.h"
#include "SmartData/InternalStorage.h"

namespace SmartData {
class PointerMemberLookup {};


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
    void NotifyIgnoringArgs(unsigned int a, unsigned int b);
};

class Observer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(unsigned int a, unsigned int b);
};
}

// FUNCTION: 0x0062F7C0
void SmartData::Attribute::NotifyIgnoringArgs(unsigned int a, unsigned int b)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        Observer* o = (Observer*)((char*)(*p) + 0x34);
        o->vf0C(a, b);
    }
    this->vf24();
}
