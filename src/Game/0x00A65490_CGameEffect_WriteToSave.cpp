#include <windows.h>

namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    bool HasField(unsigned int id);
    int x, y, z;
    BlockRef GetStructField(unsigned int id);
};
}

class CResGFF {
public:
    int WriteFieldBYTE(void* structRef, unsigned char value, const char* label);
    int WriteFieldWORD(void* structRef, unsigned short value, const char* label);
    int WriteFieldDWORD(void* structRef, unsigned int value, const char* label);
};

class CDataArrays {
public:
    char pad0[0x20];
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
};

struct Triple {
    int x, y, z;
};

struct Stub {
    int GetDword_0x34();
    int GetDword_0x3C();
};

class CGameEffect {
public:
    char pad0[0x20];
    int id;
    int effectType;
    int durationType;
    int duration;
    int elapsed;
    int unk34;
    int unk38;
    int unk3C;
    int creatorId;
    int abilityId;
    int unk48;
    int unk4C;
    int unk50;
    CDataArrays engineParams;
    int vfxHandle;
    int aoeObjectId;

    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
    int GetAnimationPriority();
};

// FUNCTION: 0x00A65490
void CGameEffect::WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef)
{
    Gff4::BlockRef* this_00 = (Gff4::BlockRef*)blockRef;
    Gff4::BlockRef a;
    Gff4::BlockRef b;

    void* ps = (void*)parentStruct;

    if ((*(int*)blockRef != 0) ? (a.x = 0, a.y = 0, a.z = 0, b.x = 0, b.y = 0, b.z = 0, true) : (a.x = 0, a.y = 0, a.z = 0, b.x = 0, b.y = 0, b.z = 0, false)) {
        blockRef = (void*)(unsigned int)id;
        this_00->SetInt32(0x40e5, &blockRef);
        blockRef = (void*)(unsigned int)effectType;
        this_00->SetInt32(0x40e6, &blockRef);
        blockRef = (void*)(unsigned int)durationType;
        this_00->SetInt32(0x40e7, &blockRef);
        blockRef = (void*)(unsigned int)duration;
        this_00->SetInt32(0x40e8, &blockRef);
        blockRef = (void*)(unsigned int)elapsed;
        this_00->SetInt32(0x40ea, &blockRef);
        blockRef = (void*)(unsigned int)((Stub*)this)->GetDword_0x34();
        this_00->SetInt32(0x40eb, &blockRef);
        blockRef = (void*)(unsigned int)GetAnimationPriority();
        this_00->SetInt32(0x40ec, &blockRef);
        blockRef = (void*)(unsigned int)creatorId;
        this_00->SetUInt32(0x40ed, &blockRef);
        blockRef = (void*)(unsigned int)abilityId;
        this_00->SetInt32(0x40ee, &blockRef);
        if (this_00->HasField(0x40f1)) {
            blockRef = (void*)(unsigned int)aoeObjectId;
            this_00->SetInt32(0x40f1, &blockRef);
        }
        if (this_00->HasField(0x40f3)) {
            blockRef = (void*)(unsigned int)((Stub*)this)->GetDword_0x3C();
            this_00->SetInt32(0x40f3, &blockRef);
        }
        a = this_00->GetStructField(0x4100);
        b = this_00->GetStructField(0x40f0);
    } else {
        ((CResGFF*)resGff)->WriteFieldDWORD(ps, id, "Id");
        ((CResGFF*)resGff)->WriteFieldWORD(ps, (unsigned short)effectType, "Type");
        ((CResGFF*)resGff)->WriteFieldBYTE(ps, (unsigned char)durationType, "DurationType");
        ((CResGFF*)resGff)->WriteFieldDWORD(ps, duration, "Duration");
        ((CResGFF*)resGff)->WriteFieldDWORD(ps, elapsed, "Time");
        ((CResGFF*)resGff)->WriteFieldDWORD(ps, creatorId, "CreatorId");
        ((CResGFF*)resGff)->WriteFieldDWORD(ps, abilityId, "AbilityId");
    }
    ((CDataArrays*)this)->WriteToSave(resGff, parentStruct, &a);
    engineParams.WriteToSave(resGff, parentStruct, &b);
}
