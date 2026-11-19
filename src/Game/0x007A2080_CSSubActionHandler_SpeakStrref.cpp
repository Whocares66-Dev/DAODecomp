// Candidate for 0x007A2080 CSSubActionHandler::SpeakStrref.

class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

class CSubActionOwner {
public:
    virtual void unkVirt0();
    virtual void unkVirt4();
    virtual void unkVirt8();
    virtual void unkVirtC();
    virtual int unkVirt10();
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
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
    CDataArrays *arrays = sa->arrays;
    CSubActionOwner *o = (CSubActionOwner *)owner;
    arrays->GetInteger(0);
    arrays->GetInteger(1);
    return o->unkVirt10() != 0 ? 1 : -1;
}
