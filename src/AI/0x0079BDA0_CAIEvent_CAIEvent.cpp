// Candidate for 0x0079BDA0 CAIEvent::CAIEvent.

typedef unsigned int ObjectId;

class CAIEvent {
public:
    CAIEvent();
    virtual ~CAIEvent();
    int dueDay;
    int dueMilliseconds;
    ObjectId callerId;
    ObjectId targetId;
    int kind;
    void* data;
};

// FUNCTION: 0x0079BDA0
CAIEvent::CAIEvent()
{
    dueDay = 0;
    dueMilliseconds = 0;
    callerId = 0xffffffff;
    targetId = 0xffffffff;
    kind = 0;
    data = 0;
}
