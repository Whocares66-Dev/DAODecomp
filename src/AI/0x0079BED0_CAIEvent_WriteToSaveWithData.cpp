// Candidate for 0x0079BED0 CAIEvent::WriteToSaveWithData. Check: python tools/daocheck.py <this file>

typedef unsigned int ObjectId;

namespace Gff4 {
class BlockRef {
public:
    void GetStructField(void* out, unsigned int id);
};
}

class CScriptEvent {
public:
    void WriteToSave(void* handle);
};

class CAIEvent {
public:
    virtual ~CAIEvent();
    int dueDay;
    int dueMilliseconds;
    ObjectId callerId;
    ObjectId targetId;
    int kind;
    void* data;
    void WriteBaseToSave(void* saveStruct);
    void WriteToSaveWithData(void* saveStruct);
};

// FUNCTION: 0x0079BED0
void CAIEvent::WriteToSaveWithData(void* saveStruct)
{
    int local[3];
    WriteBaseToSave(saveStruct);
    if (data != 0) {
        reinterpret_cast<Gff4::BlockRef*>(saveStruct)->GetStructField(local, 0x410a);
        reinterpret_cast<CScriptEvent*>(data)->WriteToSave(local);
    }
}
