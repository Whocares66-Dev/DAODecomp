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
    unsigned int GetSaveStructType();
    static unsigned int s_saveTemplateBase;
    static unsigned int s_saveTemplateScript;
};

// FUNCTION: 0x0079BDF0
unsigned int CAIEvent::GetSaveStructType()
{
    switch (kind) {
    case 10:
        return s_saveTemplateScript;
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
        return s_saveTemplateBase;
    case 27:
        return s_saveTemplateBase;
    default:
        return s_saveTemplateBase;
    }
}
