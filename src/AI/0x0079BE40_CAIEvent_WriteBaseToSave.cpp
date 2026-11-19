// Candidate for 0x0079BE40 CAIEvent::WriteBaseToSave. Check: python tools/daocheck.py <this file>

typedef unsigned int ObjectId;

namespace Gff4 {
class BlockRef {
public:
    void SetUInt32(unsigned int fieldId, void* value);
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
    void WriteBaseToSave(Gff4::BlockRef* saveStruct);
};

// FUNCTION: 0x0079BE40
void CAIEvent::WriteBaseToSave(Gff4::BlockRef* saveStruct)
{
    int v = dueDay;
    saveStruct->SetUInt32(0x40f7, &v);
    void* p = (void*)dueMilliseconds;
    saveStruct->SetUInt32(0x40f8, &p);
    p = (void*)callerId;
    saveStruct->SetUInt32(0x40f9, &p);
    p = (void*)targetId;
    saveStruct->SetUInt32(0x40fa, &p);
    p = (void*)kind;
    saveStruct->SetUInt32(0x40fb, &p);
}
