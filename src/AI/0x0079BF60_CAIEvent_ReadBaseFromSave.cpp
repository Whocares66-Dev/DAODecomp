// Candidate for 0x0079BF60 CAIEvent::ReadBaseFromSave.

typedef unsigned int ObjectId;

namespace Gff4 {
class BlockRef {
public:
    int GetRawDword(unsigned int id, unsigned int* out);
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
};

// FUNCTION: 0x0079BF60
int CAIEvent::ReadBaseFromSave(Gff4::BlockRef* saveStruct)
{
    unsigned int a = dueDay;
    dueDay = saveStruct->GetRawDword(0x40f7, &a);
    unsigned int b = dueMilliseconds;
    dueMilliseconds = saveStruct->GetRawDword(0x40f8, &b);
    callerId = saveStruct->GetRawDword(0x40f9, &callerId);
    targetId = saveStruct->GetRawDword(0x40fa, &targetId);
    b = kind;
    kind = saveStruct->GetRawDword(0x40fb, &b);
    data = 0;
    return true;
}
