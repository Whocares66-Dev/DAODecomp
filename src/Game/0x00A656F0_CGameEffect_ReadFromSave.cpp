#include "Gff4/BlockRef.h"

class CResGFF {
public:
    unsigned int ReadFieldDWORD(void* structRef, const char* label, int* success, unsigned int defaultValue);
    unsigned short ReadFieldWORD(unsigned int* structHandle, const char* label, int* success, unsigned short defaultValue);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, const char* label, int* success, unsigned char defaultValue);
};

#include "Stub.h"

#include "CGameEffect.h"

// FUNCTION: 0x00A656F0
void CGameEffect::ReadFromSave(CResGFF* resGff, unsigned int parentStruct, Gff4::BlockRef* blockRef)
{
    Gff4::BlockRef* block = blockRef;
    Gff4::BlockRef v1;
    Gff4::BlockRef v2;
    if (*(int*)block != 0) {
        v1.block = 0; v1.unk4 = 0; v1.offset = 0;
        v2.block = 0; v2.unk4 = 0; v2.offset = 0;
        blockRef = 0;
        this->id = block->GetRawDword(0x40e5, (unsigned int*)&blockRef);
        blockRef = (Gff4::BlockRef*)this->effectType;
        this->effectType = block->GetRawDword(0x40e6, (unsigned int*)&blockRef);
        blockRef = (Gff4::BlockRef*)this->durationType;
        this->durationType = block->GetRawDword(0x40e7, (unsigned int*)&blockRef);
        blockRef = (Gff4::BlockRef*)this->duration;
        this->duration = block->GetRawDword(0x40e8, (unsigned int*)&blockRef);
        blockRef = (Gff4::BlockRef*)this->elapsed;
        this->elapsed = block->GetRawDword(0x40ea, (unsigned int*)&blockRef);
        blockRef = (Gff4::BlockRef*)((Stub*)this)->GetDword_0x34();
        this->animation = block->GetRawDword(0x40eb, (unsigned int*)&blockRef);
        blockRef = (Gff4::BlockRef*)this->GetAnimationPriority();
        this->animationPriority = block->GetRawDword(0x40ec, (unsigned int*)&blockRef);
        blockRef = (Gff4::BlockRef*)this->creatorId;
        this->SetCreator(block->GetRawDword(0x40ed, (unsigned int*)&blockRef));
        blockRef = (Gff4::BlockRef*)this->abilityId;
        this->abilityId = block->GetRawDword(0x40ee, (unsigned int*)&blockRef);
        if (block->HasField(0x40f1)) {
            blockRef = (Gff4::BlockRef*)this->aoeObjectId;
            this->aoeObjectId = block->GetRawDword(0x40f1, (unsigned int*)&blockRef);
        }
        if (!block->IsFieldUnset(0x40f3)) {
            blockRef = (Gff4::BlockRef*)((Stub*)this)->GetDword_0x3C();
            this->flags = block->GetRawDword(0x40f3, (unsigned int*)&blockRef);
        }
        v1 = block->GetStructField(0x4100);
        if (block->HasField(0x40f0)) {
            v2 = block->GetStructField(0x40f0);
            engineParams.ReadFromSave(resGff, parentStruct, &v2);
        }
    }
    else {
        v1.block = 0; v1.unk4 = 0; v1.offset = 0;
        v2.block = 0; v2.unk4 = 0; v2.offset = 0;
        this->id = resGff->ReadFieldDWORD((void*)parentStruct, "Id", (int*)&blockRef, 0);
        this->effectType = resGff->ReadFieldWORD((unsigned int*)parentStruct, "Type", (int*)&blockRef, 0);
        this->durationType = resGff->ReadFieldBYTE((unsigned int*)parentStruct, "DurationType", (int*)&blockRef, 0);
        this->duration = resGff->ReadFieldDWORD((void*)parentStruct, "Duration", (int*)&blockRef, 0);
        this->elapsed = resGff->ReadFieldDWORD((void*)parentStruct, "Time", (int*)&blockRef, 0);
        this->SetCreator(resGff->ReadFieldDWORD((void*)parentStruct, "CreatorId", (int*)&blockRef, 0));
        this->abilityId = resGff->ReadFieldDWORD((void*)parentStruct, "AbilityId", (int*)&blockRef, 0);
    }
    CDataArrays::ReadFromSave(resGff, parentStruct, &v1);
}
