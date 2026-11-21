#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class CResGFF;
class CDataArrays;

namespace Gff4 {
class BlockRef {
public:
    int unk0, unk4, unk8;
    void SetUInt8(unsigned int fieldId, void* value);
    bool HasField(unsigned int id);
    BlockRef GetStructField(unsigned int id);
    void SetUInt16(unsigned int label, unsigned short* value);
};
}

class CResGFF {
public:
    int AddStructField(int* outStructIndex, void* structRef, char* label, unsigned int structType);
    int WriteFieldBYTE(void* structRef, unsigned char value, char* label);
    int WriteFieldWORD(void* structRef, unsigned short value, char* label);
};

class CDataArrays {
public:
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
};

class Command {
public:
    unsigned short sequence;
    unsigned char type;
    CDataArrays* data;
    int signalComplete;
    int isStatic;
    int playerIssued;

    int Write(CResGFF* gff, void* a2, Gff4::BlockRef& a3);
};

// FUNCTION: 0x007439C0
int Command::Write(CResGFF* gff, void* a2, Gff4::BlockRef& a3)
{
    Gff4::BlockRef* blk = &a3;
    if (blk->unk0 != 0) {
        blk->SetUInt8(0x4152, &type);
        blk->SetUInt16(0x4153, &sequence);
        unsigned char temp = (unsigned char)isStatic;
        blk->SetUInt8(0x4154, &temp);
        if (blk->HasField(0x4156)) {
            temp = (unsigned char)playerIssued;
            blk->SetUInt8(0x4156, &temp);
        }
        if (data != 0) {
            Gff4::BlockRef local = blk->GetStructField(0x4155);
            if (local.unk0 != 0) {
                data->WriteToSave(0, 0, &local);
                return 1;
            }
        }
    }
    else {
        int structIndex;
        gff->AddStructField(&structIndex, a2, "CommandNode", 0x7594);
        gff->WriteFieldBYTE((void*)&structIndex, type, "CommandId");
        gff->WriteFieldWORD((void*)&structIndex, sequence, "Id");
        gff->WriteFieldBYTE((void*)&structIndex, (unsigned char)isStatic, "Static");
        if (data != 0) {
            int local[3];
            local[0] = 0;
            local[1] = 0;
            local[2] = 0;
            data->WriteToSave(gff, (unsigned int)&structIndex, local);
        }
    }
    return 1;
}

