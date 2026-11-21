struct Triple {
    int a;
    int b;
    int c;
};

namespace Gff4 {
class BlockRef {
public:
    int GetRawDword(unsigned int id, unsigned int* out);
    bool HasField(unsigned int id);
    bool IsFieldUnset(unsigned int id);
    Triple* GetStructField(void* out, unsigned int id);
};
}

class CResGFF {
public:
    unsigned int ReadFieldDWORD(void* structRef, const char* label, int* success, unsigned int defaultValue);
    unsigned short ReadFieldWORD(unsigned int* structHandle, const char* label, int* success, unsigned short defaultValue);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, const char* label, int* success, unsigned char defaultValue);
};

struct Stub {
    int GetDword_0x34();
    int GetDword_0x3C();
};

class CDataArrays {
public:
    char pad0[0x20];
    void ReadFromSave(CResGFF* resGff, unsigned int parentStruct, void* blockRef);
};

class CGameEffect : public CDataArrays {
public:
    int id;
    int effectType;
    int durationType;
    int duration;
    int elapsed;
    int animation;
    int animationPriority;
    int flags;
    int creatorId;
    int abilityId;
    int invalid;
    int syncState;
    unsigned char started;
    char pad54[3];
    CDataArrays engineParams;
    int vfxHandle;
    int aoeObjectId;

    void SetCreator(int id);
    int GetAnimationPriority();
    void ReadFromSave(CResGFF* resGff, unsigned int parentStruct, Gff4::BlockRef* blockRef);
};

// FUNCTION: 0x00A656F0
void CGameEffect::ReadFromSave(CResGFF* resGff, unsigned int parentStruct, Gff4::BlockRef* blockRef)
{
    Gff4::BlockRef* block = blockRef;
    Triple v1;
    Triple v2;
    Triple tmp;
    if (*(int*)block != 0) {
        v1.a = 0; v1.b = 0; v1.c = 0;
        v2.a = 0; v2.b = 0; v2.c = 0;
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
        v1 = *block->GetStructField(&tmp, 0x4100);
        if (block->HasField(0x40f0)) {
            v2 = *block->GetStructField(&tmp, 0x40f0);
            engineParams.ReadFromSave(resGff, parentStruct, &v2);
        }
    }
    else {
        v1.a = 0; v1.b = 0; v1.c = 0;
        v2.a = 0; v2.b = 0; v2.c = 0;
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
