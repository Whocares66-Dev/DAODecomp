#include "SmartData/Attribute.h"
#include "CCPlaceable.h"
#include "Gff4/BlockRef.h"
class ItemRepository;

namespace Gff4 {
}



class ItemRepository {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void SaveItemList(void* saveStruct, unsigned int label);
};


// keeps its own CCPlaceable: C2118 negative subscript

// FUNCTION: 0x0074D600
void CCPlaceable::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    saveStruct = (void*)GetMaxHealth();
    blk->SetInt32(0x3f7c, &saveStruct);
    saveStruct = (void*)GetHealth();
    blk->SetInt32(0x3f7b, &saveStruct);
    saveStruct = (void*)(unsigned int)state;
    blk->SetUInt16(0x3ee4, (unsigned short*)&saveStruct);
    *(unsigned char*)&saveStruct = interactive;
    blk->SetUInt8(0x3ee6, &saveStruct);
    *(unsigned char*)&saveStruct = isBodyBag != 0;
    blk->SetUInt8(0x40d9, &saveStruct);
    saveStruct = (void*)lootableObjectId;
    blk->SetUInt32(0x40da, &saveStruct);
    if (blk->HasField(0x3f7d)) {
        blk->SetInt32(0x3f7d, &treasureRank);
    }
    if (blk->HasField(0x3f82)) {
        blk->SetInt32(0x3f82, &pickLock);
    }
    if (blk->HasField(0x3f7e)) {
        blk->SetInt32(0x3f7e, &treasureCategory);
    }
    if (blk->HasField(0x3f81)) {
        blk->SetUInt16(0x3f81, &bodyBagAppearanceType);
    }
    if (blk->HasField(0x4047)) {
        *(unsigned char*)&saveStruct = isPlotGiver;
        blk->SetUInt8(0x4047, &saveStruct);
    }
    inventory.Get()->SaveItemList(blk, 0x3f5f);
    blk->SetInt32(0x4045, &teamId);
    if (blk->HasField(0x3f86)) {
        blk->SetFloat(0x3f86, &interactionRadius);
    }
    if (blk->HasField(0x3f83)) {
        *(unsigned char*)&saveStruct = trapDetected;
        blk->SetUInt8(0x3f83, &saveStruct);
    }
    if (blk->HasField(0x3f84)) {
        blk->SetInt32(0x3f84, &trapDetection);
    }
    if (blk->HasField(0x3f85)) {
        blk->SetInt32(0x3f85, &trapDisarm);
    }
}
