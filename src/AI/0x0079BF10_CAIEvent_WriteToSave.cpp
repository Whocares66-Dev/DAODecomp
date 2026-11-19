typedef unsigned int ObjectId;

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
    void WriteToSave(void* saveStruct);
};

// FUNCTION: 0x0079BF10
void CAIEvent::WriteToSave(void* saveStruct)
{
    switch (kind) {
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 27:
        WriteBaseToSave(saveStruct);
        break;
    case 10:
    case 24:
        WriteToSaveWithData(saveStruct);
        break;
    default:
        WriteBaseToSave(saveStruct);
        break;
    }
}
