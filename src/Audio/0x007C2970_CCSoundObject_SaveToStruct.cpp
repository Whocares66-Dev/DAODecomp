#include "Gff4/BlockRef.h"
#include "CCSoundObject.h"



// FUNCTION: 0x007C2970
void CCSoundObject::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    blk->SetStringById(0x4204, &tagText);
    saveStruct = (void*)(unsigned int)active;
    blk->SetInt32(0x4205, &saveStruct);
    blk->SetStringById(0x4206, &sound);
    blk->SetFloat(0x4207, &position.x);
    blk->SetFloat(0x4208, &position.y);
    blk->SetFloat(0x4209, &position.z);
    blk->SetFloat(0x420a, &orientation.x);
    blk->SetFloat(0x420b, &orientation.y);
    blk->SetFloat(0x420c, &orientation.z);
    *(float*)&saveStruct = 1.0f;
    blk->SetFloat(0x420d, (float*)&saveStruct);
    blk->SetFloat(0x420e, &volume);
    blk->SetFloat(0x420f, &pitch);
    blk->SetInt32(0x4210, &fadeInMs);
    blk->SetInt32(0x4211, &fadeOutMs);
    blk->SetFloat(0x4212, &maxDistanceMult);
    blk->SetFloat(0x4213, &coneInside);
    blk->SetFloat(0x4214, &coneOutside);
    blk->SetFloat(0x4215, &coneVolume);
    blk->SetInt32(0x4216, &priority);
    saveStruct = (void*)(unsigned int)occludable;
    blk->SetInt32(0x4217, &saveStruct);
}
