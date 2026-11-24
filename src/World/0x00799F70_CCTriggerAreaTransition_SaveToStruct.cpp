#include "Gff4/BlockRef.h"
#include "CCTriggerAreaTransition.h"
namespace Gff4 {
}



// FUNCTION: 0x00799F70
void CCTriggerAreaTransition::SaveToStruct(void* saveStruct)
{
    CCTrigger::SaveToStruct(saveStruct);
    unsigned int v = this->loadScreenId;
    ((Gff4::BlockRef*)saveStruct)->SetInt32(0x3eee, &v);
}
