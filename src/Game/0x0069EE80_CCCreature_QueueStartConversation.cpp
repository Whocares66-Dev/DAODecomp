// Candidate for 0x0069EE80 CCCreature::QueueStartConversation.

#include "CCCreature.h"
#include "CDataArrays.h"

// FUNCTION: 0x0069EE80
int CCCreature::QueueStartConversation(int targetId, void* name, int a, ECBase::ECString* b)
{
    CDataArrays* arr = new CDataArrays();
    arr->SetObject(0, targetId);
    arr->SetString(0, b);
    QueueNewCommand(0x12, (int)arr, (int)name, a, 0, -1, 1);
    return 1;
}
