#include "CCAreaOfEffectObject.h"
#include "Gff4/BlockRef.h"
namespace Gff4 {
}



// FUNCTION: 0x007E4C70
void CCAreaOfEffectObject::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* this_00 = (Gff4::BlockRef*)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    this_00->SetInt32(0x40db, &this->areaEffectId);
    *(unsigned char*)&saveStruct = this->shape;
    this_00->SetUInt8(0x40dc, &saveStruct);
    this_00->SetFloat(0x40dd, &this->radius);
    this_00->SetFloat(0x40de, &this->width);
    this_00->SetFloat(0x40df, &this->length);
    saveStruct = (void*)this->creatorId;
    this_00->SetInt32(0x40e0, &saveStruct);
    saveStruct = (void*)this->durationMs;
    this_00->SetUInt32(0x40e1, &saveStruct);
    this_00->SetUInt8(0x40e2, &this->durationType);
    *(unsigned char*)&saveStruct = (unsigned char)this->placeAtOwnerPending;
    this_00->SetUInt8(0x40e3, &saveStruct);
    this_00->SetInt32(0x416e, &this->abilityId);
    this_00->SetInt32(0x416f, &this->flags);
    if (this_00->HasField(0x4170)) {
        *(unsigned char*)&saveStruct = (unsigned char)this->stationary;
        this_00->SetUInt8(0x4170, &saveStruct);
    }
}
