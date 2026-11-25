// Candidate for 0x00695F20 CCObject::QueueExecuteEffect.

#include "Stub.h"

#include "CGameEffect.h"

#include "CCObject.h"

// FUNCTION: 0x00695F20
void CCObject::QueueExecuteEffect(CGameEffect* param_1)
{
    CDataArrays* arr = new CDataArrays();
    if (param_1->durationType == 1) {
        int v = reinterpret_cast<Stub*>(param_1)->GetDword_0x34();
        arr->SetInteger(1, v);
        v = param_1->GetAnimationPriority();
        arr->SetInteger(2, v);
        arr->SetObject(1, param_1->creatorId);
    }
    QueueNewCommand(0x20, (int)arr, 1, 1, 0, -1, 1);
}
