typedef unsigned int ObjectId;

namespace Gff4 {
class BlockRef {
public:
    int GetRawDword(unsigned int fieldId, unsigned int* value);
};
}

class CAIEvent {
public:
    virtual ~CAIEvent();
    int dueDay;
    int dueMilliseconds;
    ObjectId callerId;
    ObjectId targetId;
    int kind;
    void* data;
    int ReadBaseFromSave(Gff4::BlockRef* saveStruct);
    int ReadFromSaveWithData(Gff4::BlockRef* saveStruct);
    int ReadFromSave(Gff4::BlockRef* saveStruct);
};

// FUNCTION: 0x0079C0C0
int CAIEvent::ReadFromSave(Gff4::BlockRef* saveStruct)
{
    int result = 0;
    unsigned int local = 0;
    int type = saveStruct->GetRawDword(0x40fb, &local);
    switch (type) {
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 27:
        result = ReadBaseFromSave(saveStruct);
        break;
    case 10:
    case 24:
        result = ReadFromSaveWithData(saveStruct);
        break;
    default:
        break;
    }
    return result;
}
