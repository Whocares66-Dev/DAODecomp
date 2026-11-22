// Candidate for 0x007A2080 CSSubActionHandler::SpeakStrref.

// This accessor is named GetInteger at 0x00A5A220.
#define GetFlag GetInteger
#include "SubAction.h"
#undef GetFlag

class CSubActionOwner {
public:
    virtual void unkVirt0();
    virtual void unkVirt4();
    virtual void unkVirt8();
    virtual void unkVirtC();
    virtual int unkVirt10();
};

class CSSubActionHandler {
public:
    int pad0;
    int SpeakStrref(void *subAction, void *owner);
};

// FUNCTION: 0x007A2080
int CSSubActionHandler::SpeakStrref(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->data;
    CSubActionOwner *o = (CSubActionOwner *)owner;
    arrays->GetInteger(0);
    arrays->GetInteger(1);
    return o->unkVirt10() != 0 ? 1 : -1;
}
