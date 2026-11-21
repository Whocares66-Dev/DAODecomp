class CDataArrays;

class CResGFF {
public:
    int GetStruct(int* outStruct, unsigned int* structHandle, char* label);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
    unsigned short ReadFieldWORD(unsigned int* structHandle, char* label, int* success, unsigned short defaultValue);
};

namespace Gff4 {
class BlockRef {
public:
    __declspec(noalias) unsigned char GetUInt8(unsigned int fieldId, unsigned char* defaultValue);
    bool HasField(unsigned int id);
    class Block* block; unsigned int unk4, offset;
    BlockRef GetStructField(unsigned int id);
};
}

void* operator_new(unsigned int size);

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void ReadFromSave(CResGFF* resGff, unsigned int parentStruct, Gff4::BlockRef* blockRef);
};

class Command {
public:
    unsigned short sequence;
    unsigned char type;
    CDataArrays* data;
    int signalComplete;
    int isStatic;
    int playerIssued;

    Command();
    int Read(CResGFF* dataNode, int key, Gff4::BlockRef& gffStruct);
    void SetType(unsigned char t);
    void SetSequence(unsigned short sequence);
};

// FUNCTION: 0x00744DF0
int Command::Read(CResGFF* dataNode, int key, Gff4::BlockRef& gffStruct)
{
    unsigned char def;
    Gff4::BlockRef local;
    if (gffStruct.block != 0) {
        Gff4::BlockRef* blk = &gffStruct;
        def = 0;
        SetType(blk->GetUInt8(0x4152, &def));
        def = 0;
        int v = blk->GetUInt8(0x4154, &def);
        isStatic = v;
        if (blk->HasField(0x4156)) {
            def = 0;
            int v2 = blk->GetUInt8(0x4156, &def);
            playerIssued = v2;
        }
        Gff4::BlockRef child = blk->GetStructField(0x4155);
        if (child.block == 0) {
            return true;
        }
        if (data == 0) {
            data = new CDataArrays();
        }
        data->ReadFromSave(0, 0, &child);
        return true;
    }
    int handle;
    dataNode->GetStruct(&handle, (unsigned int*)key, "CommandNode");
    def = dataNode->ReadFieldBYTE((unsigned int*)&handle, "CommandId", &key, 0);
    if (key == 1) {
        SetType(def);
    }
    unsigned short seq = dataNode->ReadFieldWORD((unsigned int*)&handle, "Id", &key, 0);
    if (key == 1) {
        SetSequence(seq);
    }
    unsigned int st = dataNode->ReadFieldBYTE((unsigned int*)&handle, "Static", &key, 0);
    if (key == 1) {
        isStatic = st;
    }
    if (data == 0) {
        return true;
    }
    local.block = 0;
    local.unk4 = 0;
    local.offset = 0;
    data->ReadFromSave(dataNode, (unsigned int)&handle, &local);
    return true;
}
