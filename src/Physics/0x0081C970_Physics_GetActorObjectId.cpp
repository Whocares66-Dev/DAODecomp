#include "SmartData/Attribute.h"
class ActorRef {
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
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual short GetObjectKind();
    int* holder;
};

namespace Physics {
unsigned int __cdecl GetActorObjectId(ActorRef* p);
}

// FUNCTION: 0x0081C970
unsigned int __cdecl Physics::GetActorObjectId(ActorRef* p)
{
    if (p != 0 && p->holder != 0) {
        if (p->GetObjectKind() == 4) {
            return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)p->holder + 4))->Get();
        }
        return (unsigned int)*p->holder;
    }
    return 0xffffffff;
}
