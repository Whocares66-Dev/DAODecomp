#include "ECBase/ECString.h"

// Supply the two accessor declarations missing from the shared header.
// This adds no data members and leaves its class layouts unchanged.
#include "SubAction.h"

class OwnerObj {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual int Poll();
};

class CSSubActionHandler {
public:
    int SpeakString(void *subAction, void *owner);
};

// FUNCTION: 0x007A1FC0
int CSSubActionHandler::SpeakString(void *subAction, void *owner)
{
    ECBase::ECString text;
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->data;
    text = *(ECBase::ECString*)arrays->GetString(0);
    arrays->GetInteger(0);
    int r = ((OwnerObj *)owner)->Poll();
    if (r == 0) {
        return -1;
    }
    return 1;
}
