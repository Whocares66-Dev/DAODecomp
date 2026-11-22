// Candidate for 0x007A1E70 CSSubActionHandler::WaitForAnimationLength.

// Supply the integer accessor declaration missing from the verified header.
// This adds no fields or virtual slots to CDataArrays.
#define WriteToSave(a, b, c) WriteToSave(a, b, c); unsigned short GetInteger(int index)
#include "SubAction.h"
#undef WriteToSave

class CCObject {
public:
    int AnimationLength(int id);
};

class CSSubActionHandler {
public:
    int pad0;
    int WaitForAnimationLength(void *subAction, void *owner);
};

// FUNCTION: 0x007A1E70
int CSSubActionHandler::WaitForAnimationLength(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CCObject *obj = (CCObject *)owner;
    int flag = sa->data->GetFlag(0);
    unsigned short id = sa->data->GetInteger(0);
    if (flag == 0) {
        sa->data->SetFlag(flag, 1);
        sa->durationMs = obj->AnimationLength(id);
        return 0;
    }
    return (sa->durationMs - sa->elapsedMs) <= 0;
}
