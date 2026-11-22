// Candidate for 0x007A1F10 CSSubActionHandler::ForceFollowObject.

// Complete the nonvirtual accessor declarations missing from this version of
// the shared header, without replacing its CDataArrays definition or layout.
#define DefineSaveStruct(arg) DefineSaveStruct(arg); \
    int GetObject(unsigned int index); \
    float GetFloat(unsigned int index); \
    int GetInteger(unsigned int index)
#include "SubAction.h"
#undef DefineSaveStruct

class CCObject {
public:
    int AddSubAction41(void *owner, unsigned int targetId, float distance, int value, int front);
    int AddWaitSubAction(void *owner, int delayMs, int front);
    int AddApproachRangedSubAction(void *owner, unsigned int targetId, int flag1, float f0, float f1, int unused, int front);
};

class CSSubActionHandler {
public:
    int pad0[0x13];
    int ForceFollowObject(void *subAction, void *owner);
};

// FUNCTION: 0x007A1F10
int CSSubActionHandler::ForceFollowObject(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->data;
    unsigned int targetId = arrays->GetObject(0);
    float fVal = arrays->GetFloat(0);
    arrays->GetFloat(2);
    int value = arrays->GetInteger(0);
    int delayMs = arrays->GetInteger(1);
    if (owner == 0) {
        return -1;
    }
    CCObject *self = (CCObject *)this;
    self->AddSubAction41(owner, targetId, fVal, value, 1);
    self->AddWaitSubAction(owner, delayMs, 1);
    self->AddApproachRangedSubAction(owner, targetId, 1, 0.0f, 0.0f, 0, 0);
    return 0;
}
