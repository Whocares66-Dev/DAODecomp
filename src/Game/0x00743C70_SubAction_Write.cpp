namespace Gff4 {
class BlockRef {
public:
    void SetUInt8(unsigned int fieldId, void* value);
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    void GetStructField(void* out, unsigned int id);
};
}

class CDataArrays {
public:
    int GetFlag(unsigned int index);
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
    void SetFlag(unsigned int index, int value);
};

class SubAction {
public:
    void Write(Gff4::BlockRef* structRef);
    int type;
    unsigned char uninterruptible;
    int savedField415D;
    int elapsedMs;
    int savedField415F;
    int durationMs;
    int startDelayMs;
    CDataArrays* data;
};

// FUNCTION: 0x00743C70
void SubAction::Write(Gff4::BlockRef* structRef)
{
    int local_10 = type;
    structRef->SetUInt32(0x415b, &local_10);
    unsigned char b = uninterruptible;
    structRef->SetUInt8(0x415c, &b);
    b = (unsigned char)savedField415D;
    structRef->SetUInt8(0x415d, &b);
    structRef->SetInt32(0x415e, &elapsedMs);
    structRef->SetInt32(0x415f, &savedField415F);
    structRef->SetInt32(0x4160, &durationMs);
    structRef->SetInt32(0x4161, &startDelayMs);
    int buf[3];
    structRef->GetStructField(buf, 0x4162);
    if (data != 0) {
        bool bl;
        int flag = 0;
        if (type == 0xe || type == 0xf || type == 4 || type == 0x34) {
            bl = true;
            flag = data->GetFlag(0);
            data->SetFlag(0, 0);
        } else {
            bl = false;
        }
        data->WriteToSave(0, 0, buf);
        if (bl) {
            data->SetFlag(0, flag);
        }
    }
}
