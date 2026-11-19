typedef unsigned int ObjectId;

namespace Gff4 {
class BlockRef {
public:
    void GetStructField(void* out, unsigned int id);
};
}

class CScriptEvent {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    int ReadFromSave(Gff4::BlockRef* saveStruct);
    int pad[0x13];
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
    int ReadBaseFromSave(Gff4::BlockRef* saveStruct);
    int ReadFromSaveWithData(Gff4::BlockRef* saveStruct);
};

// FUNCTION: 0x0079C000
int CAIEvent::ReadFromSaveWithData(Gff4::BlockRef* saveStruct)
{
    int buf[3];
    int ok = ReadBaseFromSave(saveStruct);
    CScriptEvent* ev = new CScriptEvent();
    if (ev != 0) {
        saveStruct->GetStructField(buf, 0x410a);
        ok = ok & ev->ReadFromSave((Gff4::BlockRef*)buf);
    }
    void* result = ev;
    if (ok == 0) {
        delete ev;
        result = 0;
    }
    data = result;
    return ok;
}
